#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <vector>

namespace drift {

// Where the speech of a generated sentence ends, in samples. A sentence the voice model never closes
// trails off in silence or in a steady murmur far below the voice (13 s of it at -33 dB after 3 s of
// speech at -10 dB). `droned` says that such a tail followed: the sentence probably went wrong.
struct SpeechTail {
    size_t end = 0;
    bool droned = false;
};

inline SpeechTail findSpeechTail(const std::vector<float> &wav, int sampleRate)
{
    constexpr float kQuiet = 0.008f;     // silence, sample by sample
    constexpr double kBelowVoice = 0.1;  // 20 dB under the loudest windows is not the voice
    SpeechTail tail;
    size_t last = wav.size();
    while (last > 0 && std::fabs(wav[last - 1]) < kQuiet)
        --last;
    tail.end = last;
    const size_t window = size_t(std::max(1, sampleRate / 20));
    if (last < window * 4)
        return tail;

    std::vector<double> level;
    for (size_t at = 0; at + window <= last; at += window) {
        double sum = 0.0;
        for (size_t k = at; k < at + window; ++k)
            sum += double(wav[k]) * double(wav[k]);
        level.push_back(std::sqrt(sum / double(window)));
    }
    // The voice's own level: its loudest windows, so that a long murmur does not lower it.
    std::vector<double> loudest = level;
    const size_t top = std::min<size_t>(4, loudest.size());
    std::partial_sort(loudest.begin(), loudest.begin() + std::ptrdiff_t(top), loudest.end(), std::greater<>());
    double voice = 0.0;
    for (size_t k = 0; k < top; ++k)
        voice += loudest[k] / double(top);

    size_t spoken = level.size();
    while (spoken > 0 && level[spoken - 1] < voice * kBelowVoice)
        --spoken;
    const size_t spokenEnd = spoken * window;
    // A soft last syllable is short; a second of it is not speech.
    if (last - spokenEnd > size_t(sampleRate)) {
        tail.end = spokenEnd;
        tail.droned = true;
    }
    return tail;
}

} // namespace drift
