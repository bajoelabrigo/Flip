#include "QwenTts.h"

#include "GpuPackageParse.h"
#include "OrtSupport.h"
#include "QwenTokenizer.h"
#include "SpeechTail.h"

#include <QCoreApplication>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFloat16>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <random>

namespace drift {

namespace {

using drift::ort::ortPath;

const char *const kRequiredFiles[] = {
    "talker.onnx",     "talker.onnx_data", "predictor.onnx", "predictor.onnx_data", "decoder.onnx",
    "text_embed.bin",  "codec_embed.bin",  "vocab.json",     "merges.txt",
};
const char *const kSpeakerFile = "speaker.onnx"; // who speaks, from a recording: the voice model only

constexpr int kHidden = 2048;
constexpr int kHeads = 8;
constexpr int kHeadDim = 128;
constexpr int kTalkerLayers = 28;
constexpr int kPredictorLayers = 5;
constexpr int kPredictorRoom = QwenTts::kCodebooks + 1;
constexpr int kFirstBook = 3072;  // entries of the first codebook, control sounds included
constexpr int kOtherBook = 2048;
constexpr size_t kFrameSamples = 1920; // of sound, at 24 kHz
constexpr int kTextVocab = 151936;

// Control sounds of the first codebook.
constexpr int kSoundBegin = 2149, kSoundEnd = 2150, kSoundPad = 2148;
constexpr int kThink = 2154, kThinkBegin = 2156, kThinkEnd = 2157;
// Control words of the text.
constexpr int kTurnBegin = 151644, kTurnEnd = 151645, kTextPad = 151671, kTextBegin = 151672, kTextEnd = 151673;

// The settings the model was published with.
constexpr float kTemperature = 0.9f;
constexpr int kTopK = 50;
constexpr float kRepetitionPenalty = 1.05f;
constexpr int kMinFrames = 2;
constexpr quint32 kMaxOwnFrames = 375; // of a made-up voice's first words: half a minute
constexpr double kPitchDrift = 0.15;   // ln(Hz / Hz): farther than this it is heard as another person

constexpr quint32 kVoiceMagic = 0x56515744; // "DWQV"
constexpr quint32 kVoiceVersion = 1;
constexpr quint32 kMadeUpVersion = 2; // after the same, its sounds, words, description and pitch

struct Language
{
    const char *code;
    int id;
};
constexpr Language kLanguages[] = {{"de", 2053}, {"en", 2050}, {"es", 2054}, {"fr", 2061}, {"it", 2070},
                                   {"ja", 2058}, {"ko", 2064}, {"pt", 2071}, {"ru", 2069}, {"zh", 2055}};

int languageId(const QString &code)
{
    for (const Language &l : kLanguages) {
        if (code == QLatin1String(l.code))
            return l.id;
    }
    return 0;
}

int pickSound(const float *scores, int count, std::mt19937 &rng)
{
    std::vector<int> order(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i)
        order[size_t(i)] = i;
    const int top = std::min(kTopK, count);
    std::partial_sort(order.begin(), order.begin() + top, order.end(),
                      [scores](int a, int b) { return scores[a] > scores[b]; });
    std::vector<double> weights(static_cast<size_t>(top));
    for (int k = 0; k < top; ++k)
        weights[size_t(k)] = std::exp(double(scores[order[size_t(k)]] - scores[order[0]]) / kTemperature);
    std::discrete_distribution<int> pick(weights.begin(), weights.end());
    return order[size_t(pick(rng))];
}

// One of the two transformers, with its memory of the sentence. The graph writes each step in place,
// into the same buffers it reads, so a step costs the same at the end of a sentence as at the start.
struct Transformer
{
    std::unique_ptr<Ort::Session> session;
    int layers = 0;
    int room = 0; // steps the buffers hold
    int used = 0;
    std::vector<std::vector<float>> cache;
    std::vector<std::string> pastNames, presentNames;

    void setLayers(int count)
    {
        layers = count;
        pastNames.clear();
        presentNames.clear();
        for (int i = 0; i < count; ++i) {
            for (const char *kind : {"key", "value"}) {
                pastNames.push_back("past." + std::to_string(i) + "." + kind);
                presentNames.push_back("present." + std::to_string(i) + "." + kind);
            }
        }
    }
    void start(int steps)
    {
        used = 0;
        if (steps <= room)
            return;
        room = steps;
        cache.assign(size_t(layers) * 2, std::vector<float>(size_t(kHeads) * size_t(room) * kHeadDim));
    }
    // `embeds`: count x kHidden. Returns the first `outputs` of the graph.
    std::vector<Ort::Value> run(std::vector<float> &embeds, std::initializer_list<const char *> outputs,
                                int64_t *step = nullptr)
    {
        const Ort::MemoryInfo &mem = drift::ort::cpuMemory();
        const int64_t count = int64_t(embeds.size()) / kHidden;
        used += int(count);
        int32_t last = used - 1, total = used;
        const int64_t embedShape[] = {1, count, kHidden};
        const int64_t one[] = {1};
        const int64_t cacheShape[] = {1, kHeads, room, kHeadDim};

        std::vector<const char *> inNames{"inputs_embeds", "seqlens_k", "total_length"};
        std::vector<Ort::Value> in;
        in.push_back(Ort::Value::CreateTensor<float>(mem, embeds.data(), embeds.size(), embedShape, 3));
        in.push_back(Ort::Value::CreateTensor<int32_t>(mem, &last, 1, one, 1));
        in.push_back(Ort::Value::CreateTensor<int32_t>(mem, &total, 1, nullptr, 0));
        if (step) {
            inNames.push_back("step");
            in.push_back(Ort::Value::CreateTensor<int64_t>(mem, step, 1, one, 1));
        }
        std::vector<const char *> outNames(outputs);
        std::vector<Ort::Value> out;
        for (size_t i = 0; i < outNames.size(); ++i)
            out.emplace_back(nullptr);
        for (size_t i = 0; i < cache.size(); ++i) {
            inNames.push_back(pastNames[i].c_str());
            in.push_back(Ort::Value::CreateTensor<float>(mem, cache[i].data(), cache[i].size(), cacheShape, 4));
            outNames.push_back(presentNames[i].c_str());
            out.push_back(Ort::Value::CreateTensor<float>(mem, cache[i].data(), cache[i].size(), cacheShape, 4));
        }
        session->Run(Ort::RunOptions{nullptr}, inNames.data(), in.data(), in.size(), outNames.data(), out.data(),
                     out.size());
        out.erase(out.begin() + std::ptrdiff_t(outputs.size()), out.end());
        return out;
    }
};

} // namespace

static QString firstComplete(const QStringList &roots, bool withSpeaker)
{
    for (const QString &root : roots) {
        const auto there = [&root](const char *f) { return QFile::exists(QDir(root).filePath(QLatin1String(f))); };
        if (std::all_of(std::begin(kRequiredFiles), std::end(kRequiredFiles), there) && (!withSpeaker || there(kSpeakerFile)))
            return root;
    }
    return {};
}

QString resolveQwenTtsModelDir()
{
    return firstComplete(GpuPackageParse::defaultSearchPaths(QStringLiteral("DRIFT_QWEN_TTS_MODEL_DIR"),
                                                             QStringLiteral("models/qwen3-tts"), QStringLiteral("qwen-tts-model")),
                         true);
}

QString resolveQwenDesignModelDir()
{
    return firstComplete(GpuPackageParse::defaultSearchPaths(QStringLiteral("DRIFT_QWEN_DESIGN_MODEL_DIR"),
                                                             QStringLiteral("models/qwen3-design"), QStringLiteral("qwen-design-model")),
                         false);
}

QByteArray QwenVoice::serialize() const
{
    QByteArray out;
    QDataStream s(&out, QIODevice::WriteOnly);
    s.setByteOrder(QDataStream::LittleEndian);
    s.setFloatingPointPrecision(QDataStream::SinglePrecision);
    s << kVoiceMagic << (madeUp() ? kMadeUpVersion : kVoiceVersion) << quint32(speaker.size());
    for (const float v : speaker)
        s << v;
    if (madeUp()) {
        s << quint32(sounds.size());
        for (const int id : sounds)
            s << quint16(id);
        s << words << described << pitch;
    }
    return out;
}

std::optional<QwenVoice> QwenVoice::deserialize(const QByteArray &data)
{
    QDataStream s(data);
    s.setByteOrder(QDataStream::LittleEndian);
    s.setFloatingPointPrecision(QDataStream::SinglePrecision);
    quint32 magic = 0, version = 0, size = 0;
    s >> magic >> version >> size;
    const bool made = version == kMadeUpVersion;
    if (s.status() != QDataStream::Ok || magic != kVoiceMagic || (version != kVoiceVersion && !made)
        || (size != kHidden && !(made && size == 0)))
        return std::nullopt;
    QwenVoice v;
    v.speaker.resize(size);
    for (float &x : v.speaker)
        s >> x;
    if (made) {
        quint32 count = 0;
        s >> count;
        if (s.status() != QDataStream::Ok || count == 0 || count % QwenTts::kCodebooks != 0 || count > kMaxOwnFrames * QwenTts::kCodebooks)
            return std::nullopt;
        v.sounds.resize(count);
        for (quint32 i = 0; i < count; ++i) {
            quint16 id = 0;
            s >> id;
            if (id >= kOtherBook)
                return std::nullopt;
            v.sounds[i] = id;
        }
        s >> v.words >> v.described >> v.pitch;
        if (v.words.isEmpty())
            return std::nullopt;
    }
    if (s.status() != QDataStream::Ok)
        return std::nullopt;
    return v;
}

struct QwenTts::Impl
{
    explicit Impl(QwenTts::Model model) : model(model) {}

    const QwenTts::Model model;
    bool loaded = false;
    QString modelDir;
    QwenTokenizer tokenizer;
    Transformer talker, predictor;
    std::unique_ptr<Ort::Session> decoder;
    // The two embedding tables stay on disk and are read where needed: 450 MB that are not memory.
    QFile textFile, soundFile;
    const uchar *textTable = nullptr;
    const uchar *soundTable = nullptr;

    bool ensureLoaded(QString *err);
    bool mapTables(QString *err);
    // Adds the embedding to `out` (kHidden floats).
    void addWord(int id, float *out) const;
    void addSound(int book, int id, float *out) const;
    std::vector<float> decode(const std::vector<int> &codes);
    // A reading: frames x 16. `finished` false: the model never said it was done.
    // Spoken by `voice`, or by whoever `description` says when there is none.
    std::vector<int> speak(const QString &text, int language, const QwenVoice *voice, const QString &description, unsigned seed,
                           const std::function<bool(double)> &report, bool *cancelled, bool *finished);
};

bool QwenTts::Impl::mapTables(QString *err)
{
    textFile.setFileName(QDir(modelDir).filePath(QStringLiteral("text_embed.bin")));
    soundFile.setFileName(QDir(modelDir).filePath(QStringLiteral("codec_embed.bin")));
    const qint64 textSize = qint64(kTextVocab) * (kHidden + 4);
    const qint64 soundSize = qint64(kFirstBook + (QwenTts::kCodebooks - 1) * kOtherBook) * kHidden * 2;
    if (textFile.open(QIODevice::ReadOnly) && soundFile.open(QIODevice::ReadOnly) && textFile.size() == textSize
        && soundFile.size() == soundSize) {
        textTable = textFile.map(0, textSize);
        soundTable = soundFile.map(0, soundSize);
    }
    if (textTable && soundTable)
        return true;
    if (err)
        *err = QCoreApplication::translate("QwenTts", "The natural voice's files are damaged: install the extra again.");
    return false;
}

bool QwenTts::Impl::ensureLoaded(QString *err)
{
    if (loaded)
        return true;
    const bool designs = model == QwenTts::Model::Design;
    modelDir = designs ? resolveQwenDesignModelDir() : resolveQwenTtsModelDir();
    if (modelDir.isEmpty()) {
        if (err)
            *err = designs ? QCoreApplication::translate("QwenTts", "Voices from a description are not installed. Install them in Extras.")
                           : QCoreApplication::translate("QwenTts", "The natural voice is not installed. Install it in Extras.");
        return false;
    }
    if (!drift::ort::ensureLoaded(err) || !tokenizer.load(modelDir, err) || !mapTables(err))
        return false;
    Ort::Env &env = drift::ort::env();
    const QDir dir(modelDir);
    const bool ok = drift::ort::buildSessions(env, "tts", false, err, [&](Ort::SessionOptions &opts) {
        // The two networks take turns sixteen times a frame: threads that wait spinning for the next piece of
        // one get in the way of the other (a fifth faster without, measured).
        opts.AddConfigEntry("session.intra_op.allow_spinning", "0");
        const auto open = [&](const char *name) {
            return std::make_unique<Ort::Session>(env, ortPath(dir.filePath(QLatin1String(name))).c_str(), opts);
        };
        talker.session = open("talker.onnx");
        predictor.session = open("predictor.onnx");
        decoder = open("decoder.onnx");
    });
    if (!ok) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The natural voice could not be loaded: %1").arg(*err);
        return false;
    }
    talker.setLayers(kTalkerLayers);
    predictor.setLayers(kPredictorLayers);
    loaded = true;
    return true;
}

void QwenTts::Impl::addWord(int id, float *out) const
{
    const uchar *row = textTable + qint64(std::clamp(id, 0, kTextVocab - 1)) * (kHidden + 4);
    float scale = 0.0f;
    std::memcpy(&scale, row, 4);
    const auto *values = reinterpret_cast<const signed char *>(row + 4);
    for (int i = 0; i < kHidden; ++i)
        out[i] += float(values[i]) * scale;
}

void QwenTts::Impl::addSound(int book, int id, float *out) const
{
    const qint64 row = book == 0 ? id : qint64(kFirstBook) + qint64(book - 1) * kOtherBook + id;
    float values[kHidden];
    qFloatFromFloat16(values, reinterpret_cast<const qfloat16 *>(soundTable + row * kHidden * 2), kHidden);
    for (int i = 0; i < kHidden; ++i)
        out[i] += values[i];
}

std::vector<float> QwenTts::Impl::decode(const std::vector<int> &codes)
{
    const int64_t frames = int64_t(codes.size()) / QwenTts::kCodebooks;
    std::vector<int64_t> byBook(codes.size());
    for (int64_t f = 0; f < frames; ++f) {
        for (int64_t b = 0; b < QwenTts::kCodebooks; ++b)
            byBook[size_t(b * frames + f)] = codes[size_t(f * QwenTts::kCodebooks + b)];
    }
    const int64_t shape[] = {1, QwenTts::kCodebooks, frames};
    Ort::Value in = Ort::Value::CreateTensor<int64_t>(drift::ort::cpuMemory(), byBook.data(), byBook.size(), shape, 3);
    const std::vector<std::string> outs = drift::ort::sessionNames(*decoder, false);
    const char *inName = "codes";
    const char *outName = outs.front().c_str();
    auto result = decoder->Run(Ort::RunOptions{nullptr}, &inName, &in, 1, &outName, 1);
    const size_t n = result[0].GetTensorTypeAndShapeInfo().GetElementCount();
    const float *data = result[0].GetTensorData<float>();
    return {data, data + n};
}

std::vector<int> QwenTts::Impl::speak(const QString &text, int language, const QwenVoice *voice, const QString &description, unsigned seed,
                                      const std::function<bool(double)> &report, bool *cancelled, bool *finished)
{
    std::mt19937 rng{seed};
    *finished = false;
    std::vector<float> prompt;
    // One more step of the prompt: a word, a sound, or both.
    const auto step = [&prompt]() {
        prompt.resize(prompt.size() + kHidden, 0.0f);
        return prompt.data() + prompt.size() - kHidden;
    };
    // Who is to speak, asked for as one asks a person.
    std::vector<int> turn;
    const bool own = voice && voice->madeUp();
    if (!voice || own) {
        turn.push_back(kTurnBegin);
        for (const int id : tokenizer.encode(QStringLiteral("user\n") + (own ? voice->described : description)))
            turn.push_back(id);
        turn.push_back(kTurnEnd);
        for (const int id : tokenizer.encode(QStringLiteral("\n")))
            turn.push_back(id);
    }
    turn.push_back(kTurnBegin);
    for (const int id : tokenizer.encode(QStringLiteral("assistant\n")))
        turn.push_back(id);
    for (const int id : turn)
        addWord(id, step());
    // Language, then who speaks, over padding; the text begins with the last one.
    for (const int sound : {kThink, kThinkBegin, language, kThinkEnd}) {
        float *at = step();
        addWord(kTextPad, at);
        addSound(0, sound, at);
    }
    {
        float *at = nullptr;
        if (voice && !own) {
            at = step();
            addWord(kTextPad, at);
            for (int i = 0; i < kHidden; ++i)
                at[i] += voice->speaker[size_t(i)];
        }
        at = step();
        addWord(kTextBegin, at);
        addSound(0, kSoundPad, at);
    }

    // The text is read a word a frame while it is spoken, the first one with the sound that begins.
    std::vector<int> words = tokenizer.encode(text);
    words.push_back(kTextEnd);
    size_t nextWord = 1;
    if (own) {
        // It goes on from what it said when it was made up: those words and these first, then those sounds.
        std::vector<int> before = tokenizer.encode(voice->words + QLatin1Char(' '));
        before.insert(before.end(), words.begin(), words.end());
        for (const int id : before) {
            float *at = step();
            addWord(id, at);
            addSound(0, kSoundPad, at);
        }
        float *at = step();
        addWord(kTextPad, at);
        addSound(0, kSoundBegin, at);
        for (size_t f = 0; f + QwenTts::kCodebooks <= voice->sounds.size(); f += QwenTts::kCodebooks) {
            at = step();
            addWord(kTextPad, at);
            for (int b = 0; b < QwenTts::kCodebooks; ++b)
                addSound(b, voice->sounds[f + size_t(b)], at);
        }
        nextWord = words.size();
    } else {
        float *at = step();
        addWord(words.front(), at);
        addSound(0, kSoundBegin, at);
    }

    // Nobody takes this long to say it: past here it is murmur.
    const double expected = 6.0 + double(text.size()) * 0.95;
    const int maxFrames = int(24.0 + double(text.size()) * 2.4);
    talker.start(int(prompt.size() / kHidden) + maxFrames + 1);
    predictor.start(kPredictorRoom);

    std::vector<int> frames;
    std::vector<char> said(kFirstBook, 0);
    auto out = talker.run(prompt, {"hidden", "logits"});
    for (int f = 0; f < maxFrames; ++f) {
        const float *scores = out[1].GetTensorData<float>();
        std::vector<float> first(scores, scores + kFirstBook);
        for (int i = 0; i < kFirstBook; ++i) {
            float &s = first[size_t(i)];
            if (said[size_t(i)])
                s = s < 0 ? s * kRepetitionPenalty : s / kRepetitionPenalty;
            if (i >= kOtherBook && (i != kSoundEnd || f < kMinFrames))
                s = -1e9f;
        }
        const int sound = pickSound(first.data(), kFirstBook, rng);
        if (sound == kSoundEnd) {
            *finished = true;
            break;
        }
        said[size_t(sound)] = 1;
        frames.push_back(sound);

        // The other fifteen sounds of this frame, each knowing the ones before.
        std::vector<float> next(kHidden, 0.0f);
        addSound(0, sound, next.data());
        std::vector<float> in(size_t(kHidden) * 2, 0.0f);
        std::copy_n(out[0].GetTensorData<float>(), kHidden, in.begin());
        addSound(0, sound, in.data() + kHidden);
        predictor.used = 0;
        for (int64_t b = 0; b < QwenTts::kCodebooks - 1; ++b) {
            auto p = predictor.run(in, {"logits"}, &b);
            const int id = pickSound(p[0].GetTensorData<float>(), kOtherBook, rng);
            frames.push_back(id);
            in.assign(kHidden, 0.0f);
            addSound(int(b) + 1, id, in.data());
            for (int i = 0; i < kHidden; ++i)
                next[size_t(i)] += in[size_t(i)];
        }
        addWord(nextWord < words.size() ? words[nextWord] : kTextPad, next.data());
        if (nextWord < words.size())
            ++nextWord;
        if (!report(std::min(0.97, double(f + 1) / expected))) {
            *cancelled = true;
            return {};
        }
        out = talker.run(next, {"hidden", "logits"});
    }
    return frames;
}

QwenTts::QwenTts(Model model)
    : m_model(model)
    , d(std::make_unique<Impl>(model))
{
}

QwenTts::~QwenTts() = default;

void QwenTts::unload()
{
    d = std::make_unique<Impl>(m_model);
}

bool QwenTts::load(QString *err)
{
    if (d->ensureLoaded(err))
        return true;
    d = std::make_unique<Impl>(m_model); // nothing half open for the next try
    return false;
}

QStringList QwenTts::supportedLanguages()
{
    QStringList out;
    for (const Language &l : kLanguages)
        out << QLatin1String(l.code);
    return out;
}

std::optional<QwenVoice> QwenTts::encodeVoice(const std::vector<float> &pcm24k, QString *err)
{
    if (!load(err))
        return std::nullopt;
    std::vector<float> audio(pcm24k.begin(),
                             pcm24k.begin() + std::ptrdiff_t(std::min(pcm24k.size(), size_t(kSampleRate) * 20)));
    if (audio.size() < size_t(kSampleRate)) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The voice's recording is too short.");
        return std::nullopt;
    }
    // Only for a new voice: opened, used and given back.
    Ort::Env &env = drift::ort::env();
    std::unique_ptr<Ort::Session> speaker;
    if (!drift::ort::buildSessions(env, "tts", false, err, [&](Ort::SessionOptions &opts) {
            speaker = std::make_unique<Ort::Session>(
                env, ortPath(QDir(d->modelDir).filePath(QStringLiteral("speaker.onnx"))).c_str(), opts);
        }))
        return std::nullopt;
    try {
        const int64_t shape[] = {1, int64_t(audio.size())};
        Ort::Value in = Ort::Value::CreateTensor<float>(drift::ort::cpuMemory(), audio.data(), audio.size(), shape, 2);
        const std::vector<std::string> outs = drift::ort::sessionNames(*speaker, false);
        const char *inName = "audio";
        const char *outName = outs.front().c_str();
        auto who = speaker->Run(Ort::RunOptions{nullptr}, &inName, &in, 1, &outName, 1);
        if (who[0].GetTensorTypeAndShapeInfo().GetElementCount() != size_t(kHidden))
            throw Ort::Exception("unexpected voice size", ORT_FAIL);
        const float *data = who[0].GetTensorData<float>();
        QwenVoice v;
        v.speaker.assign(data, data + kHidden);
        return v;
    } catch (const Ort::Exception &e) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The voice could not be prepared: %1").arg(QString::fromUtf8(e.what()));
        return std::nullopt;
    }
}

std::vector<float> QwenTts::synthesize(const QString &text, const QString &lang, const QwenVoice &voice,
                                       const std::function<bool(double)> &progress, QString *err, unsigned variant)
{
    return read(text, lang, &voice, {}, progress, err, variant, nullptr);
}

void QwenVoice::dropStart(size_t samples, const std::vector<float> &rest)
{
    unheard += samples;
    const size_t frames = std::min(unheard / kFrameSamples, sounds.size() / QwenTts::kCodebooks);
    if (frames * QwenTts::kCodebooks < sounds.size()) {
        sounds.erase(sounds.begin(), sounds.begin() + std::ptrdiff_t(frames * QwenTts::kCodebooks));
        unheard -= frames * kFrameSamples;
    }
    pitch = float(speechPitch(rest, QwenTts::kSampleRate));
}

std::vector<float> QwenTts::design(const QString &text, const QString &lang, const QString &description,
                                   const std::function<bool(double)> &progress, QString *err, unsigned variant, QwenVoice *made)
{
    return read(text, lang, nullptr, description.simplified(), progress, err, variant, made);
}

std::vector<float> QwenTts::read(const QString &text, const QString &lang, const QwenVoice *voice, const QString &description,
                                 const std::function<bool(double)> &progress, QString *err, unsigned variant, QwenVoice *made)
{
    const bool own = voice && voice->madeUp();
    if (own && m_model != Model::Design) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "Voices from a description are not installed. Install them in Extras.");
        return {};
    }
    if (!load(err))
        return {};
    const int language = languageId(lang);
    if (language == 0) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The natural voice does not speak this language: %1").arg(lang);
        return {};
    }
    if (voice && !own && voice->speaker.size() != size_t(kHidden)) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The voice's recording is too short.");
        return {};
    }
    const QString words = text.simplified();
    if (words.isEmpty())
        return {};
    std::vector<float> best;
    double bestOff = 0.0;
    int goodOnes = 0;
    try {
        // A reading that never ends, or that ends before the words can fit, is said again.
        constexpr int kReadings = 3;
        for (int reading = 0; reading < kReadings; ++reading) {
            bool cancelled = false, finished = false;
            const std::vector<int> codes = d->speak(
                words, language, voice, description, variant * 31u + unsigned(reading) * 104729u + 1u,
                [&](double p) { return !progress || progress(p); }, &cancelled, &finished);
            if (cancelled)
                return {};
            if (codes.empty())
                continue;
            // The first second of a made-up voice is decoded with what came before it, so it does not start cold.
            std::vector<int> heard;
            if (own) {
                const size_t lead = std::min(voice->sounds.size(), size_t(25 * kCodebooks));
                heard.assign(voice->sounds.end() - std::ptrdiff_t(lead), voice->sounds.end());
            }
            const size_t before = heard.size() / kCodebooks * kFrameSamples;
            heard.insert(heard.end(), codes.begin(), codes.end());
            std::vector<float> wav = d->decode(heard);
            wav.erase(wav.begin(), wav.begin() + std::ptrdiff_t(std::min(before, wav.size())));
            const SpeechTail tail = findSpeechTail(wav, kSampleRate);
            wav.resize(std::min(wav.size(), tail.end + size_t(kSampleRate) * 15 / 100));
            const double least = double(words.size()) / 26.0; // seconds, at the fastest anyone reads
            const bool good = finished && !tail.droned && double(tail.end) / kSampleRate >= least;
            const size_t start = findSpeechStart(wav, kSampleRate);
            wav.erase(wav.begin(), wav.begin() + std::ptrdiff_t(start));
            if (!good) {
                if (goodOnes == 0 && wav.size() > best.size())
                    best = std::move(wav);
                continue;
            }
            // A made-up voice that came out higher or lower than itself is said once more, and the nearer one stays.
            const double pitch = own && voice->pitch > 0.0f ? speechPitch(wav, kSampleRate) : 0.0;
            const double off = pitch > 0.0 ? std::abs(std::log(pitch / double(voice->pitch))) : 0.0;
            if (goodOnes++ == 0 || off < bestOff) {
                bestOff = off;
                best = std::move(wav);
                if (made) {
                    const size_t frames = std::min({codes.size() / kCodebooks, tail.end / kFrameSamples + 1, size_t(kMaxOwnFrames)});
                    *made = {};
                    made->sounds.assign(codes.begin(), codes.begin() + std::ptrdiff_t(frames * kCodebooks));
                    made->words = words;
                    made->described = description;
                    made->unheard = start;
                    made->pitch = float(speechPitch(best, kSampleRate));
                }
            }
            if (off <= kPitchDrift || goodOnes == 2)
                break;
        }
    } catch (const Ort::Exception &e) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The sentence could not be spoken: %1").arg(QString::fromUtf8(e.what()));
        return {};
    }
    if (best.empty()) {
        if (err)
            *err = QCoreApplication::translate("QwenTts", "The sentence could not be spoken: %1").arg(words);
        return {};
    }
    if (progress && !progress(1.0))
        return {};
    return best;
}

} // namespace drift
