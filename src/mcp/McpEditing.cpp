#include "mcp/McpEditing.h"

#include "core/Clip.h"
#include "core/CutOps.h"
#include "core/Project.h"
#include "core/SpeechText.h"
#include "core/Track.h"
#include "engine/SceneTemplateCatalog.h"
#include "engine/SoundEffectCatalog.h"
#include "mcp/McpCatalog.h"
#include "mcp/McpDispatcher.h"
#include "mcp/McpJson.h"
#include "models/AppController.h"
#include "models/AssetLibrary.h"

#include <QHash>
#include <QJsonArray>
#include <QSet>

#include <algorithm>
#include <cmath>
#include <limits>

namespace drift::mcp {
namespace {

constexpr TimeUs kForever = std::numeric_limits<TimeUs>::max() / 4;

double round2(double v)
{
    return std::round(v * 100.0) / 100.0;
}

const Project &projectOf(const AppController *c)
{
    return *c->project();
}

struct Said
{
    double start = 0.0;
    double end = 0.0;
    QString clipId;
    QString text;
    QString context;
};

// Where `phrase` is said on the timeline. `transcribed` is false when nothing in view has a transcript.
QList<Said> whereSaid(const AppController *c, const QString &phrase, TimeUs from, TimeUs to, const QString &onlyClip,
                      bool *transcribed)
{
    const QList<TimelineWord> words = transcriptWordsOnTimeline(projectOf(c), from, to, onlyClip);
    if (transcribed)
        *transcribed = !words.isEmpty();
    QList<TranscriptWord> plain;
    plain.reserve(words.size());
    for (const TimelineWord &w : words)
        plain.append(w.word);
    const auto join = [&](qsizetype a, qsizetype b) {
        QStringList parts;
        for (qsizetype i = std::max<qsizetype>(0, a); i < std::min<qsizetype>(plain.size(), b); ++i) {
            const QString t = plain.at(i).text.trimmed();
            if (!t.isEmpty())
                parts.append(t);
        }
        return parts.join(QLatin1Char(' '));
    };
    QList<Said> out;
    for (const PhraseMatch &m : findPhrase(plain, phrase)) {
        Said s;
        s.start = usToSeconds(plain.at(m.first).startUs);
        s.end = usToSeconds(plain.at(m.last).endUs);
        s.clipId = words.at(m.first).clipId;
        s.text = join(m.first, m.last + 1);
        s.context = join(m.first - 8, m.last + 9);
        out.append(s);
    }
    return out;
}

QJsonObject findWords(const AppController *c, const QJsonObject &args)
{
    const QString phrase = args.value(QStringLiteral("text")).toString().trimmed();
    if (spokenKey(phrase).isEmpty())
        return err("bad_args", QStringLiteral("text required: the words to look for"));
    const QString clip = args.value(QStringLiteral("clip")).toString().trimmed();
    if (!clip.isEmpty() && c->mcp()->locateClip(clip).first < 0)
        return clipRefError(args);
    const TimeUs from = secondsToUs(args.value(QStringLiteral("start")).toDouble(0.0));
    const TimeUs to = args.contains(QStringLiteral("end")) ? secondsToUs(args.value(QStringLiteral("end")).toDouble())
                                                           : kForever;
    bool transcribed = false;
    const QList<Said> said = whereSaid(c, phrase, from, to, clip, &transcribed);
    if (!transcribed)
        return err("not_found", QStringLiteral("Nothing there is transcribed yet; run transcribe, then get_job"));
    const int limit = std::clamp(args.value(QStringLiteral("limit")).toInt(20), 1, 200);
    QJsonArray hits;
    for (const Said &s : said) {
        if (hits.size() >= limit)
            break;
        hits.append(QJsonObject{{QStringLiteral("start"), round2(s.start)},
                                {QStringLiteral("end"), round2(s.end)},
                                {QStringLiteral("clip"), s.clipId},
                                {QStringLiteral("text"), s.text},
                                {QStringLiteral("context"), s.context}});
    }
    QJsonObject out{{QStringLiteral("hits"), hits}, {QStringLiteral("n"), said.size()}};
    if (said.isEmpty()) {
        // The recogniser may have written one of the words its own way: say how far the phrase goes.
        const QStringList parts = phrase.split(QLatin1Char(' '), Qt::SkipEmptyParts);
        for (qsizetype n = parts.size() - 1; n > 0; --n) {
            const QList<Said> near = whereSaid(c, parts.mid(0, n).join(QLatin1Char(' ')), from, to, clip, nullptr);
            if (near.isEmpty())
                continue;
            out.insert(QStringLiteral("near"), QJsonObject{{QStringLiteral("start"), round2(near.first().start)},
                                                           {QStringLiteral("context"), near.first().context}});
            break;
        }
    }
    return ok(out);
}

QJsonObject fixTranscriptOp(AppController *c, const QJsonObject &args)
{
    QStringList assets;
    const QString clip = args.value(QStringLiteral("clip")).toString().trimmed();
    const QString given = args.value(QStringLiteral("asset")).toVariant().toString().trimmed();
    if (!clip.isEmpty()) {
        const QPair<int, int> at = c->mcp()->locateClip(clip);
        if (at.first < 0)
            return clipRefError(args);
        assets.append(projectOf(c).tracks().at(at.first).clips.at(at.second).assetId);
    } else if (!given.isEmpty()) {
        QString id;
        for (const MediaAsset &a : projectOf(c).assets()) {
            if (a.id == given || a.name.compare(given, Qt::CaseInsensitive) == 0)
                id = a.id;
        }
        bool number = false;
        const int index = given.toInt(&number);
        if (id.isEmpty() && number)
            id = c->assetLibrary()->assetIdAt(index);
        if (id.isEmpty())
            return err("not_found", QStringLiteral("Unknown asset %1").arg(given));
        assets.append(id);
    }
    return c->mcp()->fixTranscript(assets, clip, args.value(QStringLiteral("replace")).toArray(),
                                   args.value(QStringLiteral("insert")).toArray(),
                                   args.value(QStringLiteral("captions")).toBool(true));
}

struct Target
{
    QString id;
    TimeUs start = 0;
};

QJsonObject forEachClip(McpDispatcher &d, AppController *c, const QJsonObject &args)
{
    const QString op = canonicalOpName(args.value(QStringLiteral("op")).toString().trimmed());
    if (!isKnownOp(op))
        return err("bad_args", QStringLiteral("op: unknown op %1").arg(op));
    if (op == QLatin1String("for_each_clip")
        || !opInputSchema(op).value(QStringLiteral("properties")).toObject().contains(QStringLiteral("clip")))
        return err("bad_args", QStringLiteral("%1 does not work on a clip").arg(op));

    // One set of args for all, or several taken in turns.
    QList<QJsonObject> turns;
    const QJsonValue given = args.value(QStringLiteral("args"));
    for (const QJsonValue &v : given.toArray())
        turns.append(v.toObject());
    if (turns.isEmpty())
        turns.append(given.toObject());

    const Project &project = projectOf(c);
    QList<Target> targets;
    const QJsonArray ids = args.value(QStringLiteral("clips")).toArray();
    if (!ids.isEmpty()) {
        for (const QJsonValue &v : ids) {
            const QPair<int, int> at = c->mcp()->locateClip(v.toString().trimmed());
            if (at.first < 0)
                return clipRefError(QJsonObject{{QStringLiteral("clip"), v.toString()}});
            const Clip &clip = project.tracks().at(at.first).clips.at(at.second);
            targets.append({clip.id, clip.timelineStart});
        }
    } else {
        if (!args.contains(QStringLiteral("track")))
            return err("bad_args", QStringLiteral("clips:[ids], or track (with from/to to narrow it), required"));
        const int track = args.value(QStringLiteral("track")).toInt(-1);
        if (track < 0 || track >= project.tracks().size())
            return err("not_found", QStringLiteral("No such track"));
        const TimeUs from = secondsToUs(args.value(QStringLiteral("from")).toDouble(0.0));
        const TimeUs to = args.contains(QStringLiteral("to")) ? secondsToUs(args.value(QStringLiteral("to")).toDouble())
                                                              : kForever;
        for (const Clip &clip : project.tracks().at(track).clips) {
            if (clip.timelineStart >= from - 1000 && clip.timelineStart < to)
                targets.append({clip.id, clip.timelineStart});
        }
    }
    std::stable_sort(targets.begin(), targets.end(), [](const Target &a, const Target &b) { return a.start < b.start; });

    // At least this far apart: a zoom every 20 s, not one per cut.
    const TimeUs spacing = secondsToUs(args.value(QStringLiteral("min_spacing")).toDouble(0.0));
    if (spacing > 0) {
        QList<Target> spaced;
        for (const Target &t : std::as_const(targets)) {
            if (spaced.isEmpty() || t.start - spaced.last().start >= spacing)
                spaced.append(t);
        }
        targets = spaced;
    }
    if (targets.isEmpty())
        return err("not_found", QStringLiteral("No clips there"));

    c->mcp()->beginBatch();
    int done = 0;
    int failures = 0;
    QJsonArray failed;
    QJsonObject sample;
    for (int i = 0; i < targets.size(); ++i) {
        QJsonObject one = turns.at(i % turns.size());
        one.insert(QStringLiteral("clip"), targets.at(i).id);
        const QJsonObject r = d.applyOne(op, one);
        if (r.value(QStringLiteral("ok")).toBool()) {
            if (done++ == 0)
                sample = r;
            continue;
        }
        ++failures;
        if (failed.size() < 10)
            failed.append(QJsonObject{{QStringLiteral("clip"), targets.at(i).id},
                                      {QStringLiteral("at"), round2(usToSeconds(targets.at(i).start))},
                                      {QStringLiteral("error"), r.value(QStringLiteral("error"))},
                                      {QStringLiteral("detail"), r.value(QStringLiteral("detail"))}});
    }
    c->mcp()->endBatch(QStringLiteral("MCP: %1 × %2").arg(op).arg(done), done > 0 && !isReadOnlyOp(op));
    if (done == 0) {
        QJsonObject e = err("failed", QStringLiteral("%1 failed on every clip").arg(op));
        e.insert(QStringLiteral("failed"), failed);
        return e;
    }
    QJsonObject out{{QStringLiteral("op"), op}, {QStringLiteral("done"), done}, {QStringLiteral("first"), sample}};
    if (failures > 0) {
        out.insert(QStringLiteral("failures"), failures);
        out.insert(QStringLiteral("failed"), failed);
    }
    return ok(out);
}

// The row the voice is on: the one with most transcribed media, else with most sound.
int speechTrack(const Project &project)
{
    int best = -1;
    double bestScore = 0.0;
    for (int t = 0; t < project.tracks().size(); ++t) {
        const Track &track = project.tracks().at(t);
        if (track.muted || !track.carriesSound())
            continue;
        double score = 0.0;
        for (const Clip &clip : track.clips) {
            if (clip.type != ClipType::Video && clip.type != ClipType::Audio)
                continue;
            if (clip.type == ClipType::Video && !clip.linkId.isEmpty())
                continue; // its sound is on the audio row
            const double seconds = usToSeconds(clip.timelineDuration);
            score += project.transcript(clip.assetId) ? seconds * 100.0 : seconds;
        }
        if (score > bestScore) {
            bestScore = score;
            best = t;
        }
    }
    return best;
}

QJsonObject listTemplates(const QJsonObject &args)
{
    const QStringList wanted = args.value(QStringLiteral("q")).toString().simplified().split(QLatin1Char(' '), Qt::SkipEmptyParts);
    const int limit = std::clamp(args.value(QStringLiteral("limit")).toInt(40), 1, 500);
    QJsonArray rows;
    int n = 0;
    for (const SceneTemplateEntry &t : sceneTemplateCatalog()) {
        const QString where = spokenKey(t.id + t.displayName + t.category + t.tags.join(QString()));
        const bool matches = std::all_of(wanted.cbegin(), wanted.cend(), [&](const QString &w) { return where.contains(spokenKey(w)); });
        if (!matches || ++n > limit)
            continue;
        rows.append(QJsonObject{{QStringLiteral("id"), t.id}, {QStringLiteral("name"), t.displayName},
                                {QStringLiteral("category"), t.category}, {QStringLiteral("w"), t.width},
                                {QStringLiteral("h"), t.height}, {QStringLiteral("dur"), round2(usToSeconds(t.durationUs))},
                                {QStringLiteral("texts"), t.textCount}, {QStringLiteral("photos"), t.slotCount}});
    }
    return ok({{QStringLiteral("templates"), rows}, {QStringLiteral("n"), n}});
}

// The Audio panel's songs and sound effects (0.36: an agent had no way to reach the music pack).
QJsonObject listSounds(const QJsonObject &args)
{
    const QStringList wanted = args.value(QStringLiteral("q")).toString().simplified().split(QLatin1Char(' '), Qt::SkipEmptyParts);
    const int limit = std::clamp(args.value(QStringLiteral("limit")).toInt(40), 1, 500);
    QJsonArray rows;
    int n = 0;
    for (const SoundEffectEntry &e : ::soundEffects()) {
        const QString where = spokenKey(e.id + e.label + e.category);
        const bool matches = std::all_of(wanted.cbegin(), wanted.cend(), [&](const QString &w) { return where.contains(spokenKey(w)); });
        if (!matches || ++n > limit)
            continue;
        rows.append(QJsonObject{{QStringLiteral("id"), e.id}, {QStringLiteral("label"), e.label},
                                {QStringLiteral("category"), e.category}, {QStringLiteral("dur"), round2(e.duration)},
                                {QStringLiteral("path"), e.path}});
    }
    QJsonArray categories;
    for (const SoundEffectCategory &cat : ::soundEffectCategories())
        categories.append(cat.id);
    return ok({{QStringLiteral("sounds"), rows}, {QStringLiteral("n"), n}, {QStringLiteral("categories"), categories}});
}

int trackIndexOf(const Project &project, const QString &trackId)
{
    for (int t = 0; t < project.tracks().size(); ++t) {
        if (project.tracks().at(t).id == trackId)
            return t;
    }
    return -1;
}

QJsonObject addMusicBed(McpDispatcher &d, AppController *c, const QJsonObject &args)
{
    const double start = std::max(0.0, args.value(QStringLiteral("start")).toDouble(0.0));
    const double end = args.value(QStringLiteral("end")).toDouble(c->durationSeconds());
    if (end - start < 0.5)
        return err("bad_args", QStringLiteral("Nothing to put music under (start %1, end %2)").arg(start).arg(end));
    const double volume = std::clamp(args.value(QStringLiteral("volume")).toDouble(0.25), 0.0, 2.0);
    const double duck = std::clamp(args.value(QStringLiteral("duck")).toDouble(0.35), 0.0, 1.0);
    const double fade = std::clamp(args.value(QStringLiteral("fade")).toDouble(1.5), 0.0, 20.0);

    // By id from here on: the new row moves the numbers.
    const bool voiceGiven = args.contains(QStringLiteral("over_track"));
    const int voice = voiceGiven ? args.value(QStringLiteral("over_track")).toInt(-1) : speechTrack(projectOf(c));
    if (voiceGiven && (voice < 0 || voice >= projectOf(c).tracks().size()))
        return err("not_found", QStringLiteral("No such over_track"));
    const QString voiceId = voice >= 0 ? projectOf(c).tracks().at(voice).id : QString();

    c->mcp()->beginBatch();
    const auto finish = [c](const QJsonObject &reply) {
        c->mcp()->endBatch(QStringLiteral("MCP: add_music_bed"), true);
        return reply;
    };
    QStringList pieces;
    double at = start;
    while (end - at > 0.2 && pieces.size() < 200) {
        QJsonObject place{{QStringLiteral("asset"), args.value(QStringLiteral("asset"))},
                          {QStringLiteral("at"), at},
                          {QStringLiteral("duration"), end - at},
                          {QStringLiteral("volume"), volume}};
        if (pieces.isEmpty()) {
            place.insert(QStringLiteral("new_track"), true);
            place.insert(QStringLiteral("track"), int(projectOf(c).tracks().size()));
        } else {
            place.insert(QStringLiteral("track"), c->mcp()->locateClip(pieces.last()).first);
        }
        const QJsonObject r = d.applyOne(QStringLiteral("place_clip"), place);
        if (!r.value(QStringLiteral("ok")).toBool())
            return finish(r);
        const QString id = r.value(QStringLiteral("id")).toString();
        const QPair<int, int> loc = c->mcp()->locateClip(id);
        if (loc.first < 0)
            return finish(err("failed", QStringLiteral("The music was not placed")));
        const Clip &clip = projectOf(c).tracks().at(loc.first).clips.at(loc.second);
        pieces.append(id);
        const double next = usToSeconds(clip.timelineEnd());
        if (next <= at + 0.1)
            break; // nothing of it to repeat
        at = next;
    }
    for (int i = 0; i < pieces.size(); ++i) {
        const QPair<int, int> loc = c->mcp()->locateClip(pieces.at(i));
        const double seconds = usToSeconds(projectOf(c).tracks().at(loc.first).clips.at(loc.second).timelineDuration);
        // Soft at the two ends of the bed, and a short dip where the song starts over.
        c->setClipFade(loc.first, loc.second, std::min(i == 0 ? fade : 0.4, seconds / 2.0),
                       std::min(i + 1 == pieces.size() ? fade : 0.4, seconds / 2.0));
    }
    int keys = 0;
    QString note;
    if (duck < 1.0 && voiceId.isEmpty())
        note = QStringLiteral("no voice track found to duck under");
    for (const QString &id : std::as_const(pieces)) {
        if (duck >= 1.0 || voiceId.isEmpty())
            break;
        const QPair<int, int> loc = c->mcp()->locateClip(id);
        const QJsonObject r = c->mcp()->duckUnder(loc.first, loc.second, trackIndexOf(projectOf(c), voiceId), {}, duck,
                                                  0.25, 0.6);
        if (r.value(QStringLiteral("ok")).toBool())
            keys += r.value(QStringLiteral("keys")).toInt();
        else
            note = r.value(QStringLiteral("detail")).toString();
    }
    QJsonObject out{{QStringLiteral("clips"), QJsonArray::fromStringList(pieces)},
                    {QStringLiteral("track"), c->mcp()->locateClip(pieces.first()).first},
                    {QStringLiteral("start"), round2(start)},
                    {QStringLiteral("end"), round2(at)},
                    {QStringLiteral("volume"), volume},
                    {QStringLiteral("duck_keys"), keys}};
    if (!note.isEmpty())
        out.insert(QStringLiteral("note"), note);
    return finish(ok(out));
}

} // namespace

QString canonicalOpName(const QString &tool)
{
    static const QHash<QString, QString> k = {
        {QStringLiteral("get_keyframes"), QStringLiteral("list_keyframes")},
        {QStringLiteral("add_keyframe"), QStringLiteral("set_keyframe")},
        {QStringLiteral("add_clip"), QStringLiteral("place_clip")},
        {QStringLiteral("insert_clip"), QStringLiteral("place_clip")},
        {QStringLiteral("remove_clip"), QStringLiteral("delete_clip")},
        {QStringLiteral("add_template"), QStringLiteral("insert_template")},
        {QStringLiteral("place_template"), QStringLiteral("insert_template")},
        {QStringLiteral("export"), QStringLiteral("export_video")},
        {QStringLiteral("add_subtitles"), QStringLiteral("generate_subtitles")},
        {QStringLiteral("add_captions"), QStringLiteral("generate_subtitles")},
        {QStringLiteral("open_project"), QStringLiteral("load_project")},
        {QStringLiteral("set_playhead"), QStringLiteral("seek")},
    };
    const QString known = k.value(tool);
    return isKnownOp(tool) || known.isEmpty() || !isKnownOp(known) ? tool : known;
}

QJsonObject settleArgs(AppController *c, const QJsonObject &schema, QJsonObject &args)
{
    const QJsonObject props = schema.value(QStringLiteral("properties")).toObject();
    static const QList<QPair<QString, QString>> names = {
        {QStringLiteral("seconds"), QStringLiteral("at")},       {QStringLiteral("time"), QStringLiteral("at")},
        {QStringLiteral("t"), QStringLiteral("at")},             {QStringLiteral("clip_id"), QStringLiteral("clip")},
        {QStringLiteral("clipId"), QStringLiteral("clip")},      {QStringLiteral("asset_id"), QStringLiteral("asset")},
        {QStringLiteral("assetId"), QStringLiteral("asset")},    {QStringLiteral("effect_id"), QStringLiteral("effect")},
        {QStringLiteral("template_id"), QStringLiteral("id")},   {QStringLiteral("job_id"), QStringLiteral("id")},
        {QStringLiteral("id"), QStringLiteral("effect")},        {QStringLiteral("id"), QStringLiteral("clip")},
        {QStringLiteral("param"), QStringLiteral("key")},        {QStringLiteral("property"), QStringLiteral("prop")},
        {QStringLiteral("dur"), QStringLiteral("duration")},     {QStringLiteral("content"), QStringLiteral("text")},
        {QStringLiteral("file"), QStringLiteral("path")},
        // The search ops take q; an agent writing query searched for everything (market_search
        // returned unrelated stock while only "ignored" said why).
        {QStringLiteral("query"), QStringLiteral("q")},          {QStringLiteral("search"), QStringLiteral("q")},
        {QStringLiteral("keywords"), QStringLiteral("q")},       {QStringLiteral("term"), QStringLiteral("q")},
    };
    for (const auto &[from, to] : names) {
        if (args.contains(from) && !props.contains(from) && props.contains(to) && !args.contains(to))
            args.insert(to, args.take(from));
    }

    if (!args.contains(QStringLiteral("at_words")) || !props.contains(QStringLiteral("at")))
        return {};
    if (args.contains(QStringLiteral("at")))
        return err("bad_args", QStringLiteral("at or at_words, not both"));
    QString phrase = args.value(QStringLiteral("at_words")).toString().trimmed();
    // "the phrase#2": its second time.
    int nth = 0;
    const qsizetype hash = phrase.lastIndexOf(QLatin1Char('#'));
    if (hash > 0) {
        bool number = false;
        const int n = phrase.mid(hash + 1).trimmed().toInt(&number);
        if (number && n > 0) {
            nth = n;
            phrase = phrase.left(hash).trimmed();
        }
    }
    bool transcribed = false;
    const QList<Said> said = whereSaid(c, phrase, 0, kForever, {}, &transcribed);
    if (!transcribed)
        return err("not_found", QStringLiteral("at_words needs a transcript; run transcribe first"));
    if (said.isEmpty() || nth > said.size())
        return err("not_found", QStringLiteral("\"%1\" is said %2 time(s) on the timeline; try find_words with fewer words")
                                    .arg(phrase)
                                    .arg(said.size()));
    if (nth == 0 && said.size() > 1) {
        QStringList times;
        for (const Said &s : said.mid(0, 8))
            times.append(QString::number(round2(s.start)));
        return err("ambiguous", QStringLiteral("\"%1\" is said %2 times (%3 s): use more words, or \"%1#2\" for the second")
                                    .arg(phrase)
                                    .arg(said.size())
                                    .arg(times.join(QStringLiteral(", "))));
    }
    args.remove(QStringLiteral("at_words"));
    args.insert(QStringLiteral("at"), said.at(std::max(0, nth - 1)).start);
    return {};
}

void orderTemplateTexts(QJsonObject &info)
{
    struct Row
    {
        double start, end, x, y, px;
        QJsonObject o;
    };
    QList<Row> rows;
    for (const QJsonValue &v : info.value(QStringLiteral("texts")).toArray()) {
        const QJsonObject o = v.toObject();
        const double start = o.value(QStringLiteral("startSec")).toDouble();
        rows.append({start, start + std::max(0.01, o.value(QStringLiteral("durationSec")).toDouble(1e6)),
                     o.value(QStringLiteral("x")).toDouble(), o.value(QStringLiteral("y")).toDouble(),
                     o.value(QStringLiteral("pixelSize")).toDouble(), o});
    }
    std::stable_sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) { return a.start < b.start; });
    // A scene is what shares the screen: a text that starts once one before it is gone opens another.
    QJsonArray out;
    for (qsizetype i = 0; i < rows.size();) {
        double until = rows.at(i).end;
        qsizetype j = i + 1;
        while (j < rows.size() && rows.at(j).start < until - 0.05) {
            until = std::min(until, rows.at(j).end);
            ++j;
        }
        std::stable_sort(rows.begin() + i, rows.begin() + j, [](const Row &a, const Row &b) { return a.y < b.y; });
        // Lines: what sits at about the same height reads left to right.
        for (qsizetype k = i; k < j;) {
            const double reach = std::max(8.0, rows.at(k).px * 0.4);
            qsizetype m = k + 1;
            while (m < j && rows.at(m).y - rows.at(k).y < reach)
                ++m;
            std::stable_sort(rows.begin() + k, rows.begin() + m, [](const Row &a, const Row &b) { return a.x < b.x; });
            k = m;
        }
        for (qsizetype k = i; k < j; ++k) {
            QJsonObject o = rows.at(k).o;
            o.insert(QStringLiteral("order"), int(out.size()) + 1);
            out.append(o);
        }
        i = j;
    }
    info.insert(QStringLiteral("texts"), out);
}

void addSlowZoom(AppController *c, int track, int clip, bool in, double scale)
{
    const Clip &placed = projectOf(c).tracks().at(track).clips.at(clip);
    const double start = usToSeconds(placed.timelineStart);
    const double end = usToSeconds(placed.timelineEnd()) - 0.001;
    const auto value = [&](const char *prop) {
        return c->propertyValueAt(track, clip, QString::fromLatin1(prop), start, 0.0);
    };
    const double x = value("x"), y = value("y"), w = value("width"), h = value("height");
    if (w <= 0.0 || h <= 0.0)
        return;
    const double s = std::clamp(scale, 1.01, 2.0);
    const auto key = [&](double at, double k) {
        c->setClipKeyframe(track, clip, QStringLiteral("x"), at, x - w * (k - 1.0) / 2.0);
        c->setClipKeyframe(track, clip, QStringLiteral("y"), at, y - h * (k - 1.0) / 2.0);
        c->setClipKeyframe(track, clip, QStringLiteral("width"), at, w * k);
        c->setClipKeyframe(track, clip, QStringLiteral("height"), at, h * k);
    };
    key(start, in ? 1.0 : s);
    key(end, in ? s : 1.0);
}

QJsonObject dressTemplate(McpDispatcher &d, AppController *c, const QString &clipId, const QJsonObject &args)
{
    const auto where = [&] { return c->mcp()->locateClip(clipId); };
    const auto now = [&]() -> const Clip & {
        const QPair<int, int> loc = where();
        return projectOf(c).tracks().at(loc.first).clips.at(loc.second);
    };
    QStringList problems;

    if (args.contains(QStringLiteral("at"))) {
        const double at = args.value(QStringLiteral("at")).toDouble();
        double start = usToSeconds(now().timelineStart);
        const SceneTemplateEntry *entry = sceneTemplateForId(args.value(QStringLiteral("id")).toString().trimmed());
        // The playhead stops at the end of the timeline; the template may go past it.
        if (at > start + 0.02 && !(entry && sceneTemplateIsTransition(*entry))) {
            c->setClipStart(where().first, where().second, at);
            start = usToSeconds(now().timelineStart);
        }
        if (std::abs(start - at) > 0.02)
            problems.append(QStringLiteral("placed at %1, not %2").arg(round2(start)).arg(round2(at)));
    }
    const QPair<int, int> loc = where();
    const double length = c->templateStretch(loc.first, loc.second).value(QStringLiteral("lengthSec")).toDouble();
    if (args.contains(QStringLiteral("hold"))) {
        c->setTemplateHoldSeconds(loc.first, loc.second, args.value(QStringLiteral("hold")).toDouble());
    } else if (args.contains(QStringLiteral("duration"))) {
        // Longer than it was made: it stays on screen and then plays its exit, as in its panel.
        const double wanted = args.value(QStringLiteral("duration")).toDouble();
        if (length > 0.0 && wanted > length + 0.02)
            c->setTemplateHoldSeconds(loc.first, loc.second, wanted - length);
        else if (wanted > 0.0)
            c->setClipDuration(loc.first, loc.second, wanted);
        if (wanted > 0.0 && std::abs(usToSeconds(now().timelineDuration) - wanted) > 0.1)
            problems.append(QStringLiteral("it lasts %1, not %2").arg(round2(usToSeconds(now().timelineDuration))).arg(wanted));
    }

    const QString asset = c->sceneTemplateAssetAt(loc.first, loc.second);
    QJsonObject info = QJsonObject::fromVariantMap(c->sceneTemplateInfo(asset));
    orderTemplateTexts(info);
    const QJsonArray texts = info.value(QStringLiteral("texts")).toArray();
    const QJsonArray photoSlots = info.value(QStringLiteral("slots")).toArray();

    // Every text is addressed before any is changed: retyping a letter-by-letter title gives it a new id.
    const QJsonValue wantedTexts = args.value(QStringLiteral("texts"));
    QVariantMap changes;
    const QJsonArray list = wantedTexts.toArray();
    for (int i = 0; i < list.size(); ++i) {
        if (list.at(i).isNull())
            continue; // keep that one
        if (i >= texts.size()) {
            problems.append(QStringLiteral("it has %1 text(s); \"%2\" has no place")
                                .arg(texts.size())
                                .arg(list.at(i).toString().left(40)));
            continue;
        }
        changes.insert(texts.at(i).toObject().value(QStringLiteral("clipId")).toString(), list.at(i).toString());
    }
    const QJsonObject map = wantedTexts.toObject();
    for (auto it = map.begin(); it != map.end(); ++it) {
        const QString key = it.key().trimmed();
        bool found = false;
        for (const QJsonValue &v : texts) {
            const QJsonObject t = v.toObject();
            if (t.value(QStringLiteral("clipId")).toString() != key
                && QString::number(t.value(QStringLiteral("order")).toInt()) != key
                && t.value(QStringLiteral("text")).toString().trimmed().compare(key, Qt::CaseInsensitive) != 0)
                continue;
            changes.insert(t.value(QStringLiteral("clipId")).toString(), it.value().toString());
            found = true;
            break;
        }
        if (!found)
            problems.append(QStringLiteral("no text says \"%1\"").arg(key.left(40)));
    }
    for (auto it = changes.cbegin(); it != changes.cend(); ++it) {
        if (!c->setTemplateText(it.key(), it.value().toString()))
            problems.append(QStringLiteral("a text was not changed (\"%1\")").arg(it.value().toString().left(40)));
    }

    // "none": only its texts and drawing, over the video below, as unticking its photo in the panel.
    if (args.value(QStringLiteral("photos")).toString().compare(QLatin1String("none"), Qt::CaseInsensitive) == 0) {
        for (const QJsonValue &v : photoSlots)
            c->setTemplateSlotShown(asset, v.toObject().value(QStringLiteral("slotId")).toString(), false);
    }
    const QJsonArray photos = args.value(QStringLiteral("photos")).toArray();
    for (int i = 0; i < photos.size(); ++i) {
        if (photos.at(i).isNull())
            continue;
        if (i >= photoSlots.size()) {
            problems.append(QStringLiteral("it has %1 photo slot(s)").arg(photoSlots.size()));
            break;
        }
        const QJsonObject r =
            d.applyOne(QStringLiteral("fill_template_slot"),
                       {{QStringLiteral("slot"), photoSlots.at(i).toObject().value(QStringLiteral("clipId"))},
                        {QStringLiteral("asset"), photos.at(i).toVariant().toString()}});
        if (!r.value(QStringLiteral("ok")).toBool())
            problems.append(QStringLiteral("slot %1: %2").arg(i + 1).arg(r.value(QStringLiteral("detail")).toString()));
    }

    // What it says now, so the caller sees the result without asking again.
    info = QJsonObject::fromVariantMap(c->sceneTemplateInfo(asset));
    orderTemplateTexts(info);
    QJsonArray says;
    for (const QJsonValue &v : info.value(QStringLiteral("texts")).toArray())
        says.append(v.toObject().value(QStringLiteral("text")));
    QJsonObject out{{QStringLiteral("clip_id"), clipId},
                    {QStringLiteral("track"), where().first},
                    {QStringLiteral("start"), round2(usToSeconds(now().timelineStart))},
                    {QStringLiteral("dur"), round2(usToSeconds(now().timelineDuration))},
                    {QStringLiteral("texts"), says}};
    if (info.value(QStringLiteral("emptySlots")).toInt() > 0)
        out.insert(QStringLiteral("empty_slots"), info.value(QStringLiteral("emptySlots")));
    if (!problems.isEmpty())
        out.insert(QStringLiteral("problems"), QJsonArray::fromStringList(problems));
    return ok(out);
}

QJsonObject editingOp(McpDispatcher &d, AppController *c, const QString &tool, const QJsonObject &args, bool *handled)
{
    *handled = true;
    if (tool == QLatin1String("find_words"))
        return findWords(c, args);
    if (tool == QLatin1String("fix_transcript"))
        return fixTranscriptOp(c, args);
    if (tool == QLatin1String("for_each_clip"))
        return forEachClip(d, c, args);
    if (tool == QLatin1String("add_music_bed"))
        return addMusicBed(d, c, args);
    if (tool == QLatin1String("list_templates"))
        return listTemplates(args);
    if (tool == QLatin1String("list_sounds"))
        return listSounds(args);
    if (tool == QLatin1String("review_timeline"))
        return reviewTimeline(c, args);
    if (tool == QLatin1String("list_credits"))
        return listCredits(c);
    *handled = false;
    return {};
}

} // namespace drift::mcp
