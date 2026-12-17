// The part of McpController that works on what was said, and that follows slow work as jobs (0.35).

#include "McpController.h"

#include "core/CutOps.h"
#include "core/SpeechText.h"
#include "core/SubtitleCue.h"
#include "core/TextStyle.h"
#include "core/Transcript.h"
#include "mcp/McpJson.h"
#include "models/AppController.h"
#include "models/CloudProviders.h"
#include "models/JobRegistry.h"

#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFileInfo>
#include <QPointer>
#include <QSet>
#include <QTimer>

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>

using namespace drift::mcp;

namespace {

double seconds2(drift::TimeUs us)
{
    return std::round(drift::usToSeconds(us) * 100.0) / 100.0;
}

// A caption's words as transcript words, so the same replacing works on both.
drift::Transcript transcriptOfCue(const drift::SubtitleCue &cue)
{
    drift::Transcript t;
    const QStringList words = cue.text.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    const bool timed = cue.wordEndsUs.size() == words.size();
    const drift::TimeUs span = cue.endUs - cue.startUs;
    drift::TimeUs from = cue.startUs;
    for (int i = 0; i < words.size(); ++i) {
        drift::TranscriptWord w;
        w.startUs = from;
        w.endUs = timed ? cue.wordEndsUs.at(i) : cue.startUs + span * (i + 1) / words.size();
        w.text = words.at(i);
        from = w.endUs;
        t.words.append(w);
    }
    return t;
}

} // namespace

QJsonObject McpController::getJob(const QString &id, double waitSeconds)
{
    if (m_app->m_jobs->job(id).isEmpty())
        return err("not_found", QStringLiteral("Unknown job"));
    if (waitSeconds > 0.0 && m_app->m_jobs->active(id)) {
        QEventLoop loop;
        QTimer deadline;
        deadline.setSingleShot(true);
        QObject::connect(&deadline, &QTimer::timeout, &loop, &QEventLoop::quit);
        QObject::connect(m_app->m_jobs, &JobRegistry::jobFinished, &loop, [&loop, id](const QString &done, bool) {
            if (done == id)
                loop.quit();
        });
        deadline.start(int(std::min(waitSeconds, 600.0) * 1000.0));
        loop.exec();
    }
    const QJsonObject job = m_app->m_jobs->job(id);
    if (job.isEmpty())
        return err("not_found", QStringLiteral("Unknown job"));
    return ok(job);
}

QString McpController::openExportJob(const QString &path, const QJsonObject &settings)
{
    AppController *app = m_app;
    const QString id = app->m_jobs->open(QStringLiteral("export"), path, [app] { app->cancelExport(); });
    m_exportByAgent = true;
    emit exportByAgentChanged();
    auto *watch = new QObject(this);
    connect(app, &AppController::exportProgressChanged, watch, [app, id] {
        app->m_jobs->update(id, app->exportProgress(), app->lastMessage());
    });
    connect(app, &AppController::exportFinished, watch, [this, app, id, watch, path, settings](bool success) {
        watch->deleteLater();
        // Cleared after the handlers of this same ending have read it (the dialog closes on exportInProgress).
        QTimer::singleShot(0, this, [this] {
            m_exportByAgent = false;
            emit exportByAgentChanged();
        });
        QJsonObject result = settings;
        result.insert(QStringLiteral("path"), path);
        result.insert(QStringLiteral("bytes"), double(QFileInfo(path).size()));
        app->m_jobs->close(id, success, result, QStringLiteral("export_failed"), app->lastMessage());
    });
    return id;
}

QJsonObject McpController::cutSilences(int trackIndex, int clipIndex, double minPause, bool fillers)
{
    if (!m_app->isValidClipIndex(trackIndex, clipIndex))
        return err("not_found", QStringLiteral("Unknown clip"));
    const drift::Clip &clip = m_app->m_project.tracks().at(trackIndex).clips.at(clipIndex);
    const QString clipId = clip.id;
    const QString assetId = clip.assetId;
    const auto measure = [this, assetId](int *pieces) {
        drift::TimeUs total = 0;
        int count = 0;
        QSet<QString> links;
        for (const drift::Track &track : m_app->m_project.tracks()) {
            for (const drift::Clip &c : track.clips) {
                if (c.assetId != assetId || (!c.linkId.isEmpty() && links.contains(c.linkId)))
                    continue;
                links.insert(c.linkId);
                total += c.timelineDuration;
                ++count;
            }
        }
        *pieces = count;
        return total;
    };
    int piecesBefore = 0;
    const drift::TimeUs before = measure(&piecesBefore);
    const auto outcome = [this, measure, before, piecesBefore] {
        int pieces = 0;
        const drift::TimeUs after = measure(&pieces);
        QJsonObject r{{QStringLiteral("cut"), after != before || pieces != piecesBefore},
                      {QStringLiteral("pieces"), pieces},
                      {QStringLiteral("removed_seconds"), seconds2(before - after)}};
        if (after == before && pieces == piecesBefore)
            r.insert(QStringLiteral("note"), m_app->lastMessage());
        return r;
    };

    QSet<QString> pendingBefore;
    for (auto it = m_app->m_pendingSilenceCuts.cbegin(); it != m_app->m_pendingSilenceCuts.cend(); ++it)
        pendingBefore.insert(it.key());
    const QString error = m_app->cutSilencesAndFillers(trackIndex, clipIndex, minPause, fillers);
    if (!error.isEmpty())
        return err("failed", error);
    QString listening;
    for (auto it = m_app->m_pendingSilenceCuts.cbegin(); it != m_app->m_pendingSilenceCuts.cend(); ++it) {
        if (!pendingBefore.contains(it.key()))
            listening = it.key();
    }
    if (listening.isEmpty()) { // already transcribed: cut by now
        QJsonObject r = outcome();
        r.insert(QStringLiteral("done"), true);
        return ok(r);
    }

    JobRegistry *jobs = m_app->m_jobs;
    const QString id = jobs->open(QStringLiteral("cut_silences"), clipId, [jobs, listening] { jobs->cancel(listening); });
    auto *watch = new QTimer(this);
    watch->setInterval(300);
    connect(watch, &QTimer::timeout, this, [this, jobs, id, listening, watch, outcome] {
        const QJsonObject job = jobs->job(listening);
        if (job.value(QStringLiteral("active")).toBool()) {
            jobs->update(id, 0.95 * job.value(QStringLiteral("progress")).toDouble(),
                         job.value(QStringLiteral("status")).toString());
            return;
        }
        watch->stop();
        watch->deleteLater();
        const QJsonObject failure = job.value(QStringLiteral("error")).toObject();
        if (!job.value(QStringLiteral("ok")).toBool()) {
            jobs->close(id, false, {}, failure.value(QStringLiteral("code")).toString(),
                        failure.value(QStringLiteral("message")).toString());
            return;
        }
        // The editor queues the cut right behind the transcript: let it land first.
        QTimer::singleShot(0, this, [jobs, id, outcome] { jobs->close(id, true, outcome()); });
    });
    watch->start();
    return ok({{QStringLiteral("started"), true}, {QStringLiteral("job_id"), id}});
}

QJsonArray McpController::unheardOnTimeline(const QString &onlyClipId, drift::TimeUs from, drift::TimeUs to) const
{
    QJsonArray out;
    QSet<QString> links;
    for (const drift::Track &track : m_app->m_project.tracks()) {
        if (onlyClipId.isEmpty() && track.muted)
            continue;
        for (const drift::Clip &clip : track.clips) {
            if ((!onlyClipId.isEmpty() && clip.id != onlyClipId) || clip.timelineEnd() <= from || clip.timelineStart >= to)
                continue;
            const drift::TranscriptPtr t = m_app->m_project.transcript(clip.assetId);
            if (!t || (!clip.linkId.isEmpty() && links.contains(clip.linkId)))
                continue;
            links.insert(clip.linkId);
            for (const auto &gap : t->unheard) {
                drift::TimeRangeUs there;
                if (out.size() < 50 && drift::sourceRangeToTimeline(clip, {gap.first, gap.second}, there)
                    && there.length() > 300'000)
                    out.append(QJsonArray{seconds2(there.startUs), seconds2(there.endUs)});
            }
        }
    }
    return out;
}

QJsonObject McpController::fixTranscript(const QStringList &assetIds, const QString &clipId, const QJsonArray &replace,
                                         const QJsonArray &insert, bool captions)
{
    if (replace.isEmpty() && insert.isEmpty())
        return err("bad_args", QStringLiteral("replace:[{from,to}] or insert:[{start,end,text}] required"));
    QStringList assets = assetIds;
    if (assets.isEmpty())
        assets = m_app->m_project.transcripts().keys();
    assets.removeIf([this](const QString &id) { return !m_app->m_project.transcript(id); });
    if (assets.isEmpty())
        return err("not_found", QStringLiteral("No transcript to correct; run transcribe first"));
    if (!insert.isEmpty() && assets.size() != 1)
        return err("bad_args", QStringLiteral("insert needs one clip (timeline seconds) or one asset (source seconds)"));

    struct Pair
    {
        QString from;
        QString to;
        int hits = 0;
    };
    QList<Pair> pairs;
    for (const QJsonValue &v : replace) {
        const QJsonObject o = v.toObject();
        const QString from = o.value(QStringLiteral("from")).toString().trimmed();
        if (drift::spokenKey(from).isEmpty())
            return err("bad_args", QStringLiteral("every replace needs a `from` with letters in it"));
        pairs.append({from, o.value(QStringLiteral("to")).toString().trimmed()});
    }

    const drift::Clip *clip = nullptr;
    if (!clipId.isEmpty()) {
        const QPair<int, int> at = locateClip(clipId);
        if (at.first >= 0)
            clip = &std::as_const(m_app->m_project).tracks().at(at.first).clips.at(at.second);
    }

    QJsonArray refused;
    int inserted = 0;
    for (const QString &assetId : std::as_const(assets)) {
        auto copy = std::make_shared<drift::Transcript>(*m_app->m_project.transcript(assetId));
        bool changed = false;
        for (Pair &p : pairs) {
            const int n = drift::replacePhrase(*copy, p.from, p.to);
            p.hits += n;
            changed = changed || n > 0;
        }
        for (const QJsonValue &v : insert) {
            const QJsonObject o = v.toObject();
            drift::TimeUs start = drift::secondsToUs(o.value(QStringLiteral("start")).toDouble());
            drift::TimeUs end = drift::secondsToUs(o.value(QStringLiteral("end")).toDouble());
            if (clip) {
                start = clip->timelineToSourceUs(start);
                end = clip->timelineToSourceUs(end);
                if (start > end)
                    std::swap(start, end);
            }
            if (drift::insertPhrase(*copy, start, end, o.value(QStringLiteral("text")).toString())) {
                ++inserted;
                changed = true;
            } else {
                refused.append(v);
            }
        }
        if (changed) {
            // Corrected by hand: it must not be refused because the file moved since.
            m_app->m_project.setTranscript(assetId, std::move(copy));
            bumpEditRevision();
            m_app->projectFile()->setDirty(true);
        }
    }

    // The captions already on the timeline say the same wrong words.
    int cuesFixed = 0;
    if (captions && !pairs.isEmpty()) {
        const drift::Project before = m_app->m_project.detachedCopy();
        for (int t = 0; t < before.tracks().size(); ++t) {
            for (int c = 0; c < before.tracks().at(t).clips.size(); ++c) {
                const drift::Clip &old = before.tracks().at(t).clips.at(c);
                if (old.type != drift::ClipType::Subtitle)
                    continue;
                QList<drift::SubtitleCue> cues = old.subtitleCues;
                int here = 0;
                for (drift::SubtitleCue &cue : cues) {
                    drift::Transcript words = transcriptOfCue(cue);
                    int hits = 0;
                    for (const Pair &p : std::as_const(pairs))
                        hits += drift::replacePhrase(words, p.from, p.to);
                    if (hits == 0)
                        continue;
                    QStringList text;
                    cue.wordEndsUs.clear();
                    for (const drift::TranscriptWord &w : std::as_const(words.words)) {
                        text.append(w.text);
                        cue.wordEndsUs.append(w.endUs);
                    }
                    cue.text = text.join(QLatin1Char(' '));
                    ++here;
                }
                if (here == 0)
                    continue;
                cues.removeIf([](const drift::SubtitleCue &cue) { return cue.text.trimmed().isEmpty(); });
                m_app->m_project.tracks()[t].clips[c].subtitleCues = cues;
                cuesFixed += here;
            }
        }
        if (cuesFixed > 0) {
            const QString label = QStringLiteral("Correct captions");
            m_app->pushProjectEdit(before, label);
            m_app->finishEdit(label);
        }
    }

    QJsonArray done;
    QJsonArray missed;
    for (const Pair &p : std::as_const(pairs)) {
        if (p.hits > 0)
            done.append(QJsonObject{{QStringLiteral("from"), p.from}, {QStringLiteral("to"), p.to}, {QStringLiteral("n"), p.hits}});
        else
            missed.append(p.from);
    }
    QJsonObject out{{QStringLiteral("replaced"), done}, {QStringLiteral("captions"), cuesFixed}};
    if (!insert.isEmpty())
        out.insert(QStringLiteral("inserted"), inserted);
    if (!missed.isEmpty())
        out.insert(QStringLiteral("missed"), missed);
    if (!refused.isEmpty()) {
        out.insert(QStringLiteral("refused"), refused);
        out.insert(QStringLiteral("refused_why"),
                   QStringLiteral("empty range, or words are already there (use replace, or a range from unheard)"));
    }
    return ok(out);
}

QJsonObject McpController::captionSources(QList<CaptionSource> sources, const QJsonObject &options)
{
    // A linked pair carries the same speech twice: one of the two is enough.
    QSet<QString> links;
    QStringList silentAssets;
    QList<CaptionSource> kept;
    for (const CaptionSource &s : std::as_const(sources)) {
        const QPair<int, int> at = locateClip(s.clipId);
        if (at.first < 0)
            return clipRefError(QJsonObject{{QStringLiteral("clip"), s.clipId}});
        const drift::Clip &clip = std::as_const(m_app->m_project).tracks().at(at.first).clips.at(at.second);
        if (clip.type != drift::ClipType::Video && clip.type != drift::ClipType::Audio)
            return err("bad_args", QStringLiteral("Captions come from video or audio clips"));
        if (!clip.linkId.isEmpty()) {
            if (links.contains(clip.linkId))
                continue;
            links.insert(clip.linkId);
        }
        kept.append(s);
        const drift::TranscriptPtr t = m_app->m_project.transcript(clip.assetId);
        if (!(t && t->source.matches(clip.path)) && !silentAssets.contains(clip.assetId))
            silentAssets.append(clip.assetId);
    }
    sources = kept;
    if (sources.isEmpty())
        return err("bad_args", QStringLiteral("No video or audio clips to caption"));
    std::sort(sources.begin(), sources.end(),
              [](const CaptionSource &a, const CaptionSource &b) { return a.startUs < b.startUs; });
    for (int i = 1; i < sources.size(); ++i) {
        if (sources.at(i).startUs < sources.at(i - 1).endUs - 1000)
            return err("bad_args", QStringLiteral("These clips overlap in time; caption them separately"));
    }
    const QString style = options.value(QStringLiteral("style")).toString().trimmed();
    if (!style.isEmpty() && !drift::textStyleForPresetId(style))
        return err("not_found", QStringLiteral("Unknown text style %1; see list_text_presets").arg(style));

    if (silentAssets.isEmpty())
        return buildCaptions(sources, options);

    const bool cloud = m_app->subtitleCloudEngine() && m_app->subtitleCloudReady();
    const QJsonObject started = transcribe(
        silentAssets, {{QStringLiteral("language"), options.value(QStringLiteral("language")).toString()},
                       {QStringLiteral("force"), true}, // reached here only for a missing or stale one
                       {QStringLiteral("engine"), cloud ? QStringLiteral("elevenlabs") : QStringLiteral("local")}});
    if (!started.value(QStringLiteral("ok")).toBool())
        return started;
    QStringList waiting;
    for (const QJsonValue &v : started.value(QStringLiteral("jobs")).toArray())
        waiting.append(v.toObject().value(QStringLiteral("job_id")).toString());

    JobRegistry *jobs = m_app->m_jobs;
    const QString id = jobs->open(QStringLiteral("subtitles"), sources.first().clipId, [jobs, waiting] {
        for (const QString &w : waiting)
            jobs->cancel(w);
    });
    auto *watch = new QTimer(this);
    watch->setInterval(300);
    connect(watch, &QTimer::timeout, this, [this, jobs, id, waiting, watch, sources, options] {
        double progress = 0.0;
        QString status;
        bool active = false;
        QJsonObject failure;
        for (const QString &w : waiting) {
            const QJsonObject job = jobs->job(w);
            if (job.value(QStringLiteral("active")).toBool()) {
                active = true;
                progress += job.value(QStringLiteral("progress")).toDouble();
                if (status.isEmpty())
                    status = job.value(QStringLiteral("status")).toString();
            } else {
                progress += 1.0;
                if (!job.value(QStringLiteral("ok")).toBool())
                    failure = job.value(QStringLiteral("error")).toObject();
            }
        }
        if (active) {
            jobs->update(id, 0.97 * progress / std::max<qsizetype>(1, waiting.size()), status);
            return;
        }
        watch->stop();
        watch->deleteLater();
        if (!failure.isEmpty()) {
            jobs->close(id, false, {}, failure.value(QStringLiteral("code")).toString(),
                        failure.value(QStringLiteral("message")).toString());
            return;
        }
        QJsonObject built = buildCaptions(sources, options);
        const bool good = built.take(QStringLiteral("ok")).toBool();
        jobs->close(id, good, built, built.value(QStringLiteral("error")).toString(),
                    built.value(QStringLiteral("detail")).toString());
    });
    watch->start();
    return ok({{QStringLiteral("started"), true}, {QStringLiteral("job_id"), id}});
}

QJsonObject McpController::buildCaptions(const QList<CaptionSource> &sources, const QJsonObject &options)
{
    drift::CaptionOptions caption;
    caption.maxChars = options.contains(QStringLiteral("max_chars"))
                           ? qBound(8, options.value(QStringLiteral("max_chars")).toInt(42), 120)
                           : m_app->subtitleLineWidth();
    caption.maxWords = qMax(0, int(options.value(QStringLiteral("max_words_per_cue")).toDouble()));
    if (options.contains(QStringLiteral("min_duration")))
        caption.minDurationUs = drift::secondsToUs(qBound(0.0, options.value(QStringLiteral("min_duration")).toDouble(), 10.0));
    else if (caption.maxWords > 0 && caption.maxWords < 4)
        caption.minDurationUs = 0; // word by word follows the voice

    QList<drift::TranscriptWord> words;
    drift::TimeUs from = std::numeric_limits<drift::TimeUs>::max();
    drift::TimeUs to = 0;
    for (const CaptionSource &s : sources) {
        if (locateClip(s.clipId).first < 0)
            return err("not_found", QStringLiteral("The clip is gone; nothing was captioned"));
        from = std::min(from, s.startUs);
        to = std::max(to, s.endUs);
        for (const drift::TimelineWord &w :
             drift::transcriptWordsOnTimeline(m_app->m_project, s.startUs, s.endUs, s.clipId))
            words.append(w.word);
    }
    std::stable_sort(words.begin(), words.end(),
                     [](const drift::TranscriptWord &a, const drift::TranscriptWord &b) { return a.startUs < b.startUs; });
    QList<drift::SubtitleCue> cues = drift::captionsFromWords(words, caption);
    for (drift::SubtitleCue &cue : cues) {
        cue.endUs = std::min(cue.endUs, to);
        drift::shiftSubtitleCue(cue, -from);
    }
    cues.removeIf([](const drift::SubtitleCue &cue) { return cue.endUs <= cue.startUs; });
    if (cues.isEmpty())
        return err("no_speech", QStringLiteral("No speech in that stretch"));

    beginBatch();
    int replaced = 0;
    if (options.value(QStringLiteral("replace")).toBool()) {
        for (drift::Track &track : m_app->m_project.tracks()) {
            if (track.type == drift::TrackType::Subtitle && !track.locked)
                replaced += int(track.clips.removeIf([&](const drift::Clip &c) {
                    return c.type == drift::ClipType::Subtitle && c.timelineStart >= from - 1000
                           && c.timelineEnd() <= to + 1000;
                }));
        }
        if (replaced > 0)
            bumpEditRevision();
    }
    m_app->finalizeGeneratedSubtitles(from, to - from, cues);
    const int track = m_app->m_selectedTrack;
    const int index = m_app->m_selectedClip;
    if (!m_app->isValidClipIndex(track, index)
        || m_app->m_project.tracks().at(track).clips.at(index).type != drift::ClipType::Subtitle) {
        endBatch(QStringLiteral("Captions"), true);
        return err("failed", m_app->lastMessage());
    }
    const QString style = options.value(QStringLiteral("style")).toString().trimmed();
    drift::Clip &clip = m_app->m_project.tracks()[track].clips[index];
    if (!style.isEmpty())
        clip.textStyle = *drift::textStyleForPresetId(style);
    if (options.value(QStringLiteral("size")).toDouble() > 0.0)
        clip.textStyle.pixelSize = qBound(8.0, options.value(QStringLiteral("size")).toDouble(), 600.0);
    const QString position = options.value(QStringLiteral("position")).toString();
    if (position == QLatin1String("top") || position == QLatin1String("middle")) {
        const double centre = position == QLatin1String("top") ? 0.14 : 0.5;
        clip.transformY.setKeyframe(0, m_app->m_project.height() * centre - clip.transformH.evaluateAt(0) / 2.0);
    }
    const QString clipId = clip.id;
    const qsizetype count = clip.subtitleCues.size();
    double fastest = 0.0;
    for (const drift::SubtitleCue &cue : std::as_const(clip.subtitleCues))
        fastest = std::max(fastest, cue.text.size() / std::max(0.05, drift::usToSeconds(cue.endUs - cue.startUs)));
    endBatch(QStringLiteral("Captions"), true);

    QJsonObject out{{QStringLiteral("done"), true},
                    {QStringLiteral("clip"), clipId},
                    {QStringLiteral("track"), track},
                    {QStringLiteral("index"), index},
                    {QStringLiteral("n"), count},
                    {QStringLiteral("start"), seconds2(from)},
                    {QStringLiteral("end"), seconds2(to)},
                    {QStringLiteral("max_chars"), caption.maxChars},
                    {QStringLiteral("fastest_cps"), std::round(fastest)}};
    if (replaced > 0)
        out.insert(QStringLiteral("replaced"), replaced);
    // What the recogniser heard but could not write leaves a hole in the captions: say where.
    QJsonArray holes;
    for (const CaptionSource &s : sources) {
        for (const QJsonValue &v : unheardOnTimeline(s.clipId, s.startUs, s.endUs))
            holes.append(v);
    }
    if (!holes.isEmpty())
        out.insert(QStringLiteral("unheard"), holes);
    return ok(out);
}
