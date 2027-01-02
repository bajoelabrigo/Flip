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

// How high somebody speaks, in Hz: the middle one of their voiced moments, or 0 when there are none.
inline double speechPitch(const std::vector<float> &wav, int sampleRate)
{
    const size_t window = size_t(sampleRate) / 20, hop = size_t(sampleRate) / 50;
    const size_t shortest = size_t(sampleRate) / 500, longest = size_t(sampleRate) / 60;
    float peak = 0.0f;
    for (const float v : wav)
        peak = std::max(peak, std::abs(v));
    const double quiet = std::max(0.005, 0.12 * double(peak));
    std::vector<double> found;
    std::vector<float> x(window);
    for (size_t at = 0; at + window <= wav.size(); at += hop) {
        double mean = 0.0, energy = 0.0;
        for (size_t i = 0; i < window; ++i)
            mean += wav[at + i];
        mean /= double(window);
        for (size_t i = 0; i < window; ++i) {
            x[i] = wav[at + i] - float(mean);
            energy += double(x[i]) * x[i];
        }
        if (std::sqrt(energy / double(window)) < quiet)
            continue;
        double best = 0.0;
        size_t lag = 0;
        for (size_t k = shortest; k < longest; ++k) {
            float sum = 0.0f;
            for (size_t i = 0; i + k < window; ++i)
                sum += x[i] * x[i + k];
            if (sum > best) {
                best = sum;
                lag = k;
            }
        }
        if (lag > 0 && best > 0.5 * energy)
            found.push_back(double(sampleRate) / double(lag));
    }
    if (found.empty())
        return 0.0;
    const auto middle = found.begin() + std::ptrdiff_t(found.size() / 2);
    std::nth_element(found.begin(), middle, found.end());
    return *middle;
}

// How loud each stretch of `window` samples is, and the voice's own level: the mean of its loudest twenty.
inline std::vector<double> speechLevels(const std::vector<float> &wav, size_t window)
{
    std::vector<double> level(wav.size() / window, 0.0);
    for (size_t w = 0; w < level.size(); ++w) {
        for (size_t k = w * window; k < (w + 1) * window; ++k)
            level[w] += double(wav[k]) * double(wav[k]);
        level[w] = std::sqrt(level[w] / double(window));
    }
    return level;
}

inline double loudestLevel(std::vector<double> level)
{
    const size_t top = std::min<size_t>(20, level.size());
    std::partial_sort(level.begin(), level.begin() + std::ptrdiff_t(top), level.end(), std::greater<>());
    double sum = 0.0;
    for (size_t k = 0; k < top; ++k)
        sum += level[k] / double(top);
    return sum;
}

// Whether nobody speaks from `from` to the end: less than a second, and no more than the last
// quarter of a second of a word in it (a transcriber says a sentence ends a little before it does).
inline bool isSilentRest(const std::vector<float> &wav, size_t from, int sampleRate)
{
    if (from >= wav.size())
        return true;
    if (wav.size() - from >= size_t(sampleRate))
        return false;
    const size_t window = size_t(std::max(1, sampleRate / 100));
    const std::vector<double> level = speechLevels(wav, window);
    const double voice = loudestLevel(level);
    int loud = 0;
    for (size_t w = from / window; w < level.size(); ++w)
        loud += level[w] > 0.0 && level[w] >= voice * 0.06;
    return loud <= 25;
}

// Where the speech of a generated sentence starts, with a breath of air before it: silence ahead of the
// first word would add itself to the pause between sentences.
// The voice taking breath, 30 dB under itself, goes with that silence; a soft first consonant does not.
inline size_t findSpeechStart(const std::vector<float> &wav, int sampleRate)
{
    const size_t window = size_t(std::max(1, sampleRate / 100));
    const std::vector<double> level = speechLevels(wav, window);
    const double voice = loudestLevel(level);
    if (voice <= 0.0)
        return 0;
    size_t w = 0;
    while (level[w] < voice * 0.06)
        ++w;
    for (size_t k = 0; k < 12 && w > 0 && level[w - 1] >= voice * 0.01; ++k)
        --w;
    const size_t at = w * window;
    const size_t air = size_t(sampleRate) * 6 / 100;
    return at > air ? at - air : 0;
}

// A short sound alone at the start of a sentence («eh… ¿Sabías…», a gasp, a sigh): the voice model says one now and then, and
// a transcriber leaves it out. Where the sentence starts after it, or 0 when there is none. It can also be a
// real first word («No…»), so whoever cuts must listen to the rest.
inline size_t findAfterStraySound(const std::vector<float> &wav, int sampleRate)
{
    const size_t window = size_t(std::max(1, sampleRate / 100));
    const size_t n = wav.size() / window;
    if (n < 100)
        return 0;
    const std::vector<double> level = speechLevels(wav, window);
    const double voice = loudestLevel(level);
    const auto speaks = [&](size_t w) { return level[w] > 0.0 && level[w] >= voice * 0.06; };

    size_t from = 0;
    while (from < n && !speaks(from))
        ++from;
    // The sound ends where 0.15 s of silence starts.
    constexpr size_t kGap = 15;
    size_t to = from, quiet = 0;
    for (size_t w = from; w < n && quiet < kGap; ++w) {
        quiet = speaks(w) ? 0 : quiet + 1;
        if (quiet == 0)
            to = w + 1;
    }
    if (quiet < kGap || to - from > 70)
        return 0;
    size_t next = to;
    while (next < n && !speaks(next))
        ++next;
    if (n - next < 60)
        return 0;
    return (next - 5) * window; // the gap is at least 15 windows long
}

// How many hisses ([s], [z], [ch]) are heard: stretches of 50 ms or more with most of their sound over 4 kHz.
// A transcriber writes «video» for «vizeo»; its hiss gives it away.
inline int countHisses(const std::vector<float> &wav, int sampleRate)
{
    // A fourth-order high-pass at 4 kHz: two sections, twelve decibels an octave each.
    std::vector<float> high(wav);
    const double w0 = 2.0 * 3.14159265358979323846 * 4000.0 / sampleRate;
    for (const double q : {0.541196, 1.306563}) {
        const double cosw = std::cos(w0), alpha = std::sin(w0) / (2.0 * q), a0 = 1.0 + alpha;
        const double b0 = (1.0 + cosw) / 2.0 / a0, b1 = -(1.0 + cosw) / a0, a1 = -2.0 * cosw / a0, a2 = (1.0 - alpha) / a0;
        double x1 = 0.0, x2 = 0.0, y1 = 0.0, y2 = 0.0;
        for (float &v : high) {
            const double x = double(v), y = b0 * x + b1 * x1 + b0 * x2 - a1 * y1 - a2 * y2;
            x2 = x1;
            x1 = x;
            y2 = y1;
            y1 = y;
            v = float(y);
        }
    }
    const size_t window = size_t(std::max(1, sampleRate / 100));
    const std::vector<double> all = speechLevels(wav, window), sharp = speechLevels(high, window);
    const double voice = loudestLevel(all);
    int hisses = 0, run = 0;
    for (size_t w = 0; w + 1 < all.size(); ++w) {
        const double whole = all[w] * all[w] + all[w + 1] * all[w + 1], top = sharp[w] * sharp[w] + sharp[w + 1] * sharp[w + 1];
        const bool hiss = whole > 2.0 * voice * voice * 0.0025 && top > 0.6 * whole;
        run = hiss ? run + 1 : 0;
        if (run == 5)
            ++hisses;
    }
    return hisses;
}

} // namespace drift
