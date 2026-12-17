#pragma once

#include "SubtitleCue.h"
#include "Transcript.h"

#include <QList>
#include <QString>

namespace drift {

// Working with what was said, by what was said (0.35): finding a phrase, correcting it, and laying
// it out as captions. Words keep their measured times throughout.

// A run of words [first, last] whose text matches a phrase.
struct PhraseMatch
{
    int first = -1;
    int last = -1;
};

// Lower case, no accents, no punctuation: "¿Pentecostés?" and "pentecostes" are the same word.
// Empty for a token with no letter or digit.
QString spokenKey(const QString &text);

// Every place `phrase` is said in `words`, in order, not overlapping. Spacing, events and fillers
// between the words are stepped over. A verse may be written either way: "2:28" also matches "2 28".
QList<PhraseMatch> findPhrase(const QList<TranscriptWord> &words, const QString &phrase);

// Replaces each occurrence of `from` with `to` and returns how many there were. The same number of
// words keeps each word's own time; otherwise the run's time is shared by length. `to` empty drops
// the words. `limit` 0 = all.
int replacePhrase(Transcript &transcript, const QString &from, const QString &to, int limit = 0);

// Writes in words the recogniser missed, said in [startUs, endUs). They go between the words around
// them, and that stretch stops being `unheard`. False when the range is empty or overlaps words.
bool insertPhrase(Transcript &transcript, TimeUs startUs, TimeUs endUs, const QString &text);

struct CaptionOptions
{
    int maxChars = 42;
    TimeUs minDurationUs = 900'000;
    TimeUs breakOnGapUs = 600'000;
    int maxWords = 0; // 0 = no cap
};

// One-line captions as an editor breaks them: at a pause or the end of a sentence, at a comma once
// the line is half full, never leaving an article or a preposition hanging at the end nor a short
// word alone. `words` carry the times the cues get.
QList<SubtitleCue> captionsFromWords(const QList<TranscriptWord> &words, const CaptionOptions &options = {});

} // namespace drift
