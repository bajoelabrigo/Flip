#include "QwenTokenizer.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QStringList>

#include <array>
#include <limits>

namespace drift {

namespace {

// Every byte as a printable character: the visible ones stand for themselves, the rest from U+0100 on.
const std::array<QChar, 256> &byteCharacters()
{
    static const std::array<QChar, 256> table = [] {
        std::array<QChar, 256> t{};
        int next = 0;
        for (int b = 0; b < 256; ++b) {
            const bool visible = (b >= 33 && b <= 126) || (b >= 161 && b <= 172) || b >= 174;
            t[size_t(b)] = visible ? QChar(ushort(b)) : QChar(ushort(256 + next++));
        }
        return t;
    }();
    return table;
}

const QRegularExpression &wordRe()
{
    static const QRegularExpression re(
        QStringLiteral("(?i:'s|'t|'re|'ve|'m|'ll|'d)|[^\\r\\n\\p{L}\\p{N}]?\\p{L}+|\\p{N}|"
                       " ?[^\\s\\p{L}\\p{N}]+[\\r\\n]*|\\s*[\\r\\n]+|\\s+(?!\\S)|\\s+"),
        QRegularExpression::UseUnicodePropertiesOption);
    return re;
}

} // namespace

bool QwenTokenizer::load(const QString &dir, QString *err)
{
    QFile vocab(QDir(dir).filePath(QStringLiteral("vocab.json")));
    QFile merges(QDir(dir).filePath(QStringLiteral("merges.txt")));
    if (!vocab.open(QIODevice::ReadOnly) || !merges.open(QIODevice::ReadOnly)) {
        if (err)
            *err = QStringLiteral("Cannot read the voice model's vocabulary");
        return false;
    }
    return loadData(vocab.readAll(), merges.readAll(), err);
}

bool QwenTokenizer::loadData(const QByteArray &vocabJson, const QByteArray &merges, QString *err)
{
    m_vocab.clear();
    m_ranks.clear();
    const QJsonObject words = QJsonDocument::fromJson(vocabJson).object();
    m_vocab.reserve(words.size());
    for (auto it = words.begin(); it != words.end(); ++it)
        m_vocab.insert(it.key(), it.value().toInt());
    int rank = 0;
    for (const QByteArray &line : merges.split('\n')) {
        const QString pair = QString::fromUtf8(line).trimmed();
        if (pair.isEmpty() || pair.startsWith(QLatin1String("#version")))
            continue;
        m_ranks.insert(pair, rank++);
    }
    if (m_vocab.isEmpty() || m_ranks.isEmpty()) {
        m_vocab.clear();
        if (err)
            *err = QStringLiteral("The voice model's vocabulary is damaged");
        return false;
    }
    return true;
}

std::vector<int> QwenTokenizer::encode(const QString &text) const
{
    std::vector<int> out;
    const std::array<QChar, 256> &characters = byteCharacters();
    auto words = wordRe().globalMatch(text.normalized(QString::NormalizationForm_C));
    while (words.hasNext()) {
        QStringList pieces;
        for (const char byte : words.next().captured().toUtf8())
            pieces.append(QString(characters[size_t(uchar(byte))]));
        while (pieces.size() > 1) {
            int best = std::numeric_limits<int>::max();
            int at = -1;
            for (int i = 0; i + 1 < pieces.size(); ++i) {
                const auto it = m_ranks.constFind(pieces.at(i) + QLatin1Char(' ') + pieces.at(i + 1));
                if (it != m_ranks.constEnd() && *it < best) {
                    best = *it;
                    at = i;
                }
            }
            if (at < 0)
                break;
            pieces[at] += pieces.at(at + 1);
            pieces.removeAt(at + 1);
        }
        for (const QString &piece : std::as_const(pieces)) {
            const auto it = m_vocab.constFind(piece);
            if (it != m_vocab.constEnd())
                out.push_back(*it);
        }
    }
    return out;
}

} // namespace drift
