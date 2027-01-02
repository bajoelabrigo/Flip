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
                    {QStringLiteral("designs_voices"), tts->hasDesign()},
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
// Every voice it can speak with: the ones that come with the app and the person's own, recorded or described.
QJsonArray allVoices(const VoiceLibrary *voices)
{
    QJsonArray out;
    for (const QVariant &entry : voices->allVoices()) {
        const QVariantMap v = entry.toMap();
        QJsonObject row{{QStringLiteral("id"), v.value(QStringLiteral("id")).toString()},
                        {QStringLiteral("name"), v.value(QStringLiteral("name")).toString()},
                        {QStringLiteral("builtIn"), v.value(QStringLiteral("builtIn")).toBool()}};
        if (!v.value(QStringLiteral("ready")).toBool() && !v.value(QStringLiteral("builtIn")).toBool())
            row.insert(QStringLiteral("own"), true);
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
        const QJsonArray list = allVoices(voices);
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
        const QJsonArray all = allVoices(voices);
        if (voice.isEmpty())
            voice = tts->lastVoice();
        // The id of a voice given by its id or its name; empty when there is none.
        // «Erick» is «Érick»: the name is compared without its accents when no other matches as written.
        const auto voiceId = [&all](const QString &wanted) {
            const auto plain = [](const QString &name) {
                QString out;
                for (const QChar ch : name.trimmed().normalized(QString::NormalizationForm_D)) {
                    if (ch.category() != QChar::Mark_NonSpacing)
                        out += ch.toCaseFolded();
                }
                return out;
            };
            QString alike;
            for (const QJsonValue &v : all) {
                const QJsonObject row = v.toObject();
                const QString id = row.value(QStringLiteral("id")).toString();
                const QString name = row.value(QStringLiteral("name")).toString();
                if (id == wanted || name.compare(wanted, Qt::CaseInsensitive) == 0)
                    return id;
                if (alike.isEmpty() && !wanted.trimmed().isEmpty() && plain(name) == plain(wanted))
                    alike = id;
            }
            return alike;
        };
        const bool known = !voiceId(voice).isEmpty();
        if (known)
            voice = voiceId(voice);
        if (!known && args.contains(QStringLiteral("voice")))
            return err("not_found", QStringLiteral("No voice \"%1\": see list_local_voices").arg(voice));
        if (!known) {
            if (all.isEmpty())
                return err("not_found", QStringLiteral("No voice is ready yet"));
            voice = all.first().toObject().value(QStringLiteral("id")).toString();
        }
        // A dialogue: who says each line, by the name written before the colon.
        QVariantMap speakers;
        const QJsonObject cast = args.value(QStringLiteral("voices")).toObject();
        for (auto it = cast.constBegin(); it != cast.constEnd(); ++it) {
            const QString id = voiceId(it.value().toString());
            if (id.isEmpty())
                return err("not_found", QStringLiteral("No voice \"%1\" for %2: see list_local_voices").arg(it.value().toString(), it.key()));
            speakers.insert(it.key(), id);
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

        tts->generate(text, voice, lang, exaggeration, speed, pitch, speakers);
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
    if (tool == QLatin1String("design_local_voice")) {
        if (!tts->hasDesign())
            return err("not_installed", QStringLiteral("Making up voices comes with the natural voice, an extra: ask the user to press \"Create a voice from a description\" in Audio > Voice"));
        if (tts->running() || voices->encoding() || voices->designing())
            return err("busy", QStringLiteral("Another voice is being spoken or prepared; poll its job with get_job"));
        const QString description = args.value(QStringLiteral("description")).toString();
        const QString who = args.value(QStringLiteral("who")).toString();
        const QString lang = args.value(QStringLiteral("language")).toString(QStringLiteral("es"));
        if (description.trimmed().isEmpty() && who.isEmpty())
            return err("bad_args", QStringLiteral("description is required"));
        if (voices->designSample(lang).isEmpty())
            return err("bad_args", QStringLiteral("language \"%1\" is not one of es, en, pt, fr, de, it, ru, ja, ko, zh").arg(lang));
        const QString country = args.value(QStringLiteral("country")).toString().toLower();
        QStringList countries;
        for (const QVariant &c : voices->designCountries(lang))
            countries << c.toMap().value(QStringLiteral("code")).toString();
        if (!country.isEmpty() && !countries.contains(country))
            return err("bad_args", countries.isEmpty() ? QStringLiteral("language \"%1\" has no countries to choose from").arg(lang)
                                                       : QStringLiteral("country for \"%1\" is one of %2").arg(lang, countries.join(QStringLiteral(", "))));
        QString failure;
        const auto listen = QObject::connect(voices, &VoiceLibrary::error, voices, [&failure](const QString &m) { failure = m; });
        voices->design(description, lang, who, args.value(QStringLiteral("age")).toString(), args.value(QStringLiteral("sample")).toString(), country);
        QObject::disconnect(listen);
        if (!voices->designing())
            return err("bad_args", failure);
        return ok({{QStringLiteral("job_id"), voices->designJobId()},
                   {QStringLiteral("note"), QStringLiteral("Async, up to a minute per voice: poll get_job. Its result has proposals [{n, path, seconds}]. Let the "
                                                           "user hear them (Audio > Voice > Create a voice from a description shows them) and "
                                                           "keep the one they choose with keep_local_voice.")}});
    }
    if (tool == QLatin1String("keep_local_voice")) {
        const int n = args.value(QStringLiteral("n")).toInt();
        const QString name = args.value(QStringLiteral("name")).toString().trimmed();
        if (name.isEmpty())
            return err("bad_args", QStringLiteral("name is required"));
        if (voices->designing() || voices->encoding() || tts->running())
            return err("busy", QStringLiteral("Another voice is being spoken or prepared; poll its job with get_job"));
        const int count = int(voices->proposals().size());
        if (n < 1 || n > count)
            return err("not_found", count == 0 ? QStringLiteral("No proposals waiting: design_local_voice first")
                                               : QStringLiteral("n is 1 to %1").arg(count));
        if (!tts->available())
            return err("not_installed", QStringLiteral("The voice model is not installed: ask the user to install it in Audio > Voice"));
        QString kept;
        const auto listen = QObject::connect(voices, &VoiceLibrary::voiceAdded, voices, [&kept](const QString &id) { kept = id; });
        const bool saved = voices->keepProposal(n - 1, name);
        QObject::disconnect(listen);
        if (!saved)
            return err("internal", QStringLiteral("The voice could not be kept"));
        return ok({{QStringLiteral("voice"), kept}, {QStringLiteral("name"), name}});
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
