#pragma once

#include <QByteArray>
#include <QHash>
#include <QString>

#include <vector>

namespace drift {

// The byte-level word pieces Qwen models read: text is cut into words, numbers and punctuation, and
// each into the longest pieces the model learnt, in the order it learnt to join them.
class QwenTokenizer
{
public:
    // vocab.json and merges.txt, as the model publishes them.
    bool load(const QString &dir, QString *err);
    bool loadData(const QByteArray &vocabJson, const QByteArray &merges, QString *err);
    bool loaded() const { return !m_vocab.isEmpty(); }

    std::vector<int> encode(const QString &text) const;

private:
    QHash<QString, int> m_vocab;
    QHash<QString, int> m_ranks; // "left right" -> how early it was learnt
};

} // namespace drift
