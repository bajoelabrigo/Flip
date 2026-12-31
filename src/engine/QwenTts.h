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

// A voice as this model needs it: who speaks, taken once from a recording of them.
struct QwenVoice
{
    std::vector<float> speaker; // [2048]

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

    QwenTts();
    ~QwenTts();

    bool load(QString *err);
    void unload();
    static QStringList supportedLanguages();

    // pcm: 24 kHz mono, at most the first 20 s are used. The model can also go on from the recording and
    // its words, but it often lost its way and sounded no closer to the voice (.98 either way).
    std::optional<QwenVoice> encodeVoice(const std::vector<float> &pcm24k, QString *err);

    // As ChatterboxTts::synthesize: progress returning false cancels (empty, *err untouched), a failure
    // is empty with *err set, and the same variant is always the same reading.
    std::vector<float> synthesize(const QString &text, const QString &lang, const QwenVoice &voice,
                                  const std::function<bool(double)> &progress, QString *err, unsigned variant = 0);

    QwenTts(const QwenTts &) = delete;
    QwenTts &operator=(const QwenTts &) = delete;

private:
    struct Impl;
    std::unique_ptr<Impl> d;
};

} // namespace drift
