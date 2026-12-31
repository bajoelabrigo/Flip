#include "mcp/McpLocalVoice.h"

#include "mcp/McpJson.h"
#include "models/AppController.h"
#include "models/JobRegistry.h"
#include "models/TtsController.h"
#include "models/VoiceLibrary.h"

#include <QJsonArray>
#include <QPointer>

#include <algorithm>
#include <cmath>
#include <memory>

namespace drift::mcp {
namespace {

QJsonObject takeSummary(const TtsController *tts)
{
    if (!tts->hasTake())
        return {};
    QJsonArray doubtful;
    const QVariantList sentences = tts->sentences();
    for (int i = 0; i < sentences.size(); ++i) {
        const QVariantMap s = sentences.at(i).toMap();
        if (s.value(QStringLiteral("doubtful")).toBool())
            doubtful.append(QJsonObject{{QStringLiteral("sentence"), i + 1},
                                        {QStringLiteral("text"), s.value(QStringLiteral("text")).toString()},
                                        {QStringLiteral("heard"), s.value(QStringLiteral("heard")).toString()}});
    }
    QJsonObject out{{QStringLiteral("seconds"), std::round(tts->takeSeconds() * 100.0) / 100.0},
                    {QStringLiteral("sentences"), int(sentences.size())}};
    if (!doubtful.isEmpty())
        out.insert(QStringLiteral("doubtful"), doubtful);
    return out;
}

QStringList languageCodes(const TtsController *tts)
{
    QStringList codes;
    for (const QVariant &option : tts->languageOptions())
        codes.append(option.toMap().value(QStringLiteral("code")).toString());
    return codes;
}

QJsonObject status(const TtsController *tts)
{
    QJsonArray engines;
    if (tts->hasNatural())
        engines.append(QStringLiteral("natural"));
    if (tts->hasExpressive())
        engines.append(QStringLiteral("expressive"));
    QJsonObject out{{QStringLiteral("available"), tts->available()},
                    {QStringLiteral("loaded"), tts->modelLoaded()},
                    {QStringLiteral("loading"), tts->loading()},
                    {QStringLiteral("running"), tts->running()},
                    {QStringLiteral("progress"), tts->progress()},
                    {QStringLiteral("status"), tts->status()},
                    {QStringLiteral("engine"), tts->engineId()},
                    {QStringLiteral("engines"), engines},
                    {QStringLiteral("checks_speech"), tts->checkSpeech() && tts->canCheck()},
                    {QStringLiteral("languages"), QJsonArray::fromStringList(languageCodes(tts))}};
    if (!tts->jobId().isEmpty())
        out.insert(QStringLiteral("job_id"), tts->jobId());
    const QJsonObject take = takeSummary(tts);
    if (!take.isEmpty())
        out.insert(QStringLiteral("take"), take);
    if (!tts->available())
        out.insert(QStringLiteral("hint"),
                   QStringLiteral("The voice model is not installed: ask the user to install it in Audio > Voice"));
    return out;
}

// Ready voices only: a voice still being prepared cannot speak yet.
QJsonArray readyVoices(const VoiceLibrary *voices)
{
    QJsonArray out;
    for (const QVariant &entry : voices->allVoices()) {
        const QVariantMap v = entry.toMap();
        if (!v.value(QStringLiteral("ready")).toBool())
            continue;
        QJsonObject row{{QStringLiteral("id"), v.value(QStringLiteral("id")).toString()},
                        {QStringLiteral("name"), v.value(QStringLiteral("name")).toString()},
                        {QStringLiteral("builtIn"), v.value(QStringLiteral("builtIn")).toBool()}};
        for (const char *key : {"gender", "style"}) {
            const QString value = v.value(QLatin1String(key)).toString();
            if (!value.isEmpty())
                row.insert(QLatin1String(key), value);
        }
        out.append(row);
    }
    return out;
}

QString place(TtsController *tts, double at, bool captions)
{
    if (at >= 0.0)
        tts->setInsertAt(at);
    return tts->insertTake(captions);
}

} // namespace

QJsonObject localVoiceOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled)
{
    *handled = true;
    TtsController *tts = controller->tts();
    VoiceLibrary *voices = controller->voices();
    if (tool == QLatin1String("local_voice_status"))
        return ok(status(tts));
    if (tool == QLatin1String("list_local_voices")) {
        const QJsonArray list = readyVoices(voices);
        return ok({{QStringLiteral("voices"), list},
                   {QStringLiteral("n"), list.size()},
                   {QStringLiteral("default_voice"), tts->lastVoice()},
                   {QStringLiteral("languages"), QJsonArray::fromStringList(languageCodes(tts))}});
    }
    if (tool == QLatin1String("local_tts_generate")) {
        const QString text = args.value(QStringLiteral("text")).toString().trimmed();
        if (text.isEmpty())
            return err("bad_args", QStringLiteral("text is required"));
        if (!tts->available())
            return err("not_installed", QStringLiteral("The voice model is not installed: ask the user to install it in Audio > Voice"));
        if (tts->running())
            return err("busy", QStringLiteral("A voice is being spoken; poll local_voice_status or get_job"));
        if (tts->hasTake())
            return err("busy", QStringLiteral("A take is waiting: local_tts_place or local_tts_discard it first"));
        QString voice = args.value(QStringLiteral("voice")).toString();
        const QJsonArray ready = readyVoices(voices);
        if (voice.isEmpty())
            voice = tts->lastVoice();
        bool known = false;
        for (const QJsonValue &v : ready) {
            const QJsonObject row = v.toObject();
            if (row.value(QStringLiteral("id")).toString() == voice
                || row.value(QStringLiteral("name")).toString().compare(voice, Qt::CaseInsensitive) == 0) {
                voice = row.value(QStringLiteral("id")).toString();
                known = true;
                break;
            }
        }
        if (!known && args.contains(QStringLiteral("voice")))
            return err("not_found", QStringLiteral("No ready voice \"%1\": see list_local_voices").arg(voice));
        if (!known) {
            if (ready.isEmpty())
                return err("not_found", QStringLiteral("No voice is ready yet"));
            voice = ready.first().toObject().value(QStringLiteral("id")).toString();
        }
        const QString engine = args.value(QStringLiteral("engine")).toString();
        if (!engine.isEmpty()) {
            if ((engine == QLatin1String("natural") && !tts->hasNatural())
                || (engine == QLatin1String("expressive") && !tts->hasExpressive()))
                return err("not_installed", QStringLiteral("The %1 voice is not installed: ask the user to install it in Audio > Voice").arg(engine));
            tts->setEngineId(engine);
        }
        QString lang = args.value(QStringLiteral("language")).toString();
        if (lang.isEmpty())
            lang = tts->lastLanguage().isEmpty() ? QStringLiteral("es") : tts->lastLanguage();
        if (!languageCodes(tts).contains(lang))
            return err("bad_args", QStringLiteral("language \"%1\" is not one of %2")
                                       .arg(lang, languageCodes(tts).join(QStringLiteral(", "))));
        const double exaggeration = std::clamp(args.value(QStringLiteral("exaggeration")).toDouble(tts->lastExaggeration()), 0.25, 2.0);
        const double speed = std::clamp(args.value(QStringLiteral("speed")).toDouble(1.0), 0.5, 2.0);
        const double pitch = std::clamp(args.value(QStringLiteral("pitch")).toDouble(1.0), 0.5, 2.0);
        const bool placeIt = args.value(QStringLiteral("place")).toBool(true);
        const double at = args.value(QStringLiteral("at")).toDouble(-1.0);
        const bool captions = args.value(QStringLiteral("captions")).toBool(false);

        tts->generate(text, voice, lang, exaggeration, speed, pitch);
        if (!tts->running())
            return err("internal", tts->status().isEmpty() ? QStringLiteral("The voice did not start") : tts->status());
        if (placeIt) {
            // When the take lands, put it on the timeline once; a failure just drops the hook.
            auto connections = std::make_shared<QList<QMetaObject::Connection>>();
            const QPointer<AppController> app(controller);
            const QPointer<TtsController> self(tts);
            const QString job = tts->jobId();
            const auto disconnectAll = [connections]() {
                for (const auto &c : *connections)
                    QObject::disconnect(c);
                connections->clear();
            };
            connections->append(QObject::connect(tts, &TtsController::takeChanged, tts, [=]() {
                if (!self || !app || self->running() || !self->hasTake())
                    return;
                disconnectAll();
                const QString clip = place(self, at, captions);
                if (!clip.isEmpty())
                    app->jobRegistry()->annotate(job, {{QStringLiteral("clip"), clip}});
            }));
            connections->append(QObject::connect(tts, &TtsController::finished, tts, [=](bool done, const QString &) {
                if (!done)
                    disconnectAll();
            }));
        }
        return ok({{QStringLiteral("job_id"), tts->jobId()},
                   {QStringLiteral("voice"), voice},
                   {QStringLiteral("language"), lang},
                   {QStringLiteral("place"), placeIt},
                   {QStringLiteral("note"), QStringLiteral("Async: the first take loads the model (about a minute). "
                                                           "Each take takes minutes; poll get_job: its result has the take's seconds and path.")}});
    }
    if (tool == QLatin1String("local_tts_pronounce")) {
        QString lang = args.value(QStringLiteral("language")).toString();
        if (lang.isEmpty())
            lang = tts->lastLanguage();
        if (!languageCodes(tts).contains(lang))
            return err("bad_args", QStringLiteral("language \"%1\" is not one of %2")
                                       .arg(lang, languageCodes(tts).join(QStringLiteral(", "))));
        const QString write = args.value(QStringLiteral("write")).toString();
        if (!write.trimmed().isEmpty())
            tts->setPronunciation(lang, write, args.value(QStringLiteral("say")).toString());
        QJsonArray list;
        for (const drift::Pronunciation &p : TtsController::pronunciationList(lang))
            list.append(QJsonObject{{QStringLiteral("write"), p.write}, {QStringLiteral("say"), p.say}});
        QJsonObject out{{QStringLiteral("language"), lang}, {QStringLiteral("words"), list}};
        const QString text = args.value(QStringLiteral("text")).toString();
        if (!text.isEmpty())
            out.insert(QStringLiteral("said"), tts->spokenPreview(text, lang));
        return ok(out);
    }
    if (tool == QLatin1String("local_tts_place")) {
        if (tts->running())
            return err("busy", QStringLiteral("Still speaking; wait for local_voice_status.running = false"));
        if (!tts->hasTake())
            return err("not_found", QStringLiteral("No take waiting"));
        const QString clip = place(tts, args.value(QStringLiteral("at")).toDouble(-1.0),
                                   args.value(QStringLiteral("captions")).toBool(false));
        return ok({{QStringLiteral("status"), tts->status()}, {QStringLiteral("clip"), clip}});
    }
    if (tool == QLatin1String("local_tts_discard")) {
        if (tts->running()) {
            tts->cancel();
            return ok({{QStringLiteral("cancelled"), true}});
        }
        const bool had = tts->hasTake();
        tts->discardTake();
        return ok({{QStringLiteral("discarded"), had}});
    }
    *handled = false;
    return {};
}

} // namespace drift::mcp
