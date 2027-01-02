#pragma once

#include <QByteArray>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>
#include <vector>

namespace drift {

// First root with the two files of VoxCPM2 (GGUF). Empty when none is.
QString resolveVoxModelDir();
// The program that runs it, which comes with the app: llama.cpp's llama-server (MIT). Empty when it is not there.
QString resolveVoxServer();

// A voice as this model needs it: somebody speaking, 24 kHz mono, and nothing to learn beforehand. A voice
// made up from a description is the recording of its first words.
struct VoxVoice
{
    std::vector<float> recording;
    bool empty() const { return recording.empty(); }
};

// VoxCPM2 (Apache-2.0) in a llama-server of our own: a hidden process that listens on this computer only,
// with a key made for it, and is closed by unload(), by the destructor or with the app. It goes to the
// graphics card, and to the processor when it cannot open or speak there. Synchronous; one caller at a time,
// from any thread.
class VoxTts
{
public:
    static constexpr int kSampleRate = 24000; // what the rest of the app speaks in; the model says it in 48 kHz

    VoxTts();
    ~VoxTts();

    bool load(QString *err);
    void unload();
    static bool present() { return !resolveVoxModelDir().isEmpty() && !resolveVoxServer().isEmpty(); }
    static QStringList supportedLanguages();

    // As ChatterboxTts::synthesize: progress returning false cancels (empty, *err untouched), a failure is
    // empty with *err set, and the same variant is always the same reading.
    std::vector<float> synthesize(const QString &text, const QString &lang, const VoxVoice &voice,
                                  const std::function<bool(double)> &progress, QString *err, unsigned variant = 0);

    // The text said by somebody who sounds as described (in English: it is what the model understands). Each
    // variant is another person.
    std::vector<float> design(const QString &text, const QString &lang, const QString &description,
                              const std::function<bool(double)> &progress, QString *err, unsigned variant = 0);

    // Brackets at the start of a text are a description to this model: a sentence that begins with them loses them.
    static QString plainWords(const QString &text);
    // A sentence that begins with a word English also has is begun in English («Miles de personas» came out «mailes»
    // four times of four, never further in). What to say before it so the model is already speaking the language;
    // empty when there is no need. It is cut off at the pause behind it.
    static QString leadFor(const QString &words, const QString &lang);
    // The sample where the sentence begins, behind the lead's pause; 0 when no pause tells them apart.
    static size_t findAfterLead(const std::vector<float> &pcm, int sampleRate);
    // Seconds the words can take at the slowest anybody reads; a reading that goes past it lost its way.
    static double longestSeconds(const QString &words, const QString &lang);
    static std::vector<float> halved(const std::vector<float> &pcm48k);
    static QByteArray wav(const std::vector<float> &pcm, int sampleRate);

    VoxTts(const VoxTts &) = delete;
    VoxTts &operator=(const VoxTts &) = delete;

private:
    std::vector<float> read(const QString &description, const QString &words, const QString &lang, const VoxVoice *voice,
                            const std::function<bool(double)> &progress, QString *err, unsigned variant);
    struct Impl;
    std::unique_ptr<Impl> d;
};

} // namespace drift
