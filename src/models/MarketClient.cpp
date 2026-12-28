#include "MarketClient.h"
#include "AccountController.h"

#include "AssetLibrary.h"
#include "MarketEndpoint.h"
#include "MarketIdentity.h"
#include "engine/SceneTemplateCatalog.h"

#include <QCryptographicHash>
#include <QDateTime>
#include <QElapsedTimer>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QNetworkAccessManager>
#include <QNetworkDiskCache>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPointer>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>
#include <QUrlQuery>

#include <algorithm>
#include <cmath>
#include <memory>
#include <utility>

using namespace drift::market;

namespace {

constexpr int kApiTimeoutMs = 20000;
constexpr int kFileTimeoutMs = 10 * 60 * 1000;
constexpr int kPollIntervalMs = 1000;
// Three at once: enough that a handful of clips do not run one behind the other, few enough
// that a click-happy session does not open a dozen sockets against a source that is already
// rate-limiting per client. The rest wait in "waiting" and start as slots free.
constexpr int kMaxConcurrentDownloads = 3;
// Speed is sampled rather than averaged over the whole transfer, so it tracks a source that
// slows down instead of reporting the mean of a stall and a burst. The same tick throttles
// the model rebuild: downloadProgress fires per network chunk, and rebuilding the job list
// that often would have three transfers respinning it hundreds of times a second.
constexpr int kSpeedSampleMs = 400;
constexpr int kSearchLimit = 30;
constexpr qint64 kTokenRefreshSkewSecs = 60;

QString settingsKey(const char *name)
{
    return QLatin1String("market/") + QLatin1String(name);
}

QString downloadsRoot()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
        + QStringLiteral("/marketplace/downloads");
}

QString sanitizeFileName(QString name)
{
    name = QFileInfo(name).fileName();
    name.replace(QLatin1Char('/'), QLatin1Char('_'));
    name.replace(QLatin1Char('\\'), QLatin1Char('_'));
    if (name == QLatin1String(".") || name == QLatin1String("..") || name.isEmpty())
        name = QStringLiteral("download");
    return name;
}

QString extensionForMime(const QString &mime)
{
    if (mime.contains(QLatin1String("mp4")))
        return QStringLiteral(".mp4");
    if (mime.contains(QLatin1String("wav")))
        return QStringLiteral(".wav");
    if (mime.contains(QLatin1String("aac")))
        return QStringLiteral(".m4a");
    if (mime.contains(QLatin1String("png")))
        return QStringLiteral(".png");
    if (mime.contains(QLatin1String("webp")))
        return QStringLiteral(".webp");
    if (mime.contains(QLatin1String("jpeg")) || mime.contains(QLatin1String("jpg")))
        return QStringLiteral(".jpg");
    if (mime.contains(QLatin1String("mpeg")))
        return QStringLiteral(".mp3");
    return {};
}

QVariantMap objectToMap(const QJsonObject &object)
{
    return object.toVariantMap();
}

} // namespace

struct MarketClient::Job
{
    QString itemId;
    QString jobId;
    QString title;
    // video | audio | image, straight from the catalog item. Kept on the job because the
    // manager outlives the search results the item came from.
    QString mediaKind;
    QString variantId;
    QString destinationDir;
    QString filePath;
    QString assetId;
    // What the editor calls an installed item (a preset or shape id), when it says.
    QString installedId;
    // waiting -> queued/processing -> downloading -> importing -> done, or failed/cancelled.
    // "waiting" is ours (behind the concurrency cap); the middle ones come from the service.
    QString status;
    double progress = 0;
    QString phase;
    QString errorCode;
    QString errorMessage;
    qint64 bytesReceived = 0;
    qint64 bytesTotal = 0;
    double speedBytesPerSec = 0;
    QDateTime startedAt;
    QDateTime finishedAt;
    // Sampling window for the speed readout.
    QElapsedTimer sampleClock;
    qint64 sampleBytes = 0;
    QPointer<QNetworkReply> reply;
    bool cancelled = false;
    // A Stock template downloaded through "Use": once installed it goes on the timeline.
    bool useWhenReady = false;
    // How the finished file is delivered: "media" (the bin), "scene-template", or one of the
    // kinds the installer puts in place (isInstalledDelivery).
    QString delivery;
    // The package's sha256 as the service sent it: kept next to an installed template (.stock-sha256) so a
    // rebuilt one on Stock is fetched again instead of the old copy being used forever.
    QString sha256;
};

namespace {
// Next to a Stock template installed in the user's templates folder: the sha256 of the package it came from.
QString stockShaPath(const QString &templateId)
{
    return QDir(userSceneTemplatesDir()).filePath(templateId + QStringLiteral("/.stock-sha256"));
}
} // namespace

bool MarketClient::isInstalledDelivery(const QString &delivery)
{
    static const QStringList kinds{QStringLiteral("lut"), QStringLiteral("effect-preset"),
                                   QStringLiteral("text-style"), QStringLiteral("text-animation"),
                                   QStringLiteral("transition"), QStringLiteral("shape"),
                                   QStringLiteral("effect")};
    return kinds.contains(delivery);
}

bool MarketClient::jobIsRunning(const Job &job)
{
    return job.status == QLatin1String("queued") || job.status == QLatin1String("processing")
        || job.status == QLatin1String("downloading") || job.status == QLatin1String("importing");
}

bool MarketClient::jobIsFinished(const Job &job)
{
    return job.status == QLatin1String("done") || job.status == QLatin1String("failed")
        || job.status == QLatin1String("cancelled");
}

MarketClient::MarketClient(QObject *parent)
    : QObject(parent)
    , m_network(new QNetworkAccessManager(this))
    , m_pollTimer(new QTimer(this))
{
    auto *cache = new QNetworkDiskCache(this);
    cache->setCacheDirectory(QStandardPaths::writableLocation(QStandardPaths::CacheLocation)
                             + QStringLiteral("/marketplace"));
    cache->setMaximumCacheSize(256 * 1024 * 1024);
    m_network->setCache(cache);

    m_pollTimer->setInterval(kPollIntervalMs);
    connect(m_pollTimer, &QTimer::timeout, this, &MarketClient::pollJobs);

    m_resolvePollTimer = new QTimer(this);
    m_resolvePollTimer->setInterval(kPollIntervalMs);
    connect(m_resolvePollTimer, &QTimer::timeout, this, &MarketClient::pollResolve);

    m_consented = QSettings().value(settingsKey("consented"), false).toBool();
    m_lastDownloadDir = QSettings().value(settingsKey("lastDownloadDir")).toUrl();

    // Favorites go up a moment after the last change, so a burst of stars is one request.
    m_favoritesTimer = new QTimer(this);
    m_favoritesTimer->setSingleShot(true);
    m_favoritesTimer->setInterval(1500);
    connect(m_favoritesTimer, &QTimer::timeout, this, [this] {
        if (!configured() || !authenticated())
            return;
        QJsonObject body{{QStringLiteral("favorites"), QJsonObject::fromVariantMap(m_pendingFavorites)}};
        QNetworkReply *reply = sendJson("PUT", accountUrl(QStringLiteral("/favorites")),
                                        QJsonDocument(body).toJson(QJsonDocument::Compact));
        connect(reply, &QNetworkReply::finished, this, [this, reply] {
            reply->deleteLater();
            const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if (status == 401 && m_account && !m_favoritesRetried) {
                m_favoritesRetried = true;
                m_account->refresh([this](bool ok) {
                    if (ok)
                        m_favoritesTimer->start();
                });
                return;
            }
            m_favoritesRetried = false;
            if (reply->error() != QNetworkReply::NoError)
                return; // tried again with the next change
            const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
            emit favoritesPushed(QDateTime::fromString(root.value(QStringLiteral("updatedAt")).toString(), Qt::ISODate));
        });
    });

    loadStoredAuth();
    if (configured()) {
        QDir().mkpath(downloadsRoot());
        if (!m_refreshToken.isEmpty())
            fetchMe();
    }
}

MarketClient::~MarketClient() = default;

// Where the preview of one of our own templates is kept, or empty for anything else (Pexels and Pixabay footage is
// large and plays from its own servers). The address carries the package's version, so a rebuilt one is a new file.
QString MarketClient::previewCachePath(const QString &url)
{
    const QUrl parsed(url);
    if (!parsed.scheme().startsWith(QLatin1String("http")) || parsed.host() != QUrl(apiBase()).host()
        || !parsed.path().endsWith(QLatin1String(".mp4")))
        return {};
    return QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/stock-previews/")
           + QString::fromLatin1(QCryptographicHash::hash(url.toUtf8(), QCryptographicHash::Sha1).toHex())
           + QStringLiteral(".mp4");
}

QString MarketClient::previewFile(const QString &url) const
{
    const QString path = previewCachePath(url);
    if (path.isEmpty() || m_previewsFailed.contains(url))
        return url;
    return QFileInfo::exists(path) ? QUrl::fromLocalFile(path).toString() : QString();
}

void MarketClient::fetchPreview(const QString &url, bool first)
{
    const QString path = previewCachePath(url);
    if (path.isEmpty() || m_previewsComing.contains(url) || m_previewsFailed.contains(url) || QFileInfo::exists(path))
        return;
    m_previewQueue.removeAll(url);
    if (first)
        m_previewQueue.prepend(url);
    else
        m_previewQueue.append(url);
    // Scrolled past: the cards on screen now come before the ones of a while ago.
    while (!first && m_previewQueue.size() > 48)
        m_previewQueue.removeFirst();
    pumpPreviews();
}

void MarketClient::pumpPreviews()
{
    if (!m_previewCachePruned) {
        m_previewCachePruned = true;
        // Newest first; what is past 300 MB goes.
        const QDir dir(QFileInfo(previewCachePath(apiBase() + QStringLiteral("/x.mp4"))).absolutePath());
        dir.mkpath(QStringLiteral("."));
        qint64 total = 0;
        for (const QFileInfo &file : dir.entryInfoList({QStringLiteral("*.mp4")}, QDir::Files, QDir::Time)) {
            total += file.size();
            if (total > qint64(300) * 1024 * 1024)
                QFile::remove(file.absoluteFilePath());
        }
    }
    while (m_previewsComing.size() < 4 && !m_previewQueue.isEmpty()) {
        const QString url = m_previewQueue.takeFirst();
        m_previewsComing.insert(url);
        QNetworkRequest request{QUrl(url)};
        request.setTransferTimeout(kApiTimeoutMs);
        request.setAttribute(QNetworkRequest::CacheSaveControlAttribute, false);
        QNetworkReply *reply = m_network->get(request);
        connect(reply, &QNetworkReply::finished, this, [this, reply, url] {
            reply->deleteLater();
            m_previewsComing.remove(url);
            const QByteArray data = reply->error() == QNetworkReply::NoError ? reply->readAll() : QByteArray();
            QSaveFile out(previewCachePath(url));
            // Failed: the player opens the address itself, as before.
            if (data.isEmpty() || !out.open(QIODevice::WriteOnly) || out.write(data) != data.size() || !out.commit())
                m_previewsFailed.insert(url);
            emit previewReady(url);
            pumpPreviews();
        });
    }
}

void MarketClient::acceptTerms()
{
    if (m_consented)
        return;
    m_consented = true;
    QSettings().setValue(settingsKey("consented"), true);
    emit consentedChanged();
}

void MarketClient::setAssetLibrary(AssetLibrary *library)
{
    m_library = library;
}

AccountController *MarketClient::account() const
{
    return m_account.data();
}

void MarketClient::setAccount(AccountController *account)
{
    m_account = account;
    if (!account)
        return;
    m_panelAccount = account->signedIn() ? account->email() : QString();
    connect(account, &AccountController::accountChanged, this, [this] {
        // Another account (or none): the panels' Stock lists are theirs no more. A refreshed
        // token is the same account and keeps them.
        const QString who = m_account->signedIn() ? m_account->email() : QString();
        if (who != m_panelAccount) {
            m_panelAccount = who;
            resetPanelLists();
        }
        emit authChanged();
        if (!m_account->signedIn()) {
            m_accountLibrary.clear();
            emit libraryChanged();
            m_types.clear();
            emit catalogChanged();
            m_items.clear();
            m_itemIndex.clear();
            emit itemsChanged();
        } else {
            refreshLibrary();
            fetchFavorites();
            if (m_consented)
                refreshCatalog();
        }
    });
    if (account->signedIn()) {
        QTimer::singleShot(0, this, &MarketClient::refreshLibrary);
        QTimer::singleShot(0, this, &MarketClient::fetchFavorites);
    }
    QTimer::singleShot(0, this, &MarketClient::checkNews);
}

void MarketClient::refreshLibrary()
{
    if (!configured() || !authenticated())
        return;
    QNetworkReply *reply = get(apiUrl(QStringLiteral("/library")));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            QString code;
            QString reason;
            bool retryable = true;
            parseProblem(reply->readAll(), reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(),
                         &code, &reason, &retryable, int(reply->error()));
            retryAfterAuth(code, [this] { refreshLibrary(); });
            return; // the list is a convenience: keep what was shown
        }
        QVariantList items;
        for (const QJsonValue &value : QJsonDocument::fromJson(reply->readAll()).object().value(QStringLiteral("items")).toArray())
            items.append(objectToMap(value.toObject()));
        m_accountLibrary = items;
        emit libraryChanged();
    });
}

void MarketClient::fetchTemplateSuggestions(const QString &photoBucket, const QString &nextBucket,
                                            const QString &shape)
{
    const int generation = ++m_templateSuggestionsGeneration;
    m_templateSuggestions.clear();
    m_templateSuggestionsPending = 0;
    if (!configured() || !authenticated()) {
        emit templateSuggestionsChanged();
        return;
    }
    QStringList buckets{photoBucket};
    if (!nextBucket.isEmpty() && nextBucket != photoBucket)
        buckets.append(nextBucket);
    auto pages = std::make_shared<QHash<QString, QJsonArray>>();
    for (const QString &bucket : std::as_const(buckets)) {
        QUrl url = apiUrl(QStringLiteral("/search"));
        QUrlQuery query;
        query.addQueryItem(QStringLiteral("type"), QStringLiteral("template"));
        query.addQueryItem(QStringLiteral("provider"), QStringLiteral("flip"));
        query.addQueryItem(QStringLiteral("limit"), QStringLiteral("30"));
        if (!bucket.isEmpty())
            query.addQueryItem(QStringLiteral("photos"), bucket);
        if (!shape.isEmpty())
            query.addQueryItem(QStringLiteral("orientation"), shape);
        url.setQuery(query);
        ++m_templateSuggestionsPending;
        QNetworkReply *reply = get(url);
        connect(reply, &QNetworkReply::finished, this, [this, reply, bucket, buckets, pages, generation] {
            reply->deleteLater();
            if (generation != m_templateSuggestionsGeneration)
                return;
            if (reply->error() == QNetworkReply::NoError)
                pages->insert(bucket, QJsonDocument::fromJson(reply->readAll()).object().value(QStringLiteral("items")).toArray());
            if (--m_templateSuggestionsPending > 0)
                return;
            // The closer bucket first; one row per item.
            QSet<QString> seen;
            for (const QString &b : buckets) {
                for (const QJsonValue &value : pages->value(b)) {
                    const QVariantMap item = objectToMap(value.toObject());
                    const QString id = item.value(QStringLiteral("id")).toString();
                    if (id.isEmpty() || seen.contains(id))
                        continue;
                    seen.insert(id);
                    m_templateSuggestions.append(item);
                }
            }
            emit templateSuggestionsChanged();
        });
    }
    emit templateSuggestionsChanged();
}

// Titles › Trending and Effects › Trending are those types' Tendencias in each panel now (the
// most used, one short list: fetchPanelList); these keep the properties the panels bind to.
void MarketClient::fetchTextTrends(bool more)
{
    if (more) {
        fetchPanelList(QStringLiteral("text-style"), {}, true);
        return;
    }
    const QString key = panelListKey(QStringLiteral("text-style"));
    if (!m_panelLists.value(key).loading)
        m_panelLists.remove(key); // asked again: a fresh list
    fetchPanelList(QStringLiteral("text-style"));
}

void MarketClient::fetchEffectTrends(bool more)
{
    if (more) {
        fetchPanelList(QStringLiteral("effect"), {}, true);
        return;
    }
    const QString key = panelListKey(QStringLiteral("effect"));
    if (!m_panelLists.value(key).loading)
        m_panelLists.remove(key);
    fetchPanelList(QStringLiteral("effect"));
}

void MarketClient::mirrorTrends(const QString &key)
{
    const PanelList list = m_panelLists.value(key);
    if (key == panelListKey(QStringLiteral("text-style"))) {
        m_textTrends = list.items;
        m_textTrendsCursor = list.cursor;
        m_textTrendsLoading = list.loading;
        emit textTrendsChanged();
    } else if (key == panelListKey(QStringLiteral("effect"))) {
        m_effectTrends = list.items;
        m_effectTrendsCursor = list.cursor;
        m_effectTrendsLoading = list.loading;
        emit effectTrendsChanged();
    }
}

namespace {

// Pages of «All» read for the most used (the server sorts it by uses): enough for every type's top.
constexpr int kUsagePages = 3;

// Per type, the server's category → the desktop panel's own chip it joins (the web's
// stockPanels.ts › STOCK_CHIP_MAP, with the desktop's chip ids). A category left out, or whose
// chip the panel does not have, gets a chip of its own named as Stock names it.
QString chipForCategory(const QString &type, const QString &category)
{
    static const QHash<QString, QHash<QString, QString>> map{
        // EffectCatalog's categories (EffectBrowser)
        {QStringLiteral("effect"),
         {{QStringLiteral("particulas"), QStringLiteral("dreamy")}, {QStringLiteral("luz"), QStringLiteral("dreamy")},
          {QStringLiteral("energia"), QStringLiteral("impact")}, {QStringLiteral("glitch"), QStringLiteral("glitch")},
          {QStringLiteral("retro"), QStringLiteral("retro")}, {QStringLiteral("estilo"), QStringLiteral("dreamy")},
          {QStringLiteral("marcos"), QStringLiteral("artistic")}, {QStringLiteral("amor"), QStringLiteral("dreamy")},
          {QStringLiteral("camara"), QStringLiteral("impact")}, {QStringLiteral("dividir"), QStringLiteral("impact")}}},
        // TransitionCatalog's categories (TransitionsTab), the same ids as the web's
        {QStringLiteral("transition"),
         {{QStringLiteral("glitch"), QStringLiteral("glitch")}, {QStringLiteral("liquido"), QStringLiteral("liquid")},
          {QStringLiteral("luz"), QStringLiteral("cinematic")}, {QStringLiteral("formas"), QStringLiteral("geometric")},
          {QStringLiteral("barridos"), QStringLiteral("basic")}, {QStringLiteral("movimiento"), QStringLiteral("basic")}}},
        // TextAssetsTab: Trending, Basic and the template packs' categories
        {QStringLiteral("text-style"), {{QStringLiteral("titulos"), QStringLiteral("builtin")}}},
        // The music pack's moods (SoundEffectsTab with music)
        {QStringLiteral("music"),
         {{QStringLiteral("alegre"), QStringLiteral("alegre")}, {QStringLiteral("tranquilo"), QStringLiteral("tranquila")},
          {QStringLiteral("epico"), QStringLiteral("epica")}, {QStringLiteral("divertido"), QStringLiteral("divertida")},
          {QStringLiteral("romantico"), QStringLiteral("romantica")}, {QStringLiteral("suspenso"), QStringLiteral("suspenso")},
          {QStringLiteral("mundo"), QStringLiteral("del-mundo")}}},
        // The sounds pack (SoundEffectsTab)
        {QStringLiteral("sound"),
         {{QStringLiteral("transiciones"), QStringLiteral("transiciones")}, {QStringLiteral("impactos"), QStringLiteral("impactos")},
          {QStringLiteral("interfaz"), QStringLiteral("botones")}, {QStringLiteral("comedia"), QStringLiteral("comedia")},
          {QStringLiteral("magia"), QStringLiteral("magia")}}},
        // The stickers pack (StickersTab)
        {QStringLiteral("animation"),
         {{QStringLiteral("celebracion"), QStringLiteral("celebracion")}, {QStringLiteral("emociones"), QStringLiteral("amor")},
          {QStringLiteral("clima"), QStringLiteral("naturaleza")}, {QStringLiteral("flechas"), QStringLiteral("senales")}}},
        // ShapeStyle's categories (ShapesTab)
        {QStringLiteral("shape"),
         {{QStringLiteral("geometric"), QStringLiteral("basic")}, {QStringLiteral("arrows"), QStringLiteral("arrows")},
          {QStringLiteral("bubbles"), QStringLiteral("bubbles")}, {QStringLiteral("hearts"), QStringLiteral("fun")},
          {QStringLiteral("stars"), QStringLiteral("fun")}, {QStringLiteral("clouds"), QStringLiteral("fun")},
          {QStringLiteral("symbols"), QStringLiteral("fun")}}},
    };
    return map.value(type).value(category);
}

// The favorites group of each Stock type: the panel's (the web's stockFavorites.ts).
QString favoriteGroupForType(const QString &type)
{
    static const QHash<QString, QString> groups{
        {QStringLiteral("effect"), QStringLiteral("effects")},
        {QStringLiteral("overlay"), QStringLiteral("effects")},
        {QStringLiteral("look"), QStringLiteral("looks")},
        {QStringLiteral("lut"), QStringLiteral("luts")},
        {QStringLiteral("transition"), QStringLiteral("transitions")},
        {QStringLiteral("text-style"), QStringLiteral("textStyles")},
        {QStringLiteral("text-animation"), QStringLiteral("textAnimations")},
        {QStringLiteral("animation"), QStringLiteral("stickers")},
        {QStringLiteral("vfx"), QStringLiteral("stickers")},
        {QStringLiteral("background"), QStringLiteral("stickers")},
        {QStringLiteral("shape"), QStringLiteral("shapes")},
        {QStringLiteral("music"), QStringLiteral("music")},
        {QStringLiteral("sound"), QStringLiteral("sounds")},
        {QStringLiteral("template"), QStringLiteral("sceneTemplates")},
    };
    return groups.value(type, QStringLiteral("stock"));
}

// What the server delivers each type as, and the folder of its files (flipstudio-api › PACKS): a
// starred item with nothing kept about it is drawn from these.
QString deliveryForType(const QString &type)
{
    static const QHash<QString, QString> deliveries{
        {QStringLiteral("lut"), QStringLiteral("lut")},
        {QStringLiteral("look"), QStringLiteral("effect-preset")},
        {QStringLiteral("text-style"), QStringLiteral("text-style")},
        {QStringLiteral("text-animation"), QStringLiteral("text-animation")},
        {QStringLiteral("transition"), QStringLiteral("transition")},
        {QStringLiteral("effect"), QStringLiteral("effect")},
        {QStringLiteral("shape"), QStringLiteral("shape")},
        {QStringLiteral("template"), QStringLiteral("scene-template")},
    };
    return deliveries.value(type, QStringLiteral("media"));
}

QString folderForType(const QString &type)
{
    static const QHash<QString, QString> folders{
        {QStringLiteral("animation"), QStringLiteral("animaciones")},
        // Stock › VFX (0.26): the cartoon / anime effects, Lottie like the animations.
        {QStringLiteral("vfx"), QStringLiteral("vfx")},
        {QStringLiteral("overlay"), QStringLiteral("superposiciones")},
        {QStringLiteral("background"), QStringLiteral("fondos")},
        {QStringLiteral("sound"), QStringLiteral("sonidos")},
        {QStringLiteral("music"), QStringLiteral("musica")},
        {QStringLiteral("lut"), QStringLiteral("luts")},
        {QStringLiteral("look"), QStringLiteral("looks")},
        {QStringLiteral("text-style"), QStringLiteral("estilos-texto")},
        {QStringLiteral("text-animation"), QStringLiteral("textos-animados")},
        {QStringLiteral("transition"), QStringLiteral("transiciones")},
        {QStringLiteral("effect"), QStringLiteral("efectos")},
        {QStringLiteral("shape"), QStringLiteral("formas")},
        {QStringLiteral("template"), QString()},
    };
    return folders.value(type, QStringLiteral("?"));
}

QString favoriteItemsKey()
{
    return QStringLiteral("market/favoriteItems");
}

} // namespace

QString MarketClient::panelListKey(const QString &type, const QStringList &categories) const
{
    if (categories.isEmpty())
        return QStringLiteral("top:") + type;
    return QStringLiteral("chip:") + type + QLatin1Char(':') + categories.join(QLatin1Char(','));
}

QVariantMap MarketClient::panelList(const QString &key) const
{
    const auto it = m_panelLists.constFind(key);
    if (it == m_panelLists.cend())
        return {};
    return QVariantMap{
        {QStringLiteral("items"), it->items},
        {QStringLiteral("loading"), it->loading},
        {QStringLiteral("loaded"), it->loaded},
        {QStringLiteral("hasMore"), !it->cursor.isEmpty()},
        {QStringLiteral("error"), it->error},
    };
}

void MarketClient::setPanelList(const QString &key, const PanelList &list)
{
    m_panelLists.insert(key, list);
    mirrorTrends(key);
    emit panelListChanged(key);
}

void MarketClient::resetPanelLists()
{
    const QStringList keys(m_panelLists.keyBegin(), m_panelLists.keyEnd());
    ++m_panelGeneration;
    m_panelLists.clear();
    m_usageLoaded = false;
    m_usageLoading = false;
    m_usageWeekly.clear();
    m_usageUsed.clear();
    const auto waiting = std::exchange(m_usageWaiting, {});
    for (const auto &then : waiting)
        then(false);
    m_catalogAsked = false;
    m_panelTypes.clear();
    if (!m_weeklyTrending.isEmpty()) {
        m_weeklyTrending.clear();
        emit weeklyTrendingChanged();
    }
    for (const QString &key : keys)
        emit panelListChanged(key);
    mirrorTrends(panelListKey(QStringLiteral("text-style")));
    mirrorTrends(panelListKey(QStringLiteral("effect")));
    emit catalogChanged();
}

void MarketClient::searchPage(const QString &type, const QString &category, const QString &cursor,
                              const std::function<void(bool, const QJsonObject &)> &then)
{
    QUrl url = apiUrl(QStringLiteral("/search"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("type"), type);
    query.addQueryItem(QStringLiteral("provider"), QStringLiteral("flip"));
    if (!category.isEmpty())
        query.addQueryItem(QStringLiteral("category"), category);
    if (!cursor.isEmpty())
        query.addQueryItem(QStringLiteral("cursor"), cursor);
    url.setQuery(query);
    QNetworkReply *reply = get(url);
    connect(reply, &QNetworkReply::finished, this, [reply, then] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            qWarning("MarketClient: panel list: %s", qPrintable(reply->errorString()));
            then(false, QJsonObject());
            return;
        }
        then(true, QJsonDocument::fromJson(reply->readAll()).object());
    });
}

void MarketClient::loadUsage(const std::function<void(bool)> &then)
{
    if (m_usageLoaded) {
        then(true);
        return;
    }
    m_usageWaiting.append(then);
    if (m_usageLoading)
        return;
    m_usageLoading = true;
    const int generation = m_panelGeneration;
    const auto finish = [this, generation](bool ok) {
        if (generation != m_panelGeneration)
            return;
        m_usageLoading = false;
        m_usageLoaded = ok;
        const auto waiting = std::exchange(m_usageWaiting, {});
        for (const auto &next : waiting)
            next(ok);
    };
    QNetworkReply *reply = get(apiUrl(QStringLiteral("/home")));
    connect(reply, &QNetworkReply::finished, this, [this, reply, generation, finish] {
        reply->deleteLater();
        if (generation != m_panelGeneration)
            return;
        // The home is a help, not a must: without it Tendencias is the most used and the first page.
        if (reply->error() == QNetworkReply::NoError) {
            QSet<QString> weekly;
            const QJsonArray shelves = QJsonDocument::fromJson(reply->readAll()).object().value(QStringLiteral("shelves")).toArray();
            for (const QJsonValue &value : shelves) {
                const QJsonObject shelf = value.toObject();
                if (shelf.value(QStringLiteral("id")).toString() != QLatin1String("trending")
                    && shelf.value(QStringLiteral("kind")).toString() != QLatin1String("trending"))
                    continue;
                for (const QJsonValue &row : shelf.value(QStringLiteral("items")).toArray()) {
                    const QVariantMap item = objectToMap(row.toObject());
                    const QString id = item.value(QStringLiteral("id")).toString();
                    if (id.isEmpty())
                        continue;
                    weekly.insert(id);
                    m_usageWeekly.append(item);
                }
            }
            if (weekly != m_weeklyTrending) {
                m_weeklyTrending = weekly;
                emit weeklyTrendingChanged();
            }
        }
        // Then «All», sorted by uses, a few pages of it.
        auto page = std::make_shared<std::function<void(int, const QString &)>>();
        *page = [this, generation, finish, page](int index, const QString &cursor) {
            searchPage(QStringLiteral("all"), QString(), cursor,
                       [this, generation, finish, page, index](bool ok, const QJsonObject &body) {
                if (generation != m_panelGeneration) {
                    QTimer::singleShot(0, this, [page] { *page = nullptr; });
                    return;
                }
                if (ok) {
                    for (const QJsonValue &value : body.value(QStringLiteral("items")).toArray())
                        m_usageUsed.append(objectToMap(value.toObject()));
                }
                const QString next = ok ? body.value(QStringLiteral("next_cursor")).toString() : QString();
                if (ok && !next.isEmpty() && index + 1 < kUsagePages) {
                    (*page)(index + 1, next);
                    return;
                }
                finish(true);
                // Breaks the cycle the function holds on itself, after it is done with it.
                QTimer::singleShot(0, this, [page] { *page = nullptr; });
            });
        };
        (*page)(0, QString());
    });
}

QString MarketClient::fetchPanelList(const QString &type, const QStringList &categories, bool more)
{
    const QString key = panelListKey(type, categories);
    if (type.isEmpty())
        return key;
    PanelList list = m_panelLists.value(key);
    if (list.loading)
        return key;
    if (more && list.cursor.isEmpty())
        return key;
    // Asked again with its first page in: kept, unless it failed or came back empty.
    if (!more && list.loaded && list.error.isEmpty() && !list.items.isEmpty())
        return key;
    if (!configured() || !authenticated()) {
        PanelList out;
        out.loaded = true;
        out.error = QStringLiteral("auth");
        setPanelList(key, out);
        return key;
    }
    if (!more)
        list = PanelList();
    list.loading = true;
    list.error.clear();
    list.generation = m_panelGeneration;
    setPanelList(key, list);
    const int generation = m_panelGeneration;

    // Tendencias is all of the type, page by page, the trending first (the server's order), as the
    // web's stockTrends.ts › trendsFor (Jorge, 2026-10-24: «no quería que modifiques nada ahí»; «las
    // tendencias de transiciones no está completo»): a chip with no category filter. This week's
    // shelf still comes in for weeklyTrendingIds.
    if (categories.isEmpty() && !more)
        loadUsage([](bool) {});
    const QStringList cats = categories.isEmpty() ? QStringList{QString()} : categories;

    // A chip's Stock items: its categories one after the other; the cursor is
    // "<category index>:<the server's cursor>".
    const QString cursor = more ? list.cursor : QString();
    const int at = cursor.indexOf(QLatin1Char(':'));
    const int index = at > 0 ? cursor.left(at).toInt() : 0;
    const QString server = at > 0 ? cursor.mid(at + 1) : QString();
    if (index < 0 || index >= cats.size()) {
        list.loading = false;
        list.cursor.clear();
        setPanelList(key, list);
        return key;
    }
    searchPage(type, cats.at(index), server,
               [this, key, cats, index, generation](bool ok, const QJsonObject &body) {
        if (generation != m_panelGeneration)
            return;
        PanelList out = m_panelLists.value(key);
        out.loading = false;
        out.loaded = true;
        if (!ok) {
            out.error = QStringLiteral("error");
            setPanelList(key, out);
            return;
        }
        // Appended, never replaced: the cards already shown stay where they are.
        QSet<QString> seen;
        for (const QVariant &row : std::as_const(out.items))
            seen.insert(row.toMap().value(QStringLiteral("id")).toString());
        for (const QJsonValue &value : body.value(QStringLiteral("items")).toArray()) {
            const QVariantMap item = objectToMap(value.toObject());
            const QString id = item.value(QStringLiteral("id")).toString();
            if (id.isEmpty() || seen.contains(id))
                continue;
            seen.insert(id);
            out.items.append(item);
        }
        const QString next = body.value(QStringLiteral("next_cursor")).toString();
        out.cursor = !next.isEmpty() ? QString::number(index) + QLatin1Char(':') + next
                   : index + 1 < cats.size() ? QString::number(index + 1) + QLatin1Char(':')
                                                    : QString();
        setPanelList(key, out);
    });
    return key;
}

QVariantList MarketClient::stockCategories(const QString &type)
{
    if (!configured() || !authenticated())
        return {};
    if (m_panelTypes.isEmpty()) {
        // The catalogue's types, apart from the Stock tab's own (applyCatalog moves its type).
        if (!m_catalogAsked) {
            m_catalogAsked = true;
            const int generation = m_panelGeneration;
            QNetworkReply *reply = get(apiUrl(QStringLiteral("/catalog")));
            connect(reply, &QNetworkReply::finished, this, [this, reply, generation] {
                reply->deleteLater();
                if (generation != m_panelGeneration)
                    return;
                if (reply->error() != QNetworkReply::NoError) {
                    m_catalogAsked = false; // asked again the next time a panel opens
                    return;
                }
                m_panelTypes = objectToMap(QJsonDocument::fromJson(reply->readAll()).object())
                                   .value(QStringLiteral("types")).toList();
                emit catalogChanged();
            });
        }
        return {};
    }
    for (const QVariant &row : std::as_const(m_panelTypes)) {
        const QVariantMap map = row.toMap();
        if (map.value(QStringLiteral("id")).toString() != type)
            continue;
        const QVariantList providers = map.value(QStringLiteral("providers")).toList();
        QVariantMap provider = providers.isEmpty() ? QVariantMap() : providers.first().toMap();
        for (const QVariant &p : providers) {
            if (p.toMap().value(QStringLiteral("id")).toString() == QLatin1String("flip"))
                provider = p.toMap();
        }
        for (const QVariant &f : provider.value(QStringLiteral("filters")).toList()) {
            const QVariantMap filter = f.toMap();
            if (filter.value(QStringLiteral("id")).toString() == QLatin1String("category"))
                return filter.value(QStringLiteral("options")).toList();
        }
        return {};
    }
    return {};
}

QVariantMap MarketClient::stockChips(const QString &type, const QVariantList &localChips)
{
    // Names compared without case or accents: «Redes sociales» from Stock is the panel's «Redes sociales».
    const auto fold = [](const QString &text) {
        QString out;
        for (const QChar c : text.normalized(QString::NormalizationForm_D)) {
            if (c.category() != QChar::Mark_NonSpacing)
                out.append(c.toLower());
        }
        return out.simplified();
    };
    QSet<QString> have;
    QHash<QString, QString> chipByName;
    for (const QVariant &chip : localChips) {
        const QVariantMap map = chip.toMap();
        const QString id = map.isEmpty() ? chip.toString() : map.value(QStringLiteral("id")).toString();
        if (id.isEmpty())
            continue;
        have.insert(id);
        const QString label = map.value(QStringLiteral("label")).toString();
        if (!label.isEmpty() && !chipByName.contains(fold(label)))
            chipByName.insert(fold(label), id);
        // The panel's names follow the UI language and Stock's do not: the id («del-mundo») still says «Del mundo».
        const QString byId = fold(QString(id).replace(QLatin1Char('-'), QLatin1Char(' ')));
        if (!chipByName.contains(byId))
            chipByName.insert(byId, id);
    }
    static const QSet<QString> trendNames{QStringLiteral("tendencias"), QStringLiteral("trending"),
                                          QStringLiteral("tendencia")};
    QVariantList extra;
    QVariantMap categoriesOf;
    for (const QVariant &row : stockCategories(type)) {
        const QVariantMap option = row.toMap();
        const QString category = option.value(QStringLiteral("id")).toString();
        if (category.isEmpty() || category == QLatin1String("mine"))
            continue;
        const QString label = option.value(QStringLiteral("label")).toString();
        // Already in Tendencias, which lists all of the type.
        if (trendNames.contains(fold(category)) || trendNames.contains(fold(label)))
            continue;
        QString into = chipForCategory(type, category);
        if (into.isEmpty() || !have.contains(into))
            into = chipByName.value(fold(label.isEmpty() ? category : label));
        const QString chip = !into.isEmpty() && have.contains(into) ? into : QStringLiteral("stock:") + category;
        if (chip.startsWith(QLatin1String("stock:")) && !categoriesOf.contains(chip)) {
            extra.append(QVariantMap{
                {QStringLiteral("id"), chip},
                {QStringLiteral("label"), label.isEmpty() ? category : label},
            });
        }
        QStringList cats = categoriesOf.value(chip).toStringList();
        cats.append(category);
        categoriesOf.insert(chip, cats);
    }
    return QVariantMap{{QStringLiteral("extra"), extra}, {QStringLiteral("categoriesOf"), categoriesOf}};
}

bool MarketClient::isTrendingItem(const QVariantMap &item) const
{
    if (item.value(QStringLiteral("trending")).toBool())
        return true;
    if (m_weeklyTrending.contains(item.value(QStringLiteral("id")).toString()))
        return true;
    const QString category = item.value(QStringLiteral("category")).toString();
    if (category == QLatin1String("tendencias") || category == QLatin1String("trending"))
        return true;
    // Each panel's Tendencias lists all of its type, so all of our own Stock with a panel is a trend
    // (Jorge, 2026-10-24: «en stock casi nada tiene la llamita»); Pexels' and Pixabay's are not.
    const QString provider = item.value(QStringLiteral("provider")).toString();
    if (!provider.isEmpty() && provider != QLatin1String("flip"))
        return false;
    static const QSet<QString> panelTypes{
        QStringLiteral("effect"), QStringLiteral("overlay"), QStringLiteral("look"), QStringLiteral("lut"),
        QStringLiteral("transition"), QStringLiteral("text-style"), QStringLiteral("text-animation"),
        QStringLiteral("animation"), QStringLiteral("vfx"), QStringLiteral("background"), QStringLiteral("shape"),
        QStringLiteral("music"), QStringLiteral("sound"), QStringLiteral("template")};
    return panelTypes.contains(item.value(QStringLiteral("type")).toString());
}

QString MarketClient::placedId(const QString &itemId) const
{
    return QSettings().value(settingsKey("placed")).toMap().value(itemId).toString();
}

void MarketClient::rememberPlaced(const QString &itemId, const QString &localId)
{
    if (itemId.isEmpty() || localId.isEmpty())
        return;
    QSettings settings;
    QVariantMap placed = settings.value(settingsKey("placed")).toMap();
    placed.insert(itemId, localId);
    settings.setValue(settingsKey("placed"), placed);
}

QString MarketClient::stockFavoriteGroup(const QVariantMap &item) const
{
    const QString type = item.value(QStringLiteral("type")).toString();
    // The voice presets among the effects are «voices», as the voice changer's.
    if (type == QLatin1String("effect") && deliveryForItem(item) == QLatin1String("effect-preset"))
        return QStringLiteral("voices");
    return favoriteGroupForType(type);
}

QString MarketClient::stockFavoriteKey(const QString &itemId) const
{
    // "flip:transition:acordeon" → "stock:transition:acordeon"
    const QStringList parts = itemId.split(QLatin1Char(':'));
    if (parts.size() < 3)
        return {};
    return QStringLiteral("stock:") + parts.at(1) + QLatin1Char(':') + parts.mid(2).join(QLatin1Char(':'));
}

void MarketClient::keepFavoriteItem(const QVariantMap &item)
{
    const QString key = stockFavoriteKey(item.value(QStringLiteral("id")).toString());
    if (key.isEmpty())
        return;
    QVariantMap kept;
    for (const char *field : {"id", "type", "delivery", "media_kind", "provider", "title", "thumb_url", "preview_url",
                              "thumb_wide_url", "preview_wide_url", "duration_ms", "width", "height", "category"}) {
        const QString name = QLatin1String(field);
        if (item.contains(name))
            kept.insert(name, item.value(name));
    }
    QSettings settings;
    QVariantMap all = settings.value(favoriteItemsKey()).toMap();
    all.insert(key, kept);
    settings.setValue(favoriteItemsKey(), all);
    ++m_favoriteItemsRevision;
    emit favoriteItemsChanged();
}

QVariantList MarketClient::stockFavoriteItems(const QStringList &keys, const QStringList &types,
                                              const QString &group) const
{
    static const QRegularExpression pattern(QStringLiteral("^stock:([a-z][a-z-]*):([^:]+)$"));
    const QVariantMap kept = QSettings().value(favoriteItemsKey()).toMap();
    QVariantList out;
    for (const QString &key : keys) {
        const QRegularExpressionMatch match = pattern.match(key);
        if (!match.hasMatch())
            continue;
        const QString type = match.captured(1);
        const QString id = match.captured(2);
        QVariantMap item = kept.value(key).toMap();
        if (item.isEmpty()) {
            // Starred on another computer: drawn from its key, its card where Stock keeps them.
            const QString folder = folderForType(type);
            if (folder == QLatin1String("?"))
                continue;
            QString title = id;
            title.replace(QLatin1Char('-'), QLatin1Char(' ')).replace(QLatin1Char('_'), QLatin1Char(' '));
            if (!title.isEmpty())
                title[0] = title.at(0).toUpper();
            item = QVariantMap{
                {QStringLiteral("id"), QStringLiteral("flip:") + type + QLatin1Char(':') + id},
                {QStringLiteral("type"), type},
                {QStringLiteral("delivery"), group == QLatin1String("voices") ? QStringLiteral("effect-preset")
                                                                              : deliveryForType(type)},
                {QStringLiteral("provider"), QStringLiteral("flip")},
                {QStringLiteral("title"), title},
                {QStringLiteral("thumb_url"), QStringLiteral("https://api.getflipstudio.com/plantillas/")
                                                  + (folder.isEmpty() ? QString() : folder + QLatin1Char('/'))
                                                  + QString::fromUtf8(QUrl::toPercentEncoding(id))
                                                  + QStringLiteral("/thumbnail.png")},
            };
        }
        if (!types.isEmpty() && !types.contains(item.value(QStringLiteral("type")).toString()))
            continue;
        out.append(item);
    }
    return out;
}

void MarketClient::removeFromLibrary(const QString &itemId)
{
    if (!configured() || !authenticated() || itemId.isEmpty())
        return;
    for (int i = m_accountLibrary.size() - 1; i >= 0; --i) {
        if (m_accountLibrary.at(i).toMap().value(QStringLiteral("id")).toString() == itemId)
            m_accountLibrary.removeAt(i);
    }
    emit libraryChanged();
    QNetworkRequest request(apiUrl(QStringLiteral("/library/") + QString::fromLatin1(QUrl::toPercentEncoding(itemId))));
    request.setRawHeader("Accept", "application/json");
    request.setTransferTimeout(kApiTimeoutMs);
    sign(&request, "DELETE", {});
    QNetworkReply *reply = m_network->deleteResource(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        refreshLibrary();
    });
}

bool MarketClient::authenticated() const
{
    return m_account ? m_account->signedIn() : !m_accessToken.isEmpty();
}

QString MarketClient::accountName() const
{
    return m_account ? m_account->name() : m_accountName;
}

// A request refused for an expired session: refresh the account token once and run `retry`.
// Returns false when there is nothing to retry with, so the caller shows the error.
bool MarketClient::retryAfterAuth(const QString &code, const std::function<void()> &retry)
{
    if (code != QLatin1String("auth_required") || !m_account || !m_account->signedIn()
        || m_authRetrying)
        return false;
    m_authRetrying = true;
    m_account->refresh([this, retry](bool ok) {
        if (ok)
            retry();
        m_authRetrying = false;
    });
    return true;
}

// DRIFT_MARKET_API_URL in the environment points the client at another service — a local
// fake in tests, a staging deployment — without a rebuild. The compiled-in key still signs.
QString MarketClient::apiBase()
{
    const QString override = qEnvironmentVariable("DRIFT_MARKET_API_URL");
    return override.isEmpty() ? drift::market::kApiUrl : override;
}

bool MarketClient::configured() const
{
    return !apiBase().isEmpty() && (!drift::market::kClientKey.isEmpty()
                                    || !qEnvironmentVariable("DRIFT_MARKET_API_URL").isEmpty());
}

QVariantList MarketClient::providers() const
{
    return activeType().value(QStringLiteral("providers")).toList();
}

QVariantList MarketClient::filters() const
{
    return activeProvider().value(QStringLiteral("filters")).toList();
}

bool MarketClient::hasCapability(const QString &name) const
{
    const QVariantList caps = activeProvider().value(QStringLiteral("capabilities")).toList();
    for (const QVariant &value : caps) {
        if (value.toString() == name)
            return true;
    }
    return false;
}

bool MarketClient::canSearch() const
{
    if (searchingAll())
        return canSearchAll();
    const QVariantList caps = activeProvider().value(QStringLiteral("capabilities")).toList();
    // Older catalogs omit capabilities; treat that as a normal searchable source.
    if (caps.isEmpty())
        return true;
    return hasCapability(QStringLiteral("search")) || hasCapability(QStringLiteral("featured"));
}

bool MarketClient::canResolve() const
{
    if (!searchingAll())
        return hasCapability(QStringLiteral("resolve"));
    for (const QVariant &row : providers()) {
        if (row.toMap().value(QStringLiteral("capabilities")).toList().contains(QStringLiteral("resolve")))
            return true;
    }
    return false;
}

QStringList MarketClient::allProviderIds() const
{
    QStringList ids;
    for (const QVariant &row : providers()) {
        const QVariantMap p = row.toMap();
        const QVariantList caps = p.value(QStringLiteral("capabilities")).toList();
        const bool searchable = caps.isEmpty() || caps.contains(QStringLiteral("search"))
            || caps.contains(QStringLiteral("featured"));
        // The catalog omits quota for an unlimited source.
        if (searchable && !p.contains(QStringLiteral("quota")))
            ids.append(p.value(QStringLiteral("id")).toString());
    }
    return ids;
}

bool MarketClient::hasMore() const
{
    if (!searchingAll())
        return !m_nextCursor.isEmpty();
    for (const QString &cursor : m_fanoutCursors) {
        if (!cursor.isEmpty())
            return true;
    }
    return false;
}

void MarketClient::setLastDownloadDir(const QUrl &dir)
{
    if (dir == m_lastDownloadDir)
        return;
    m_lastDownloadDir = dir;
    QSettings().setValue(settingsKey("lastDownloadDir"), dir);
    emit lastDownloadDirChanged();
}

void MarketClient::abortInFlightSearch()
{
    // abort() emits finished() synchronously, and that handler clears m_searchReply — so
    // touching the member again after the call dereferenced a null QPointer and took the
    // whole app down. Switching type mid-search did exactly that, because setActiveTypeId
    // lands here through setActiveProviderId. Detach first, then work from the local.
    // A resolve in progress is a job on the server; stop chasing it before dropping the reply.
    if (m_resolvePollTimer)
        m_resolvePollTimer->stop();
    m_resolveJobId.clear();

    ++m_fanoutGeneration;
    const QList<QPointer<QNetworkReply>> fanout = m_fanoutReplies;
    m_fanoutReplies.clear();
    for (const QPointer<QNetworkReply> &r : fanout) {
        if (!r)
            continue;
        r->setProperty("driftAborted", true);
        r->abort();
    }

    const QPointer<QNetworkReply> reply = m_searchReply;
    m_searchReply.clear();
    if (!reply)
        return;
    // A transfer timeout is also delivered as OperationCanceledError, so the finished
    // handler cannot tell a timeout from a cancellation by error code alone — and it used
    // to treat both as ours and return silently, which left a timed-out search showing no
    // results and no reason. Mark the ones we really do cancel.
    reply->setProperty("driftAborted", true);
    reply->abort();
    if (reply)
        reply->deleteLater();
}

void MarketClient::cancelSearch()
{
    // Between resolve poll ticks there is a job but no reply, and Cancel has to work then
    // too — that gap is most of the wait on a slow extraction.
    if (!m_searchReply && m_resolveJobId.isEmpty() && m_fanoutReplies.isEmpty())
        return;
    abortInFlightSearch();
    // The finished handler normally clears this, but it does not run when the reply was
    // already gone, and a spinner left turning is worse than a redundant assignment.
    setSearching(false);
    setSearchError({});
}

void MarketClient::setActiveTypeId(const QString &id)
{
    if (id == m_activeTypeId)
        return;
    m_activeTypeId = id;
    const QVariantList list = providers();
    QString providerId;
    if (canSearchAll())
        providerId = QStringLiteral("*");
    else if (!list.isEmpty())
        providerId = list.first().toMap().value(QStringLiteral("id")).toString();
    emit activeTypeIdChanged();
    emit providersChanged();
    // Photos and videos both default to "*" (all sources), so the provider id often does not
    // change with the type. Without clearing it, setActiveProviderId took its "unchanged" early
    // return: the previous type's search kept running and landing, its results stayed on
    // screen, and no search for the new type started.
    m_activeProviderId.clear();
    setActiveProviderId(providerId);
}

void MarketClient::setActiveProviderId(const QString &id)
{
    if (id == m_activeProviderId && !id.isEmpty()) {
        emit providersChanged();
        const QVariantMap q = activeProvider().value(QStringLiteral("quota")).toMap();
        if (q != m_quota) {
            m_quota = q;
            emit quotaChanged();
        }
        return;
    }
    m_activeProviderId = id;
    abortInFlightSearch();
    m_items.clear();
    m_itemIndex.clear();
    m_nextCursor.clear();
    m_fanoutCursors.clear();
    setSearchError({});
    emit activeProviderIdChanged();
    emit providersChanged();
    emit itemsChanged();
    const QVariantMap q = activeProvider().value(QStringLiteral("quota")).toMap();
    if (q != m_quota) {
        m_quota = q;
        emit quotaChanged();
    }
}

void MarketClient::refreshCatalog()
{
    if (!configured()) {
        setCatalogError(tr("Marketplace is not available in this build."));
        return;
    }
    setCatalogLoading(true);
    setCatalogError({});
    QNetworkReply *reply = get(apiUrl(QStringLiteral("/catalog")));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        setCatalogLoading(false);
        if (reply->error() != QNetworkReply::NoError) {
            QString code;
            QString reason;
            bool retryable = true;
            const QString message =
                parseProblem(reply->readAll(),
                             reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(),
                             &code, &reason, &retryable, int(reply->error()));
            if (retryAfterAuth(code, [this] { refreshCatalog(); }))
                return;
            setCatalogError(message, retryable);
            return;
        }
        const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
        applyCatalog(root.value(QStringLiteral("types")).toArray());
    });
}

void MarketClient::search(const QString &query, const QVariantMap &filterValues)
{
    m_query = query;
    m_filterValues = filterValues;
    m_nextCursor.clear();
    startSearch(false);
}

void MarketClient::resolveUrl(const QString &url)
{
    if (!configured()) {
        setSearchError(tr("Marketplace is not available in this build."));
        return;
    }
    const QString trimmed = url.trimmed();
    if (trimmed.isEmpty())
        return;

    abortInFlightSearch();
    m_nextCursor.clear();

    QJsonObject body;
    body.insert(QStringLiteral("url"), trimmed);
    if (!m_activeTypeId.isEmpty())
        body.insert(QStringLiteral("type"), m_activeTypeId);

    setSearching(true);
    setSearchError({});
    QNetworkReply *reply =
        post(apiUrl(QStringLiteral("/resolve")), QJsonDocument(body).toJson(QJsonDocument::Compact));
    m_searchReply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (m_searchReply == reply)
            m_searchReply.clear();
        if (reply->property("driftAborted").toBool()) {
            setSearching(false);
            return;
        }
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray payload = reply->readAll();
        // Fast failures stay on the POST: a link nobody owns, or one whose provider is
        // switched off. Those are answered here and never become a job.
        if (reply->error() != QNetworkReply::NoError) {
            setSearching(false);
            QString code;
            QString reason;
            bool retryable = true;
            const QString message =
                parseProblem(payload, status, &code, &reason, &retryable, int(reply->error()));
            setSearchError(message, retryable, code);
            m_items.clear();
            m_itemIndex.clear();
            emit itemsChanged();
            return;
        }
        const QJsonObject job = QJsonDocument::fromJson(payload).object();
        m_resolveJobId = job.value(QStringLiteral("id")).toString();
        if (m_resolveJobId.isEmpty()) {
            setSearching(false);
            setSearchError(fallbackMessageForCode(QStringLiteral("not_found")), false,
                           QStringLiteral("not_found"));
            return;
        }
        // Extraction may already be done by the time the POST returns.
        if (job.value(QStringLiteral("status")).toString() == QLatin1String("ready")) {
            m_resolveJobId.clear();
            setSearching(false);
            applyResolvedItem(job.value(QStringLiteral("item")).toObject());
            return;
        }
        m_resolvePollTimer->start();
    });
}

void MarketClient::finishResolveFailure(const QJsonObject &problem)
{
    const QString code = problem.value(QStringLiteral("code")).toString();
    const QString reason = problem.value(QStringLiteral("reason")).toString();
    const QString detail = problem.value(QStringLiteral("detail")).toString().trimmed();
    setSearchError(detail.isEmpty() ? fallbackMessageForCode(code) : detail,
                   isRetryable(code, reason), code);
    m_items.clear();
    m_itemIndex.clear();
    emit itemsChanged();
}

void MarketClient::pollResolve()
{
    if (m_resolveJobId.isEmpty()) {
        m_resolvePollTimer->stop();
        return;
    }
    // One request in flight at a time; a slow answer must not stack up behind the tick.
    if (m_searchReply)
        return;

    QNetworkReply *reply = get(apiUrl(QStringLiteral("/resolve/") + m_resolveJobId));
    m_searchReply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (m_searchReply == reply)
            m_searchReply.clear();
        // Cancelling or switching provider aborts the poll; the job is then not ours.
        if (reply->property("driftAborted").toBool())
            return;
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray payload = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            m_resolvePollTimer->stop();
            m_resolveJobId.clear();
            setSearching(false);
            QString code;
            QString reason;
            bool retryable = true;
            const QString message =
                parseProblem(payload, status, &code, &reason, &retryable, int(reply->error()));
            setSearchError(message, retryable, code);
            return;
        }
        const QJsonObject job = QJsonDocument::fromJson(payload).object();
        const QString state = job.value(QStringLiteral("status")).toString();
        if (state == QLatin1String("ready")) {
            m_resolvePollTimer->stop();
            m_resolveJobId.clear();
            setSearching(false);
            applyResolvedItem(job.value(QStringLiteral("item")).toObject());
            return;
        }
        if (state == QLatin1String("failed")) {
            m_resolvePollTimer->stop();
            m_resolveJobId.clear();
            setSearching(false);
            // The job carries the same Problem shape the HTTP errors use, so a source that
            // timed out during extraction reads as a reason rather than a bare failure.
            finishResolveFailure(job.value(QStringLiteral("error")).toObject());
            return;
        }
    });
}

void MarketClient::loadMore()
{
    if (m_searching || !hasMore())
        return;
    startSearch(true);
}

void MarketClient::download(const QString &itemId, const QString &variantId,
                            const QUrl &destinationDir, const QString &title,
                            const QString &mediaKind)
{
    if (!configured() || itemId.isEmpty())
        return;
    // A finished job for the same item is history, not a conflict: replace it so the item
    // can be fetched again. One still running is a genuine duplicate.
    if (const auto existing = m_jobs.value(itemId)) {
        if (!jobIsFinished(*existing) )
            return;
        m_jobs.remove(itemId);
        m_jobOrder.removeAll(itemId);
    }

    auto job = std::make_shared<Job>();
    job->itemId = itemId;
    job->title = title;
    job->mediaKind = mediaKind;
    {
        QVariantMap item = itemById(itemId);
        if (item.isEmpty()) {
            // An item from the account's library, which the grid may not be showing.
            for (const QVariant &row : std::as_const(m_accountLibrary)) {
                if (row.toMap().value(QStringLiteral("id")).toString() == itemId) {
                    item = row.toMap();
                    break;
                }
            }
        }
        if (item.isEmpty()) {
            // "flip:<type>:<id>": the type is in the id.
            const QStringList parts = itemId.split(QLatin1Char(':'));
            if (parts.size() == 3 && parts.first() == QLatin1String("flip"))
                item.insert(QStringLiteral("type"), parts.at(1));
        }
        job->delivery = deliveryForItem(item);
    }
    job->variantId = variantId;
    // Anything that is not a local folder falls back to the app data area rather than
    // being pasted into a filesystem path it is not.
    job->destinationDir = destinationDir.isLocalFile() ? destinationDir.toLocalFile() : QString();
    job->status = QStringLiteral("waiting");
    job->phase = tr("Waiting…");
    job->startedAt = QDateTime::currentDateTime();
    m_jobs.insert(itemId, job);
    m_jobOrder.append(itemId);
    emit downloadStarted(itemId);
    bumpDownloads();
    emit downloadProgress(itemId, 0, job->phase);
    pumpDownloadQueue();
}

void MarketClient::pumpDownloadQueue()
{
    int running = 0;
    for (const auto &job : m_jobs) {
        if (job && jobIsRunning(*job))
            ++running;
    }
    // Oldest first, so the queue drains in the order the user asked for.
    for (const QString &itemId : std::as_const(m_jobOrder)) {
        if (running >= kMaxConcurrentDownloads)
            return;
        const auto job = m_jobs.value(itemId);
        if (!job || job->status != QLatin1String("waiting") || job->cancelled)
            continue;
        beginJob(job);
        ++running;
    }
}

void MarketClient::beginJob(const std::shared_ptr<Job> &job)
{
    const QString itemId = job->itemId;
    const QString variantId = job->variantId;
    job->status = QStringLiteral("queued");
    job->phase = tr("Starting…");
    bumpDownloads();
    emit downloadProgress(itemId, 0, job->phase);

    QJsonObject body;
    body.insert(QStringLiteral("item_id"), itemId);
    if (!variantId.isEmpty())
        body.insert(QStringLiteral("variant_id"), variantId);

    QNetworkReply *reply = post(apiUrl(QStringLiteral("/downloads")),
                                QJsonDocument(body).toJson(QJsonDocument::Compact));
    job->reply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, itemId, reply] {
        reply->deleteLater();
        const auto job = m_jobs.value(itemId);
        if (!job || job->cancelled)
            return;
        job->reply.clear();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray payload = reply->readAll();
        if (reply->error() != QNetworkReply::NoError && status != 201) {
            QString code;
            failJob(itemId, code,
                    parseProblem(payload, status, &code, nullptr, nullptr, int(reply->error())));
            return;
        }
        const QJsonObject obj = QJsonDocument::fromJson(payload).object();
        job->jobId = obj.value(QStringLiteral("id")).toString();
        job->status = obj.value(QStringLiteral("status")).toString(QStringLiteral("queued"));
        job->progress = obj.value(QStringLiteral("progress")).toDouble();
        if (job->status == QLatin1String("ready")) {
            finishJobFile(job.get(), obj.value(QStringLiteral("file")).toObject(),
                          obj.value(QStringLiteral("attribution")).toString());
            return;
        }
        if (job->status == QLatin1String("failed")) {
            const QJsonObject err = obj.value(QStringLiteral("error")).toObject();
            const QString code = err.value(QStringLiteral("code")).toString();
            const QString detail = err.value(QStringLiteral("detail")).toString().trimmed();
            failJob(itemId, code, detail.isEmpty() ? fallbackMessageForCode(code) : detail);
            return;
        }
        job->phase = tr("Preparing…");
        bumpDownloads();
        if (!m_pollTimer->isActive())
            m_pollTimer->start();
    });
}

void MarketClient::cancelDownload(const QString &itemId)
{
    const auto job = m_jobs.value(itemId);
    if (!job)
        return;
    job->cancelled = true;
    job->status = QStringLiteral("cancelled");
    job->phase = tr("Cancelled");
    job->finishedAt = QDateTime::currentDateTime();
    job->speedBytesPerSec = 0;
    if (job->reply)
        job->reply->abort();
    bumpDownloads();
    pumpDownloadQueue();
}

int MarketClient::maxConcurrentDownloads() const
{
    return kMaxConcurrentDownloads;
}

int MarketClient::activeDownloadCount() const
{
    int n = 0;
    for (const auto &job : m_jobs) {
        // Waiting counts: from the user's side it is a download they asked for and have
        // not got yet, and a badge that ignored the queue would undercount.
        if (job && !jobIsFinished(*job))
            ++n;
    }
    return n;
}

QVariantMap MarketClient::jobToMap(const Job &job) const
{
    // What the Downloads window says under a finished item: where it went. Installed kinds
    // (effects, transitions, LUTs…) and templates end with that place as their phase; plain
    // media leave it empty and the window says "in the media bin".
    const bool installedSomewhere = job.status == QLatin1String("done")
                                    && (isInstalledDelivery(job.delivery)
                                        || job.delivery == QLatin1String("scene-template"));
    return QVariantMap{
        {QStringLiteral("doneDetail"), installedSomewhere ? job.phase : QString()},
        {QStringLiteral("itemId"), job.itemId},
        {QStringLiteral("title"), job.title.isEmpty() ? job.itemId : job.title},
        {QStringLiteral("mediaKind"), job.mediaKind},
        {QStringLiteral("status"), job.status},
        {QStringLiteral("phase"), job.phase},
        {QStringLiteral("progress"), job.progress},
        {QStringLiteral("bytesReceived"), job.bytesReceived},
        {QStringLiteral("bytesTotal"), job.bytesTotal},
        {QStringLiteral("speed"), job.speedBytesPerSec},
        {QStringLiteral("filePath"), job.filePath},
        {QStringLiteral("assetId"), job.assetId},
        {QStringLiteral("installedId"), job.installedId},
        {QStringLiteral("destinationDir"), job.destinationDir},
        {QStringLiteral("errorCode"), job.errorCode},
        {QStringLiteral("errorMessage"), job.errorMessage},
        {QStringLiteral("startedAt"), job.startedAt},
        {QStringLiteral("finishedAt"), job.finishedAt},
        {QStringLiteral("running"), jobIsRunning(job)},
        {QStringLiteral("finished"), jobIsFinished(job)},
        // No reason is kept per job, so this is the code-level answer; isRetryable falls
        // back to exactly that when a reason is absent.
        {QStringLiteral("retryable"), job.status == QLatin1String("failed")
                                      && isRetryable(job.errorCode, QString())},
    };
}

QVariantList MarketClient::downloads() const
{
    QVariantList out;
    out.reserve(m_jobOrder.size());
    for (const QString &itemId : m_jobOrder) {
        if (const auto job = m_jobs.value(itemId))
            out.append(jobToMap(*job));
    }
    return out;
}

void MarketClient::clearFinishedDownloads()
{
    QStringList kept;
    for (const QString &itemId : std::as_const(m_jobOrder)) {
        const auto job = m_jobs.value(itemId);
        if (job && jobIsFinished(*job)) {
            m_jobs.remove(itemId);
            continue;
        }
        kept.append(itemId);
    }
    if (kept.size() == m_jobOrder.size())
        return;
    m_jobOrder = kept;
    bumpDownloads();
}

void MarketClient::retryDownload(const QString &itemId)
{
    const auto job = m_jobs.value(itemId);
    if (!job || !jobIsFinished(*job))
        return;
    // Reuses the row rather than appending a second one for the same item, so a flaky
    // source retried three times does not read as three separate downloads.
    job->cancelled = false;
    job->jobId.clear();
    job->errorCode.clear();
    job->errorMessage.clear();
    job->progress = 0;
    job->bytesReceived = 0;
    job->bytesTotal = 0;
    job->speedBytesPerSec = 0;
    job->sampleClock.invalidate();
    job->finishedAt = QDateTime();
    job->startedAt = QDateTime::currentDateTime();
    job->status = QStringLiteral("waiting");
    job->phase = tr("Waiting…");
    bumpDownloads();
    pumpDownloadQueue();
}

QVariantMap MarketClient::downloadInfo(const QString &itemId) const
{
    const auto job = m_jobs.value(itemId);
    if (!job)
        return {};
    return QVariantMap{
        {QStringLiteral("status"), job->status},
        {QStringLiteral("progress"), job->progress},
        {QStringLiteral("phase"), job->phase},
        {QStringLiteral("errorCode"), job->errorCode},
        {QStringLiteral("errorMessage"), job->errorMessage},
        {QStringLiteral("delivery"), job->delivery},
        {QStringLiteral("filePath"), job->filePath},
        {QStringLiteral("assetId"), job->assetId},
        {QStringLiteral("installedId"), job->installedId},
    };
}

QVariantMap MarketClient::itemById(const QString &itemId) const
{
    const int at = m_itemIndex.value(itemId, -1);
    if (at >= 0 && at < m_items.size())
        return m_items.at(at).toMap();
    if (m_homeItems.contains(itemId))
        return m_homeItems.value(itemId);
    for (const QVariant &row : m_textTrends) {
        if (row.toMap().value(QStringLiteral("id")).toString() == itemId)
            return row.toMap();
    }
    for (const QVariant &row : m_effectTrends) {
        if (row.toMap().value(QStringLiteral("id")).toString() == itemId)
            return row.toMap();
    }
    // The panels' Stock lists, and the starred cards of their Favoritos.
    for (const PanelList &list : m_panelLists) {
        for (const QVariant &row : list.items) {
            if (row.toMap().value(QStringLiteral("id")).toString() == itemId)
                return row.toMap();
        }
    }
    const QString key = stockFavoriteKey(itemId);
    if (!key.isEmpty()) {
        const QVariantList kept = stockFavoriteItems({key});
        if (!kept.isEmpty())
            return kept.first().toMap();
    }
    return m_rememberedItems.value(itemId);
}

void MarketClient::rememberItems(const QVariantList &items)
{
    // A few searches' worth: an agent downloads what it just found, not what it found an hour ago.
    if (m_rememberedItems.size() > 600)
        m_rememberedItems.clear();
    for (const QVariant &row : items) {
        const QVariantMap item = row.toMap();
        const QString id = item.value(QStringLiteral("id")).toString();
        if (!id.isEmpty())
            m_rememberedItems.insert(id, item);
    }
}

QString MarketClient::deliveryForItem(const QVariantMap &item) const
{
    const QString own = item.value(QStringLiteral("delivery")).toString();
    if (!own.isEmpty())
        return own;
    const QString type = item.value(QStringLiteral("type")).toString();
    if (type == QLatin1String("template"))
        return QStringLiteral("scene-template");
    for (const QVariant &row : m_types) {
        const QVariantMap map = row.toMap();
        if (map.value(QStringLiteral("id")).toString() == type) {
            const QString delivery = map.value(QStringLiteral("delivery")).toString();
            return delivery.isEmpty() || delivery == QLatin1String("mixed") ? QStringLiteral("media") : delivery;
        }
    }
    return QStringLiteral("media");
}

QString MarketClient::compactCount(qint64 n) const
{
    const QLocale locale;
    if (n < 1000)
        return locale.toString(n);
    const bool millions = n >= 1000000;
    const double value = double(n) / (millions ? 1000000.0 : 1000.0);
    // One decimal below 10 ("1,2 k"), none above ("12 k"); never a trailing ",0".
    QString number = locale.toString(value, 'f', value < 10.0 ? 1 : 0);
    const QString zero = QString(locale.decimalPoint()) + locale.zeroDigit();
    if (number.endsWith(zero))
        number.chop(zero.size());
    return number + (millions ? QStringLiteral(" M") : QStringLiteral(" k"));
}

QUrl MarketClient::accountUrl(const QString &path) const
{
    QString base = apiBase();
    while (base.endsWith(QLatin1Char('/')))
        base.chop(1);
    if (base.endsWith(QLatin1String("/market")))
        base.chop(int(qstrlen("/market")));
    return QUrl(base + QStringLiteral("/me") + path);
}

QNetworkReply *MarketClient::sendJson(const QByteArray &verb, const QUrl &url, const QByteArray &body)
{
    QNetworkRequest request(url);
    request.setRawHeader("Accept", "application/json");
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("Accept-Language", QLocale().bcp47Name().toUtf8());
    request.setTransferTimeout(kApiTimeoutMs);
    sign(&request, verb, body);
    if (verb == "POST")
        return m_network->post(request, body);
    if (verb == "PUT")
        return m_network->put(request, body);
    return m_network->sendCustomRequest(request, verb, body);
}

void MarketClient::refreshHome()
{
    if (!configured() || !authenticated() || m_homeLoading)
        return;
    m_homeLoading = true;
    emit homeChanged();
    QNetworkReply *reply = get(apiUrl(QStringLiteral("/home")));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        m_homeLoading = false;
        if (reply->error() != QNetworkReply::NoError) {
            QString code;
            parseProblem(reply->readAll(), reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(),
                         &code, nullptr, nullptr, int(reply->error()));
            emit homeChanged();
            retryAfterAuth(code, [this] { refreshHome(); });
            return; // the home is a convenience: keep what was shown
        }
        QVariantList shelves;
        const QJsonArray rows = QJsonDocument::fromJson(reply->readAll()).object().value(QStringLiteral("shelves")).toArray();
        for (const QJsonValue &value : rows) {
            QVariantMap shelf = objectToMap(value.toObject());
            const QVariantList items = shelf.value(QStringLiteral("items")).toList();
            if (items.isEmpty())
                continue;
            for (const QVariant &item : items) {
                const QVariantMap map = item.toMap();
                const QString id = map.value(QStringLiteral("id")).toString();
                if (!id.isEmpty())
                    m_homeItems.insert(id, map);
            }
            shelves.append(shelf);
        }
        m_home = shelves;
        emit homeChanged();
    });
}

void MarketClient::checkNews()
{
    if (!configured() || !m_consented)
        return;
    QSettings settings;
    QString since = settings.value(settingsKey("newsSeenAt")).toString();
    if (since.isEmpty()) {
        // First run: what came out this past week is news to this person too.
        since = QDateTime::currentDateTimeUtc().addDays(-7).toString(Qt::ISODate);
        settings.setValue(settingsKey("newsSeenAt"), since);
    }
    QUrl url = apiUrl(QStringLiteral("/news"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("since"), since);
    url.setQuery(query);
    QNetworkReply *reply = get(url);
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError)
            return;
        const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
        m_newsCheckedAt = root.value(QStringLiteral("now")).toString();
        QVariantList types;
        QStringList parts;
        int total = 0;
        for (const QJsonValue &value : root.value(QStringLiteral("types")).toArray()) {
            const QJsonObject row = value.toObject();
            const int count = row.value(QStringLiteral("count")).toInt();
            if (count <= 0)
                continue;
            total += count;
            types.append(objectToMap(row));
            parts.append(tr("%1 new: %2").arg(row.value(QStringLiteral("label")).toString()).arg(count));
        }
        m_news = types;
        m_newsCount = total;
        m_newsSummary = parts.join(QStringLiteral(" · "));
        emit newsChanged();
    });
}

void MarketClient::markNewsSeen()
{
    const QString now = m_newsCheckedAt.isEmpty() ? QDateTime::currentDateTimeUtc().toString(Qt::ISODate)
                                                  : m_newsCheckedAt;
    QSettings().setValue(settingsKey("newsSeenAt"), now);
    if (m_newsCount == 0 && m_news.isEmpty())
        return;
    m_newsCount = 0;
    m_news.clear();
    m_newsSummary.clear();
    emit newsChanged();
}

void MarketClient::refreshRequests(const QString &sort)
{
    if (!configured() || !authenticated())
        return;
    m_requestsSort = sort == QLatin1String("new") ? QStringLiteral("new") : QStringLiteral("top");
    m_requestsLoading = true;
    emit requestsChanged();
    QUrl url = apiUrl(QStringLiteral("/requests"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("sort"), m_requestsSort);
    url.setQuery(query);
    QNetworkReply *reply = get(url);
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        m_requestsLoading = false;
        if (reply->error() != QNetworkReply::NoError) {
            QString code;
            parseProblem(reply->readAll(), reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(),
                         &code, nullptr, nullptr, int(reply->error()));
            emit requestsChanged();
            retryAfterAuth(code, [this] { refreshRequests(m_requestsSort); });
            return;
        }
        QVariantList rows;
        for (const QJsonValue &value : QJsonDocument::fromJson(reply->readAll()).object().value(QStringLiteral("requests")).toArray())
            rows.append(objectToMap(value.toObject()));
        m_requests = rows;
        emit requestsChanged();
    });
}

void MarketClient::submitRequest(const QString &text, const QString &type)
{
    const QString trimmed = text.simplified();
    if (!configured() || !authenticated()) {
        emit requestSubmitted(false, tr("Sign in to ask for a template."));
        return;
    }
    if (trimmed.size() < 3) {
        emit requestSubmitted(false, tr("Tell us a little more about what you need."));
        return;
    }
    const QJsonObject body{{QStringLiteral("text"), trimmed.left(300)},
                           {QStringLiteral("type"), type.isEmpty() ? QStringLiteral("template") : type}};
    QNetworkReply *reply = post(apiUrl(QStringLiteral("/requests")), QJsonDocument(body).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            QString code;
            const QString message =
                parseProblem(reply->readAll(), reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(),
                             &code, nullptr, nullptr, int(reply->error()));
            emit requestSubmitted(false, message);
            return;
        }
        emit requestSubmitted(true, tr("Thanks! Others can vote for your idea now."));
        refreshRequests(QStringLiteral("new"));
    });
}

void MarketClient::voteRequest(const QString &requestId)
{
    if (!configured() || !authenticated() || requestId.isEmpty())
        return;
    // Shown at once; the reply puts the real count in.
    for (QVariant &row : m_requests) {
        QVariantMap map = row.toMap();
        if (map.value(QStringLiteral("id")).toString() != requestId)
            continue;
        const bool voted = !map.value(QStringLiteral("voted")).toBool();
        map.insert(QStringLiteral("voted"), voted);
        map.insert(QStringLiteral("votes"), qMax(0, map.value(QStringLiteral("votes")).toInt() + (voted ? 1 : -1)));
        row = map;
    }
    emit requestsChanged();
    QNetworkReply *reply = post(apiUrl(QStringLiteral("/requests/")
                                       + QString::fromLatin1(QUrl::toPercentEncoding(requestId)) + QStringLiteral("/vote")),
                                QByteArrayLiteral("{}"));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            refreshRequests(m_requestsSort);
            return;
        }
        const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
        const QString id = root.value(QStringLiteral("id")).toString();
        for (QVariant &row : m_requests) {
            QVariantMap map = row.toMap();
            if (map.value(QStringLiteral("id")).toString() != id)
                continue;
            map.insert(QStringLiteral("votes"), root.value(QStringLiteral("votes")).toInt());
            map.insert(QStringLiteral("voted"), root.value(QStringLiteral("voted")).toBool());
            row = map;
        }
        emit requestsChanged();
    });
}

void MarketClient::fetchFavorites()
{
    if (!configured() || !authenticated())
        return;
    QNetworkReply *reply = get(accountUrl(QStringLiteral("/favorites")));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError)
            return; // local favorites keep working; the next sign-in or change tries again
        const QJsonObject root = QJsonDocument::fromJson(reply->readAll()).object();
        emit favoritesFetched(root.value(QStringLiteral("favorites")).toObject().toVariantMap(),
                              QDateTime::fromString(root.value(QStringLiteral("updatedAt")).toString(), Qt::ISODate));
    });
}

void MarketClient::pushFavorites(const QVariantMap &favorites)
{
    m_pendingFavorites = favorites;
    if (configured() && authenticated())
        m_favoritesTimer->start();
}

bool MarketClient::handleIncomingUrl(const QUrl &url)
{
    if (!isAuthCallbackUrl(url))
        return false;
    const QUrlQuery query(url);
    const QString code = query.queryItemValue(QStringLiteral("code"));
    const QString state = query.queryItemValue(QStringLiteral("state"));
    if (code.isEmpty()) {
        emit authFinished(false, tr("Could not connect the marketplace account."));
        return true;
    }
    exchangeCode(code, state);
    return true;
}

void MarketClient::disconnectAccount()
{
    const QString refresh = m_refreshToken;
    clearAuth();
    emit authChanged();
    if (!configured() || refresh.isEmpty())
        return;
    QJsonObject body;
    body.insert(QStringLiteral("refresh_token"), refresh);
    QNetworkReply *reply =
        post(apiUrl(QStringLiteral("/auth/logout")), QJsonDocument(body).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, reply, &QObject::deleteLater);
}

QUrl MarketClient::apiUrl(const QString &path) const
{
    QString base = apiBase();
    while (base.endsWith(QLatin1Char('/')))
        base.chop(1);
    QString rel = path;
    if (!rel.startsWith(QLatin1Char('/')))
        rel.prepend(QLatin1Char('/'));
    return QUrl(base + rel);
}

void MarketClient::sign(QNetworkRequest *request, const QByteArray &method, const QByteArray &body) const
{
    if (m_account) {
        // Flip Studio's service authorizes by account; the HMAC identity is CutWire's and its
        // client id is derived from the machine, which Flip Studio does not send.
        request->setRawHeader("X-Cutwire-App", appHeader().toUtf8());
        request->setRawHeader("X-Cutwire-Distribution", distributionId().toUtf8());
        request->setHeader(QNetworkRequest::UserAgentHeader, appHeader());
        applyAuthHeader(request);
        return;
    }
    const QString timestamp = QString::number(QDateTime::currentSecsSinceEpoch());
    const QString nonce = makeNonce();
    const QString id = clientId();
    const QString target = pathAndQuery(request->url());
    const QString signature =
        signRequest(hmacKeyBytes(), timestamp, nonce, id, method, target, body);
    request->setRawHeader("X-Cutwire-Client", id.toUtf8());
    request->setRawHeader("X-Cutwire-Timestamp", timestamp.toUtf8());
    request->setRawHeader("X-Cutwire-Nonce", nonce.toUtf8());
    request->setRawHeader("X-Cutwire-Signature", signature.toUtf8());
    request->setRawHeader("X-Cutwire-App", appHeader().toUtf8());
    request->setRawHeader("X-Cutwire-Distribution", distributionId().toUtf8());
    request->setHeader(QNetworkRequest::UserAgentHeader, appHeader());
    applyAuthHeader(request);
}

void MarketClient::applyAuthHeader(QNetworkRequest *request) const
{
    const QString token = m_account ? m_account->accessToken() : m_accessToken;
    if (token.isEmpty())
        return;
    request->setRawHeader("Authorization", QByteArray("Bearer ") + token.toUtf8());
}

QNetworkReply *MarketClient::get(const QUrl &url)
{
    QNetworkRequest request(url);
    request.setRawHeader("Accept", "application/json");
    // The service names things (types, templates) in the language of the UI, not the system's.
    request.setRawHeader("Accept-Language", QLocale().bcp47Name().toUtf8());
    request.setTransferTimeout(kApiTimeoutMs);
    sign(&request, "GET", {});
    return m_network->get(request);
}

QNetworkReply *MarketClient::post(const QUrl &url, const QByteArray &body)
{
    QNetworkRequest request(url);
    request.setRawHeader("Accept", "application/json");
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("Accept-Language", QLocale().bcp47Name().toUtf8());
    request.setTransferTimeout(kApiTimeoutMs);
    sign(&request, "POST", body);
    return m_network->post(request, body);
}

void MarketClient::setCatalogLoading(bool loading)
{
    if (m_catalogLoading == loading)
        return;
    m_catalogLoading = loading;
    emit catalogLoadingChanged();
}

void MarketClient::setCatalogError(const QString &error, bool retryable)
{
    if (m_catalogError == error && m_catalogErrorRetryable == retryable)
        return;
    m_catalogError = error;
    m_catalogErrorRetryable = retryable;
    emit catalogErrorChanged();
}

void MarketClient::setSearching(bool searching)
{
    if (m_searching == searching)
        return;
    m_searching = searching;
    emit searchingChanged();
}

void MarketClient::setSearchError(const QString &error, bool retryable, const QString &code)
{
    if (m_searchError == error && m_searchErrorRetryable == retryable && m_searchErrorCode == code)
        return;
    m_searchError = error;
    m_searchErrorRetryable = retryable;
    m_searchErrorCode = code;
    emit searchErrorChanged();
}

void MarketClient::bumpDownloads()
{
    ++m_downloadsRevision;
    emit downloadsRevisionChanged();
}

QVariantMap MarketClient::activeType() const
{
    for (const QVariant &row : m_types) {
        const QVariantMap map = row.toMap();
        if (map.value(QStringLiteral("id")).toString() == m_activeTypeId)
            return map;
    }
    return {};
}

QVariantMap MarketClient::activeProvider() const
{
    for (const QVariant &row : providers()) {
        const QVariantMap map = row.toMap();
        if (map.value(QStringLiteral("id")).toString() == m_activeProviderId)
            return map;
    }
    return {};
}

void MarketClient::applyCatalog(const QJsonArray &types)
{
    QVariantList filtered;
    for (const QJsonValue &value : types) {
        QVariantMap type = objectToMap(value.toObject());
        const QString delivery = type.value(QStringLiteral("delivery")).toString();
        // Scene templates arrive as packages that install into the Templates tab; LUTs, looks,
        // text styles and animations, transitions and shapes are put in place by the editor;
        // "mixed" is the "All" type, whose items each carry their own delivery.
        if (!delivery.isEmpty() && delivery != QLatin1String("media")
            && delivery != QLatin1String("scene-template") && delivery != QLatin1String("mixed")
            && !isInstalledDelivery(delivery))
            continue;
        filtered.append(type);
    }
    m_types = filtered;
    emit catalogChanged();

    QString typeId = m_activeTypeId;
    bool typeOk = false;
    for (const QVariant &row : m_types) {
        if (row.toMap().value(QStringLiteral("id")).toString() == typeId) {
            typeOk = true;
            break;
        }
    }
    if (!typeOk)
        typeId = m_types.isEmpty() ? QString()
                                   : m_types.first().toMap().value(QStringLiteral("id")).toString();
    // Force provider refresh even when the type id is unchanged (catalog reload).
    const QString previousType = m_activeTypeId;
    m_activeTypeId.clear();
    if (previousType != typeId)
        emit activeTypeIdChanged();
    setActiveTypeId(typeId);
}

void MarketClient::applySearchPage(const QJsonObject &page, bool append)
{
    if (page.contains(QStringLiteral("quota"))) {
        m_quota = objectToMap(page.value(QStringLiteral("quota")).toObject());
        emit quotaChanged();
    }
    m_nextCursor = page.value(QStringLiteral("next_cursor")).toString();
    const QJsonArray items = page.value(QStringLiteral("items")).toArray();
    if (!append) {
        m_items.clear();
        m_itemIndex.clear();
    }
    for (const QJsonValue &value : items) {
        const QVariantMap item = objectToMap(value.toObject());
        const QString id = item.value(QStringLiteral("id")).toString();
        if (id.isEmpty())
            continue;
        m_itemIndex.insert(id, m_items.size());
        m_items.append(item);
    }
    emit itemsChanged();
}

void MarketClient::applyResolvedItem(const QJsonObject &item)
{
    const QVariantMap map = objectToMap(item);
    m_items.clear();
    m_itemIndex.clear();
    m_nextCursor.clear();
    const QString id = map.value(QStringLiteral("id")).toString();
    if (!id.isEmpty()) {
        m_itemIndex.insert(id, 0);
        m_items.append(map);
    }
    emit itemsChanged();

    const QString provider = map.value(QStringLiteral("provider")).toString();
    if (provider.isEmpty() || provider == m_activeProviderId)
        return;
    bool known = false;
    for (const QVariant &row : providers()) {
        if (row.toMap().value(QStringLiteral("id")).toString() == provider) {
            known = true;
            break;
        }
    }
    if (!known)
        return;
    m_activeProviderId = provider;
    emit activeProviderIdChanged();
    emit providersChanged();
    const QVariantMap q = activeProvider().value(QStringLiteral("quota")).toMap();
    if (q != m_quota) {
        m_quota = q;
        emit quotaChanged();
    }
}

void MarketClient::startSearch(bool append)
{
    if (!configured()) {
        setSearchError(tr("Marketplace is not available in this build."));
        return;
    }
    if (!canSearch())
        return;
    if (m_activeTypeId.isEmpty() || m_activeProviderId.isEmpty()) {
        setSearchError(tr("Nothing is available from the marketplace right now."));
        return;
    }
    // Each search has its number: a reply that is not the latest one's (aborted, or answering an earlier search that
    // finished late) must not say the search is over, or a caller waiting on searching() reads the old items (0.37
    // reels: an agent's second Pexels search returned the panel's empty-query results).
    const int generation = ++m_searchGeneration;
    if (searchingAll()) {
        startFanoutSearch(append);
        return;
    }
    abortInFlightSearch();

    QUrl url = apiUrl(QStringLiteral("/search"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("type"), m_activeTypeId);
    query.addQueryItem(QStringLiteral("provider"), m_activeProviderId);
    if (!m_query.trimmed().isEmpty())
        query.addQueryItem(QStringLiteral("q"), m_query.trimmed());
    query.addQueryItem(QStringLiteral("limit"), QString::number(kSearchLimit));
    if (append && !m_nextCursor.isEmpty())
        query.addQueryItem(QStringLiteral("cursor"), m_nextCursor);
    for (auto it = m_filterValues.cbegin(); it != m_filterValues.cend(); ++it) {
        const QString value = it.value().toString();
        if (value.isEmpty())
            continue;
        query.addQueryItem(it.key(), value);
    }
    url.setQuery(query);

    setSearching(true);
    setSearchError({});
    QNetworkReply *reply = get(url);
    m_searchReply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, reply, append, generation] {
        reply->deleteLater();
        if (m_searchReply == reply)
            m_searchReply.clear();
        if (generation != m_searchGeneration || reply->property("driftAborted").toBool()) {
            if (generation == m_searchGeneration)
                setSearching(false);
            return;
        }
        setSearching(false);
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray payload = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            QString code;
            QString reason;
            bool retryable = true;
            const QString message =
                parseProblem(payload, status, &code, &reason, &retryable, int(reply->error()));
            if (retryAfterAuth(code, [this, append] { startSearch(append); }))
                return;
            m_searchDoneGeneration = generation;
            setSearchError(message, retryable, code);
            return;
        }
        m_searchDoneGeneration = generation;
        applySearchPage(QJsonDocument::fromJson(payload).object(), append);
    });
}

void MarketClient::startFanoutSearch(bool append)
{
    abortInFlightSearch();
    QStringList ids;
    for (const QString &id : allProviderIds()) {
        if (!append || !m_fanoutCursors.value(id).isEmpty())
            ids.append(id);
    }
    if (ids.isEmpty())
        return;

    struct Fanout
    {
        int remaining = 0;
        QHash<QString, QJsonArray> pages;
        QString firstError;
        bool firstRetryable = true;
        QString firstCode;
    };
    auto state = std::make_shared<Fanout>();
    state->remaining = int(ids.size());
    const int generation = m_fanoutGeneration;
    // Enough per source that the merged page is about one ordinary page long.
    const int perSource = std::max(12, int(std::ceil(double(kSearchLimit) / ids.size())));

    setSearching(true);
    setSearchError({});
    for (const QString &providerId : ids) {
        QUrl url = apiUrl(QStringLiteral("/search"));
        QUrlQuery query;
        query.addQueryItem(QStringLiteral("type"), m_activeTypeId);
        query.addQueryItem(QStringLiteral("provider"), providerId);
        if (!m_query.trimmed().isEmpty())
            query.addQueryItem(QStringLiteral("q"), m_query.trimmed());
        query.addQueryItem(QStringLiteral("limit"), QString::number(perSource));
        if (append)
            query.addQueryItem(QStringLiteral("cursor"), m_fanoutCursors.value(providerId));
        url.setQuery(query);

        QNetworkReply *reply = get(url);
        m_fanoutReplies.append(reply);
        connect(reply, &QNetworkReply::finished, this,
                [this, reply, providerId, ids, state, generation, append] {
            reply->deleteLater();
            m_fanoutReplies.removeAll(reply);
            if (generation != m_fanoutGeneration || reply->property("driftAborted").toBool())
                return;
            const QByteArray payload = reply->readAll();
            if (reply->error() != QNetworkReply::NoError) {
                m_fanoutCursors.insert(providerId, QString());
                if (state->firstError.isEmpty()) {
                    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
                    QString reason;
                    state->firstError = parseProblem(payload, status, &state->firstCode, &reason,
                                                     &state->firstRetryable, int(reply->error()));
                }
            } else {
                const QJsonObject page = QJsonDocument::fromJson(payload).object();
                m_fanoutCursors.insert(providerId, page.value(QStringLiteral("next_cursor")).toString());
                state->pages.insert(providerId, page.value(QStringLiteral("items")).toArray());
            }
            if (--state->remaining > 0)
                return;

            // Round-robin, so the first screen shows every source rather than one source's
            // whole page followed by the next.
            if (!append) {
                m_items.clear();
                m_itemIndex.clear();
            }
            for (int row = 0;; ++row) {
                bool any = false;
                for (const QString &id : ids) {
                    const QJsonArray page = state->pages.value(id);
                    if (row >= page.size())
                        continue;
                    any = true;
                    const QVariantMap item = objectToMap(page.at(row).toObject());
                    const QString itemId = item.value(QStringLiteral("id")).toString();
                    if (itemId.isEmpty() || m_itemIndex.contains(itemId))
                        continue;
                    m_itemIndex.insert(itemId, m_items.size());
                    m_items.append(item);
                }
                if (!any)
                    break;
            }
            setSearching(false);
            if (state->pages.isEmpty())
                setSearchError(state->firstError, state->firstRetryable, state->firstCode);
            emit itemsChanged();
        });
    }
}

void MarketClient::pollJobs()
{
    bool any = false;
    for (auto it = m_jobs.begin(); it != m_jobs.end(); ++it) {
        const auto &job = it.value();
        if (!job || job->cancelled || job->jobId.isEmpty())
            continue;
        // Finished jobs stay in m_jobs now so the download manager can list them. They keep
        // their jobId, so without this they stayed pollable: the service still answers
        // "ready" for a completed job, and polling one re-ran finishJobFile, which fetched
        // the file and imported it into the bin again on every tick.
        if (jobIsFinished(*job))
            continue;
        if (job->status == QLatin1String("ready") || job->status == QLatin1String("downloading")
            || job->status == QLatin1String("importing"))
            continue;
        any = true;
        if (job->reply)
            continue;
        QNetworkReply *reply = get(apiUrl(QStringLiteral("/downloads/") + job->jobId));
        job->reply = reply;
        const QString itemId = job->itemId;
        connect(reply, &QNetworkReply::finished, this, [this, itemId, reply] {
            reply->deleteLater();
            const auto job = m_jobs.value(itemId);
            if (!job || job->cancelled)
                return;
            job->reply.clear();
            const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            const QByteArray payload = reply->readAll();
            if (reply->error() != QNetworkReply::NoError) {
                QString code;
                failJob(itemId, code,
                        parseProblem(payload, status, &code, nullptr, nullptr, int(reply->error())));
                return;
            }
            const QJsonObject obj = QJsonDocument::fromJson(payload).object();
            job->status = obj.value(QStringLiteral("status")).toString(job->status);
            job->progress = obj.value(QStringLiteral("progress")).toDouble(job->progress);
            if (job->status == QLatin1String("ready")) {
                finishJobFile(job.get(), obj.value(QStringLiteral("file")).toObject(),
                              obj.value(QStringLiteral("attribution")).toString());
                return;
            }
            if (job->status == QLatin1String("failed")) {
                const QJsonObject err = obj.value(QStringLiteral("error")).toObject();
                const QString code =
                    err.value(QStringLiteral("code")).toString(QStringLiteral("download_failed"));
                const QString detail = err.value(QStringLiteral("detail")).toString().trimmed();
                failJob(itemId, code, detail.isEmpty() ? fallbackMessageForCode(code) : detail);
                return;
            }
            job->phase = tr("Preparing…");
            bumpDownloads();
            emit downloadProgress(itemId, job->progress, job->phase);
        });
    }
    if (!any)
        m_pollTimer->stop();
}

void MarketClient::finishJobFile(Job *job, const QJsonObject &file, const QString &attribution)
{
    Q_UNUSED(attribution);
    if (!job)
        return;
    // Fetching the file is not idempotent — it writes to disk and imports into the bin — so
    // it must not be re-entered for a job that is already past this point, whatever route
    // asked for it.
    if (job->status == QLatin1String("downloading") || job->status == QLatin1String("importing")
        || jobIsFinished(*job))
        return;
    const QString url = file.value(QStringLiteral("url")).toString();
    if (url.isEmpty()) {
        failJob(job->itemId, QStringLiteral("download_failed"),
                fallbackMessageForCode(QStringLiteral("download_failed")));
        return;
    }

    job->status = QStringLiteral("downloading");
    job->phase = tr("Downloading…");
    job->progress = 0;
    bumpDownloads();
    emit downloadProgress(job->itemId, 0, job->phase);

    QString name = sanitizeFileName(file.value(QStringLiteral("filename")).toString());
    if (QFileInfo(name).suffix().isEmpty())
        name += extensionForMime(file.value(QStringLiteral("mime")).toString());
    // A folder the user picked is written to directly; without one the file goes to the
    // per-item app data area it always used.
    const QString dir = job->destinationDir.isEmpty()
                        // "pexels:photo:123": a colon is not allowed in a Windows folder name.
                        ? downloadsRoot() + QLatin1Char('/') + sanitizeFileName(QString(job->itemId).replace(QLatin1Char(':'), QLatin1Char('_')))
                        : job->destinationDir;
    QDir().mkpath(dir);
    // Their own folder may already hold a file of this name, and silently writing over it
    // would destroy something we did not put there.
    QString path = dir + QLatin1Char('/') + name;
    if (!job->destinationDir.isEmpty() && QFileInfo::exists(path)) {
        const QString base = QFileInfo(name).completeBaseName();
        const QString suffix = QFileInfo(name).suffix();
        const QString dotted = suffix.isEmpty() ? QString() : QLatin1Char('.') + suffix;
        for (int n = 2; n < 1000; ++n) {
            const QString candidate =
                QStringLiteral("%1/%2 (%3)%4").arg(dir, base, QString::number(n), dotted);
            if (!QFileInfo::exists(candidate)) {
                path = candidate;
                break;
            }
        }
    }
    job->filePath = path;
    const QString expectedSha = file.value(QStringLiteral("sha256")).toString().trimmed().toLower();
    job->sha256 = expectedSha;

    QNetworkRequest request{QUrl(url)};
    request.setTransferTimeout(kFileTimeoutMs);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);
    // The file itself never comes from (or goes into) the disk cache: our packages are served with a week's
    // max-age, so one rebuilt on the server came back with the old bytes and failed the sha256 check below
    // («The downloaded file does not match…», 0.32.3). The cache is for cards and API pages, not for files.
    request.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::AlwaysNetwork);
    request.setAttribute(QNetworkRequest::CacheSaveControlAttribute, false);
    QNetworkReply *reply = m_network->get(request);
    job->reply = reply;
    const QString itemId = job->itemId;
    auto *out = new QSaveFile(path);
    if (!out->open(QIODevice::WriteOnly)) {
        delete out;
        failJob(itemId, QStringLiteral("download_failed"), tr("Could not save that file."));
        return;
    }
    auto *hasher = new QCryptographicHash(QCryptographicHash::Sha256);
    connect(reply, &QNetworkReply::readyRead, this, [reply, out, hasher] {
        const QByteArray chunk = reply->readAll();
        out->write(chunk);
        hasher->addData(chunk);
    });
    connect(reply, &QNetworkReply::downloadProgress, this,
            [this, itemId](qint64 received, qint64 total) {
                const auto job = m_jobs.value(itemId);
                if (!job)
                    return;
                job->bytesReceived = received;
                job->bytesTotal = total;
                // A source that sends no Content-Length leaves total at -1; the manager
                // hides the bar rather than showing a wrong percentage.
                job->progress = total > 0 ? double(received) / double(total) : 0;
                emit downloadProgress(itemId, job->progress, job->phase);

                if (!job->sampleClock.isValid()) {
                    job->sampleClock.start();
                    job->sampleBytes = received;
                    return;
                }
                if (job->sampleClock.elapsed() < kSpeedSampleMs)
                    return;
                const qint64 delta = received - job->sampleBytes;
                const qint64 ms = job->sampleClock.restart();
                if (ms > 0 && delta >= 0)
                    job->speedBytesPerSec = double(delta) * 1000.0 / double(ms);
                job->sampleBytes = received;
                bumpDownloads();
            });
    connect(reply, &QNetworkReply::finished, this,
            [this, itemId, reply, out, hasher, expectedSha, name, path] {
        reply->deleteLater();
        hasher->addData(reply->readAll());
        const auto job = m_jobs.value(itemId);
        if (!job || job->cancelled) {
            out->cancelWriting();
            delete out;
            delete hasher;
            return;
        }
        job->reply.clear();
        if (reply->error() != QNetworkReply::NoError) {
            out->cancelWriting();
            delete out;
            delete hasher;
            failJob(itemId, QStringLiteral("download_failed"),
                    fallbackMessageForCode(QStringLiteral("download_failed")));
            return;
        }
        const QString actual = QString::fromLatin1(hasher->result().toHex());
        delete hasher;
        if (!expectedSha.isEmpty() && actual != expectedSha) {
            out->cancelWriting();
            delete out;
            failJob(itemId, QStringLiteral("download_failed"),
                    tr("The downloaded file did not match what the marketplace sent."));
            return;
        }
        if (!out->commit()) {
            delete out;
            failJob(itemId, QStringLiteral("download_failed"), tr("Could not save that file."));
            return;
        }
        delete out;
        importReadyFile(itemId, path, QFileInfo(name).completeBaseName());
    });
}

void MarketClient::failJob(const QString &itemId, const QString &code, const QString &message)
{
    const auto job = m_jobs.value(itemId);
    const QString resolvedCode = code.isEmpty() ? QStringLiteral("download_failed") : code;
    const QString trimmed = message.trimmed();
    const QString resolved = trimmed.isEmpty() ? fallbackMessageForCode(resolvedCode) : trimmed;
    if (job) {
        job->status = QStringLiteral("failed");
        job->errorCode = resolvedCode;
        job->errorMessage = resolved;
        job->phase = resolved;
        job->finishedAt = QDateTime::currentDateTime();
        job->speedBytesPerSec = 0;
    }
    bumpDownloads();
    pumpDownloadQueue();
    emit downloadFailed(itemId, resolvedCode, resolved);
}

QString MarketClient::sceneTemplateIdForItem(const QString &itemId) const
{
    static const QString prefix = QStringLiteral("flip:template:");
    return itemId.startsWith(prefix) ? itemId.mid(prefix.size()) : QString();
}

bool MarketClient::sceneTemplateInstalled(const QString &itemId) const
{
    const QString id = sceneTemplateIdForItem(itemId);
    return !id.isEmpty() && sceneTemplateForId(id) != nullptr;
}

void MarketClient::forgetSceneTemplates(const QStringList &templateIds)
{
    if (templateIds.isEmpty())
        return;
    QSet<QString> itemIds;
    for (const QString &id : templateIds)
        itemIds.insert(QStringLiteral("flip:template:") + id);
    bool jobsChanged = false;
    for (const QString &itemId : std::as_const(itemIds)) {
        const auto job = m_jobs.value(itemId);
        if (job && jobIsFinished(*job)) {
            m_jobs.remove(itemId);
            m_jobOrder.removeAll(itemId);
            jobsChanged = true;
        }
    }
    if (jobsChanged)
        bumpDownloads();
    QSettings settings;
    QVariantList history = settings.value(settingsKey("history")).toList();
    const qsizetype before = history.size();
    for (qsizetype i = history.size() - 1; i >= 0; --i) {
        if (itemIds.contains(history.at(i).toMap().value(QStringLiteral("itemId")).toString()))
            history.removeAt(i);
    }
    if (history.size() != before) {
        settings.setValue(settingsKey("history"), history);
        emit downloadHistoryChanged();
    }
    QVariantMap placed = settings.value(settingsKey("placed")).toMap();
    bool placedChanged = false;
    for (const QString &itemId : std::as_const(itemIds))
        placedChanged = placed.remove(itemId) > 0 || placedChanged;
    if (placedChanged)
        settings.setValue(settingsKey("placed"), placed);
    // Off Stock › Templates › My templates too (the account's list, and the open page of it), or they come back as
    // templates to download.
    for (const QString &itemId : std::as_const(itemIds)) {
        bool listed = false;
        for (const QVariant &row : std::as_const(m_accountLibrary))
            listed = listed || row.toMap().value(QStringLiteral("id")).toString() == itemId;
        if (listed || m_itemIndex.contains(itemId))
            removeFromLibrary(itemId);
    }
    bool dropped = false;
    for (qsizetype i = m_items.size() - 1; i >= 0; --i) {
        if (itemIds.contains(m_items.at(i).toMap().value(QStringLiteral("id")).toString())) {
            m_items.removeAt(i);
            dropped = true;
        }
    }
    if (dropped) {
        m_itemIndex.clear();
        for (qsizetype i = 0; i < m_items.size(); ++i)
            m_itemIndex.insert(m_items.at(i).toMap().value(QStringLiteral("id")).toString(), int(i));
        emit itemsChanged();
    }
}

bool MarketClient::knowsTemplate(const QString &templateId) const
{
    const QString itemId = QStringLiteral("flip:template:") + templateId;
    if (m_itemIndex.contains(itemId))
        return true;
    for (const QVariant &row : m_accountLibrary) {
        if (row.toMap().value(QStringLiteral("id")).toString() == itemId)
            return true;
    }
    return false;
}

void MarketClient::useSceneTemplate(const QString &itemId, const QString &title)
{
    const QString id = sceneTemplateIdForItem(itemId);
    if (id.isEmpty())
        return;
    if (sceneTemplateForId(id) && !stockTemplateOutdated(itemId, id)) {
        emit sceneTemplateReady(id, true);
        return;
    }
    download(itemId, QString(), QUrl(), title, QStringLiteral("template"));
    if (const auto job = m_jobs.value(itemId))
        job->useWhenReady = true;
}

// A Stock template installed here whose package Stock has rebuilt since (the item's version, or the `v=` of its
// card, is not the sha256 kept at install). One installed before 0.32.3 kept none: it is fetched once more, which
// is how the fixes made to Stock's effects reach the people who already had them (window QA, 2026-12-03).
bool MarketClient::stockTemplateOutdated(const QString &itemId, const QString &templateId) const
{
    if (!QDir(userSceneTemplatesDir()).exists(templateId))
        return false; // one that ships with the app
    QVariantMap item = itemById(itemId);
    if (item.isEmpty()) {
        for (const QVariant &row : m_accountLibrary) {
            if (row.toMap().value(QStringLiteral("id")).toString() == itemId) {
                item = row.toMap();
                break;
            }
        }
    }
    QString latest = item.value(QStringLiteral("version")).toString().trimmed().toLower();
    if (latest.isEmpty())
        latest = QUrlQuery(QUrl(item.value(QStringLiteral("thumb_url")).toString())).queryItemValue(QStringLiteral("v"))
                     .trimmed().toLower();
    if (latest.isEmpty())
        return false; // nothing to compare with: keep the one installed
    QFile mark(stockShaPath(templateId));
    const QString installed = mark.open(QIODevice::ReadOnly) ? QString::fromLatin1(mark.readAll()).trimmed().toLower()
                                                             : QString();
    return installed.isEmpty() || !installed.startsWith(latest);
}

void MarketClient::importReadyFile(const QString &itemId, const QString &path,
                                   const QString &displayName)
{
    const auto job = m_jobs.value(itemId);
    if (job) {
        job->status = QStringLiteral("importing");
        job->phase = tr("Importing…");
        job->progress = 1;
        bumpDownloads();
    }
    // LUTs, looks, text styles and animations, transitions and shapes go where the editor keeps
    // them, not into the media bin.
    if (job && isInstalledDelivery(job->delivery)) {
        if (!m_installer) {
            failJob(itemId, QStringLiteral("download_failed"), tr("This kind of item cannot be installed here."));
            pumpDownloadQueue();
            return;
        }
        QPointer<MarketClient> self(this);
        m_installer(job->delivery, path, job->title.isEmpty() ? displayName : job->title,
                    [self, itemId, path, displayName](bool ok, const QString &where, const QString &installedPath,
                                                      const QString &error, const QString &localId) {
                        if (self)
                            self->finishInstalledJob(itemId, path, displayName, ok, where, installedPath, error,
                                                     localId);
                    });
        return;
    }
    // A template package installs into the Templates tab instead of the media bin.
    if (!sceneTemplateIdForItem(itemId).isEmpty()) {
        QString error;
        const QString templateId = installSceneTemplatePackage(path, &error);
        if (templateId.isEmpty()) {
            qWarning("MarketClient: template %s: %s", qPrintable(itemId), qPrintable(error));
            failJob(itemId, QStringLiteral("download_failed"), tr("Could not install that template."));
            pumpDownloadQueue();
            return;
        }
        QFile::remove(path); // the package is unpacked; the zip is not needed any more
        if (job && !job->sha256.isEmpty()) {
            QFile mark(stockShaPath(templateId));
            if (mark.open(QIODevice::WriteOnly | QIODevice::Truncate))
                mark.write(job->sha256.toLatin1());
        }
        const bool use = job && job->useWhenReady;
        if (job) {
            job->status = QStringLiteral("done");
            job->phase = tr("In Templates");
            job->progress = 1;
            job->filePath = QDir(userSceneTemplatesDir()).filePath(templateId);
            job->finishedAt = QDateTime::currentDateTime();
            job->speedBytesPerSec = 0;
            if (job->title.isEmpty())
                job->title = displayName;
        }
        bumpDownloads();
        rememberDownload(itemId, QDir(userSceneTemplatesDir()).filePath(templateId), displayName);
        pumpDownloadQueue();
        emit sceneTemplateReady(templateId, use);
        // Not "added to Media" under its file name: it is in Templates, by its title. One that goes straight on the
        // timeline says so itself ("Template added").
        if (!use) {
            const QString title = job && !job->title.isEmpty() ? job->title : displayName;
            emit downloadInstalled(itemId, title, tr("In Templates"));
        }
        refreshLibrary();
        return;
    }
    if (!m_library) {
        failJob(itemId, QStringLiteral("download_failed"), tr("Could not import that file."));
        return;
    }
    const QStringList ids = m_library->importLocalPaths({path});
    if (ids.isEmpty()) {
        failJob(itemId, QStringLiteral("download_failed"), tr("Could not import that file."));
        pumpDownloadQueue();
        return;
    }
    if (job) {
        job->status = QStringLiteral("done");
        job->phase = tr("In the media bin");
        job->progress = 1;
        job->filePath = path;
        job->assetId = ids.first();
        job->finishedAt = QDateTime::currentDateTime();
        job->speedBytesPerSec = 0;
        if (job->title.isEmpty())
            job->title = displayName;
    }
    bumpDownloads();
    rememberDownload(itemId, path, displayName);
    rememberPlaced(itemId, ids.first());
    // A finished job frees a slot for whatever is waiting behind it.
    pumpDownloadQueue();
    emit downloadImported(itemId, displayName);
    refreshLibrary();
}

void MarketClient::finishInstalledJob(const QString &itemId, const QString &path, const QString &displayName,
                                      bool ok, const QString &where, const QString &installedPath,
                                      const QString &error, const QString &localId)
{
    if (!ok) {
        failJob(itemId, QStringLiteral("download_failed"),
                error.isEmpty() ? tr("Could not install that item.") : tr("Could not install that item: %1").arg(error));
        pumpDownloadQueue();
        return;
    }
    // Installed by copying it into place; the download itself is not needed any more.
    if (!installedPath.isEmpty() && QFileInfo(installedPath).absoluteFilePath() != QFileInfo(path).absoluteFilePath())
        QFile::remove(path);
    const QString kept = installedPath.isEmpty() ? path : installedPath;
    {
        // What it is called in its panel now, so the panel can apply it with no second download.
        QString local = localId;
        const QString slug = itemId.section(QLatin1Char(':'), -1).toLower();
        QString underscored;
        for (const QChar ch : slug)
            underscored.append((ch >= QLatin1Char('a') && ch <= QLatin1Char('z')) || ch.isDigit() ? ch : QLatin1Char('_'));
        while (underscored.startsWith(QLatin1Char('_')))
            underscored.remove(0, 1);
        while (underscored.endsWith(QLatin1Char('_')))
            underscored.chop(1);
        const auto job = m_jobs.value(itemId);
        const QString delivery = job ? job->delivery : QString();
        // A .driftfx installs under the ids tools/effects_trends and tools/transitions_stock give it.
        if (local.isEmpty() && delivery == QLatin1String("effect"))
            local = QStringLiteral("stockfx_") + underscored;
        else if (local.isEmpty() && delivery == QLatin1String("transition"))
            local = QStringLiteral("stock.") + underscored;
        rememberPlaced(itemId, local);
        if (job)
            job->installedId = local;
    }
    if (const auto job = m_jobs.value(itemId)) {
        job->status = QStringLiteral("done");
        job->phase = where.isEmpty() ? tr("Installed") : where;
        job->progress = 1;
        job->filePath = kept;
        if (job->installedId.isEmpty())
            job->installedId = localId;
        job->finishedAt = QDateTime::currentDateTime();
        job->speedBytesPerSec = 0;
        if (job->title.isEmpty())
            job->title = displayName;
    }
    bumpDownloads();
    rememberDownload(itemId, kept, displayName);
    pumpDownloadQueue();
    // Not "added to Media": it went where the editor keeps that kind of thing. Named by its title
    // in Stock, not by the downloaded file ("tend-a-vlog-diario").
    const auto job = m_jobs.value(itemId);
    emit downloadInstalled(itemId, job && !job->title.isEmpty() ? job->title : displayName, where);
    refreshLibrary();
}

namespace {
constexpr int kDownloadHistoryMax = 200;
}

void MarketClient::rememberDownload(const QString &itemId, const QString &path,
                                    const QString &displayName)
{
    const QVariantMap item = itemById(itemId);
    const auto job = m_jobs.value(itemId);
    QVariantMap entry{
        {QStringLiteral("itemId"), itemId},
        {QStringLiteral("title"), job && !job->title.isEmpty() ? job->title : displayName},
        {QStringLiteral("mediaKind"), job ? job->mediaKind : QString()},
        {QStringLiteral("provider"), item.value(QStringLiteral("provider"))},
        {QStringLiteral("thumb"), item.value(QStringLiteral("thumb_url"))},
        {QStringLiteral("author"), item.value(QStringLiteral("creator")).toMap().value(QStringLiteral("name"))},
        {QStringLiteral("filePath"), path},
        // Mi cuenta › Descargas uses these to put it in the edit again without downloading it.
        {QStringLiteral("delivery"), job ? job->delivery : QString()},
        {QStringLiteral("installedId"), job ? job->installedId : QString()},
        {QStringLiteral("at"), QDateTime::currentDateTime()},
    };
    QVariantList history = QSettings().value(settingsKey("history")).toList();
    // The same item downloaded again moves to the top instead of appearing twice.
    for (int i = history.size() - 1; i >= 0; --i) {
        if (history.at(i).toMap().value(QStringLiteral("itemId")).toString() == itemId)
            history.removeAt(i);
    }
    history.prepend(entry);
    while (history.size() > kDownloadHistoryMax)
        history.removeLast();
    QSettings().setValue(settingsKey("history"), history);
    emit downloadHistoryChanged();
}

QVariantList MarketClient::downloadHistory() const
{
    QVariantList out;
    for (const QVariant &row : QSettings().value(settingsKey("history")).toList()) {
        QVariantMap entry = row.toMap();
        entry.insert(QStringLiteral("exists"),
                     QFileInfo::exists(entry.value(QStringLiteral("filePath")).toString()));
        out.append(entry);
    }
    return out;
}

void MarketClient::clearDownloadHistory()
{
    QSettings().remove(settingsKey("history"));
    emit downloadHistoryChanged();
}

void MarketClient::loadStoredAuth()
{
    QSettings settings;
    m_accessToken = settings.value(settingsKey("accessToken")).toString();
    m_refreshToken = settings.value(settingsKey("refreshToken")).toString();
    m_tokenExpiresAt = settings.value(settingsKey("expiresAt")).toLongLong();
    m_accountId = settings.value(settingsKey("accountId")).toString();
    m_accountName = settings.value(settingsKey("accountName")).toString();
    m_coins = settings.value(settingsKey("coins")).toInt();
}

void MarketClient::storeAuth()
{
    QSettings settings;
    settings.setValue(settingsKey("accessToken"), m_accessToken);
    settings.setValue(settingsKey("refreshToken"), m_refreshToken);
    settings.setValue(settingsKey("expiresAt"), m_tokenExpiresAt);
    settings.setValue(settingsKey("accountId"), m_accountId);
    settings.setValue(settingsKey("accountName"), m_accountName);
    settings.setValue(settingsKey("coins"), m_coins);
}

void MarketClient::clearAuth()
{
    m_accessToken.clear();
    m_refreshToken.clear();
    m_tokenExpiresAt = 0;
    m_accountId.clear();
    m_accountName.clear();
    m_coins = 0;
    QSettings settings;
    settings.remove(settingsKey("accessToken"));
    settings.remove(settingsKey("refreshToken"));
    settings.remove(settingsKey("expiresAt"));
    settings.remove(settingsKey("accountId"));
    settings.remove(settingsKey("accountName"));
    settings.remove(settingsKey("coins"));
}

void MarketClient::applyAccount(const QJsonObject &account)
{
    if (account.isEmpty())
        return;
    m_accountId = account.value(QStringLiteral("id")).toString(m_accountId);
    m_accountName = account.value(QStringLiteral("display_name")).toString(m_accountName);
    if (account.contains(QStringLiteral("coins")))
        m_coins = account.value(QStringLiteral("coins")).toInt();
}

void MarketClient::exchangeCode(const QString &code, const QString &state)
{
    if (!configured()) {
        emit authFinished(false, tr("Marketplace is not available in this build."));
        return;
    }
    QJsonObject body;
    body.insert(QStringLiteral("code"), code);
    if (!state.isEmpty())
        body.insert(QStringLiteral("state"), state);
    QNetworkReply *reply =
        post(apiUrl(QStringLiteral("/auth/token")), QJsonDocument(body).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray payload = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            QString errorCode;
            emit authFinished(false, parseProblem(payload, status, &errorCode, nullptr, nullptr,
                                                  int(reply->error())));
            return;
        }
        const QJsonObject obj = QJsonDocument::fromJson(payload).object();
        m_accessToken = obj.value(QStringLiteral("access_token")).toString();
        m_refreshToken = obj.value(QStringLiteral("refresh_token")).toString();
        const int expiresIn = obj.value(QStringLiteral("expires_in")).toInt();
        m_tokenExpiresAt = QDateTime::currentSecsSinceEpoch() + qMax(0, expiresIn);
        applyAccount(obj.value(QStringLiteral("account")).toObject());
        storeAuth();
        emit authChanged();
        emit authFinished(true, tr("Marketplace account connected."));
        refreshCatalog();
    });
}

void MarketClient::refreshAccessToken(const std::function<void(bool)> &then)
{
    if (m_refreshToken.isEmpty() || !configured()) {
        then(false);
        return;
    }
    if (m_refreshingToken) {
        then(false);
        return;
    }
    m_refreshingToken = true;
    QJsonObject body;
    body.insert(QStringLiteral("refresh_token"), m_refreshToken);
    QNetworkReply *reply =
        post(apiUrl(QStringLiteral("/auth/refresh")), QJsonDocument(body).toJson(QJsonDocument::Compact));
    connect(reply, &QNetworkReply::finished, this, [this, reply, then] {
        reply->deleteLater();
        m_refreshingToken = false;
        if (reply->error() != QNetworkReply::NoError) {
            clearAuth();
            emit authChanged();
            then(false);
            return;
        }
        const QJsonObject obj = QJsonDocument::fromJson(reply->readAll()).object();
        m_accessToken = obj.value(QStringLiteral("access_token")).toString();
        const QString refresh = obj.value(QStringLiteral("refresh_token")).toString();
        if (!refresh.isEmpty())
            m_refreshToken = refresh;
        const int expiresIn = obj.value(QStringLiteral("expires_in")).toInt();
        m_tokenExpiresAt = QDateTime::currentSecsSinceEpoch() + qMax(0, expiresIn);
        applyAccount(obj.value(QStringLiteral("account")).toObject());
        storeAuth();
        emit authChanged();
        then(true);
    });
}

void MarketClient::fetchMe()
{
    if (m_accessToken.isEmpty())
        return;
    const auto go = [this] {
        QNetworkReply *reply = get(apiUrl(QStringLiteral("/me")));
        connect(reply, &QNetworkReply::finished, this, [this, reply] {
            reply->deleteLater();
            const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if (status == 401) {
                refreshAccessToken([this](bool ok) {
                    if (ok)
                        fetchMe();
                });
                return;
            }
            if (reply->error() != QNetworkReply::NoError)
                return;
            applyAccount(QJsonDocument::fromJson(reply->readAll()).object());
            storeAuth();
            emit authChanged();
        });
    };
    if (m_tokenExpiresAt > 0
        && QDateTime::currentSecsSinceEpoch() + kTokenRefreshSkewSecs >= m_tokenExpiresAt) {
        refreshAccessToken([go](bool) { go(); });
        return;
    }
    go();
}

QString MarketClient::fallbackMessageForCode(const QString &code)
{
    if (code == QLatin1String("rate_limited"))
        return tr("Daily limit reached for this source. Try again later.");
    if (code == QLatin1String("auth_required"))
        return tr("This item needs a connected account.");
    if (code == QLatin1String("payment_required"))
        return tr("Not enough coins.");
    if (code == QLatin1String("provider_unavailable"))
        return tr("This source is temporarily unavailable.");
    if (code == QLatin1String("not_found"))
        return tr("That item is no longer available.");
    if (code == QLatin1String("invalid_client"))
        return tr("Could not reach the marketplace.");
    if (code == QLatin1String("download_failed"))
        return tr("Could not prepare that file.");
    return tr("Could not complete that request.");
}

bool MarketClient::isRetryable(const QString &code, const QString &reason)
{
    // Reason first: it is the finer cause, and one code covers both a transient source
    // failure and a permanent one. An unrecognised reason falls through to the code, per
    // the contract — a value added later must not be read as "never retry".
    if (reason == QLatin1String("source_blocked") || reason == QLatin1String("source_unreachable")
        || reason == QLatin1String("source_timeout") || reason == QLatin1String("source_error")
        || reason == QLatin1String("download_error"))
        return true;
    // An operator switched the source off, the item is gone or was never fetchable, or the
    // file cannot be produced at all. Retrying changes nothing.
    if (reason == QLatin1String("source_disabled") || reason == QLatin1String("item_removed")
        || reason == QLatin1String("item_private") || reason == QLatin1String("item_geoblocked")
        || reason == QLatin1String("item_missing") || reason == QLatin1String("link_no_media")
        || reason == QLatin1String("link_unsupported") || reason == QLatin1String("file_too_large")
        || reason == QLatin1String("live_stream"))
        return false;

    // No reason, or one this build does not know.
    if (code == QLatin1String("not_found"))
        return false;
    // Rate limits do lift, but not now, and a button that fails again on sight reads as
    // broken. reset_at carries the real answer.
    if (code == QLatin1String("rate_limited"))
        return false;
    // Signing is a build/deployment mismatch, and no account exists to spend or connect
    // from this screen, so none of these change on a second press.
    if (code == QLatin1String("invalid_client") || code == QLatin1String("auth_required")
        || code == QLatin1String("payment_required"))
        return false;
    return true;
}

QString MarketClient::parseProblem(const QByteArray &body, int httpStatus, QString *codeOut,
                                   QString *reasonOut, bool *retryableOut, int networkError)
{
    const QJsonObject obj = QJsonDocument::fromJson(body).object();
    QString code = obj.value(QStringLiteral("code")).toString();
    const QString reason = obj.value(QStringLiteral("reason")).toString();

    // No HTTP status means the request never got an answer: DNS, TLS, refused, timed out.
    // That is not a service failure and none of the service's codes describe it.
    const bool transportFailure = httpStatus == 0 && networkError != 0;

    if (code.isEmpty()) {
        if (transportFailure)
            code = QStringLiteral("provider_unavailable");
        else if (httpStatus == 429)
            code = QStringLiteral("rate_limited");
        else if (httpStatus == 401 || httpStatus == 403)
            code = QStringLiteral("auth_required");
        else if (httpStatus == 402)
            code = QStringLiteral("payment_required");
        else if (httpStatus == 404)
            code = QStringLiteral("not_found");
        else if (httpStatus == 503)
            code = QStringLiteral("provider_unavailable");
        else
            code = QStringLiteral("download_failed");
    }
    if (codeOut)
        *codeOut = code;
    if (reasonOut)
        *reasonOut = reason;
    if (retryableOut)
        *retryableOut = transportFailure ? true : isRetryable(code, reason);

    if (transportFailure) {
        if (networkError == QNetworkReply::OperationCanceledError
            || networkError == QNetworkReply::TimeoutError)
            return tr("The marketplace took too long to answer. Try again.");
        return tr("Couldn’t reach the marketplace. Check your connection and try again.");
    }

    // The service writes this sentence per reason and sanitizes it on the way out, so it
    // is both more specific than anything derivable from the code and safe to show as-is.
    const QString detail = obj.value(QStringLiteral("detail")).toString().trimmed();
    if (!detail.isEmpty())
        return detail;
    return fallbackMessageForCode(code);
}

