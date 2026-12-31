// review_timeline and list_credits (0.35): what an editor checks before exporting, and who to credit.

#include "mcp/McpEditing.h"

#include "core/Clip.h"
#include "core/CutOps.h"
#include "core/Project.h"
#include "core/SubtitleCue.h"
#include "core/Track.h"
#include "mcp/McpJson.h"
#include "mcp/McpSafeZones.h"
#include "models/AppController.h"
#include "models/MarketClient.h"

#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QMap>
#include <QRegularExpression>
#include <QSet>

#include <algorithm>
#include <cmath>

namespace drift::mcp {
namespace {

double round2(double v)
{
    return std::round(v * 100.0) / 100.0;
}

double secs(TimeUs us)
{
    return round2(usToSeconds(us));
}

// Whether the clip, while it plays, is a picture that fills most of the frame. A nested timeline (a
// template, a lower third) counts when something inside it does.
bool fillsFrame(const Project &project, const Clip &clip, double frameW, double frameH, int depth = 0)
{
    if (clip.disabled)
        return false;
    switch (clip.type) {
    case ClipType::Video:
    case ClipType::Image:
    case ClipType::Shape:
    case ClipType::Vector:
    case ClipType::Pdf:
    case ClipType::Model3d:
    case ClipType::Composite:
        break;
    default:
        return false;
    }
    const TimeUs middle = clip.timelineDuration / 2;
    const double w = clip.transformW.evaluateAt(middle);
    const double h = clip.transformH.evaluateAt(middle);
    if (w * h < 0.7 * frameW * frameH)
        return false;
    if (clip.type != ClipType::Composite || depth > 2)
        return true;
    for (const Track &track : project.sequenceTracks(clip.sequenceId)) {
        if (track.hidden)
            continue;
        for (const Clip &inner : track.clips) {
            // The nested frame is the composite's own box scaled: its size is the asset's.
            const MediaAsset *asset = project.asset(clip.assetId);
            const double nw = asset && asset->width > 0 ? asset->width : frameW;
            const double nh = asset && asset->height > 0 ? asset->height : frameH;
            if (fillsFrame(project, inner, nw, nh, depth + 1))
                return true;
        }
    }
    return false;
}

class Findings
{
public:
    explicit Findings(int limit) : m_limit(limit) {}
    void add(const QString &kind, TimeUs at, TimeUs end, const QString &detail, const QString &clipId = {})
    {
        ++m_counts[kind];
        ++m_total;
        // Each kind gets its share, so two hundred quick captions don't hide the one black hole.
        if (m_counts.value(kind) > m_limit)
            return;
        QJsonObject o{{QStringLiteral("kind"), kind}, {QStringLiteral("at"), secs(at)}, {QStringLiteral("detail"), detail}};
        if (end > at)
            o.insert(QStringLiteral("end"), secs(end));
        if (!clipId.isEmpty())
            o.insert(QStringLiteral("clip"), clipId);
        m_rows.append(o);
    }
    QJsonArray rows() const { return m_rows; }
    QJsonObject counts() const
    {
        QJsonObject o;
        for (auto it = m_counts.cbegin(); it != m_counts.cend(); ++it)
            o.insert(it.key(), it.value());
        return o;
    }
    int total() const { return m_total; }

private:
    int m_limit;
    int m_total = 0;
    QMap<QString, int> m_counts;
    QJsonArray m_rows;
};

struct Reading
{
    const Clip *clip;
    TimeUs start, end, at;
    QString text;
};

void reviewTexts(const Project &project, TimeUs from, TimeUs to, Findings &found)
{
    const int w = project.width();
    const int h = project.height();
    const bool vertical = h > w * 1.2;
    QList<Reading> all;
    for (const Track &track : project.tracks()) {
        if (track.hidden)
            continue;
        for (const Clip &clip : track.clips) {
            if (clip.disabled || clip.timelineEnd() <= from || clip.timelineStart >= to)
                continue;
            if (clip.type == ClipType::Text) {
                all.append({&clip, clip.timelineStart, clip.timelineEnd(), clip.timelineStart + clip.timelineDuration / 2,
                            clip.textContent});
            } else if (clip.type == ClipType::Subtitle) {
                for (const SubtitleCue &cue : clip.subtitleCues) {
                    const TimeUs start = clip.timelineStart + cue.startUs;
                    const TimeUs end = std::min(clip.timelineStart + cue.endUs, clip.timelineEnd());
                    if (end <= start || end <= from || start >= to)
                        continue;
                    all.append({&clip, start, end, (start + end) / 2, cue.text});
                    const double length = usToSeconds(end - start);
                    const int letters = int(cue.text.simplified().size());
                    const bool word = !cue.text.trimmed().contains(QLatin1Char(' ')); // word by word is meant to run
                    if (!word && letters / std::max(0.05, length) > 22.0)
                        found.add(QStringLiteral("caption_fast"), start, end,
                                  QStringLiteral("%1 letters in %2 s: \"%3\"").arg(letters).arg(round2(length)).arg(cue.text.left(60)),
                                  clip.id);
                    if (!word && length < 0.5)
                        found.add(QStringLiteral("caption_short"), start, end,
                                  QStringLiteral("on screen %1 s: \"%2\"").arg(round2(length)).arg(cue.text.left(60)), clip.id);
                    if (letters > (vertical ? 60 : 90))
                        found.add(QStringLiteral("caption_long"), start, end,
                                  QStringLiteral("%1 letters: \"%2\"").arg(letters).arg(cue.text.left(60)), clip.id);
                }
            }
        }
    }
    std::sort(all.begin(), all.end(), [](const Reading &a, const Reading &b) { return a.start < b.start; });
    const QRectF frame(0, 0, w, h);
    for (qsizetype i = 0; i < all.size(); ++i) {
        const Reading &r = all.at(i);
        if (r.text.trimmed().isEmpty())
            continue;
        const QRectF ink = clipInkRect(*r.clip, r.at, w, h);
        if (ink.isEmpty())
            continue;
        if (!frame.adjusted(-3, -3, 3, 3).contains(ink))
            found.add(QStringLiteral("text_off_frame"), r.start, r.end,
                      QStringLiteral("\"%1\" runs past the edge of the frame").arg(r.text.left(60)), r.clip->id);
        for (qsizetype j = i + 1; j < all.size() && all.at(j).start < r.end; ++j) {
            const Reading &other = all.at(j);
            if (other.clip == r.clip || other.text.trimmed().isEmpty() || other.text == r.text)
                continue; // its own shadow or copy says the same
            const TimeUs both = (std::max(r.start, other.start) + std::min(r.end, other.end)) / 2;
            const QRectF a = clipInkRect(*r.clip, both, w, h);
            const QRectF b = clipInkRect(*other.clip, both, w, h);
            const QRectF shared = a.intersected(b);
            const double smaller = std::min(a.width() * a.height(), b.width() * b.height());
            if (smaller > 0.0 && shared.width() * shared.height() > 0.12 * smaller)
                found.add(QStringLiteral("texts_overlap"), std::max(r.start, other.start), std::min(r.end, other.end),
                          QStringLiteral("\"%1\" over \"%2\"").arg(r.text.left(40), other.text.left(40)), other.clip->id);
        }
    }
}

// The page of a stock item, from its id ("pexels:video:123") or from the folder it was saved in.
QString pageOf(const QString &itemId)
{
    static const QRegularExpression re(QStringLiteral("^(pexels|pixabay)[:_](photo|video|image|music|audio)s?[:_](\\d+)$"),
                                       QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch m = re.match(itemId);
    if (!m.hasMatch())
        return {};
    const bool video = m.captured(2).toLower() == QLatin1String("video");
    if (m.captured(1).toLower() == QLatin1String("pexels"))
        return QStringLiteral("https://www.pexels.com/%1/%2/").arg(video ? QStringLiteral("video") : QStringLiteral("photo"),
                                                                  m.captured(3));
    return QStringLiteral("https://pixabay.com/%1/id-%2/").arg(video ? QStringLiteral("videos") : QStringLiteral("photos"),
                                                              m.captured(3));
}

} // namespace

QJsonObject reviewTimeline(AppController *c, const QJsonObject &args)
{
    const Project &project = *std::as_const(*c).project();
    TimeUs end = 0;
    for (const Track &track : project.tracks()) {
        for (const Clip &clip : track.clips)
            end = std::max(end, clip.timelineEnd());
    }
    const TimeUs from = secondsToUs(std::max(0.0, args.value(QStringLiteral("start")).toDouble(0.0)));
    const TimeUs to = args.contains(QStringLiteral("end"))
                          ? std::min(end, secondsToUs(args.value(QStringLiteral("end")).toDouble())) : end;
    if (to <= from)
        return err("bad_args", QStringLiteral("Nothing on the timeline there"));
    Findings found(std::clamp(args.value(QStringLiteral("limit")).toInt(20), 1, 200));

    // Stretches with no picture: the background colour shows, black on most projects.
    QList<TimeRangeUs> covered;
    QSet<QString> checkedTemplates;
    for (int t = 0; t < project.tracks().size(); ++t) {
        const Track &track = project.tracks().at(t);
        for (int i = 0; i < track.clips.size(); ++i) {
            const Clip &clip = track.clips.at(i);
            if (clip.timelineEnd() <= from || clip.timelineStart >= to)
                continue;
            if (!track.hidden && fillsFrame(project, clip, project.width(), project.height()))
                covered.append({clip.timelineStart, clip.timelineEnd()});
            if (!clip.disabled && !clip.path.isEmpty() && clip.sequenceId.isEmpty()
                && (clip.type == ClipType::Video || clip.type == ClipType::Image || clip.type == ClipType::Audio)
                && !clip.path.startsWith(QLatin1Char(':')) && !QFileInfo::exists(clip.path))
                found.add(QStringLiteral("media_missing"), clip.timelineStart, clip.timelineEnd(),
                          QStringLiteral("%1 is not on the disk").arg(QDir::toNativeSeparators(clip.path)), clip.id);
            if (clip.type == ClipType::Composite && project.activeSequenceId().isEmpty()) {
                const QString asset = c->sceneTemplateAssetAt(t, i);
                if (!asset.isEmpty() && !checkedTemplates.contains(asset)) {
                    checkedTemplates.insert(asset);
                    const int empty = c->sceneTemplateInfo(asset).value(QStringLiteral("emptySlots")).toInt();
                    if (empty > 0)
                        found.add(QStringLiteral("empty_slot"), clip.timelineStart, clip.timelineEnd(),
                                  QStringLiteral("%1: %2 photo slot(s) still empty").arg(clip.name).arg(empty), clip.id);
                }
            }
        }
    }
    const TimeUs frame = kUsPerSecond / std::max(1, project.fps());
    TimeUs cursor = from;
    covered = normalizedRanges(covered);
    covered.append({to, to});
    for (const TimeRangeUs &r : std::as_const(covered)) {
        if (r.startUs - cursor > frame / 2)
            found.add(QStringLiteral("no_picture"), cursor, r.startUs,
                      r.startUs - cursor < 4 * frame ? QStringLiteral("a flash of the background between two clips (close_gap)")
                                                     : QStringLiteral("only the background is seen"));
        cursor = std::max(cursor, r.endUs);
    }

    reviewTexts(project, from, to, found);

    QJsonObject out{{QStringLiteral("from"), secs(from)}, {QStringLiteral("to"), secs(to)}};
    const double length = usToSeconds(to - from);
    if (args.value(QStringLiteral("loudness")).toBool(length <= 600.0)) {
        const QJsonObject heard = c->mcp()->analyzeLoudness(-1, -1, usToSeconds(from), length);
        if (heard.value(QStringLiteral("ok")).toBool()) {
            const double lufs = heard.value(QStringLiteral("lufs")).toDouble();
            const double peak = heard.value(QStringLiteral("true_peak_db")).toDouble();
            out.insert(QStringLiteral("lufs"), round2(lufs));
            out.insert(QStringLiteral("true_peak_db"), round2(peak));
            if (lufs < -19.0)
                found.add(QStringLiteral("sound_low"), from, from,
                          QStringLiteral("%1 LUFS; YouTube, Reels and TikTok play at about -14").arg(round2(lufs)));
            if (peak > 0.0)
                found.add(QStringLiteral("sound_clips"), from, from,
                          QStringLiteral("peaks reach %1 dB: they distort").arg(round2(peak)));
            if (heard.value(QStringLiteral("ends_cut")).toBool() && to >= end)
                found.add(QStringLiteral("sound_cut"), to, to, QStringLiteral("the sound is still loud when the video ends: fade it out (set_fade)"));
            for (const QJsonValue &t : heard.value(QStringLiteral("clicks")).toArray())
                found.add(QStringLiteral("sound_click"), secondsToUs(t.toDouble()), secondsToUs(t.toDouble()),
                          QStringLiteral("a click: a cut in the middle of a sound; a fade of 0.02 s hides it"));
            const QJsonObject voice = c->mcp()->voiceOverBed(usToSeconds(from), length);
            if (!voice.isEmpty()) {
                const double over = voice.value(QStringLiteral("over")).toDouble();
                out.insert(QStringLiteral("voice_over_music"), over);
                if (over < 8.0)
                    found.add(QStringLiteral("voice_buried"), from, from,
                              QStringLiteral("the voice is only %1 LU over the rest; 12 to 18 is comfortable (duck_under, set_volume)").arg(over));
            }
        } else {
            out.insert(QStringLiteral("sound"), QStringLiteral("none"));
        }
    } else {
        out.insert(QStringLiteral("loudness"), QStringLiteral("skipped (long); pass loudness:true"));
    }
    out.insert(QStringLiteral("issues"), found.rows());
    out.insert(QStringLiteral("counts"), found.counts());
    out.insert(QStringLiteral("n"), found.total());
    return ok(out);
}

QJsonObject listCredits(AppController *c)
{
    const Project &project = *std::as_const(*c).project();
    QHash<QString, QVariantMap> byPath;
    if (c->marketClient()) {
        for (const QVariant &v : c->marketClient()->downloadHistory()) {
            const QVariantMap row = v.toMap();
            byPath.insert(QDir::cleanPath(row.value(QStringLiteral("filePath")).toString()).toLower(), row);
        }
    }
    QStringList paths;
    for (const MediaAsset &asset : project.assets()) {
        if (!asset.path.isEmpty())
            paths.append(QDir::cleanPath(asset.path));
    }
    paths.sort();
    paths.removeDuplicates();

    QJsonArray credits;
    QStringList lines;
    for (const QString &path : std::as_const(paths)) {
        const QVariantMap row = byPath.value(path.toLower());
        // Downloads remembered no more still sit in a folder named after the item.
        const QString itemId = row.value(QStringLiteral("itemId")).toString().isEmpty()
                                   ? QFileInfo(path).dir().dirName()
                                   : row.value(QStringLiteral("itemId")).toString();
        const QString page = pageOf(itemId);
        QString provider = row.value(QStringLiteral("provider")).toString();
        if (provider.isEmpty() && !page.isEmpty())
            provider = itemId.section(QRegularExpression(QStringLiteral("[:_]")), 0, 0);
        const QString author = row.value(QStringLiteral("author")).toString();
        if (page.isEmpty() && author.isEmpty())
            continue;
        if (!provider.isEmpty())
            provider[0] = provider.at(0).toUpper();
        QJsonObject o{{QStringLiteral("file"), QFileInfo(path).fileName()}, {QStringLiteral("provider"), provider}};
        if (!author.isEmpty())
            o.insert(QStringLiteral("author"), author);
        if (!page.isEmpty())
            o.insert(QStringLiteral("page"), page);
        credits.append(o);
        QString line = author.isEmpty() ? provider : QStringLiteral("%1 (%2)").arg(author, provider);
        if (!page.isEmpty())
            line += QStringLiteral(" — ") + page;
        if (!lines.contains(line))
            lines.append(line);
    }
    return ok({{QStringLiteral("credits"), credits},
               {QStringLiteral("n"), credits.size()},
               {QStringLiteral("text"), lines.join(QLatin1Char('\n'))}});
}

} // namespace drift::mcp
