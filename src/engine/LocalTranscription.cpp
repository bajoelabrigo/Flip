#include "LocalTranscription.h"

#include "CtcAligner.h"
#include "SileroVad.h"
#include "SpeakerDiarizer.h"
#include "SpeechAudio.h"
#include "WhisperTranscriber.h"

#include <QCoreApplication>
#include <QDebug>
#include <QFile>
#include <QRegularExpression>

#include <algorithm>
#include <cmath>

namespace drift {

namespace {

QStringList splitWords(const QString &text)
{
    return text.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
}

// Whisper and the aligner together hold ~1 GB; on a small machine let Whisper go first.
bool lowMemory()
{
    QFile meminfo(QStringLiteral("/proc/meminfo"));
    if (!meminfo.open(QIODevice::ReadOnly))
        return false;
    const QByteArray line = meminfo.readLine();
    const QList<QByteArray> parts = line.simplified().split(' ');
    return parts.size() >= 2 && parts.at(1).toLongLong() < 8LL * 1024 * 1024;
}

struct Segment
{
    TimeUs startUs = 0;
    TimeUs endUs = 0;
    QStringList words;
};

} // namespace

QList<TranscriptWord> interpolatedWords(const QString &text, TimeUs startUs, TimeUs endUs)
{
    const QStringList words = splitWords(text);
    QList<TranscriptWord> out;
    if (words.isEmpty())
        return out;
    int total = 0;
    for (const QString &w : words)
        total += std::max(1, static_cast<int>(w.size()));
    const TimeUs span = std::max<TimeUs>(1, endUs - startUs);
    TimeUs cursor = startUs;
    for (int i = 0; i < words.size(); ++i) {
        TranscriptWord w;
        w.text = words.at(i);
        w.startUs = cursor;
        w.endUs = i + 1 == words.size()
                      ? endUs
                      : cursor + static_cast<TimeUs>(static_cast<double>(std::max(1, static_cast<int>(words.at(i).size())))
                                                     / total * span);
        w.interpolated = true;
        cursor = w.endUs;
        out.append(w);
    }
    return out;
}

// Whisper likes to end on words nobody said: a closing «Gracias.», or the last syllable again
// («disfrutar. estar.»). The aligner finds no sound for them (score ~0, where real words score
// 0.7+), so a run of such words at the very end goes. Words the aligner did not place stay.
void dropUnheardTail(QList<TranscriptWord> &words)
{
    while (!words.isEmpty()) {
        const TranscriptWord &last = words.constLast();
        if (last.interpolated || std::isnan(last.confidence) || last.confidence >= 0.05f)
            break;
        words.removeLast();
    }
}

TimeUs lastLoudUs(const std::vector<float> &pcm, int sampleRate)
{
    // 20 ms frames; a frame is loud above -40 dBFS (RMS 0.01). Silence after it reads -90 dB.
    const size_t frame = static_cast<size_t>(std::max(1, sampleRate / 50));
    for (size_t end = pcm.size(); end >= frame; end -= frame) {
        double sum = 0.0;
        for (size_t i = end - frame; i < end; ++i)
            sum += double(pcm[i]) * pcm[i];
        if (std::sqrt(sum / double(frame)) > 0.01)
            return static_cast<TimeUs>(double(end) * 1'000'000.0 / sampleRate);
    }
    return 0;
}

void dropSilentTail(QList<TranscriptWord> &words, const QList<VadRange> &speech)
{
    if (speech.isEmpty())
        return;
    // By the middle of the word: words the aligner could not place share out their stretch, so the
    // first invented one starts where the last real word ends, inside the slack («Enjoy!» 8.2-8.72,
    // «You» 8.72-10.36 over a silence from 8.8 s).
    constexpr TimeUs kSlack = 200'000;
    const TimeUs lastVoice = speech.constLast().endUs + kSlack;
    while (!words.isEmpty() && (words.constLast().startUs + words.constLast().endUs) / 2 >= lastVoice)
        words.removeLast();
}

LocalTranscribeResult transcribeLocal(const std::vector<float> &pcmIn, TimeUs offsetUs,
                                      const LocalTranscribeOptions &options,
                                      const std::function<bool(double, const QString &)> &progress)
{
    LocalTranscribeResult result;
    auto report = [&](double f, const QString &status) { return !progress || progress(f, status); };
    if (pcmIn.empty()) {
        result.error = QStringLiteral("No audio");
        return result;
    }

    // 1. Speech map. Long stretches without speech are silenced before Whisper sees them: that is
    // where it invents text ("Thank you for watching").
    std::vector<float> pcm = pcmIn;
    QList<VadRange> speech;
    const bool haveVad = options.vad && SileroVad::modelPresent() && SileroVad::instance().available();
    if (haveVad) {
        if (!report(0.0, QCoreApplication::translate("LocalTranscription", "Finding speech…"))) {
            result.cancelled = true;
            return result;
        }
        const std::vector<float> probs = SileroVad::instance().probabilities(pcm);
        speech = vadSpeechRanges(probs, pcm.size(), VadParams{});
        constexpr TimeUs kKeep = 300'000;
        constexpr TimeUs kMinGap = 2'000'000;
        TimeUs cursor = 0;
        auto silence = [&](TimeUs a, TimeUs b) {
            if (b - a < kMinGap)
                return;
            const size_t from = speechUsToSamples(a + kKeep);
            const size_t to = std::min(pcm.size(), speechUsToSamples(b - kKeep));
            std::fill(pcm.begin() + static_cast<std::ptrdiff_t>(std::min(from, to)),
                      pcm.begin() + static_cast<std::ptrdiff_t>(to), 0.0f);
        };
        for (const VadRange &r : std::as_const(speech)) {
            silence(cursor, r.startUs);
            cursor = r.endUs;
        }
        silence(cursor, speechSamplesToUs(pcm.size()));
    }

    // 2. Words.
    WhisperTranscriber &whisper = WhisperTranscriber::instance();
    if (!whisper.available()) {
        result.error = whisper.lastError();
        return result;
    }
    const WhisperResult heard = whisper.transcribeSegments(
        pcm, [&](double f, const QString &s) { return report(0.05 + 0.6 * f, s); }, options.language);
    if (heard.cancelled) {
        result.cancelled = true;
        return result;
    }
    if (!heard.ok) {
        result.error = heard.error;
        return result;
    }
    const QString language = heard.language.isEmpty() ? options.language : heard.language;

    QList<Segment> segments;
    for (const SubtitleCue &cue : heard.cues) {
        const QStringList words = splitWords(cue.text);
        if (!words.isEmpty())
            segments.append({cue.startUs, cue.endUs, words});
    }

    auto transcript = std::make_shared<Transcript>();
    transcript->language = language;
    transcript->engine = QStringLiteral("whisper-small");
    transcript->createdAt = QDateTime::currentDateTimeUtc();

    // 3. When each word was said. Segments are batched into chunks of up to ~28 s so the aligner
    // sees context on both sides without its quadratic attention blowing up.
    const bool canAlign = options.align && CtcAligner::modelPresent(language);
    if (canAlign && lowMemory())
        whisper.unload();
    const double timingSpan = options.diarize ? 0.3 : 0.35;
    // Loading the aligner and placing the first chunk take a while with nothing said: the bar sat at
    // 67 % on Whisper's «Finishing up…» for ~20 s and looked hung (0.30 tests E49).
    if (canAlign && !report(0.66, QCoreApplication::translate("LocalTranscription", "Timing words…"))) {
        result.cancelled = true;
        return result;
    }
    CtcAligner &aligner = CtcAligner::instance();
    const bool alignerReady = canAlign && aligner.available(language);
    constexpr TimeUs kChunkMax = 28'000'000;
    constexpr TimeUs kWiden = 300'000;
    int aligned = 0;
    QList<int> wordSegment; // which Whisper segment each word came from
    for (int i = 0; i < segments.size();) {
        int j = i;
        while (j + 1 < segments.size() && segments.at(j + 1).endUs - segments.at(i).startUs <= kChunkMax)
            ++j;
        const TimeUs chunkStart = std::max<TimeUs>(0, segments.at(i).startUs - kWiden);
        const TimeUs chunkEnd = std::min(speechSamplesToUs(pcmIn.size()), segments.at(j).endUs + kWiden);
        QStringList chunkWords;
        for (int k = i; k <= j; ++k)
            chunkWords += segments.at(k).words;

        QList<AlignedWord> placed;
        if (alignerReady && i > 0
            && !report(0.65 + timingSpan * (static_cast<double>(i) / segments.size()),
                       QCoreApplication::translate("LocalTranscription", "Timing words…"))) {
            result.cancelled = true;
            return result;
        }
        if (alignerReady && chunkEnd - chunkStart <= kChunkMax + 2 * kWiden) {
            const size_t a = speechUsToSamples(chunkStart);
            const size_t b = std::min(pcmIn.size(), speechUsToSamples(chunkEnd));
            placed = aligner.align(pcmIn.data() + a, b - a, chunkWords, language);
        }

        int w = 0;
        for (int k = i; k <= j; ++k) {
            const Segment &seg = segments.at(k);
            QList<TranscriptWord> fallback = interpolatedWords(seg.words.join(QLatin1Char(' ')), seg.startUs, seg.endUs);
            for (int n = 0; n < seg.words.size(); ++n, ++w) {
                TranscriptWord word = fallback.at(n);
                if (w < placed.size() && placed.at(w).aligned) {
                    word.startUs = chunkStart + placed.at(w).startUs;
                    word.endUs = chunkStart + placed.at(w).endUs;
                    word.confidence = placed.at(w).score;
                    word.interpolated = false;
                    ++aligned;
                }
                word.type = isFillerWord(word.text) ? TranscriptTokenType::Filler : TranscriptTokenType::Word;
                transcript->words.append(word);
                wordSegment.append(k);
            }
        }
        if (!report(0.65 + timingSpan * (static_cast<double>(j + 1) / segments.size()),
                    QCoreApplication::translate("LocalTranscription", "Timing words…"))) {
            result.cancelled = true;
            return result;
        }
        i = j + 1;
    }

    // An unplaceable word sits between its placed neighbours rather than wherever Whisper's
    // segment interpolation put it, but never outside its own segment.
    for (int i = 0; i < transcript->words.size(); ++i) {
        TranscriptWord &w = transcript->words[i];
        if (!w.interpolated || aligned == 0)
            continue;
        const Segment &seg = segments.at(wordSegment.at(i));
        const TimeUs lo = i > 0 && wordSegment.at(i - 1) == wordSegment.at(i)
                              ? transcript->words.at(i - 1).endUs
                              : seg.startUs;
        int next = i + 1;
        while (next < transcript->words.size() && transcript->words.at(next).interpolated
               && wordSegment.at(next) == wordSegment.at(i))
            ++next;
        const TimeUs hi = next < transcript->words.size() && wordSegment.at(next) == wordSegment.at(i)
                              ? transcript->words.at(next).startUs
                              : seg.endUs;
        if (hi > lo) {
            const TimeUs share = (hi - lo) / (next - i);
            w.startUs = lo;
            w.endUs = lo + share;
        }
    }

    // Whisper likes to end on words nobody said (0.37, reel 6).
    if (aligned > 0)
        dropUnheardTail(transcript->words);
    // Over a silent end Whisper invents words the aligner cannot place («You you»): the speech map
    // knows nobody spoke there.
    if (haveVad) {
        dropSilentTail(transcript->words, speech);
    } else {
        // Without the speech model (most machines: it is an add-on), the sound itself says where the
        // voice ends: after the last loud moment there is only silence, and nothing to write.
        const TimeUs loud = lastLoudUs(pcmIn, kSpeechSampleRate);
        if (loud > 0)
            dropSilentTail(transcript->words, {VadRange{0, loud}});
    }

    // 3b. Whisper sometimes jumps over ten seconds of clear speech in the middle of a window (a verse
    // read aloud went missing, and Remove silences then cut it out). Listen again, on its own, to every
    // long stretch that sounds like the voice and has no words.
    for (const auto &gap : voicedGaps(pcmIn, kSpeechSampleRate, transcript->words)) {
        const TimeUs from = std::max<TimeUs>(0, gap.first - kWiden);
        const size_t a = speechUsToSamples(from);
        const size_t b = std::min(pcmIn.size(), speechUsToSamples(gap.second + kWiden));
        if (b <= a)
            continue;
        const std::vector<float> slice(pcmIn.begin() + static_cast<std::ptrdiff_t>(a),
                                       pcmIn.begin() + static_cast<std::ptrdiff_t>(b));
        const WhisperResult again = whisper.transcribeSegments(
            slice, [&](double, const QString &) {
                return report(0.65 + timingSpan, QCoreApplication::translate("LocalTranscription", "Timing words…"));
            }, language);
        if (again.cancelled) {
            result.cancelled = true;
            return result;
        }
        if (!again.ok)
            continue;
        QList<TranscriptWord> found;
        for (const SubtitleCue &cue : again.cues)
            found += interpolatedWords(cue.text, cue.startUs, cue.endUs);
        if (found.size() < 2)
            continue;
        if (alignerReady) {
            QStringList texts;
            for (const TranscriptWord &w : std::as_const(found))
                texts.append(w.text);
            const QList<AlignedWord> placed = aligner.align(slice.data(), slice.size(), texts, language);
            double score = 0.0;
            int count = 0;
            for (int n = 0; n < found.size() && n < placed.size(); ++n) {
                if (!placed.at(n).aligned)
                    continue;
                found[n].startUs = placed.at(n).startUs;
                found[n].endUs = placed.at(n).endUs;
                found[n].confidence = placed.at(n).score;
                found[n].interpolated = false;
                score += placed.at(n).score;
                ++count;
            }
            // Text the sound does not back up is the recogniser making it up over music or noise.
            if (count > 0 && score / count < 0.3)
                continue;
            aligned += count;
        }
        for (TranscriptWord &w : found) {
            w.startUs += from;
            w.endUs += from;
            if (w.endUs <= gap.first || w.startUs >= gap.second)
                continue; // the edges of the words on each side, heard twice
            w.type = isFillerWord(w.text) ? TranscriptTokenType::Filler : TranscriptTokenType::Word;
            transcript->words.append(w);
        }
        std::stable_sort(transcript->words.begin(), transcript->words.end(),
                         [](const TranscriptWord &x, const TranscriptWord &y) { return x.startUs < y.startUs; });
    }
    transcript->unheard = voicedGaps(pcmIn, kSpeechSampleRate, transcript->words);

    // Words don't run on into silence: Whisper and CTC both like to stretch a final word.
    if (!speech.isEmpty()) {
        for (TranscriptWord &w : transcript->words) {
            for (const VadRange &r : std::as_const(speech)) {
                if (w.startUs >= r.startUs - 100'000 && w.startUs < r.endUs) {
                    w.endUs = std::min(w.endUs, r.endUs + 100'000);
                    break;
                }
            }
            w.endUs = std::max(w.endUs, w.startUs + 1);
        }
    }

    std::stable_sort(transcript->words.begin(), transcript->words.end(),
                     [](const TranscriptWord &a, const TranscriptWord &b) { return a.startUs < b.startUs; });

    // 4. Who said it.
    if (options.diarize) {
        if (!SpeakerDiarizer::modelPresent()) {
            result.error = QStringLiteral("Speaker labels need the diarize-model addon");
            return result;
        }
        if (lowMemory()) {
            whisper.unload();
            aligner.unload();
        }
        SpeakerDiarizer &diarizer = SpeakerDiarizer::instance();
        if (!diarizer.available()) {
            result.error = diarizer.lastError();
            return result;
        }
        DiarizeParams params;
        params.numSpeakers = options.numSpeakers;
        bool cancelled = false;
        const QList<DiarizeSegment> turns = diarizer.diarize(
            pcmIn, params, [&](double f) { return report(0.95 + 0.05 * f, QCoreApplication::translate("LocalTranscription", "Telling speakers apart…")); },
            &cancelled);
        if (cancelled) {
            result.cancelled = true;
            return result;
        }
        assignSpeakers(*transcript, turns);
    }

    for (TranscriptWord &w : transcript->words) {
        w.startUs += offsetUs;
        w.endUs += offsetUs;
    }
    for (auto &gap : transcript->unheard) {
        gap.first += offsetUs;
        gap.second += offsetUs;
    }
    transcript->wordTimingsAligned = aligned > 0;
    if (transcript->wordTimingsAligned)
        transcript->engine += QStringLiteral("+ctc-") + language;
    if (haveVad)
        transcript->engine += QStringLiteral("+vad");
    result.transcript = transcript;
    report(1.0, QStringLiteral("Done"));
    return result;
}

} // namespace drift
