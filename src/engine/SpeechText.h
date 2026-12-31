#pragma once

#include <QList>
#include <QString>

namespace drift {

// How a name or a word is said: «Claude» → «Clod». Taught by the person (Voice panel, or an agent).
struct Pronunciation
{
    QString write;
    QString say;
};

// The script as it is said, for a voice model that reads letters: «14 m» → «catorce metros», «$10.50» →
// «diez dólares con cincuenta centavos», «Juan 3:16» → «Juan tres dieciséis», «MCP» → «eme ce pe». The
// person's pronunciations go first and nothing else touches them. Numbers, units and abbreviations are
// known in Spanish, English and Portuguese; the other languages only get the pronunciations and the
// clean-up of marks nobody says (emoji, Markdown).
QString spokenText(const QString &text, const QString &lang, const QList<Pronunciation> &pronunciations = {});

enum class NumberForm { Plain, Masculine, Feminine }; // uno, un, una
// The number in words (es, en, pt); empty for another language or a number too long to say.
QString numberWords(qint64 number, const QString &lang, NumberForm form = NumberForm::Plain);

// True when the dot at the end of `piece` belongs to an abbreviation («Sr.», «EE.», «1.» on its own), so
// the sentence goes on with `next`.
bool sentenceGoesOn(const QString &piece, const QString &next);

// How close what was heard is to what had to be said, by sound and not by spelling.
struct SpeechMatch
{
    double ratio = 0.0; // 1 = the same
    int edgeGap = 0;    // letters missing, added or changed in a row at the start or the end
    int innerGap = 0;   // the same, inside
    bool good() const;
    double score() const { return ratio - 0.02 * (edgeGap + innerGap); }
};
// `expected` and `heard` as written; both go through spokenText with the same pronunciations.
SpeechMatch compareSpeech(const QString &expected, const QString &heard, const QString &lang,
                          const QList<Pronunciation> &pronunciations = {});
// How a described voice has to read some words to say them well; only the voice sees it.
QString spelledForVoice(const QString &spoken, const QString &lang);
// How many hisses the words have at most (s, z, x, ch, ce, ci); -1 in a language whose spelling does not say.
int writtenHisses(const QString &spoken, const QString &lang);
// Letters and digits only, folded to how they sound (Spanish: b = v, silent h, z = s…).
QString soundKey(const QString &text, const QString &lang);

} // namespace drift
