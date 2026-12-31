#include "SpeechAudio.h"

#include "AudioFileWriter.h"
#include "ClipReaderPool.h"
#include "MediaProbe.h"

#include <QDir>
#include <QUuid>
#include <QVector>

#include <cmath>

namespace drift {

namespace {
// Its own decode cursor, so a transcription scan never fights playback over the same file.
constexpr quint64 kSpeechScanStreamId = 0xA5'11'5C'A4'00'00'00'08ull;
} // namespace

std::vector<float> speech24kTo16k(const std::vector<float> &pcm)
{
    // Two samples out for every three in: a windowed sinc under 7.6 kHz, one set of weights for
    // each of the two positions a sample can fall on.
    constexpr int kHalf = 36;
    constexpr double kPi = 3.14159265358979323846;
    constexpr double kCut = 2.0 * 7600.0 / 24000.0;
    static const auto weights = [] {
        std::vector<std::vector<float>> w(2, std::vector<float>(2 * kHalf));
        for (int phase = 0; phase < 2; ++phase) {
            double sum = 0.0;
            for (int k = 0; k < 2 * kHalf; ++k) {
                const double x = k - kHalf + 1 - 0.5 * phase;
                const double window = 0.5 + 0.5 * std::cos(kPi * x / kHalf);
                const double sinc = std::abs(x) < 1e-9 ? 1.0 : std::sin(kPi * kCut * x) / (kPi * kCut * x);
                w[size_t(phase)][size_t(k)] = float(sinc * window);
                sum += sinc * window;
            }
            for (float &v : w[size_t(phase)])
                v = float(v / sum);
        }
        return w;
    }();
    const qint64 n = qint64(pcm.size());
    std::vector<float> out(size_t(n * 2 / 3));
    for (qint64 i = 0; i < qint64(out.size()); ++i) {
        const qint64 centre = i * 3 / 2;
        const std::vector<float> &w = weights[size_t(i % 2)];
        float v = 0.0f;
        for (int k = 0; k < 2 * kHalf; ++k) {
            const qint64 at = centre + k - kHalf + 1;
            if (at >= 0 && at < n)
                v += pcm[size_t(at)] * w[size_t(k)];
        }
        out[size_t(i)] = v;
    }
    return out;
}

std::vector<float> readMono16k(const QString &path, TimeUs inUs, TimeUs outUs,
                               const std::function<bool(double)> &progress, bool *cancelled)
{
    return readMono(path, inUs, outUs, kSpeechSampleRate, progress, cancelled);
}

std::vector<float> readMono(const QString &path, TimeUs inUs, TimeUs outUs, int sampleRate,
                            const std::function<bool(double)> &progress, bool *cancelled)
{
    if (cancelled)
        *cancelled = false;
    if (outUs < 0) {
        outUs = MediaProbe::probe(path).durationUs;
    }
    std::vector<float> mono;
    if (outUs <= inUs)
        return mono;

    const int chunkFrames = 30 * sampleRate;
    const TimeUs spanUs = outUs - inUs;
    mono.reserve(static_cast<size_t>((spanUs * sampleRate) / kUsPerSecond) + 16);
    QVector<float> stereo;
    TimeUs pos = inUs;
    while (pos < outUs) {
        const int frames = static_cast<int>(
            qMin<int64_t>(chunkFrames, ((outUs - pos) * sampleRate) / kUsPerSecond + 1));
        if (frames <= 0)
            break;
        stereo.resize(static_cast<qsizetype>(frames) * 2);
        const int got = ClipReaderPool::instance().readAudioInterleaved(
            path, kSpeechScanStreamId, pos, frames, sampleRate, stereo.data());
        if (got <= 0)
            break;
        const size_t base = mono.size();
        mono.resize(base + got);
        for (int i = 0; i < got; ++i)
            mono[base + i] = 0.5f * (stereo[i * 2] + stereo[i * 2 + 1]);
        pos += (static_cast<int64_t>(got) * kUsPerSecond) / sampleRate;
        if (progress && !progress(std::min(1.0, static_cast<double>(pos - inUs) / spanUs))) {
            if (cancelled)
                *cancelled = true;
            return {};
        }
    }
    return mono;
}

QString writeTempFlac16k(const std::vector<float> &pcm, QString *errorOut)
{
    const QString path = QDir::temp().filePath(
        QStringLiteral("drift-speech-%1.flac").arg(QUuid::createUuid().toString(QUuid::Id128).left(12)));
    AudioFileWriter writer;
    if (!writer.open(path, kSpeechSampleRate, 1, errorOut))
        return {};
    constexpr int kBlock = 1 << 16;
    for (size_t off = 0; off < pcm.size(); off += kBlock) {
        const int n = static_cast<int>(std::min<size_t>(kBlock, pcm.size() - off));
        if (!writer.writeFrames(pcm.data() + off, n, errorOut)) {
            writer.abort();
            return {};
        }
    }
    if (!writer.finish(errorOut))
        return {};
    return path;
}

} // namespace drift
