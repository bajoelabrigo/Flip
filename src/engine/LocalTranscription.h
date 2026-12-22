#pragma once

#include "core/Transcript.h"
#include "engine/SileroVad.h"

#include <QString>

#include <functional>
#include <memory>
#include <vector>

namespace drift {

struct LocalTranscribeOptions
{
    QString language; // empty = auto-detect
    bool align = true;
    bool vad = true;
    bool diarize = false;
    int numSpeakers = -1;
};

struct LocalTranscribeResult
{
    std::shared_ptr<Transcript> transcript;
    QString error;
    bool cancelled = false;
};

// Whisper for the words, the CTC aligner for when each was said, Silero VAD (when installed) to
// keep Whisper off silence and to tighten word edges, and the diarizer for who said it. pcm is
// 16 kHz mono starting at source time offsetUs; the transcript comes back in source time.
// Synchronous and heavy: run it on a job thread.
LocalTranscribeResult transcribeLocal(const std::vector<float> &pcm, TimeUs offsetUs,
                                      const LocalTranscribeOptions &options,
                                      const std::function<bool(double, const QString &)> &progress);

// Words of a Whisper segment with times spread by character count, the fallback when no aligner
// can place them. Exposed for tests.
QList<TranscriptWord> interpolatedWords(const QString &text, TimeUs startUs, TimeUs endUs);

// Drops the words at the end that the aligner placed with no sound behind them (Whisper's invented
// «Gracias.» or a repeated last syllable). Exposed for tests.
void dropUnheardTail(QList<TranscriptWord> &words);

// Drops the words at the end that fall where the speech map found no voice: over a silent tail Whisper
// invents «You you» the aligner cannot place, so dropUnheardTail keeps it (horizontal reel 6). Exposed for tests.
void dropSilentTail(QList<TranscriptWord> &words, const QList<VadRange> &speech);
// Where the sound last rises above -40 dBFS (0 when it never does): the end of the voice when there is
// no speech model. Exposed for tests.
TimeUs lastLoudUs(const std::vector<float> &pcm, int sampleRate);

} // namespace drift
