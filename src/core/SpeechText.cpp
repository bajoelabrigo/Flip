#include "SpeechText.h"

#include <QRegularExpression>
#include <QSet>
#include <QStringList>

#include <algorithm>

namespace drift {
namespace {

bool isWordToken(const TranscriptWord &w)
{
    return w.type == TranscriptTokenType::Word && !spokenKey(w.text).isEmpty();
}

// "Joel 2:28" -> joel, 2, 28. A token of `words` may hold several keys ("2:28"), so both sides are
// split the same way.
QStringList keysOf(const QString &text)
{
    QString spaced;
    spaced.reserve(text.size());
    for (const QChar c : text) {
        const bool joins = c == QLatin1Char(':') || c == QLatin1Char('-') || c == QLatin1Char('/')
                           || c == QChar(0x2013) || c == QChar(0x2014);
        spaced.append(joins ? QLatin1Char(' ') : c);
    }
    QStringList keys;
    for (const QString &part : spaced.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts)) {
        const QString key = spokenKey(part);
        if (!key.isEmpty())
            keys.append(key);
    }
    return keys;
}

QList<TranscriptWord> spread(const QStringList &texts, TimeUs startUs, TimeUs endUs, qint16 speaker)
{
    qint64 letters = 0;
    for (const QString &t : texts)
        letters += std::max<qint64>(1, t.size());
    QList<TranscriptWord> out;
    qint64 done = 0;
    for (const QString &t : texts) {
        TranscriptWord w;
        w.startUs = startUs + (endUs - startUs) * done / letters;
        done += std::max<qint64>(1, t.size());
        w.endUs = startUs + (endUs - startUs) * done / letters;
        w.text = t;
        w.speaker = speaker;
        w.interpolated = true;
        out.append(w);
    }
    return out;
}

// Words that lean on what follows them: a line never ends in one.
bool leansForward(const QString &text)
{
    static const QSet<QString> k = [] {
        QSet<QString> s;
        // Spanish, English, Portuguese, French, Italian.
        for (const QString &w : QStringLiteral(
                 "a al de del el la los las lo un una unos unas y o u e que en con por para su sus se mi tu no "
                 "si porque como le les me te nos ni sin cuando donde the an of to in on at for and or but with "
                 "my your his her its our their is are not from by as that do da dos das em um uma ao com os "
                 "nao ou du des les une et dans pour sur ne il gli di che per con su della")
                 .split(QLatin1Char(' ')))
            s.insert(w);
        return s;
    }();
    return k.contains(spokenKey(text));
}

QChar lastMark(const QString &text)
{
    for (auto it = text.crbegin(); it != text.crend(); ++it) {
        // A closing quote or bracket hides the mark before it.
        if (*it == QLatin1Char('"') || *it == QLatin1Char('\'') || *it == QLatin1Char(')') || *it == QChar(0xBB)
            || *it == QChar(0x201D))
            continue;
        return *it;
    }
    return {};
}

bool endsSentence(const QString &text)
{
    const QChar c = lastMark(text);
    return c == QLatin1Char('.') || c == QLatin1Char('?') || c == QLatin1Char('!') || c == QChar(0x2026);
}

bool endsClause(const QString &text)
{
    const QChar c = lastMark(text);
    return c == QLatin1Char(',') || c == QLatin1Char(';') || c == QLatin1Char(':');
}

int lineLength(const QList<TranscriptWord> &line)
{
    int n = 0;
    for (const TranscriptWord &w : line)
        n += int(w.text.size()) + 1;
    return n > 0 ? n - 1 : 0;
}

} // namespace

QString spokenKey(const QString &text)
{
    QString key;
    for (const QChar c : text.normalized(QString::NormalizationForm_D)) {
        if (c.category() == QChar::Mark_NonSpacing)
            continue;
        if (c.isLetterOrNumber())
            key.append(c.toLower());
    }
    return key;
}

QList<PhraseMatch> findPhrase(const QList<TranscriptWord> &words, const QString &phrase)
{
    const QStringList wanted = keysOf(phrase);
    if (wanted.isEmpty())
        return {};
    struct Key
    {
        QString text;
        int word;
    };
    QList<Key> said;
    for (int i = 0; i < words.size(); ++i) {
        if (!isWordToken(words.at(i)))
            continue;
        for (const QString &key : keysOf(words.at(i).text))
            said.append({key, i});
    }
    QList<PhraseMatch> out;
    for (int i = 0; i + wanted.size() <= said.size();) {
        bool same = true;
        for (int k = 0; same && k < wanted.size(); ++k)
            same = said.at(i + k).text == wanted.at(k);
        if (!same) {
            ++i;
            continue;
        }
        const int last = said.at(i + wanted.size() - 1).word;
        if (out.isEmpty() || said.at(i).word > out.last().last)
            out.append({said.at(i).word, last});
        i += wanted.size();
    }
    return out;
}

int replacePhrase(Transcript &transcript, const QString &from, const QString &to, int limit)
{
    QList<PhraseMatch> found = findPhrase(transcript.words, from);
    if (limit > 0 && found.size() > limit)
        found.resize(limit);
    const QStringList texts = to.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    // From the end, so the earlier indexes stay good.
    for (auto it = found.crbegin(); it != found.crend(); ++it) {
        const int count = it->last - it->first + 1;
        QList<TranscriptWord> fresh;
        QList<int> spoken;
        for (int i = it->first; i <= it->last; ++i) {
            if (isWordToken(transcript.words.at(i)))
                spoken.append(i);
        }
        if (spoken.size() == texts.size()) {
            for (int k = 0; k < spoken.size(); ++k) {
                TranscriptWord w = transcript.words.at(spoken.at(k));
                w.text = texts.at(k);
                fresh.append(w);
            }
        } else if (!texts.isEmpty()) {
            fresh = spread(texts, transcript.words.at(it->first).startUs, transcript.words.at(it->last).endUs,
                           transcript.words.at(it->first).speaker);
        }
        transcript.words.remove(it->first, count);
        for (int k = 0; k < fresh.size(); ++k)
            transcript.words.insert(it->first + k, fresh.at(k));
    }
    return int(found.size());
}

bool insertPhrase(Transcript &transcript, TimeUs startUs, TimeUs endUs, const QString &text)
{
    const QStringList texts = text.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
    if (texts.isEmpty() || endUs <= startUs)
        return false;
    constexpr TimeUs kTouchUs = 50'000; // neighbours may brush the range
    int at = 0;
    for (int i = 0; i < transcript.words.size(); ++i) {
        const TranscriptWord &w = transcript.words.at(i);
        if (w.startUs < startUs)
            at = i + 1;
        if (w.type == TranscriptTokenType::Word && w.startUs < endUs - kTouchUs && w.endUs > startUs + kTouchUs)
            return false;
    }
    const qint16 speaker = at > 0 ? transcript.words.at(at - 1).speaker : qint16(-1);
    const QList<TranscriptWord> fresh = spread(texts, startUs, endUs, speaker);
    for (int k = 0; k < fresh.size(); ++k)
        transcript.words.insert(at + k, fresh.at(k));
    transcript.unheard.removeIf([&](const QPair<TimeUs, TimeUs> &gap) {
        const TimeUs shared = std::min(gap.second, endUs) - std::max(gap.first, startUs);
        return shared * 2 >= gap.second - gap.first;
    });
    return true;
}

QList<SubtitleCue> captionsFromWords(const QList<TranscriptWord> &words, const CaptionOptions &options)
{
    const int maxChars = std::max(8, options.maxChars);
    QList<QList<TranscriptWord>> lines;
    QList<TranscriptWord> line;
    const auto flush = [&] {
        if (!line.isEmpty())
            lines.append(line);
        line.clear();
    };
    for (const TranscriptWord &said : words) {
        if (said.type != TranscriptTokenType::Word && said.type != TranscriptTokenType::Filler)
            continue;
        TranscriptWord w = said;
        w.text = w.text.trimmed();
        if (w.text.isEmpty())
            continue;
        // Punctuation the recogniser gave as a token of its own belongs to the word before it.
        if (spokenKey(w.text).isEmpty()) {
            // Some write it twice, in the word and on its own.
            if (!line.isEmpty() && !line.last().text.endsWith(w.text))
                line.last().text += w.text;
            continue;
        }
        if (!line.isEmpty()) {
            const TranscriptWord &before = line.last();
            const bool pause = w.startUs - before.endUs > options.breakOnGapUs;
            const bool voice = w.speaker != before.speaker && w.speaker >= 0 && before.speaker >= 0;
            const bool counted = options.maxWords > 0 && line.size() >= options.maxWords;
            const int length = lineLength(line);
            if (pause || voice || counted || endsSentence(before.text)
                || (endsClause(before.text) && length * 2 > maxChars)) {
                flush();
            } else if (length + 1 + w.text.size() > maxChars) {
                // Full: what leans on the next words goes down with them.
                int keep = int(line.size());
                while (keep > 2 && leansForward(line.at(keep - 1).text))
                    --keep;
                const QList<TranscriptWord> rest = line.mid(keep);
                line.resize(keep);
                flush();
                line = rest;
            }
        }
        line.append(w);
    }
    flush();

    // A short word on its own joins the line beside it, when that fits and nobody paused.
    if (options.maxWords != 1) {
        const auto lone = [](const QList<TranscriptWord> &l) { return l.size() == 1 && l.first().text.size() < 9; };
        for (int i = 1; i < lines.size();) {
            QList<TranscriptWord> &a = lines[i - 1];
            const QList<TranscriptWord> &b = lines.at(i);
            const bool sentence = endsSentence(a.last().text);
            const bool fits = lineLength(a) + 1 + lineLength(b) <= maxChars + 4
                              && (options.maxWords <= 0 || a.size() + b.size() <= options.maxWords);
            if ((lone(a) || lone(b)) && fits && !sentence && b.first().speaker == a.last().speaker
                && b.first().startUs - a.last().endUs <= options.breakOnGapUs) {
                a.append(b);
                lines.removeAt(i);
            } else {
                ++i;
            }
        }
    }

    // The tail of a sentence left almost alone ("…un videojuego llamado / Judas.") takes words from the line
    // above until both weigh about the same.
    if (options.maxWords <= 0) {
        for (int i = 1; i < lines.size(); ++i) {
            QList<TranscriptWord> &a = lines[i - 1];
            QList<TranscriptWord> &b = lines[i];
            if (lineLength(b) * 3 > maxChars || endsSentence(a.last().text) || endsClause(a.last().text)
                || b.first().speaker != a.last().speaker || b.first().startUs - a.last().endUs > options.breakOnGapUs)
                continue;
            int cut = int(a.size());
            for (int k = int(a.size()) - 1; k >= 2; --k) {
                const int above = lineLength(a.mid(0, k));
                if (above < lineLength(a.mid(k) + b))
                    break;
                if (!leansForward(a.at(k - 1).text))
                    cut = k;
                if (endsClause(a.at(k - 1).text))
                    break;
            }
            b = a.mid(cut) + b;
            a.resize(cut);
        }
    }

    QList<SubtitleCue> cues;
    for (int i = 0; i < lines.size(); ++i) {
        const QList<TranscriptWord> &l = lines.at(i);
        SubtitleCue cue;
        cue.startUs = l.first().startUs;
        cue.speaker = l.first().speaker;
        TimeUs end = cue.startUs;
        QStringList parts;
        for (const TranscriptWord &w : l) {
            parts.append(w.text);
            end = std::max(end, w.endUs);
            // One entry per word as the caption splits it: a corrected word may hold a space.
            for (qsizetype n = w.text.split(QLatin1Char(' '), Qt::SkipEmptyParts).size(); n > 0; --n)
                cue.wordEndsUs.append(end);
        }
        cue.text = parts.join(QLatin1Char(' '));
        // Long enough to read, with a breath after the last word, never over the next one.
        TimeUs wanted = std::max(end + 250'000, cue.startUs + options.minDurationUs);
        if (i + 1 < lines.size())
            wanted = std::min(wanted, std::max(lines.at(i + 1).first().startUs, cue.startUs + 1));
        cue.endUs = std::max(wanted, cue.startUs + 1);
        for (TimeUs &wordEnd : cue.wordEndsUs)
            wordEnd = std::min(wordEnd, cue.endUs);
        cues.append(cue);
    }
    return cues;
}

} // namespace drift
