#include "TextLayout.h"

#include "EmojiCatalog.h"
#include "FontCatalog.h"
#ifdef DRIFT_WITH_SKIA
#include "SkiaFontCollection.h"
#include "SkiaFonts.h"
#include "SkiaTextGeometry.h"

#include "include/core/SkFontMetrics.h"
#include "include/core/SkFontMgr.h"
#include "include/core/SkPathBuilder.h"
#include "include/core/SkTypeface.h"
#include "modules/skparagraph/include/Paragraph.h"
#include "modules/skparagraph/include/ParagraphBuilder.h"
#include "modules/skparagraph/include/ParagraphStyle.h"
#include "modules/skparagraph/include/TextStyle.h"
#include "modules/skunicode/include/SkUnicode_icu.h"
#endif

#include <QCache>
#include <QHash>
#include <QMutex>
#include <QMutexLocker>
#include <QRegularExpression>
#include <QTextBoundaryFinder>
#include <QtMath>

#include <algorithm>
#include <cmath>
#include <limits>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace drift::text {

static quint64 highlightHash(const drift::TextHighlight &h)
{
    return qHashMulti(0, h.enabled, h.color.rgba(), h.padding, h.radius);
}

// Everything about a style that changes pixels.
quint64 styleHash(const drift::TextStyle &s)
{
    // Deliberately excludes the animation and the time: motion is applied per fragment at draw
    // time, so the laid-out pieces serve every frame.
    const drift::WordAccent &a = s.accent;
    return qHashMulti(0, s.fontFamily, s.pixelSize, s.fontWeight, s.italic, drift::textLayersHash(s.layers),
                      s.pathBend, static_cast<int>(s.align), static_cast<int>(s.valign), s.wordWrap,
                      s.lineHeight, s.letterSpacing, s.boxEnabled, s.boxColor.rgba(), s.boxPadding,
                      s.boxRadius,
                      qHashMulti(0, s.textCase, s.boxStyle, s.boxShape, s.boxPaddingX, s.boxPaddingY,
                                 s.boxOffsetX, s.boxOffsetY, s.boxBorderColor.rgba(), s.boxBorderWidth),
                      highlightHash(s.wordHighlight), s.underlineEnabled,
                      s.underlineColor.rgba(), s.underlineWidth, s.underlineOffset,
                      qHashMulti(0, s.strikeEnabled, s.wordSpacing, s.pathCircle, s.ligatures, s.smallCaps,
                                 s.shrinkToFit, s.pathSvg, s.pathOffset),
                      qHashMulti(0, static_cast<int>(a.rule), a.n, a.phase, a.colorEnabled,
                                 a.color.rgba(), a.sizeScale, a.outlineEnabled, a.outlineWidth,
                                 a.outlineColor.rgba(), highlightHash(a.highlight)));
}

// What moves glyphs, plus what sizes the cached ink bounds (paintedBounds): the stroke widths and
// the highlight paddings. Leaving those out kept the box and the block gradient at the size of the
// first stroke after the width changed (auditoría D5). The rest of the look is painted, not laid out.
quint64 layoutKey(const QString &text, const drift::TextStyle &s, double wrapWidth, double blockHeight,
                  double renderScale, int activeWordIndex, WordSplit split)
{
    const drift::WordAccent &a = s.accent;
    const auto pad = [](const drift::TextHighlight &h) { return h.enabled ? qRound(h.padding * 4.0) : -1; };
    const quint64 ink = qHashMulti(0, qRound(drift::textStrokeWidth(s, false) * 4.0),
                                   qRound(drift::textStrokeWidth(s, true) * 4.0), pad(s.wordHighlight),
                                   pad(a.highlight));
    // The letters' own styles (0.23) change the shapes and colours of the pieces.
    quint64 runs = 0;
    for (const drift::TextRun &r : s.runs)
        runs = qHashMulti(runs, r.start, r.end, r.colorEnabled, r.color.rgba(), r.sizeEnabled,
                          qRound(r.sizeScale * 1000.0), r.boldEnabled, r.bold, r.italicEnabled, r.italic,
                          r.underlineEnabled, r.underline, r.fontEnabled, r.fontFamily,
                          // 0.24: la pila, el fondo y la transformación cambian lo que se pinta.
                          r.layersEnabled, drift::textLayersHash(r.layers), r.boxEnabled, r.boxColor.rgba(),
                          qRound(r.boxPadding * 4.0), qRound(r.boxRadius * 4.0),
                          qRound(r.boxBorderWidth * 4.0), r.boxBorderColor.rgba(),
                          r.transformEnabled, qRound(r.offsetX * 4.0), qRound(r.offsetY * 4.0),
                          qRound(r.transformScale * 1000.0), qRound(r.rotation * 100.0),
                          qHashMulti(0, r.letterSpacingEnabled, qRound(r.letterSpacing * 4.0), r.lineHeightEnabled,
                                     qRound(r.lineHeight * 1000.0), r.opacityEnabled, qRound(r.opacity * 1000.0),
                                     r.baseline));
    return qHashMulti(0, text, s.textCase, s.fontFamily, s.pixelSize, s.fontWeight, s.italic, static_cast<int>(s.align),
                      static_cast<int>(s.valign), s.wordWrap, s.lineHeight, s.letterSpacing,
                      static_cast<int>(a.rule), a.n, a.phase, a.sizeScale, qRound(wrapWidth * 4.0),
                      qRound(blockHeight * 4.0), qRound(renderScale * 1000.0), activeWordIndex,
                      static_cast<int>(split), ink, s.wordSpacing, runs,
                      // 0.24: the font's features change the shapes, and shrinking changes the size.
                      qHashMulti(0, s.ligatures, s.smallCaps, s.shrinkToFit));
}

// The grapheme cluster boundaries inside [from, to), ends included. Qt's are extended clusters,
// so a ZWJ sequence, a flag or a skin-tone modifier stays in one piece.
QList<int> graphemeBoundaries(const QString &source, int from, int to)
{
    QList<int> stops{from};
    QTextBoundaryFinder finder(QTextBoundaryFinder::Grapheme, source);
    finder.setPosition(from);
    while (finder.toNextBoundary() > 0 && finder.position() < to)
        stops.append(finder.position());
    stops.append(to);
    return stops;
}

QList<WordRange> wordRanges(const QString &source)
{
    QList<WordRange> ranges;
    int i = 0;
    while (i < source.size()) {
        while (i < source.size() && source.at(i).isSpace())
            ++i;
        if (i >= source.size())
            break;
        int end = i;
        while (end < source.size() && !source.at(end).isSpace())
            ++end;
        ranges.append({i, end - i});
        i = end;
    }
    return ranges;
}

// Whether a pack's rule picks out this word. Positional rules are pure functions of the index, so
// the raster stays valid for the whole cue; Karaoke is the one rule that moves with the playhead.
static bool accentedWord(const drift::WordAccent &accent, int index, int count, int longestIndex,
                  int activeWordIndex, bool keyword)
{
    switch (accent.rule) {
    case drift::WordAccentRule::None:
        return false;
    case drift::WordAccentRule::FirstWord:
        return index == 0;
    case drift::WordAccentRule::LastWord:
        return index == count - 1;
    case drift::WordAccentRule::EveryOther:
        return index >= accent.phase && (index - accent.phase) % 2 == 0;
    case drift::WordAccentRule::EveryNth:
        return index >= accent.phase && (index - accent.phase) % qMax(1, accent.n) == 0;
    case drift::WordAccentRule::LongestWord:
        return index == longestIndex;
    case drift::WordAccentRule::RandomStable: {
        // Stable per-index draw so the same words stay accented across frames. ~1 word in 3.
        const quint32 h = qHash(static_cast<quint32>(index) * 2654435761u) ^ 0x9e3779b9u;
        return (h & 0xffffu) < 0x5555u;
    }
    case drift::WordAccentRule::Karaoke:
        return index == activeWordIndex;
    case drift::WordAccentRule::Keywords:
        return keyword;
    }
    return false;
}

#ifdef DRIFT_WITH_SKIA

namespace {

namespace skt = ::skia::textlayout;

// The text as UTF-8 for Skia, with both index maps. SkParagraph reports everything in UTF-8
// offsets; the rest of the app addresses the source QString in UTF-16.
struct Utf8Text
{
    std::string text;
    QList<int> u8At;  // UTF-16 index -> byte offset of its code point (a low surrogate shares its pair's)
    QList<int> u16At; // byte offset -> UTF-16 index of its code point; one past the end maps to size
};

void appendUtf8(std::string &out, char32_t cp)
{
    if (cp < 0x80) {
        out += char(cp);
    } else if (cp < 0x800) {
        out += char(0xC0 | (cp >> 6));
        out += char(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += char(0xE0 | (cp >> 12));
        out += char(0x80 | ((cp >> 6) & 0x3F));
        out += char(0x80 | (cp & 0x3F));
    } else {
        out += char(0xF0 | (cp >> 18));
        out += char(0x80 | ((cp >> 12) & 0x3F));
        out += char(0x80 | ((cp >> 6) & 0x3F));
        out += char(0x80 | (cp & 0x3F));
    }
}

Utf8Text toUtf8(const QString &source)
{
    Utf8Text out;
    const int n = source.size();
    out.u8At.resize(n + 1);
    for (int i = 0; i < n;) {
        const QChar c = source.at(i);
        char32_t cp = c.unicode();
        int units = 1;
        if (c.isHighSurrogate() && i + 1 < n && source.at(i + 1).isLowSurrogate()) {
            cp = QChar::surrogateToUcs4(c, source.at(i + 1));
            units = 2;
        } else if (c.isSurrogate()) {
            cp = 0xFFFD;
        }
        const int offset = int(out.text.size());
        for (int k = 0; k < units; ++k)
            out.u8At[i + k] = offset;
        appendUtf8(out.text, cp);
        while (out.u16At.size() < out.text.size())
            out.u16At.append(i);
        i += units;
    }
    out.u8At[n] = int(out.text.size());
    out.u16At.append(n);
    return out;
}

// Colour emoji ship as a CBDT/CBLC bitmap face, which carries no glyph outlines, so they have to
// be drawn as glyphs and the layout has to pick them out first.
//
// The codepoint ranges come first so ordinary text never probes the font, and VS-16 is in them
// because it forces emoji presentation on characters that are otherwise textual. The face's own
// cmap then has the final say: a dingbat the emoji font does not carry stays with the styled
// font rather than falling back to whatever the system offers.
bool isEmojiCluster(const QString &cluster, SkTypeface &emojiFace)
{
    const QList<uint> points = cluster.toUcs4();

    bool candidate = false;
    for (const uint point : points) {
        if (point == 0xFE0F || (point >= 0x1F000 && point <= 0x1FAFF)
            || (point >= 0x2600 && point <= 0x27BF) || (point >= 0x2B00 && point <= 0x2BFF)) {
            candidate = true;
            break;
        }
    }
    if (!candidate)
        return false;

    for (const uint point : points) {
        // Joiners, selectors and tag characters glue a sequence together and are in no cmap;
        // only the visible characters say anything about coverage.
        if (point == 0x200D || point == 0xFE0E || point == 0xFE0F
            || (point >= 0xE0020 && point <= 0xE007F))
            continue;
        if (emojiFace.unicharToGlyph(SkUnichar(point)) == 0)
            return false;
    }
    return true;
}

struct RunData
{
    int line = 0;
    SkFont font;
    float originX = 0;
    float advanceX = 0;
    std::vector<SkGlyphID> glyphs;
    std::vector<SkPoint> positions;
    std::vector<uint32_t> starts; // count + 1
};

// Superscript and subscript letters, against the size they would have.
constexpr double kScriptScale = 0.62;

skt::TextStyle makeTextStyle(const QString &family, int weight, bool italic, double px, double letterSpacing,
                             double wordSpacing = 0.0)
{
    skt::TextStyle style;
    style.setFontFamilies({SkString(family.toUtf8().constData())});
    style.setFontSize(float(px));
    style.setFontStyle(SkFontStyle(weight, SkFontStyle::kNormal_Width,
                                   italic ? SkFontStyle::kItalic_Slant : SkFontStyle::kUpright_Slant));
    style.setLetterSpacing(float(letterSpacing));
    if (!qFuzzyIsNull(wordSpacing))
        style.setWordSpacing(float(wordSpacing));
    return style;
}

bool rightToLeft(const QString &source)
{
    for (const uint cp : source.toUcs4()) {
        const QChar::Direction d = QChar::direction(cp);
        if (d == QChar::DirL)
            return false;
        if (d == QChar::DirR || d == QChar::DirAL)
            return true;
    }
    return false;
}

// Colour glyphs have to be drawn as glyph images. Their outlines and bounds say nothing reliable:
// a bitmap strike (CBDT, Samsung's sbix) can report empty bounds and a COLR base glyph can carry a
// placeholder outline, so the font's tables decide.
bool isColourTypeface(const SkTypeface *typeface)
{
    if (!typeface)
        return false;
    static QMutex mutex;
    static QHash<SkTypefaceID, bool> known;
    QMutexLocker lock(&mutex);
    const auto it = known.constFind(typeface->uniqueID());
    if (it != known.constEnd())
        return it.value();
    bool colour = false;
    for (const SkFourByteTag tag : {SkSetFourByteTag('C', 'B', 'D', 'T'), SkSetFourByteTag('s', 'b', 'i', 'x'),
                                    SkSetFourByteTag('C', 'O', 'L', 'R'), SkSetFourByteTag('S', 'V', 'G', ' ')}) {
        if (typeface->getTableSize(tag) > 0) {
            colour = true;
            break;
        }
    }
    known.insert(typeface->uniqueID(), colour);
    return colour;
}

QRectF toQRect(const SkRect &r)
{
    return QRectF(r.left(), r.top(), r.width(), r.height());
}

} // namespace

TextLayoutResult layoutStyledText(const QString &text, const drift::TextStyle &style, double renderScale,
                                  double wrapWidth, double blockHeight, int activeWordIndex, WordSplit split)
{
    // Same length as typed (see applyTextCase), so caret and word offsets still line up.
    QString source = drift::applyTextCase(text, style.textCase);

    // *Marked* words: remember which, then draw them without the asterisks. Stripping inside a
    // word keeps the word count, so karaoke indices still line up with the spoken words.
    QList<bool> marked;
    QList<bool> keywords;
    for (const WordRange &range : wordRanges(source)) {
        const QString word = source.mid(range.start, range.length);
        marked.append(drift::isMarkedWord(word));
        keywords.append(drift::isKeyword(drift::stripWordMark(word)));
    }
    if (marked.contains(true))
        source = drift::textWithoutWordMarks(source);

    // No early-out for text without words: the inline editor still needs the paragraph to place a
    // caret in empty or whitespace-only text. Such a set has no pieces, so nothing paints.
    const QList<WordRange> ranges = wordRanges(source);

    int longestIndex = 0;
    for (int i = 1; i < ranges.size(); ++i) {
        if (ranges.at(i).length > ranges.at(longestIndex).length)
            longestIndex = i;
    }

    QList<bool> accentFlags;
    accentFlags.reserve(ranges.size());
    for (int i = 0; i < ranges.size(); ++i)
        accentFlags.append(marked.value(i)
                           || accentedWord(style.accent, i, ranges.size(), longestIndex, activeWordIndex,
                                           keywords.value(i)));

    // Catalog lookups take the catalog's lock, so they happen before the layout lock is held:
    // the catalog registers fonts under it in the opposite order.
    const ResolvedFont resolved = resolveFont(style);
    const QString emojiFamily = emojiFontFamily();

    const double letterSpacing = qFuzzyIsNull(style.letterSpacing) ? 0.0 : style.letterSpacing * renderScale;
    const double wordSpacing = qFuzzyIsNull(style.wordSpacing) ? 0.0 : style.wordSpacing * renderScale;
    // Fractional sizes, not whole render pixels: a keyed size grows smoothly, and the preview's
    // scale and the export's lay out the same line breaks (auditoría D8).
    const double basePx = qMax(1.0, style.pixelSize * renderScale); // a floor of 4 cut long texts in small previews
    double accentPx = basePx;
    const double accentScale = style.accent.sizeScale;
    if (style.accent.rule != drift::WordAccentRule::None && accentScale > 0.0 && !qFuzzyCompare(accentScale, 1.0))
        accentPx = qMax(1.0, style.pixelSize * accentScale * renderScale);
    const bool anyAccent = std::find(accentFlags.cbegin(), accentFlags.cend(), true) != accentFlags.cend();

    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());

    sk_sp<skt::FontCollection> collection = drift::skia::textFontCollection();
    const sk_sp<SkTypeface> emojiFace = emojiFamily.isEmpty() ? nullptr : drift::skia::registeredTypeface(emojiFamily);

    const Utf8Text utf8 = toUtf8(source);

    // Grapheme ordinal of every text position, spaces included, for the animator's character
    // domain.
    const QList<int> graphemes = graphemeBoundaries(source, 0, source.size());
    QList<int> graphemeAt(source.size() + 1, 0);
    {
        int ordinal = 0;
        for (int g = 0; g + 1 < graphemes.size(); ++g, ++ordinal)
            for (int pos = graphemes.at(g); pos < graphemes.at(g + 1); ++pos)
                graphemeAt[pos] = ordinal;
        graphemeAt[source.size()] = ordinal;
    }

    // Emoji clusters take the colour face first, whatever the styled font would do with them.
    QList<bool> emojiAt(source.size() + 1, false);
    if (emojiFace) {
        for (int g = 0; g + 1 < graphemes.size(); ++g) {
            const int cs = graphemes.at(g);
            const int ce = graphemes.at(g + 1);
            if (isEmojiCluster(source.mid(cs, ce - cs), *emojiFace)) {
                for (int p = cs; p < ce; ++p)
                    emojiAt[p] = true;
            }
        }
    }
    QList<bool> accentAt(source.size() + 1, false);
    for (int wi = 0; wi < ranges.size(); ++wi) {
        if (accentFlags.at(wi)) {
            for (int p = ranges.at(wi).start; p < ranges.at(wi).start + ranges.at(wi).length; ++p)
                accentAt[p] = true;
        }
    }

    // Los tramos con estilo propio (0.23): qué tramo cubre cada posición.
    const QList<drift::TextRun> textRuns = drift::normalizedTextRuns(style.runs, source.size());
    QList<int> runAt(source.size() + 1, -1);
    for (int ri = 0; ri < textRuns.size(); ++ri) {
        const drift::TextRun &run = textRuns.at(ri);
        for (int p = run.start; p < run.end && p <= source.size(); ++p)
            runAt[p] = ri;
    }
    // Letters with their own size make their line taller (or shorter) than the block's font: the
    // paragraph's own line box decides then, as with a scaled accent.
    const bool runSizes = std::any_of(textRuns.cbegin(), textRuns.cend(), [](const drift::TextRun &run) {
        return run.sizeEnabled && run.sizeScale > 0.0 && !qFuzzyCompare(run.sizeScale, 1.0);
    });
    const bool mixedSizes = (!qFuzzyCompare(accentPx, basePx) && anyAccent) || runSizes;
    const auto runAtFor = [&](int pos) {
        const int ri = pos >= 0 && pos < runAt.size() ? runAt.at(pos) : -1;
        return ri >= 0 && ri < textRuns.size() ? &textRuns.at(ri) : nullptr;
    };

    // A run with its own font, bold or italic goes through the font catalog like the block does, so
    // a bundled family gets its real Bold or Italic face rather than a synthesized one.
    QList<ResolvedFont> runFonts;
    for (const drift::TextRun &run : textRuns) {
        drift::TextStyle face = style;
        if (run.fontEnabled && !run.fontFamily.isEmpty())
            face.fontFamily = run.fontFamily;
        if (run.boldEnabled)
            face.fontWeight = run.bold ? 700 : 400;
        if (run.italicEnabled)
            face.italic = run.italic;
        runFonts.append(resolveFont(face));
    }

    const auto styleFor = [&](bool accent, bool emoji, int runIndex) {
        double px = accent ? accentPx : basePx;
        double spacing = letterSpacing;
        ResolvedFont font = resolved;
        if (!accent && runIndex >= 0 && runIndex < textRuns.size()) {
            const drift::TextRun &run = textRuns.at(runIndex);
            if (run.sizeEnabled && run.sizeScale > 0.0 && !qFuzzyCompare(run.sizeScale, 1.0))
                px = qMax(1.0, style.pixelSize * run.sizeScale * renderScale);
            // Superscript and subscript letters are smaller; they move off the baseline below.
            if (run.baseline != 0)
                px = qMax(1.0, px * kScriptScale);
            if (run.letterSpacingEnabled)
                spacing = run.letterSpacing * renderScale;
            font = runFonts.at(runIndex);
        }
        skt::TextStyle out = emoji ? makeTextStyle(emojiFamily, 400, false, px, spacing, wordSpacing)
                                   : makeTextStyle(font.family, font.weight, font.italic, px, spacing, wordSpacing);
        if (!emoji) {
            // The font's own features (0.24): ligatures off, or its small capitals.
            if (!style.ligatures) {
                out.addFontFeature(SkString("liga"), 0);
                out.addFontFeature(SkString("clig"), 0);
            }
            if (style.smallCaps)
                out.addFontFeature(SkString("smcp"), 1);
        }
        return out;
    };

    skt::ParagraphStyle paragraphStyle;
    paragraphStyle.setTextStyle(styleFor(false, false, -1));
    // Alignment is applied by hand below, so it stays correct with NoWrap, where the natural text
    // can be wider than the box.
    paragraphStyle.setTextAlign(skt::TextAlign::kLeft);
    paragraphStyle.setTextDirection(rightToLeft(source) ? skt::TextDirection::kRtl : skt::TextDirection::kLtr);
    paragraphStyle.setApplyRoundingHack(false);

    static const sk_sp<SkUnicode> unicode = SkUnicodes::ICU::Make();
    std::unique_ptr<skt::ParagraphBuilder> builder = skt::ParagraphBuilder::make(paragraphStyle, collection, unicode);
    for (int start = 0; start < source.size();) {
        const bool accent = accentAt.at(start);
        const bool emoji = emojiAt.at(start);
        const int runIndex = runAt.at(start);
        int end = start + 1;
        while (end < source.size() && accentAt.at(end) == accent && emojiAt.at(end) == emoji
               && runAt.at(end) == runIndex)
            ++end;
        builder->pushStyle(styleFor(accent, emoji, runIndex));
        builder->addText(utf8.text.data() + utf8.u8At.at(start), size_t(utf8.u8At.at(end) - utf8.u8At.at(start)));
        builder->pop();
        start = end;
    }
    std::shared_ptr<skt::Paragraph> paragraph = builder->Build();
    paragraph->layout(style.wordWrap ? float(qMax(1.0, wrapWidth)) : 1.0e6f);

    std::vector<skt::LineMetrics> lines;
    paragraph->getLineMetrics(lines);
    // An empty paragraph may report no line at all; the caret still sits on one.
    if (lines.empty())
        lines.emplace_back(size_t(0), size_t(0), size_t(0), size_t(0), true);
    const int lineCount = int(lines.size());

    std::vector<RunData> runs;
    paragraph->visit([&](int line, const skt::Paragraph::VisitorInfo *info) {
        if (!info || info->count <= 0)
            return;
        RunData run;
        run.line = line;
        run.font = info->font;
        run.font.setHinting(SkFontHinting::kNone);
        run.font.setSubpixel(true);
        run.font.setLinearMetrics(true);
        // A family with no italic face (Inter, Anton…) leans its upright one, as a word processor's
        // synthetic italic (0.29: the I button was off for most fonts).
        if (style.italic && run.font.getTypeface()
            && run.font.getTypeface()->fontStyle().slant() == SkFontStyle::kUpright_Slant)
            run.font.setSkewX(-0.21f);
        run.originX = info->origin.fX;
        run.advanceX = info->advanceX;
        run.glyphs.assign(info->glyphs, info->glyphs + info->count);
        run.positions.assign(info->positions, info->positions + info->count);
        run.starts.assign(info->utf8Starts, info->utf8Starts + info->count + 1);
        runs.push_back(std::move(run));
    });

    // A caret (and a character-split piece) may only stop where a grapheme boundary is also a
    // shaping-cluster boundary: UAX #29 alone splits Sinhala conjuncts and pre-base vowels that
    // HarfBuzz draws as one glyph group.
    QList<bool> insideCluster(source.size() + 1, false);
    for (int p = 0; p < source.size();) {
        int next = p + (source.at(p).isHighSurrogate() && p + 1 < source.size() ? 2 : 1);
        skt::Paragraph::GlyphClusterInfo cluster;
        if (paragraph->getGlyphClusterAt(size_t(utf8.u8At.at(p)), &cluster)
            && cluster.fClusterTextRange.end < size_t(utf8.u16At.size())) {
            const int clusterEnd = utf8.u16At.at(int(cluster.fClusterTextRange.end));
            if (clusterEnd > next) {
                for (int q = next; q < clusterEnd; ++q)
                    insideCluster[q] = true;
                next = clusterEnd;
            }
        }
        p = next;
    }
    const auto validStop = [&](int pos) { return !insideCluster.at(pos); };

    auto layoutData = std::make_shared<ParagraphLayout>();
    layoutData->paragraph = paragraph;
    layoutData->text = source;
    layoutData->emPx = basePx;
    for (const int stop : graphemes) {
        if (validStop(stop))
            layoutData->caretStops.append(stop);
    }

    // Primary metrics decide the line step and baseline, as the font's own line spacing did; a
    // scaled accent makes the line's own box (from the paragraph) the authority instead.
    sk_sp<SkTypeface> primary;
    {
        const std::vector<sk_sp<SkTypeface>> found = collection->findTypefaces(
            {SkString(resolved.family.toUtf8().constData())},
            SkFontStyle(resolved.weight, SkFontStyle::kNormal_Width,
                        resolved.italic ? SkFontStyle::kItalic_Slant : SkFontStyle::kUpright_Slant));
        if (!found.empty())
            primary = found.front();
    }
    if (!primary)
        primary = drift::skia::systemFontMgr()->legacyMakeTypeface(nullptr, SkFontStyle());
    struct Metrics { double ascent = 0, descent = 0, leading = 0; };
    const auto metricsFor = [&](double px) {
        SkFont font(primary, float(px));
        font.setHinting(SkFontHinting::kNone);
        font.setSubpixel(true);
        font.setLinearMetrics(true);
        SkFontMetrics m;
        font.getMetrics(&m);
        return Metrics{-double(m.fAscent), double(m.fDescent), double(m.fLeading)};
    };
    const Metrics baseMetrics = metricsFor(basePx);
    const Metrics accentMetrics = metricsFor(accentPx);

    QList<double> steps;
    steps.reserve(lineCount);
    double totalH = 0.0;
    for (int i = 0; i < lineCount; ++i) {
        const double natural = mixedSizes ? lines[i].fAscent + lines[i].fDescent
                                          : baseMetrics.ascent + baseMetrics.descent + baseMetrics.leading;
        // Letters with their own line height (0.24): their line takes the largest one it carries.
        double lineHeight = style.lineHeight;
        bool ownHeight = false;
        for (const drift::TextRun &run : textRuns) {
            if (!run.lineHeightEnabled || run.end <= int(lines[i].fStartIndex)
                || run.start >= int(lines[i].fEndIncludingNewline))
                continue;
            lineHeight = ownHeight ? qMax(lineHeight, run.lineHeight) : run.lineHeight;
            ownHeight = true;
        }
        const double step = natural * qMax(0.1, lineHeight);
        steps.append(step);
        totalH += step;
    }

    double blockTop = 0.0;
    if (style.valign == drift::TextVAlign::Middle)
        blockTop = (blockHeight - totalH) * 0.5;
    else if (style.valign == drift::TextVAlign::Bottom)
        blockTop = blockHeight - totalH;
    layoutData->blockTop = blockTop;
    layoutData->contentHeight = totalH;

    QList<StyledWord> words;
    double y = 0.0;
    for (int i = 0; i < lineCount; ++i) {
        const skt::LineMetrics &lm = lines[i];
        const double lineTop = y;
        y += steps.at(i);

        double lineX = 0.0;
        if (style.align == drift::TextAlign::Center)
            lineX = (wrapWidth - lm.fWidth) * 0.5;
        else if (style.align == drift::TextAlign::Right)
            lineX = wrapWidth - lm.fWidth;

        // Justify: a line the wrap broke (not one a paragraph ends) spreads its spare width over
        // the gaps between its words; each word moves right by its share.
        double justifyGap = 0.0;
        QHash<int, int> wordOrdinal; // word index -> its place on this line
        if (style.align == drift::TextAlign::Justify && style.wordWrap && !lm.fHardBreak && i + 1 < lineCount) {
            const int ls = int(lm.fStartIndex);
            const int le = qMin(int(lm.fEndExcludingWhitespaces), int(source.size()));
            for (int wi = 0; wi < ranges.size(); ++wi) {
                if (ranges.at(wi).start < le && ranges.at(wi).start + ranges.at(wi).length > ls)
                    wordOrdinal.insert(wi, wordOrdinal.size());
            }
            if (wordOrdinal.size() > 1)
                justifyGap = qMax(0.0, (wrapWidth - lm.fWidth) / (wordOrdinal.size() - 1));
        }

        const double baseline = blockTop + lineTop + (mixedSizes ? lm.fAscent : baseMetrics.ascent);
        layoutData->lineX.append(lineX);
        layoutData->lineBaseline.append(baseline);
        layoutData->lineAscent.append(mixedSizes ? lm.fAscent : baseMetrics.ascent);
        layoutData->lineDescent.append(mixedSizes ? lm.fDescent : baseMetrics.descent);
        layoutData->lineStart.append(qMin(int(lm.fStartIndex), int(source.size())));
        layoutData->lineEnd.append(qMin(int(lm.fEndIndex), int(source.size())));
        layoutData->lineVisibleEnd.append(lm.fHardBreak ? qMin(int(lm.fEndIndex), int(source.size()))
                                                         : qMin(int(lm.fEndExcludingWhitespaces), int(source.size())));
        layoutData->lineHardBreak.append(lm.fHardBreak);
        layoutData->contentWidth = qMax(layoutData->contentWidth, double(lm.fWidth));

        // LineMetrics indexes are UTF-16, unlike the visitor's and the cluster queries'.
        const int start = int(lm.fStartIndex);
        const int end = qMin(int(lm.fEndIncludingNewline), int(source.size()));
        if (end <= start)
            continue;

        for (int wi = 0; wi < ranges.size(); ++wi) {
            // A word wider than the box is broken across lines; each fragment is clamped to the
            // line and keeps the whole word's index and accent.
            const int ws = qMax(ranges.at(wi).start, start);
            const int we = qMin(ranges.at(wi).start + ranges.at(wi).length, end);
            if (we <= ws)
                continue;

            const Metrics &wordMetrics = accentFlags.at(wi) ? accentMetrics : baseMetrics;
            const double justifyShift = justifyGap * wordOrdinal.value(wi, 0);

            auto appendRun = [&](int from, int to) {
                QString slice = source.mid(from, to - from);
                if (slice.trimmed().isEmpty())
                    return;

                // The glyphs come from the line's own shaping, not a re-shaped slice: a piece
                // cut from a word keeps its joined forms and marks, and RTL runs keep their
                // visual order. A glyph belongs to the piece holding the start of its cluster,
                // so a ligature spanning several pieces stays with the first.
                const uint32_t from8 = uint32_t(utf8.u8At.at(from));
                const uint32_t to8 = uint32_t(utf8.u8At.at(to));
                // Superscript sits up by a third of the block's size, subscript down by a sixth.
                const drift::TextRun *pieceRun = runAtFor(from);
                const double rise = !pieceRun || pieceRun->baseline == 0 ? 0.0
                                    : pieceRun->baseline > 0 ? -basePx * 0.36 : basePx * 0.16;
                SkPathBuilder builder;
                bool anyGlyph = false;
                bool anyOutline = false;
                bool anyBounds = false;
                auto geometry = std::make_shared<PieceGeometry>();
                float gx0 = std::numeric_limits<float>::max();
                float gx1 = std::numeric_limits<float>::lowest();
                for (const RunData &run : runs) {
                    if (run.line != i)
                        continue;
                    for (size_t g = 0; g < run.glyphs.size(); ++g) {
                        if (run.starts[g] < from8 || run.starts[g] >= to8)
                            continue;
                        anyGlyph = true;
                        const float gx = float(lineX + justifyShift) + run.originX + run.positions[g].fX;
                        const float gy = float(baseline + rise) + run.positions[g].fY;
                        gx0 = std::min(gx0, gx);
                        gx1 = std::max(gx1, gx + (g + 1 < run.glyphs.size() ? run.positions[g + 1].fX - run.positions[g].fX
                                                                           : run.advanceX - run.positions[g].fX));
                        // Winding, not odd-even: at heavy weights adjacent glyph contours overlap,
                        // and odd-even punches those overlaps out as holes.
                        const std::optional<SkPath> outline = isColourTypeface(run.font.getTypeface())
                            ? std::nullopt : run.font.getPath(run.glyphs[g]);
                        if (isColourTypeface(run.font.getTypeface())) {
                            anyBounds = true;
                        } else if (outline && !outline->isEmpty()) {
                            anyOutline = true;
                            builder.addPath(*outline, gx, gy);
                        } else if (!run.font.getBounds(run.glyphs[g], nullptr).isEmpty()) {
                            anyBounds = true;
                        }
                        if (geometry->glyphs.empty())
                            geometry->font = run.font;
                        if (run.font.getTypeface() == geometry->font.getTypeface()) {
                            geometry->glyphs.push_back(run.glyphs[g]);
                            geometry->positions.push_back({gx, gy});
                        }
                    }
                }
                if (!anyGlyph)
                    return;

                double x0 = gx0;
                double x1 = gx1;
                const std::vector<skt::TextBox> boxes =
                    paragraph->getRectsForRange(unsigned(from), unsigned(to), skt::RectHeightStyle::kTight,
                                                skt::RectWidthStyle::kTight);
                if (!boxes.empty()) {
                    x0 = std::numeric_limits<double>::max();
                    x1 = std::numeric_limits<double>::lowest();
                    for (const skt::TextBox &box : boxes) {
                        x0 = std::min(x0, lineX + justifyShift + box.rect.left());
                        x1 = std::max(x1, lineX + justifyShift + box.rect.right());
                    }
                }

                StyledWord word;
                word.cellRect = QRectF(x0, baseline + rise - wordMetrics.ascent, x1 - x0,
                                       wordMetrics.ascent + wordMetrics.descent);
                if (!anyOutline && anyBounds) {
                    geometry->colour = true;
                    word.colour = true;
                    word.inkRect = word.cellRect;
                } else {
                    geometry->text = slice;
                    if (!geometry->positions.empty())
                        geometry->origin = geometry->positions.front();
                    geometry->glyphs.clear();
                    geometry->positions.clear();
                    geometry->path = builder.detach();
                    const QRectF ink = toQRect(geometry->path.getBounds());
                    if (ink.isEmpty())
                        return;
                    word.inkRect = ink;
                }
                word.geometry = std::move(geometry);
                word.baselineY = baseline + rise;
                word.index = wi;
                word.line = i;
                word.accent = accentFlags.at(wi);
                word.charIndex = graphemeAt.at(from);
                word.nonSpaceIndex = words.size();
                word.textStart = from;
                word.textLength = to - from;
                if (const drift::TextRun *run = runAtFor(from)) {
                    if (run->colorEnabled) {
                        word.runColorSet = true;
                        word.runColor = run->color;
                    }
                    word.runUnderline = run->underlineEnabled && run->underline;
                    if (run->opacityEnabled)
                        word.runOpacity = qBound(0.0, run->opacity, 1.0);
                    // 0.24: efectos propios (pila, fondo, transformación) viajan con el trozo.
                    if (run->layersEnabled || run->boxEnabled || run->transformEnabled) {
                        word.hasRun = true;
                        word.run = *run;
                    }
                }
                words.append(word);
            };

            // Break the piece into runs of ordinary text and single emoji clusters, so each
            // emoji is its own piece and drawable bitmap; with no emoji in the piece this is the
            // one whole-piece run.
            auto emitPiece = [&](int from, int to) {
                const QList<int> stops = graphemeBoundaries(source, from, to);
                int runStart = -1;
                int runOf = -2;
                for (int s = 0; s + 1 < stops.size(); ++s) {
                    const int cs = stops.at(s);
                    const int ce = stops.at(s + 1);
                    const int ri = runAt.at(cs);
                    if (emojiAt.at(cs)) {
                        if (runStart >= 0)
                            appendRun(runStart, cs);
                        runStart = -1;
                        appendRun(cs, ce);
                        runOf = -2;
                    } else if (runStart < 0) {
                        runStart = cs;
                        runOf = ri;
                    } else if (ri != runOf) {
                        // Cambia el tramo: cada mitad se pinta con su color y su tamaño.
                        appendRun(runStart, cs);
                        runStart = cs;
                        runOf = ri;
                    }
                }
                if (runStart >= 0)
                    appendRun(runStart, to);
            };

            if (split == WordSplit::Characters) {
                // Cluster by cluster, not QChar by QChar: a flag, a ZWJ sequence or a Sinhala
                // conjunct is one character to the reader and must animate as one.
                const QList<int> stops = graphemeBoundaries(source, ws, we);
                int from = ws;
                for (int s = 1; s < stops.size(); ++s) {
                    if (s + 1 < stops.size() && !validStop(stops.at(s)))
                        continue;
                    emitPiece(from, stops.at(s));
                    from = stops.at(s);
                }
            } else {
                emitPiece(ws, we);
            }
        }
    }
    return {words, layoutData};
}

int unresolvedGlyphs(const ParagraphLayout &layout)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    return drift::skia::paragraphOf(layout) ? drift::skia::paragraphOf(layout)->unresolvedGlyphs() : 0;
}

QString firstFontFamily(const ParagraphLayout &layout)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    skt::Paragraph *paragraph = drift::skia::paragraphOf(layout);
    if (!paragraph)
        return {};
    SkString family;
    paragraph->getFontAt(0).getTypeface()->getFamilyName(&family);
    return QString::fromUtf8(family.c_str());
}

// ---------------------------------------------------------------------------------------------
// Inline-editor geometry

namespace {

skt::Paragraph *paragraphIn(const FragmentSet &set)
{
    return set.paragraph ? drift::skia::paragraphOf(*set.paragraph) : nullptr;
}

int lineOf(const ParagraphLayout &layout, int pos)
{
    int line = 0;
    for (int i = 0; i < layout.lineStart.size() && layout.lineStart.at(i) <= pos; ++i)
        line = i;
    return line;
}

// The caret stop at or below / above / nearest `pos`.
int stopBelow(const QList<int> &stops, int pos)
{
    const auto it = std::upper_bound(stops.cbegin(), stops.cend(), pos);
    return it == stops.cbegin() ? (stops.isEmpty() ? pos : stops.first()) : *(it - 1);
}

int stopAbove(const QList<int> &stops, int pos)
{
    const auto it = std::lower_bound(stops.cbegin(), stops.cend(), pos);
    return it == stops.cend() ? (stops.isEmpty() ? pos : stops.last()) : *it;
}

int stopNearest(const QList<int> &stops, int pos)
{
    const int below = stopBelow(stops, pos);
    const int above = stopAbove(stops, pos);
    return pos - below <= above - pos ? below : above;
}

// The paragraph-space band of a line is [baseline - ascent, baseline + descent]; a box belongs to
// the line its vertical middle falls in.
int lineOfBox(const std::vector<skt::LineMetrics> &lines, const skt::TextBox &box)
{
    const double mid = (box.rect.top() + box.rect.bottom()) * 0.5;
    int best = 0;
    double bestDistance = std::numeric_limits<double>::max();
    for (int i = 0; i < int(lines.size()); ++i) {
        const double distance = std::abs(mid - (lines[i].fBaseline - lines[i].fAscent * 0.5 + lines[i].fDescent * 0.5));
        if (distance < bestDistance) {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

double caretX(skt::Paragraph &paragraph, const ParagraphLayout &layout, const std::vector<skt::LineMetrics> &lines,
              int line, int pos)
{
    const skt::LineMetrics &lm = lines[size_t(line)];
    const double lineX = layout.lineX.at(line);
    const auto boxOnLine = [&](int from, int to, skt::TextBox *out) {
        for (const skt::TextBox &box :
             paragraph.getRectsForRange(unsigned(from), unsigned(to), skt::RectHeightStyle::kMax,
                                        skt::RectWidthStyle::kTight)) {
            if (lineOfBox(lines, box) == line) {
                *out = box;
                return true;
            }
        }
        return false;
    };
    const QList<int> &stops = layout.caretStops;
    const int next = stopAbove(stops, pos + 1);
    const auto before = std::lower_bound(stops.cbegin(), stops.cend(), pos);
    skt::TextBox box(SkRect::MakeEmpty(), skt::TextDirection::kLtr);
    // The grapheme after the caret, when it is on this line: its leading edge is the caret.
    if (next > pos && next <= layout.lineEnd.at(line) && boxOnLine(pos, next, &box))
        return lineX + (box.direction == skt::TextDirection::kLtr ? box.rect.left() : box.rect.right());
    if (before != stops.cbegin() && *(before - 1) >= layout.lineStart.at(line) && boxOnLine(*(before - 1), pos, &box))
        return lineX + (box.direction == skt::TextDirection::kLtr ? box.rect.right() : box.rect.left());
    return lineX + (rightToLeft(layout.text) ? lm.fWidth : 0.0);
}

} // namespace

const QList<int> &caretStops(const FragmentSet &set)
{
    static const QList<int> kNone;
    return set.paragraph ? set.paragraph->caretStops : kNone;
}

QRectF caretRect(const FragmentSet &set, int pos)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    skt::Paragraph *paragraph = paragraphIn(set);
    if (!paragraph || set.paragraph->lineStart.isEmpty())
        return {};
    const ParagraphLayout &layout = *set.paragraph;
    std::vector<skt::LineMetrics> lines;
    paragraph->getLineMetrics(lines);
    if (lines.empty())
        lines.emplace_back(size_t(0), size_t(0), size_t(0), size_t(0), true);
    pos = qBound(0, pos, int(layout.text.size()));
    const int line = qMin(lineOf(layout, pos), int(lines.size()) - 1);
    const double top = layout.lineBaseline.at(line) - layout.lineAscent.at(line);
    return QRectF(caretX(*paragraph, layout, lines, line, pos), top, 0.0,
                  layout.lineAscent.at(line) + layout.lineDescent.at(line));
}

QList<QRectF> selectionRects(const FragmentSet &set, int from, int to)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    skt::Paragraph *paragraph = paragraphIn(set);
    if (!paragraph || set.paragraph->lineStart.isEmpty())
        return {};
    const ParagraphLayout &layout = *set.paragraph;
    from = qBound(0, from, int(layout.text.size()));
    to = qBound(0, to, int(layout.text.size()));
    if (from > to)
        std::swap(from, to);
    if (from == to)
        return {};
    std::vector<skt::LineMetrics> lines;
    paragraph->getLineMetrics(lines);
    if (lines.empty())
        return {};

    QMap<int, QList<QPair<double, double>>> spans; // line -> [left, right]
    for (const skt::TextBox &box : paragraph->getRectsForRange(unsigned(from), unsigned(to),
                                                               skt::RectHeightStyle::kMax,
                                                               skt::RectWidthStyle::kTight)) {
        if (box.rect.width() < 0.01f)
            continue;
        const int line = qMin(lineOfBox(lines, box), int(layout.lineX.size()) - 1);
        const double x = layout.lineX.at(line);
        spans[line].append({x + box.rect.left(), x + box.rect.right()});
    }
    QList<QRectF> out;
    for (auto it = spans.begin(); it != spans.end(); ++it) {
        QList<QPair<double, double>> &list = it.value();
        std::sort(list.begin(), list.end());
        const double top = layout.lineBaseline.at(it.key()) - layout.lineAscent.at(it.key());
        const double height = layout.lineAscent.at(it.key()) + layout.lineDescent.at(it.key());
        double left = list.first().first;
        double right = list.first().second;
        for (int i = 1; i < list.size(); ++i) {
            if (list.at(i).first > right + 0.5) {
                out.append(QRectF(left, top, right - left, height));
                left = list.at(i).first;
            }
            right = qMax(right, list.at(i).second);
        }
        out.append(QRectF(left, top, right - left, height));
    }
    return out;
}

int hitTest(const FragmentSet &set, const QPointF &local)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    skt::Paragraph *paragraph = paragraphIn(set);
    if (!paragraph || set.paragraph->lineStart.isEmpty())
        return 0;
    const ParagraphLayout &layout = *set.paragraph;
    if (layout.text.isEmpty())
        return 0;
    std::vector<skt::LineMetrics> lines;
    paragraph->getLineMetrics(lines);
    if (lines.empty())
        return 0;

    int line = 0;
    double bestDistance = std::numeric_limits<double>::max();
    for (int i = 0; i < layout.lineBaseline.size() && i < int(lines.size()); ++i) {
        const double mid = layout.lineBaseline.at(i) + (layout.lineDescent.at(i) - layout.lineAscent.at(i)) * 0.5;
        const double distance = std::abs(local.y() - mid);
        if (distance < bestDistance) {
            bestDistance = distance;
            line = i;
        }
    }
    const skt::LineMetrics &lm = lines[size_t(line)];
    const double y = lm.fBaseline - layout.lineAscent.at(line) * 0.5 + layout.lineDescent.at(line) * 0.5;
    int pos = int(paragraph->getGlyphPositionAtCoordinate(float(local.x() - layout.lineX.at(line)), float(y)).position);
    pos = qBound(layout.lineStart.at(line), pos, int(layout.text.size()));
    // Past the end of a soft-wrapped line Skia answers with the next line's first offset, which
    // would put the caret on that line; stay before the spaces the wrap left.
    if (line + 1 < layout.lineStart.size() && pos >= layout.lineStart.at(line + 1))
        pos = qMax(layout.lineStart.at(line), layout.lineVisibleEnd.at(line));
    return stopNearest(layout.caretStops, pos);
}

std::pair<int, int> wordAt(const FragmentSet &set, int pos)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    skt::Paragraph *paragraph = paragraphIn(set);
    if (!paragraph || !set.paragraph || set.paragraph->text.isEmpty())
        return {0, 0};
    const ParagraphLayout &layout = *set.paragraph;
    pos = qBound(0, pos, int(layout.text.size()) - 1);
    const auto range = paragraph->getWordBoundary(unsigned(pos));
    int start = qBound(0, int(range.start), int(layout.text.size()));
    int end = qBound(start, int(range.end), int(layout.text.size()));
    return {stopBelow(layout.caretStops, start), stopAbove(layout.caretStops, end)};
}

int lineMoveCaret(const FragmentSet &set, int pos, int deltaLines, double preferredX)
{
    std::lock_guard<std::recursive_mutex> lock(drift::skia::textLayoutMutex());
    if (!set.paragraph || set.paragraph->lineStart.isEmpty())
        return pos;
    const ParagraphLayout &layout = *set.paragraph;
    pos = qBound(0, pos, int(layout.text.size()));
    const int target = lineOf(layout, pos) + deltaLines;
    if (target < 0)
        return 0;
    if (target >= layout.lineStart.size())
        return int(layout.text.size());
    if (std::isnan(preferredX))
        preferredX = caretRect(set, pos).x();
    const double mid = layout.lineBaseline.at(target) + (layout.lineDescent.at(target) - layout.lineAscent.at(target)) * 0.5;
    return hitTest(set, QPointF(preferredX, mid));
}

int lineEdge(const FragmentSet &set, int pos, bool end)
{
    if (!set.paragraph || set.paragraph->lineStart.isEmpty())
        return pos;
    const ParagraphLayout &layout = *set.paragraph;
    const int line = lineOf(layout, qBound(0, pos, int(layout.text.size())));
    if (!end)
        return stopBelow(layout.caretStops, layout.lineStart.at(line));
    const bool last = line + 1 >= layout.lineStart.size();
    const int target = last || layout.lineHardBreak.at(line)
                           ? layout.lineEnd.at(line)
                           : qMax(layout.lineStart.at(line), layout.lineVisibleEnd.at(line));
    return stopBelow(layout.caretStops, target);
}

#else

int unresolvedGlyphs(const ParagraphLayout &)
{
    return 0;
}

QString firstFontFamily(const ParagraphLayout &)
{
    return {};
}

TextLayoutResult layoutStyledText(const QString &, const drift::TextStyle &, double, double, double, int,
                                  WordSplit)
{
    return {};
}

const QList<int> &caretStops(const FragmentSet &)
{
    static const QList<int> kNone;
    return kNone;
}

QRectF caretRect(const FragmentSet &, int)
{
    return {};
}

QList<QRectF> selectionRects(const FragmentSet &, int, int)
{
    return {};
}

int hitTest(const FragmentSet &, const QPointF &)
{
    return 0;
}

std::pair<int, int> wordAt(const FragmentSet &, int)
{
    return {0, 0};
}

int lineMoveCaret(const FragmentSet &, int pos, int, double)
{
    return pos;
}

int lineEdge(const FragmentSet &, int pos, bool)
{
    return pos;
}

#endif // DRIFT_WITH_SKIA


double textBendRise(const drift::TextStyle &style)
{
    return std::abs(qBound(-100.0, style.pathBend, 100.0)) / 100.0 * 2.0 * style.pixelSize;
}

double highlightBleed(const drift::TextHighlight &highlight)
{
    return highlight.enabled ? highlight.padding + highlight.radius : 0.0;
}

double bleedFor(const drift::TextStyle &style)
{
    const drift::WordAccent &accent = style.accent;
    const bool accented = accent.rule != drift::WordAccentRule::None;

    // Layers do not compound: the widest one sets the margin, plus the stroke every one of them
    // may be drawn over.
    const double stroke = qMax(drift::textStrokeWidth(style, false),
                               accented ? drift::textStrokeWidth(style, true) : 0.0);
    double widest = 0.0;
    for (const drift::TextShadingLayer &layer : style.layers) {
        if (!layer.enabled)
            continue;
        // A blur's gaussian runs to three sigma (sigma ~ blur): a margin of two cut it with a visible edge.
        double reach = qMax(std::abs(layer.offsetX), std::abs(layer.offsetY)) + layer.blur * 3.0 + qMax(0.0, layer.spread)
                       + layer.sketchDeviation;
        if (layer.kind == drift::TextLayerKind::Stroke)
            reach += layer.strokeAlign == drift::StrokeAlign::Inside    ? 0.0
                     : layer.strokeAlign == drift::StrokeAlign::Center ? layer.width * 0.5
                                                                        : layer.width;
        else if (layer.kind == drift::TextLayerKind::Extrude)
            reach += layer.width;
        else
            reach += stroke;
        widest = qMax(widest, reach);
    }
    double bleed = qMax(widest, stroke);
    if (style.boxEnabled) {
        bleed += qMax(style.boxPadX(), style.boxPadY()) + style.boxRadius + style.boxBorderWidth
                 + qMax(qAbs(style.boxOffsetX), qAbs(style.boxOffsetY));
        // A bubble's tail, spikes or bumps reach past the padded box.
        if (style.boxShape != QLatin1String("rect"))
            bleed += style.pixelSize * 0.9;
    }
    bleed += qMax(highlightBleed(style.wordHighlight),
                  accented ? highlightBleed(accent.highlight) : 0.0);
    if (style.underlineEnabled)
        bleed += style.underlineOffset + style.underlineWidth;
    // A scaled accent word overshoots the block's line box on both sides.
    if (accented && accent.sizeScale > 1.0)
        bleed += style.pixelSize * (accent.sizeScale - 1.0);
    // A bent baseline lifts (or drops) the middle of the line by the arc's rise.
    bleed += textBendRise(style);
    // The letters' own stack, background and transform (0.24) paint past the block's own margin.
    double runReach = 0.0;
    for (const drift::TextRun &run : style.runs) {
        if (run.layersEnabled) {
            drift::TextStyle own = style;
            own.layers = run.layers;
            own.runs.clear();
            own.boxEnabled = false;
            runReach = qMax(runReach, bleedFor(own) - textBendRise(own));
        }
        if (run.boxEnabled)
            runReach = qMax(runReach, run.boxPadding + run.boxRadius + run.boxBorderWidth);
        if (run.transformEnabled) {
            // Half the stretch's width (about 0.6 em a letter) is what scaling and turning swing out.
            const double half = style.pixelSize * 0.6 * run.length() * 0.5;
            const double swing = half * (qMax(0.0, run.transformScale - 1.0)
                                         + std::abs(std::sin(qDegreesToRadians(run.rotation))));
            runReach = qMax(runReach, qMax(std::abs(run.offsetX), std::abs(run.offsetY)) + swing);
        }
    }
    return qMax(bleed, runReach + textBendRise(style));
}

const drift::TextHighlight *highlightFor(const drift::TextStyle &style, bool accent)
{
    if (accent && style.accent.highlight.enabled)
        return &style.accent.highlight;
    return style.wordHighlight.enabled ? &style.wordHighlight : nullptr;
}

// Fill every word's outline shape into a scratch image and blur it once. One pass serves the whole


// Everything the block actually paints over: outlined glyphs plus any highlight pills. The box
// background sizes to this.
QRectF paintedBounds(const QList<StyledWord> &words, const drift::TextStyle &style, double renderScale)
{
    QRectF bounds;
    for (const StyledWord &word : words) {
        // A colour glyph has no path, so its cell is what the box background and the per-span ink test
        // have to size to — otherwise an emoji-only span is treated as empty and dropped.
        const double grow = drift::textStrokeWidth(style, word.accent) * renderScale;
        QRectF piece = word.colour ? word.cellRect : word.inkRect.adjusted(-grow, -grow, grow, grow);
        if (const drift::TextHighlight *highlight = highlightFor(style, word.accent)) {
            const double pad = highlight->padding * renderScale;
            piece = piece.united(word.cellRect.adjusted(-pad, -pad, pad, pad));
        }
        bounds = bounds.isNull() ? piece : bounds.united(piece);
    }
    return bounds;
}

// ---------------------------------------------------------------------------------------------
// Fragment sets

namespace {

QMutex g_layoutMutex;
QCache<quint64, std::shared_ptr<const FragmentSet>> g_layoutCache(64);

} // namespace

std::shared_ptr<const FragmentSet> fragmentsFor(const QString &text, const drift::TextStyle &style, double wrapWidth,
                                                double blockHeight, double renderScale, int activeWordIndex,
                                                WordSplit split)
{
    const quint64 key = layoutKey(text, style, wrapWidth, blockHeight, renderScale, activeWordIndex, split);
    {
        QMutexLocker lock(&g_layoutMutex);
        if (const auto *hit = g_layoutCache.object(key))
            return *hit;
    }
    auto set = std::make_shared<FragmentSet>();
    set->key = key;
    set->split = split;
    TextLayoutResult laid = layoutStyledText(text, style, renderScale, wrapWidth, blockHeight, activeWordIndex, split);
    // Shrink to fit (0.24): too tall (or, unwrapped, too wide) for the box, the letters get smaller
    // until it fits. A few halvings of the size are plenty; the largest that fits wins.
    drift::TextStyle fitted = style;
    if (style.shrinkToFit && blockHeight > 0.0 && wrapWidth > 0.0) {
        // A little air on each side: round and slanted letters (O, R) reach past their advance and were cut
        // by the box when the line measured exactly its width (0.30 Academy).
        const double airX = qMax(2.0, wrapWidth * 0.03);
        const double airY = qMax(1.0, blockHeight * 0.02);
        // A word wider than the box was broken in two («VILLAVICENCI / O», 0.32.6): it gets smaller instead. Not in
        // the scripts that write without spaces, where a whole sentence would be one word.
        double wordScale = 1.0;
        if (style.wordWrap) {
            QString longest;
            for (const QString &word : text.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts)) {
                const bool spaceless = std::any_of(word.cbegin(), word.cend(), [](QChar c) {
                    const ushort u = c.unicode();
                    return (u >= 0x0E00 && u < 0x10A0) || (u >= 0x1780 && u < 0x1800) || u >= 0x2E80;
                });
                if (!spaceless && word.size() > longest.size())
                    longest = word;
            }
            if (longest.size() > 1) {
                drift::TextStyle alone = style;
                alone.wordWrap = false;
                alone.runs.clear();
                const TextLayoutResult r = layoutStyledText(longest, alone, renderScale, wrapWidth, blockHeight, -1,
                                                            split);
                if (r.paragraph && r.paragraph->contentWidth > wrapWidth)
                    wordScale = qMax(0.05, (wrapWidth - airX) / double(r.paragraph->contentWidth));
            }
        }
        const auto overflows = [&](const TextLayoutResult &r, double scale) {
            if (!r.paragraph)
                return false;
            if (scale > wordScale)
                return true;
            return r.paragraph->contentHeight > blockHeight - airY
                   || (!style.wordWrap && r.paragraph->contentWidth > wrapWidth - airX);
        };
        if (overflows(laid, 1.0)) {
            double lo = 0.05, hi = 1.0;
            TextLayoutResult best;
            for (int pass = 0; pass < 8; ++pass) {
                const double mid = (lo + hi) * 0.5;
                drift::TextStyle trial = style;
                trial.pixelSize = qMax(1.0, style.pixelSize * mid);
                trial.letterSpacing = style.letterSpacing * mid;
                trial.wordSpacing = style.wordSpacing * mid;
                TextLayoutResult r = layoutStyledText(text, trial, renderScale, wrapWidth, blockHeight, activeWordIndex,
                                                      split);
                if (overflows(r, mid)) {
                    hi = mid;
                } else {
                    lo = mid;
                    best = std::move(r);
                    fitted = trial;
                }
            }
            if (best.paragraph)
                laid = std::move(best);
        }
    }
    set->frags = std::move(laid.words);
    set->paragraph = std::move(laid.paragraph);
    set->infos.reserve(set->frags.size());
    int lines = 0;
    int words = 0;
    for (const StyledWord &w : set->frags) {
        drift::textanim::FragmentInfo info;
        info.charIndex = w.charIndex;
        info.nonSpaceIndex = w.nonSpaceIndex;
        info.wordIndex = w.index;
        info.lineIndex = w.line;
        info.advance = w.cellRect.width();
        info.ascent = w.baselineY - w.cellRect.top();
        info.textStart = w.textStart;
        info.textLength = w.textLength;
        set->infos.append(info);
        lines = qMax(lines, w.line + 1);
        words = qMax(words, w.index + 1);
    }
    QString source = text;
    source.replace(QLatin1Char('\n'), QChar::LineSeparator);
    set->domains.chars = qMax(1, graphemeBoundaries(source, 0, source.size()).size() - 1);
    set->domains.nonSpaceChars = set->frags.size();
    set->domains.words = words;
    set->domains.lines = lines;
    set->ink = paintedBounds(set->frags, fitted, renderScale);
    QMutexLocker lock(&g_layoutMutex);
    g_layoutCache.insert(key, new std::shared_ptr<const FragmentSet>(set));
    return set;
}

void clearLayoutCache()
{
    QMutexLocker lock(&g_layoutMutex);
    g_layoutCache.clear();
}

QSizeF naturalTextSize(const QString &text, const drift::TextStyle &style, double maxWidth)
{
    // Through the cache, so measuring again after an edit that left the text alone is free.
    const std::shared_ptr<const FragmentSet> set =
        fragmentsFor(text, style, qMax(1.0, maxWidth), 0.0, 1.0, -1, WordSplit::Whole);
    if (!set || !set->paragraph)
        return {};
    return QSizeF(set->paragraph->contentWidth, set->paragraph->contentHeight);
}

WordSplit splitFor(const drift::textanim::ResolvedSlots &resolved, const drift::TextStyle &style)
{
    if (textBendRise(style) > 0.0 || style.pathCircle > 0.5 || !style.pathSvg.isEmpty()) // each letter follows the curve
        return WordSplit::Characters;
    const auto perCharacter = [](const QList<drift::TextAnimator> &animators) {
        for (const drift::TextAnimator &a : animators) {
            if (!a.enabled)
                continue;
            for (const drift::TextRangeSelector &s : a.selectors) {
                if (s.domain == drift::TextSelectorDomain::Chars
                    || s.domain == drift::TextSelectorDomain::CharsExcludingSpaces)
                    return true;
            }
        }
        return false;
    };
    return perCharacter(resolved.in) || perCharacter(resolved.out) || perCharacter(resolved.loop)
               ? WordSplit::Characters
               : WordSplit::Whole;
}

drift::textanim::EvalContext evalContextFor(const drift::TextStyle &style, const QRectF &layoutRect,
                                            double renderScale, drift::TimeUs windowStartUs,
                                            drift::TimeUs windowDurationUs, drift::TimeUs timelineUs,
                                            int activeWordIndex)
{
    drift::textanim::EvalContext ctx;
    ctx.windowStartUs = windowStartUs;
    ctx.windowDurationUs = windowDurationUs;
    ctx.timelineUs = timelineUs;
    ctx.emPx = style.pixelSize * renderScale;
    ctx.boxWidthPx = layoutRect.width();
    ctx.boxHeightPx = layoutRect.height();
    ctx.renderScale = renderScale;
    ctx.alignFactor = style.align == drift::TextAlign::Left || style.align == drift::TextAlign::Justify
                          ? 0.0
                          : (style.align == drift::TextAlign::Right ? 1.0 : 0.5);
    ctx.activeWordIndex = activeWordIndex;
    ctx.baseFillColor = drift::textFillColor(style, false);
    ctx.baseStrokeColor = drift::textStrokeColor(style, false);
    return ctx;
}

QList<CharacterOutline> characterOutlines(const QString &text, const drift::TextStyle &style, double w, double h)
{
    QList<CharacterOutline> out;
    if (w <= 0.5 || h <= 0.5)
        return out;
    const auto set = fragmentsFor(text, style, w, h, 1.0, -1, WordSplit::Characters);
    if (!set)
        return out;
    for (const StyledWord &frag : set->frags) {
        if (!frag.geometry || frag.geometry->colour || frag.geometry->path.isEmpty())
            continue;
        QPainterPath path;
        path.setFillRule(Qt::WindingFill);
        SkPath::Iter iter(frag.geometry->path, false);
        SkPoint pts[4];
        for (SkPath::Verb verb = iter.next(pts); verb != SkPath::kDone_Verb; verb = iter.next(pts)) {
            switch (verb) {
            case SkPath::kMove_Verb:
                path.moveTo(pts[0].fX, pts[0].fY);
                break;
            case SkPath::kLine_Verb:
                path.lineTo(pts[1].fX, pts[1].fY);
                break;
            case SkPath::kQuad_Verb:
            case SkPath::kConic_Verb:
                path.quadTo(pts[1].fX, pts[1].fY, pts[2].fX, pts[2].fY);
                break;
            case SkPath::kCubic_Verb:
                path.cubicTo(pts[1].fX, pts[1].fY, pts[2].fX, pts[2].fY, pts[3].fX, pts[3].fY);
                break;
            case SkPath::kClose_Verb:
                path.closeSubpath();
                break;
            default:
                break;
            }
        }
        out.append({text.mid(frag.textStart, frag.textLength), path});
    }
    return out;
}

} // namespace drift::text
