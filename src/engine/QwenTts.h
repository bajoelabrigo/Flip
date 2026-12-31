#pragma once

#include <QByteArray>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace drift {

// First root with a complete Qwen3-TTS export (flip-addons/qwen_export.py). Empty when none is.
QString resolveQwenTtsModelDir();
// The same for the model that makes up a voice from a description (VoiceDesign, an extra of its own).
QString resolveQwenDesignModelDir();

// A voice as this model needs it. One that was recorded: who speaks, taken once from the recording. One made up
// from a description (0.43): its first words, the sounds they were, and the description, because the model that
// made it up goes on from there. From the recording alone a girl lost a quarter of her pitch (421 to 308 Hz).
struct QwenVoice
{
    std::vector<float> speaker; // [2048]; empty in a made-up voice

    std::vector<int> sounds; // frames x 16
    QString words;
    QString described;
    float pitch = 0.0f; // Hz, to notice a reading that came out as somebody else
    bool madeUp() const { return !sounds.empty(); }
    size_t unheard = 0; // samples left out of the recording ahead of its first sound; not saved
    // Forgets the first `samples` of its recording, where `rest` is what stays: a sigh kept there comes back in every reading.
    void dropStart(size_t samples, const std::vector<float> &rest);

    QByteArray serialize() const;
    static std::optional<QwenVoice> deserialize(const QByteArray &data);
};

// Qwen3-TTS 1.7B Base (Apache-2.0) on ONNX Runtime: a 28-layer talker says one sound of the frame, a
// 5-layer predictor its other fifteen, twelve and a half frames a second, and a decoder turns them
// into a wave. Synchronous and not thread-safe, like ChatterboxTts.
class QwenTts
{
public:
    static constexpr int kSampleRate = 24000;
    static constexpr int kCodebooks = 16;

    // Voice: speaks with a voice it is given. Design: VoiceDesign, a new one from a description of it.
    enum class Model { Voice, Design };

    explicit QwenTts(Model model = Model::Voice);
    ~QwenTts();

    bool load(QString *err);
    void unload();
    static QStringList supportedLanguages();

    // pcm: 24 kHz mono, at most the first 20 s are used. The model can also go on from the recording and
    // its words, but it often lost its way and sounded no closer to the voice (.98 either way).
    std::optional<QwenVoice> encodeVoice(const std::vector<float> &pcm24k, QString *err);

    // A made-up voice is spoken by Model::Design, a recorded one by Model::Voice.
    // As ChatterboxTts::synthesize: progress returning false cancels (empty, *err untouched), a failure
    // is empty with *err set, and the same variant is always the same reading.
    std::vector<float> synthesize(const QString &text, const QString &lang, const QwenVoice &voice,
                                  const std::function<bool(double)> &progress, QString *err, unsigned variant = 0);

    // Model::Design only: the text said by somebody who sounds as described, in any of its languages. Each
    // variant is another person; the same one always the same. `made`: that person, to go on speaking.
    std::vector<float> design(const QString &text, const QString &lang, const QString &description,
                              const std::function<bool(double)> &progress, QString *err, unsigned variant = 0,
                              QwenVoice *made = nullptr);

    QwenTts(const QwenTts &) = delete;
    QwenTts &operator=(const QwenTts &) = delete;

private:
    std::vector<float> read(const QString &text, const QString &lang, const QwenVoice *voice, const QString &description,
                            const std::function<bool(double)> &progress, QString *err, unsigned variant, QwenVoice *made);
    struct Impl;
    Model m_model;
    std::unique_ptr<Impl> d;
};

} // namespace drift
