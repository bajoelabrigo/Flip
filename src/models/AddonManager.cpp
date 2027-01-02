#include "AddonManager.h"

#include "AddonEndpoint.h"
#include "VersionCompare.h"
#include "engine/AddonPackage.h"
#include "engine/AddonRegistry.h"
#include "engine/AndroidUri.h"
#include "engine/AudioEffectCatalog.h"
#include "engine/EffectCatalog.h"
#include "engine/EffectTemplateCatalog.h"
#include "engine/SceneTemplateCatalog.h"
#include "engine/EmojiCatalog.h"
#include "engine/FontCatalog.h"
#include "engine/FacePropCatalog.h"
#include "engine/OrtRuntime.h"
#include "engine/PdfClipRenderer.h"
#include "engine/PdfiumRuntime.h"
#include "engine/StickerCatalog.h"
#include "engine/TextStyleCatalog.h"
#include "engine/SoundEffectCatalog.h"
#include "engine/TransitionCatalog.h"
#include "core/ZipArchive.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLockFile>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>
#include <QtConcurrent>
#include <QGuiApplication>

// The tray icon is the app's only use of QtWidgets here; the test targets build this file without QtWidgets, so the
// tray is compiled only where the app target defines FLIP_ADDON_TRAY (CMakeLists.txt).
#if defined(FLIP_ADDON_TRAY)
#include <QApplication>
#include <QMenu>
#include <QSystemTrayIcon>
#if QT_CONFIG(systemtrayicon)
#define FLIP_HAS_TRAY 1
#endif
#endif

#include <algorithm>
#include <atomic>
#include <tuple>
#include <utility>

using namespace drift::addon;

namespace {

constexpr qint64 kIndexMaxAgeSeconds = 6 * 60 * 60;

// The packs every install is nudged to keep as addons so shader/audio fixes can ship without an
// app release. Order matches the Extras category order (video → transitions → audio).
// The small packs a beginner meets empty without (Stickers, the font list, Audio › Sounds): about
// 18 MB together. Drift's own ids were here (effects.core…), which Flip's index never had, so the
// startup offer to install them never appeared.
const QStringList kEssentialAddonIds = {
    QStringLiteral("fonts.basic"),
    QStringLiteral("stickers.emoji"),
    QStringLiteral("stickers.emoji-animados"),
    QStringLiteral("sonidos.efectos"),
};

QString cachedIndexPath()
{
    return QDir(addonsDir()).filePath(QStringLiteral("index.json"));
}

QString settingsKey(const char *name)
{
    return QLatin1String("addons/") + QLatin1String(name);
}

QStringList kindsOf(const QJsonObject &addon)
{
    QStringList kinds;
    for (const QJsonValue &value : addon.value(QStringLiteral("provides")).toArray()) {
        const QString kind = value.toObject().value(QStringLiteral("kind")).toString();
        if (!kind.isEmpty())
            kinds.append(kind);
    }
    if (kinds.isEmpty())
        kinds.append(addon.value(QStringLiteral("kind")).toString());
    return kinds;
}

} // namespace

// A package over the 2 GiB a release file can have is published cut in pieces: `parts`, [{url, size}] in order, which
// joined are the package. Anything else is one piece, its `url`.
int AddonManager::pieceAt(const QList<Piece> &pieces, qint64 have, qint64 *offset)
{
    qint64 start = 0;
    for (int i = 0; i < pieces.size(); ++i) {
        // The size of a lone piece is only what the index says: whatever is there, the server decides what is missing.
        if (pieces.size() == 1 || have < start + pieces.at(i).size) {
            *offset = have - start;
            return i;
        }
        start += pieces.at(i).size;
    }
    *offset = 0;
    return -1;
}

QList<AddonManager::Piece> AddonManager::piecesOf(const QJsonObject &addon)
{
    QList<Piece> pieces;
    const QJsonArray parts = addon.value(QStringLiteral("parts")).toArray();
    for (const QJsonValue &value : parts) {
        const Piece piece{value.toObject().value(QStringLiteral("url")).toString(),
                          qint64(value.toObject().value(QStringLiteral("size")).toDouble())};
        if (piece.url.isEmpty() || piece.size <= 0)
            return {};
        pieces.append(piece);
    }
    if (pieces.isEmpty() && !addon.value(QStringLiteral("url")).toString().isEmpty())
        pieces.append({addon.value(QStringLiteral("url")).toString(), qint64(addon.value(QStringLiteral("downloadSize")).toDouble())});
    return pieces;
}

// Everything in flight for one addon. Held by shared_ptr so the extraction lambda can read the
// cancel flag after the manager has dropped its own reference.
struct AddonManager::Transfer
{
    QString id;
    QString version;
    QString packagePath;
    QList<Piece> pieces;
    int piece = 0;
    qint64 total = 0;
    QPointer<QNetworkReply> reply;
    QFile file;
    std::atomic_bool cancelled{false};
    bool extracting = false;
};

AddonManager::AddonManager(QObject *parent)
    : QObject(parent), m_network(new QNetworkAccessManager(this))
{
    QDir().mkpath(addonDownloadCacheDir());
    sweepDownloadCache();

    // Serve whatever we already know immediately, then go and check.
    QFile cached(cachedIndexPath());
    if (cached.open(QIODevice::ReadOnly))
        applyIndex(cached.readAll(), true);

    // Install all follows every transfer it started, whichever way it ends.
    connect(this, &AddonManager::transferSucceeded, this, [this](const QString &id) { settleBulk(id, true); });
    connect(this, &AddonManager::transferFailed, this, [this](const QString &id, const QString &) {
        settleBulk(id, false);
    });
    connect(this, &AddonManager::progressChanged, this, [this](const QString &id, double fraction, const QString &phase) {
        if (!m_bulkRunning || !m_bulkFraction.contains(id))
            return;
        m_bulkFraction.insert(id, phase == QLatin1String("Installing") ? 1.0 : fraction);
        emitBulkChanged(false);
    });

    refresh();
}

AddonManager::~AddonManager() = default;

QString AddonManager::status() const
{
    return m_status;
}

bool AddonManager::refreshing() const
{
    return m_refreshing;
}

bool AddonManager::serviceAvailable() const
{
    return addonServiceConfigured();
}

bool AddonManager::remindEssential() const
{
    return QSettings().value(settingsKey("remindEssential"), true).toBool();
}

void AddonManager::setRemindEssential(bool remind)
{
    if (remind == remindEssential())
        return;
    QSettings().setValue(settingsKey("remindEssential"), remind);
    emit remindEssentialChanged();
}

bool AddonManager::remindUpdates() const
{
    return QSettings().value(settingsKey("remindUpdates"), true).toBool();
}

void AddonManager::setRemindUpdates(bool remind)
{
    if (remind == remindUpdates())
        return;
    QSettings().setValue(settingsKey("remindUpdates"), remind);
    emit remindUpdatesChanged();
}

void AddonManager::setStatus(const QString &status)
{
    if (m_status == status)
        return;
    m_status = status;
    emit statusChanged();
}

void AddonManager::setRefreshing(bool refreshing)
{
    if (m_refreshing == refreshing)
        return;
    m_refreshing = refreshing;
    emit refreshingChanged();
}

bool AddonManager::isRetired(const QJsonObject &addon)
{
    const QString kind = addon.value(QStringLiteral("kind")).toString();
    return kind == QLatin1String("qwen-tts-model") || kind == QLatin1String("qwen-design-model");
}

QVariantList AddonManager::catalog() const
{
    QVariantList rows;
    for (const QJsonObject &addon : m_remote) {
        const QString id = addon.value(QStringLiteral("id")).toString();
        const QString version = addon.value(QStringLiteral("version")).toString();
        const InstalledAddon *installed = installedAddon(id);
        const QString minAppVersion = addon.value(QStringLiteral("minAppVersion")).toString();
        // A model this version no longer reads is not offered; who has it still sees it, to take it off.
        if (!installed && isRetired(addon))
            continue;
        const bool needsNewerApp = !minAppVersion.isEmpty()
                                   && drift::compareVersions(QStringLiteral(DRIFT_VERSION), minAppVersion) < 0;

        QString state = QStringLiteral("available");
        if (const auto transfer = m_transfers.value(id))
            state = transfer->extracting ? QStringLiteral("installing") : QStringLiteral("downloading");
        else if (m_failures.contains(id))
            state = QStringLiteral("failed");
        else if (installed)
            state = !needsNewerApp && drift::compareVersions(installed->version, version) < 0
                        ? QStringLiteral("update-available")
                        : QStringLiteral("installed");
        else if (needsNewerApp)
            state = QStringLiteral("needs-newer-app");

        int items = 0;
        for (const QJsonValue &value : addon.value(QStringLiteral("provides")).toArray())
            items += value.toObject().value(QStringLiteral("items")).toInt();

        const QJsonArray platforms = addon.value(QStringLiteral("platforms")).toArray();
        const QString platform = platforms.isEmpty() ? QString() : platforms.at(0).toString();

        rows.append(QVariantMap{
            {QStringLiteral("id"), id},
            {QStringLiteral("unofficial"), installed && installed->unofficial},
            {QStringLiteral("name"), addon.value(QStringLiteral("name")).toString()},
            {QStringLiteral("description"), addon.value(QStringLiteral("description")).toString()},
            {QStringLiteral("details"), addon.value(QStringLiteral("details")).toString()},
            {QStringLiteral("author"), addon.value(QStringLiteral("author")).toString()},
            {QStringLiteral("license"), addon.value(QStringLiteral("license")).toString()},
            {QStringLiteral("kind"), addon.value(QStringLiteral("kind")).toString()},
            // A pack can provide several kinds; `kind` is only the headline one. The category
            // filter needs all of them or an Acceleration pack that also ships an EP disappears.
            {QStringLiteral("kinds"), kindsOf(addon)},
            {QStringLiteral("version"), version},
            {QStringLiteral("installedVersion"), installed ? installed->version : QString()},
            {QStringLiteral("downloadSize"), addon.value(QStringLiteral("downloadSize")).toDouble()},
            {QStringLiteral("installedSize"), addon.value(QStringLiteral("installedSize")).toDouble()},
            {QStringLiteral("items"), items},
            {QStringLiteral("state"), state},
            {QStringLiteral("error"), m_failures.value(id)},
            {QStringLiteral("platform"), platform},
            {QStringLiteral("minAppVersion"), minAppVersion},
        });
    }

    // Installed from a file or the custom folder, and unknown to the store.
    for (const InstalledAddon &installed : installedAddons()) {
        const bool inIndex = std::any_of(m_remote.cbegin(), m_remote.cend(), [&](const QJsonObject &addon) {
            return addon.value(QStringLiteral("id")).toString() == installed.id;
        });
        if (inIndex)
            continue;
        QStringList kinds;
        for (const InstalledProvide &provide : installed.provides)
            kinds.append(provide.kind);
        rows.append(QVariantMap{
            {QStringLiteral("id"), installed.id},
            {QStringLiteral("custom"), true},
            {QStringLiteral("unofficial"), installed.unofficial},
            {QStringLiteral("name"), installed.name},
            {QStringLiteral("description"), QString()},
            {QStringLiteral("details"), QString()},
            {QStringLiteral("author"), QString()},
            {QStringLiteral("license"), QString()},
            {QStringLiteral("kind"), kinds.value(0)},
            {QStringLiteral("kinds"), kinds},
            {QStringLiteral("version"), installed.version},
            {QStringLiteral("installedVersion"), installed.version},
            {QStringLiteral("downloadSize"), 0.0},
            {QStringLiteral("installedSize"), double(installed.sizeBytes)},
            {QStringLiteral("items"), 0},
            {QStringLiteral("state"), QStringLiteral("installed")},
            {QStringLiteral("error"), QString()},
            {QStringLiteral("platform"), QString()},
            {QStringLiteral("minAppVersion"), QString()},
        });
    }
    return rows;
}

bool AddonManager::hasKind(const QString &kind) const
{
    return !addonRootsForKind(kind).isEmpty();
}

QString AddonManager::firstAddonForKind(const QString &kind) const
{
    for (const QJsonObject &addon : m_remote) {
        if (kindsOf(addon).contains(kind))
            return addon.value(QStringLiteral("id")).toString();
    }
    return {};
}

QVariantList AddonManager::missingEssentialAddons() const
{
    QVariantList rows;
    for (const QString &id : kEssentialAddonIds) {
        if (installedAddon(id))
            continue;
        for (const QJsonObject &addon : m_remote) {
            if (addon.value(QStringLiteral("id")).toString() != id)
                continue;
            rows.append(QVariantMap{
                {QStringLiteral("id"), id},
                {QStringLiteral("name"), addon.value(QStringLiteral("name")).toString()},
                {QStringLiteral("version"), addon.value(QStringLiteral("version")).toString()},
                {QStringLiteral("description"), addon.value(QStringLiteral("description")).toString()},
                {QStringLiteral("downloadSize"), addon.value(QStringLiteral("downloadSize")).toDouble()},
            });
            break;
        }
    }
    return rows;
}

QVariantList AddonManager::updatableAddons() const
{
    QVariantList rows;
    for (const QVariant &row : catalog()) {
        const QVariantMap map = row.toMap();
        if (map.value(QStringLiteral("state")).toString() != QLatin1String("update-available"))
            continue;
        rows.append(QVariantMap{
            {QStringLiteral("id"), map.value(QStringLiteral("id"))},
            {QStringLiteral("name"), map.value(QStringLiteral("name"))},
            {QStringLiteral("version"), map.value(QStringLiteral("version"))},
            {QStringLiteral("installedVersion"), map.value(QStringLiteral("installedVersion"))},
            {QStringLiteral("downloadSize"), map.value(QStringLiteral("downloadSize"))},
        });
    }
    return rows;
}

bool AddonManager::runtimeAvailable() const
{
    return drift::ort::available();
}

QVariantList AddonManager::accelerationOptions() const
{
    // "auto" and "cpu" are always offered: auto is the default, and CPU is what every runtime can
    // do, so being able to pick it is how a user rules the GPU out when chasing a bad result.
    const QStringList installed = drift::ort::selectableVariants();
    const auto row = [&](const QString &value, const QString &label) {
        return QVariantMap{{QStringLiteral("value"), value},
                           {QStringLiteral("label"), label},
                           {QStringLiteral("available"), value == QLatin1String("auto")
                                                             || installed.contains(value)}};
    };

    QVariantList rows{row(QStringLiteral("auto"), tr("Automatic (recommended)")),
                      row(QStringLiteral("cpu"), tr("This computer"))};
    for (const QString &variant : installed) {
        if (variant == QLatin1String("cpu"))
            continue;
        if (variant == QLatin1String("cuda"))
            rows.append(row(variant, tr("NVIDIA graphics (faster)")));
        else if (variant == QLatin1String("webgpu"))
            rows.append(row(variant, tr("Graphics card (faster)")));
        else
            rows.append(row(variant, variant.toUpper()));
    }
    return rows;
}

QString AddonManager::acceleration() const
{
    return drift::ort::preferredVariant();
}

void AddonManager::setAcceleration(const QString &variant)
{
    if (variant == drift::ort::preferredVariant())
        return;
    drift::ort::setPreferredVariant(variant);

    // Sessions are built per use and read the preference then, so switching to a plugin EP takes
    // effect immediately — it layers onto the core already loaded. Switching to a *different core*
    // does not: that library is loaded once per process.
    const QString active = drift::ort::activeVariant();
    if (!active.isEmpty() && variant != active && variant != QLatin1String("auto")) {
        for (const drift::ort::RuntimeInfo &runtime : drift::ort::installedRuntimes()) {
            if (runtime.variant == variant) {
                m_runtimeRestartRequired = true;
                break;
            }
        }
    }
    emit kindChanged(QString::fromLatin1(drift::ort::kRuntimeKind));
}

bool AddonManager::runtimeRestartRequired() const
{
    return m_runtimeRestartRequired;
}

void AddonManager::refresh(bool force)
{
    if (m_refreshing)
        return;

    // No store to ask; the dialog explains that through serviceAvailable instead of an error.
    if (!addonServiceConfigured())
        return;

    if (!force) {
        const QFileInfo cached(cachedIndexPath());
        if (cached.exists() && cached.lastModified().secsTo(QDateTime::currentDateTime()) < kIndexMaxAgeSeconds)
            return;
    }

    setRefreshing(true);
    QNetworkRequest request{QUrl(kIndexUrl)};
    request.setRawHeader("X-Drift-Client", kClientToken.toUtf8());
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);
    // Qt 6 has no default: a stalled socket left "refreshing" set for good, and every install after
    // it waited for an index that never came.
    request.setTransferTimeout(15000);

    QNetworkReply *reply = m_network->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        setRefreshing(false);

        if (reply->error() != QNetworkReply::NoError) {
            // Non-fatal: whatever is installed keeps working, and the cached index still lists it.
            const QString error =
                QStringLiteral("Couldn’t reach the download store: %1").arg(reply->errorString());
            qWarning() << "AddonManager: index refresh failed —" << reply->errorString()
                       << "HTTP status" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
            setStatus(error);

            // Nothing else retries installs queued on this refresh; fail them or they stall at 0%.
            const QStringList waiting = std::exchange(m_awaitingFreshIndex, {});
            for (const QString &id : waiting) {
                m_failures.insert(id, error);
                emit transferFailed(id, error);
            }
            if (!waiting.isEmpty())
                emit catalogChanged();
            return;
        }

        const QByteArray body = reply->readAll();
        QSaveFile cache(cachedIndexPath());
        if (cache.open(QIODevice::WriteOnly)) {
            cache.write(body);
            cache.commit();
        }
        applyIndex(body, false);
        setStatus(QString());

        const QStringList waiting = std::exchange(m_awaitingFreshIndex, {});
        for (const QString &id : waiting)
            startDownload(id);
    });
}

void AddonManager::applyIndex(const QByteArray &json, bool fromCache)
{
    const QJsonObject root = QJsonDocument::fromJson(json).object();
    if (root.value(QStringLiteral("schema")).toInt() != 1) {
        if (!fromCache)
            setStatus(QStringLiteral("The download store returned something this version can’t read."));
        return;
    }

    // One index serves every platform, so rows that carry native code declare which ones they are
    // for and the rest are dropped before they ever reach the UI. An absent or empty list means
    // content that runs anywhere, which is everything except the Acceleration addons.
    const QString platform = currentPlatform();
    m_remote.clear();
    for (const QJsonValue &value : root.value(QStringLiteral("addons")).toArray()) {
        const QJsonObject addon = value.toObject();
        const QJsonArray platforms = addon.value(QStringLiteral("platforms")).toArray();
        if (!platforms.isEmpty() && !platforms.contains(QJsonValue(platform)))
            continue;
        m_remote.append(addon);
    }

    emit catalogChanged();
}

void AddonManager::install(const QString &id)
{
    if (m_transfers.contains(id) || !addonServiceConfigured())
        return;

    m_failures.remove(id);
    // A failed refresh never consumes the 403 retry, so a fresh attempt must re-arm it.
    m_retried.remove(id);
    // The in-flight refresh may replace an expired download URL; wait for it instead of racing.
    if (m_refreshing) {
        if (!m_awaitingFreshIndex.contains(id))
            m_awaitingFreshIndex.append(id);
        emit catalogChanged();
        return;
    }
    startDownload(id);
}

void AddonManager::startDownload(const QString &id)
{
    QJsonObject addon;
    for (const QJsonObject &candidate : m_remote) {
        if (candidate.value(QStringLiteral("id")).toString() == id) {
            addon = candidate;
            break;
        }
    }

    const QList<Piece> pieces = piecesOf(addon);
    if (pieces.isEmpty()) {
        if (!m_awaitingFreshIndex.contains(id))
            m_awaitingFreshIndex.append(id);
        refresh(true);
        return;
    }

    auto transfer = std::make_shared<Transfer>();
    transfer->id = id;
    transfer->pieces = pieces;
    for (const Piece &piece : pieces)
        transfer->total += piece.size;
    transfer->version = addon.value(QStringLiteral("version")).toString();
    transfer->packagePath = QDir(addonDownloadCacheDir())
                                .filePath(QStringLiteral("%1-%2.driftpkg").arg(id, transfer->version));

    // Resume where a previous attempt stopped rather than re-fetching hundreds of megabytes.
    const QString partial = transfer->packagePath + QStringLiteral(".part");
    transfer->file.setFileName(partial);
    if (!transfer->file.open(QIODevice::WriteOnly | QIODevice::Append)) {
        m_failures.insert(id, QStringLiteral("Cannot write to the download cache"));
        emit catalogChanged();
        emit transferFailed(id, m_failures.value(id));
        return;
    }

    m_transfers.insert(id, transfer);
    emit catalogChanged();
    fetchPiece(id);
}

// Asks for what is missing of the piece the download stopped in; the file is open to go on writing.
void AddonManager::fetchPiece(const QString &id)
{
    const auto transfer = m_transfers.value(id);
    if (!transfer)
        return;
    const qint64 have = QFileInfo(transfer->file.fileName()).size();
    qint64 offset = 0;
    transfer->piece = pieceAt(transfer->pieces, have, &offset);
    if (transfer->piece < 0) { // whole already: the app was closed before it could open it
        transfer->file.close();
        finishPackage(id);
        return;
    }

    QNetworkRequest request{QUrl(transfer->pieces.at(transfer->piece).url)};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);
    if (offset > 0)
        request.setRawHeader("Range", QByteArrayLiteral("bytes=") + QByteArray::number(offset) + "-");
    // Idle timeout (no bytes for a minute), not a cap on the whole download.
    request.setTransferTimeout(60000);

    transfer->reply = m_network->get(request);

    QNetworkReply *reply = transfer->reply;
    const double total = double(transfer->total);

    connect(reply, &QNetworkReply::readyRead, this, [this, transfer] {
        if (!transfer->reply)
            return;
        // An error body (e.g. an expired link's 403 JSON) would corrupt the .part a retry resumes.
        const int status =
            transfer->reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray chunk = transfer->reply->readAll();
        if (status != 0 && (status < 200 || status >= 300))
            return;
        transfer->file.write(chunk);
    });
    connect(reply, &QNetworkReply::downloadProgress, this,
            [this, id, have, total](qint64 received, qint64) {
                const double done = double(have + received);
                emit progressChanged(id, total > 0 ? qMin(1.0, done / total) : 0.0,
                                     QStringLiteral("Downloading"));
            });
    connect(reply, &QNetworkReply::finished, this, [this, id] { finishDownload(id); });
}

void AddonManager::finishDownload(const QString &id)
{
    const auto transfer = m_transfers.value(id);
    if (!transfer)
        return;

    QNetworkReply *reply = transfer->reply;
    if (!reply)
        return;
    reply->deleteLater();

    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    const QByteArray tail = reply->readAll();
    // A small error body can arrive only here, never through readyRead.
    if (status == 0 || (status >= 200 && status < 300))
        transfer->file.write(tail);
    transfer->file.close();

    if (transfer->cancelled) {
        m_transfers.remove(id);
        emit catalogChanged();
        return;
    }

    if (reply->error() != QNetworkReply::NoError) {
        m_transfers.remove(id);

        // A rejected ticket, or a package no longer where the index said (moved to another
        // repository), means the index we started from has gone stale, not that anything is
        // wrong with the addon — fetch a fresh one and pick the download back up where it stopped.
        if ((status == 403 || status == 404) && !m_retried.contains(id)) {
            m_retried.insert(id);
            m_awaitingFreshIndex.append(id);
            emit catalogChanged();
            refresh(true);
            return;
        }

        m_transfers.insert(id, transfer);
        // The .part file is deliberately left in place so the next attempt resumes, except when
        // the server says the range is past the end (416): the file was already whole (the app was
        // closed before the rename) and resuming would fail the same way forever.
        if (status == 416)
            QFile::remove(transfer->packagePath + QStringLiteral(".part"));
        failTransfer(id, reply->errorString());
        return;
    }
    m_retried.remove(id);

    // The next piece goes right behind this one. A piece that did not bring exactly its bytes leaves nothing to trust.
    if (transfer->pieces.size() > 1) {
        qint64 end = 0;
        for (int i = 0; i <= transfer->piece; ++i)
            end += transfer->pieces.at(i).size;
        if (QFileInfo(transfer->file.fileName()).size() != end) {
            QFile::remove(transfer->file.fileName());
            failTransfer(id, QStringLiteral("The download did not arrive whole"));
            return;
        }
        if (transfer->piece + 1 < transfer->pieces.size()) {
            if (!transfer->file.open(QIODevice::WriteOnly | QIODevice::Append)) {
                failTransfer(id, QStringLiteral("Cannot write to the download cache"));
                return;
            }
            fetchPiece(id);
            return;
        }
    }
    finishPackage(id);
}

void AddonManager::finishPackage(const QString &id)
{
    const auto transfer = m_transfers.value(id);
    if (!transfer)
        return;
    const QString partial = transfer->packagePath + QStringLiteral(".part");
    QFile::remove(transfer->packagePath);
    if (!QFile::rename(partial, transfer->packagePath)) {
        failTransfer(id, QStringLiteral("Could not finalise the download"));
        return;
    }

    beginExtract(id, transfer->packagePath);
}

void AddonManager::beginExtract(const QString &id, const QString &packagePath)
{
    const auto transfer = m_transfers.value(id);
    if (!transfer)
        return;

    transfer->extracting = true;
    emit catalogChanged();
    emit progressChanged(id, 0.0, QStringLiteral("Installing"));

    const QString destination = addonInstallDir(id);

    // Verification and decompression are seconds of work on a large model, so they never run on
    // the GUI thread. The lambda owns a copy of the shared_ptr, so the cancel flag stays alive.
    auto *watcher = new QFutureWatcher<QPair<bool, QString>>(this);
    connect(watcher, &QFutureWatcher<QPair<bool, QString>>::finished, this,
            [this, id, packagePath, watcher] {
                watcher->deleteLater();
                const auto [ok, message] = watcher->result();
                const auto finished = m_transfers.value(id);
                m_transfers.remove(id);
                QFile::remove(packagePath);

                if (!ok) {
                    if (finished && finished->cancelled) {
                        emit catalogChanged();
                        emit transferFailed(id, QStringLiteral("Cancelled"));
                        return;
                    }
                    m_failures.insert(id, message);
                    setStatus(message);
                    emit catalogChanged();
                    emit transferFailed(id, message);
                    return;
                }

                reloadAddonRegistry();
                const InstalledAddon *installed = installedAddon(id);
                QStringList kinds;
                if (installed) {
                    for (const InstalledProvide &provide : installed->provides)
                        kinds.append(provide.kind);
                }
                reloadForKinds(kinds);
                emit catalogChanged();
                emit transferSucceeded(id);
            });

    watcher->setFuture(QtConcurrent::run([transfer, packagePath, destination]() -> QPair<bool, QString> {
        PackageInfo info;
        QString error;
        const bool ok = drift::addon::install(
            packagePath, destination,
            [transfer](qint64, qint64) { return !transfer->cancelled; }, &info, &error);
        if (!ok)
            return {false, error};
        if (!recordInstalledAddon(info, &error))
            return {false, error};
        return {true, QString()};
    }));
}

void AddonManager::failTransfer(const QString &id, const QString &message)
{
    m_transfers.remove(id);
    m_failures.insert(id, message);
    setStatus(message);
    emit catalogChanged();
    emit transferFailed(id, message);
}

void AddonManager::cancel(const QString &id)
{
    const auto transfer = m_transfers.value(id);
    if (!transfer)
        return;

    // One pack of Install all stopped by hand: the queue goes on without it (a cancelled download
    // reports nothing, so it would wait for it forever).
    if (m_bulkRunning && m_bulkActive.contains(id)) {
        m_bulkActive.removeAll(id);
        m_bulkFraction.remove(id);
        m_bulkTotal = qMax(0, m_bulkTotal - 1);
        m_bulkBytesTotal = qMax(0.0, m_bulkBytesTotal - m_bulkSize.value(id));
        QTimer::singleShot(0, this, [this] {
            savePendingBulk();
            pumpBulk();
            emitBulkChanged(true);
        });
    }

    transfer->cancelled = true;
    if (transfer->reply)
        transfer->reply->abort(); // the finished handler tidies up
}

void AddonManager::uninstall(const QString &id)
{
    const InstalledAddon *installed = installedAddon(id);
    if (!installed)
        return;

    QStringList kinds;
    for (const InstalledProvide &provide : installed->provides)
        kinds.append(provide.kind);
    const bool custom = installed->custom;

    QString error;
    QDir(installed->dir).removeRecursively();
    if (!custom)
        forgetInstalledAddon(id, &error);
    reloadAddonRegistry();
    reloadForKinds(kinds);
    m_failures.remove(id);
    emit catalogChanged();
}

void AddonManager::reloadForKinds(const QStringList &kinds)
{
    for (const QString &kind : kinds) {
        // reloadFontCatalog touches QFontDatabase, so it has to be here on the GUI thread rather
        // than on the extraction worker — same constraint as the call in main().
        if (kind == QLatin1String("fonts"))
            reloadFontCatalog();
        else if (kind == QLatin1String("stickers"))
            reloadStickerCatalog();
        else if (kind == QLatin1String("text-styles"))
            reloadTextStyleCatalog();
        else if (kind == QLatin1String("sound-effects"))
            reloadSoundEffectCatalog();
        else if (kind == QLatin1String("face-props"))
            reloadFacePropCatalog();
        else if (kind == QLatin1String("emoji-font"))
            reloadEmojiCatalog();
        else if (kind == QLatin1String("effects"))
            reloadEffectCatalog();
        else if (kind == QLatin1String("transitions"))
            reloadTransitionCatalog();
        else if (kind == QLatin1String("audio-effects"))
            reloadAudioEffectCatalog();
        else if (kind == QLatin1String("effect-templates"))
            reloadEffectTemplateCatalog();
        else if (kind == QLatin1String("scene-templates"))
            reloadSceneTemplateCatalog();
        else if (kind == QLatin1String(drift::ort::kRuntimeKind)
                 || kind == QLatin1String(drift::ort::kPluginEpKind)) {
            // Nothing to reload. But a runtime that has already been loaded stays loaded for the
            // life of the process, so an install or removal only lands on the next launch —
            // whereas installing the first one, before anything has loaded, works immediately.
            if (!drift::ort::activeVariant().isEmpty())
                m_runtimeRestartRequired = true;
        } else if (kind == QLatin1String(drift::pdfium::kPdfiumKind)) {
            // Placeholders drawn before the install must not outlive it.
            drift::clearPdfRenderCaches();
            // Same as the runtimes: a loaded library stays loaded for the life of the process.
            if (drift::pdfium::loaded())
                m_runtimeRestartRequired = true;
        }
        // whisper-model, sam2-model, face-model, body-model and object-model need nothing: sessions are
        // created lazily on next use.
        emit kindChanged(kind);
    }
}

QVariantMap AddonManager::inspectUserPackage(const QUrl &url)
{
    QFile::remove(m_userPackagePath);
    m_userPackagePath.clear();

    // Staged locally first: the installer seeks and checks the file size, which a content:// URI
    // does not reliably support.
    const auto source = AndroidUri::openForRead(url);
    if (!source)
        return {{QStringLiteral("error"), tr("Could not open that file.")}};
    const QString staged = QDir(addonDownloadCacheDir()).filePath(QStringLiteral("user-import.driftfx"));
    QFile out(staged);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate) || out.write(source->readAll()) < 0)
        return {{QStringLiteral("error"), tr("Could not read that file.")}};
    out.close();

    QString error;
    const auto info = readManifest(staged, &error, Container::User);
    if (!info) {
        QFile::remove(staged);
        return {{QStringLiteral("error"), tr("This is not a Flip Studio effect file (%1).").arg(error)}};
    }
    m_userPackagePath = staged;
    return {
        {QStringLiteral("name"), info->name},
        {QStringLiteral("kind"), info->provides.first().kind},
        {QStringLiteral("version"), info->version},
        {QStringLiteral("author"), info->author},
        {QStringLiteral("description"), info->description},
    };
}

bool AddonManager::isUserPackage(const QUrl &url) const
{
    const auto file = AndroidUri::openForRead(url);
    return file && file->read(8) == QByteArrayLiteral("DRIFTFX\0");
}

void AddonManager::installUserPackage()
{
    if (m_userPackagePath.isEmpty())
        return;
    const QString packagePath = std::exchange(m_userPackagePath, QString());
    const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    using Result = std::tuple<QString, QString, QString>; // name, kind, error
    auto *watcher = new QFutureWatcher<Result>(this);
    connect(watcher, &QFutureWatcher<Result>::finished, this, [this, watcher, packagePath] {
        watcher->deleteLater();
        QFile::remove(packagePath);
        const auto [name, kind, error] = watcher->result();
        if (error.isEmpty())
            reloadForKinds({kind});
        emit userPackageInstalled(name, error);
    });

    watcher->setFuture(QtConcurrent::run([packagePath, appData]() -> Result {
        QString error;
        const auto manifest = readManifest(packagePath, &error, Container::User);
        if (!manifest)
            return {QString(), QString(), error};
        const PackageProvide provide = manifest->provides.first();
        const QString folder = manifest->files.first().path.mid(provide.root.size() + 1).section(QLatin1Char('/'), 0, 0);

        // Extracted next to its final home so the last step is a rename on the same filesystem.
        // The user folders (<AppData>/effects, <AppData>/transitions) are the same roots the
        // catalogs already scan for unsigned packages.
        const QDir kindDir(QDir(appData).filePath(provide.kind));
        const QString staging = kindDir.filePath(QStringLiteral(".import-") + folder);
        PackageInfo info;
        if (!drift::addon::install(packagePath, staging, {}, &info, &error, Container::User))
            return {manifest->name, provide.kind, error};

        const QString destination = kindDir.filePath(folder);
        QDir(destination).removeRecursively();
        const bool moved = QDir().rename(QDir(staging).filePath(provide.root + QLatin1Char('/') + folder), destination);
        QDir(staging).removeRecursively();
        if (!moved)
            return {info.name, provide.kind, QStringLiteral("cannot move %1 into place").arg(folder)};
        return {info.name, provide.kind, QString()};
    }));
}

QVariantMap AddonManager::inspectAddonFile(const QUrl &url)
{
    if (m_addonFileBusy)
        return {{QStringLiteral("error"), tr("Another addon is still installing.")}};
    discardAddonFile();

    QString path;
    {
        const auto source = AndroidUri::openForRead(url);
        if (!source)
            return {{QStringLiteral("error"), tr("Could not open that file.")}};
        const QByteArray head = source->peek(8);
        if (head == QByteArrayLiteral("DRIFTFX\0")) {
            QVariantMap info = inspectUserPackage(url);
            info.insert(QStringLiteral("type"), QStringLiteral("driftfx"));
            return info;
        }
        if (head == QByteArrayLiteral("DRIFTPKG"))
            m_addonFileType = QStringLiteral("driftpkg");
        else if (drift::zip::looksLikeZip(head))
            m_addonFileType = QStringLiteral("zip");
        else
            return {{QStringLiteral("error"), tr("This is not a Flip Studio addon file.")}};

        if (url.isLocalFile()) {
            path = url.toLocalFile();
        } else {
            // Staged locally: both readers seek, which a content:// URI does not reliably support.
            path = QDir(addonDownloadCacheDir()).filePath(QStringLiteral("addon-import.") + m_addonFileType);
            QFile out(path);
            if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate))
                return {{QStringLiteral("error"), tr("Could not read that file.")}};
            while (!source->atEnd()) {
                const QByteArray chunk = source->read(1 << 20);
                if (chunk.isEmpty() || out.write(chunk) != chunk.size()) {
                    out.close();
                    QFile::remove(path);
                    return {{QStringLiteral("error"), tr("Could not read that file.")}};
                }
            }
            m_addonFileOwned = true;
        }
    }
    m_addonFilePath = path;

    QString error;
    std::optional<PackageInfo> info;
    if (m_addonFileType == QLatin1String("driftpkg")) {
        info = readManifest(path, &error);
    } else {
        QFile zip(path);
        const QList<drift::zip::Entry> entries =
            zip.open(QIODevice::ReadOnly) ? drift::zip::readEntries(zip, &error) : QList<drift::zip::Entry>();
        // manifest.json at the top, or inside the single folder a zipped folder unpacks to.
        const drift::zip::Entry *manifest = nullptr;
        for (const drift::zip::Entry &entry : entries) {
            if (entry.isDir || !entry.path.endsWith(QLatin1String("manifest.json")))
                continue;
            if (entry.path == QLatin1String("manifest.json")) {
                manifest = &entry;
                break;
            }
            if (!manifest && entry.path.count(QLatin1Char('/')) == 1
                && entry.path.section(QLatin1Char('/'), 1) == QLatin1String("manifest.json")) {
                manifest = &entry;
            }
        }
        if (manifest) {
            m_addonFileZipPrefix = manifest->path.left(manifest->path.size() - int(qstrlen("manifest.json")));
            QByteArray json;
            if (drift::zip::extractEntry(zip, *manifest, json))
                info = parseFolderManifest(json, &error);
            else
                error = QStringLiteral("cannot read manifest.json");
        } else if (error.isEmpty()) {
            error = QStringLiteral("no manifest.json");
        }
    }

    if (!info || !checkCompatible(*info, &error)) {
        discardAddonFile();
        return {{QStringLiteral("error"), tr("Could not use this addon (%1).").arg(error)}};
    }

    m_addonFileId = info->id;
    m_addonFileName = info->name.isEmpty() ? info->id : info->name;

    QString replaces;
    if (const InstalledAddon *existing = installedAddon(info->id)) {
        replaces = existing->name;
    } else {
        for (const QJsonObject &addon : m_remote) {
            if (addon.value(QStringLiteral("id")).toString() == info->id)
                replaces = addon.value(QStringLiteral("name")).toString();
        }
    }

    return {
        {QStringLiteral("type"), m_addonFileType},
        {QStringLiteral("name"), m_addonFileName},
        {QStringLiteral("version"), info->version},
        {QStringLiteral("author"), info->author},
        {QStringLiteral("description"), info->description},
        {QStringLiteral("nativeCode"), hasNativeCode(*info)},
        {QStringLiteral("replaces"), replaces},
    };
}

void AddonManager::installAddonFile(bool acceptUnverified)
{
    if (m_addonFilePath.isEmpty() || m_addonFileBusy)
        return;
    // A zip is never signed, so there is nothing to check before asking.
    if (m_addonFileType == QLatin1String("zip") && !acceptUnverified) {
        emit addonFileNeedsConfirmation();
        return;
    }

    m_addonFileBusy = true;
    const QString path = m_addonFilePath;
    const QString type = m_addonFileType;
    const QString prefix = m_addonFileZipPrefix;
    const QString id = m_addonFileId;
    const QString name = m_addonFileName;

    // An addon of the same id elsewhere would shadow the new one or be shadowed by it: the
    // registry lists installed.json first and skips a custom folder whose id is taken.
    QString previousDir;
    bool previousCustom = false;
    QStringList kinds;
    if (const InstalledAddon *existing = installedAddon(id)) {
        previousDir = existing->dir;
        previousCustom = existing->custom;
        for (const InstalledProvide &provide : existing->provides)
            kinds.append(provide.kind);
    }

    enum class Outcome { Installed, NeedsConfirmation, Failed };
    using Result = std::tuple<Outcome, QStringList, QString>; // outcome, kinds, error
    auto *watcher = new QFutureWatcher<Result>(this);
    connect(watcher, &QFutureWatcher<Result>::finished, this, [this, watcher, name, kinds] {
        watcher->deleteLater();
        m_addonFileBusy = false;
        const auto [outcome, installedKinds, error] = watcher->result();
        if (outcome == Outcome::NeedsConfirmation) {
            emit addonFileNeedsConfirmation();
            return;
        }
        discardAddonFile();
        reloadAddonRegistry();
        if (outcome == Outcome::Installed) {
            QStringList all = kinds + installedKinds;
            all.removeDuplicates();
            reloadForKinds(all);
        }
        emit catalogChanged();
        emit userPackageInstalled(name, error);
    });

    watcher->setFuture(QtConcurrent::run([=]() -> Result {
        QString error;
        if (type == QLatin1String("driftpkg")) {
            bool official = false;
            if (!acceptUnverified) {
                const SignatureCheck check = checkSignature(path, &error);
                if (check == SignatureCheck::Corrupt)
                    return {Outcome::Failed, {}, error};
                if (check == SignatureCheck::Unverified)
                    return {Outcome::NeedsConfirmation, {}, {}};
                official = true;
            }
            PackageInfo info;
            if (!drift::addon::install(path, addonInstallDir(id), {}, &info, &error, Container::Signed, official))
                return {Outcome::Failed, {}, error};
            if (!recordInstalledAddon(info, &error, !official))
                return {Outcome::Failed, {}, error};
            if (previousCustom)
                QDir(previousDir).removeRecursively();
            QStringList installed;
            for (const PackageProvide &provide : info.provides)
                installed.append(provide.kind);
            return {Outcome::Installed, installed, {}};
        }

        QFile zip(path);
        if (!zip.open(QIODevice::ReadOnly))
            return {Outcome::Failed, {}, zip.errorString()};
        const QList<drift::zip::Entry> entries = drift::zip::readEntries(zip, &error);
        if (entries.isEmpty())
            return {Outcome::Failed, {}, error.isEmpty() ? QStringLiteral("the zip is empty") : error};

        const QString dest = QDir(customAddonsDir()).filePath(id);
        const QString staging = dest + QStringLiteral(".partial");
        QDir(staging).removeRecursively();
        const auto failZip = [&](const QString &message) -> Result {
            QDir(staging).removeRecursively();
            return {Outcome::Failed, {}, message};
        };
        for (const drift::zip::Entry &entry : entries) {
            if (entry.isDir || !entry.path.startsWith(prefix))
                continue;
            const QString rel = entry.path.mid(prefix.size());
            QByteArray bytes;
            if (!drift::zip::extractEntry(zip, entry, bytes))
                return failZip(QStringLiteral("cannot extract %1").arg(entry.path));
            const QString target = QDir(staging).filePath(rel);
            if (!QDir().mkpath(QFileInfo(target).absolutePath()))
                return failZip(QStringLiteral("cannot create %1").arg(QFileInfo(target).absolutePath()));
            QFile out(target);
            if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate) || out.write(bytes) != bytes.size())
                return failZip(QStringLiteral("cannot write %1").arg(target));
        }

        QFile manifestFile(QDir(staging).filePath(QStringLiteral("manifest.json")));
        if (!manifestFile.open(QIODevice::ReadOnly))
            return failZip(QStringLiteral("no manifest.json"));
        const auto info = parseFolderManifest(manifestFile.readAll(), &error);
        manifestFile.close();
        if (!info)
            return failZip(error);

        if (!previousDir.isEmpty()) {
            QDir(previousDir).removeRecursively();
            if (!previousCustom)
                forgetInstalledAddon(id, &error);
        }
        QDir(dest).removeRecursively();
        if (!QDir().rename(staging, dest))
            return failZip(QStringLiteral("cannot move %1 into place").arg(id));

        QStringList installed;
        for (const PackageProvide &provide : info->provides)
            installed.append(provide.kind);
        return {Outcome::Installed, installed, {}};
    }));
}

void AddonManager::discardAddonFile()
{
    if (m_addonFileOwned)
        QFile::remove(m_addonFilePath);
    m_addonFilePath.clear();
    m_addonFileType.clear();
    m_addonFileZipPrefix.clear();
    m_addonFileId.clear();
    m_addonFileName.clear();
    m_addonFileOwned = false;
}

QUrl AddonManager::customAddonsFolderUrl() const
{
    QDir().mkpath(customAddonsDir());
    return QUrl::fromLocalFile(customAddonsDir());
}

void AddonManager::rescanCustomAddons()
{
    const auto snapshot = [] {
        QStringList entries;
        QStringList kinds;
        for (const InstalledAddon &addon : installedAddons()) {
            if (!addon.custom)
                continue;
            entries.append(addon.id + QLatin1Char('@') + addon.version);
            for (const InstalledProvide &provide : addon.provides)
                kinds.append(provide.kind);
        }
        return std::pair{entries, kinds};
    };

    const auto [before, beforeKinds] = snapshot();
    reloadAddonRegistry();
    const auto [after, afterKinds] = snapshot();
    if (before == after)
        return;

    QStringList kinds = beforeKinds + afterKinds;
    kinds.removeDuplicates();
    reloadForKinds(kinds);
    emit catalogChanged();
}

void AddonManager::sweepDownloadCache()
{
    // Completed .driftpkg files are removed after a successful install, so anything left here is
    // from a crash. Half-finished .part files are kept — the next install resumes them.
    // Not while another Flip Studio (one closed but still finishing Install all) is installing them.
    if (installAllRunningElsewhere())
        return;
    QDir cache(addonDownloadCacheDir());
    const QStringList stale = cache.entryList({QStringLiteral("*.driftpkg"), QStringLiteral("*.driftfx"),
                                               QStringLiteral("*.zip")},
                                              QDir::Files);
    for (const QString &name : stale)
        QFile::remove(cache.filePath(name));
}

// --- Install all (0.32) ---------------------------------------------------------------------

namespace {

constexpr int kBulkParallel = 2;

QString bulkLockPath()
{
    return QDir(addonDownloadCacheDir()).filePath(QStringLiteral("install-all.lock"));
}

QString pendingBulkKey()
{
    return QStringLiteral("addons/installAllPending");
}

} // namespace

QVariantMap AddonManager::installAllPlan(const QStringList &only) const
{
    QStringList names;
    double bytes = 0.0;
    int count = 0;
    for (const QVariant &value : catalog()) {
        const QVariantMap row = value.toMap();
        const QString id = row.value(QStringLiteral("id")).toString();
        const QString state = row.value(QStringLiteral("state")).toString();
        if (row.value(QStringLiteral("custom")).toBool() || (!only.isEmpty() && !only.contains(id)))
            continue;
        if (state != QLatin1String("available") && state != QLatin1String("update-available")
            && state != QLatin1String("failed"))
            continue;
        ++count;
        bytes += row.value(QStringLiteral("downloadSize")).toDouble();
        names.append(row.value(QStringLiteral("name")).toString());
    }
    return QVariantMap{{QStringLiteral("count"), count},
                       {QStringLiteral("bytes"), bytes},
                       {QStringLiteral("names"), names}};
}

bool AddonManager::installAllRunningElsewhere() const
{
    if (m_bulkRunning)
        return false;
    QLockFile probe(bulkLockPath());
    probe.setStaleLockTime(0);
    if (probe.tryLock(0)) {
        probe.unlock();
        return false;
    }
    return probe.error() == QLockFile::LockFailedError;
}

bool AddonManager::installAll(const QStringList &only)
{
    if (m_bulkRunning || !addonServiceConfigured())
        return false;
    QList<QPair<double, QVariantMap>> rows;
    for (const QVariant &value : catalog()) {
        const QVariantMap row = value.toMap();
        const QString id = row.value(QStringLiteral("id")).toString();
        const QString state = row.value(QStringLiteral("state")).toString();
        if (row.value(QStringLiteral("custom")).toBool() || (!only.isEmpty() && !only.contains(id)))
            continue;
        if (state != QLatin1String("available") && state != QLatin1String("update-available")
            && state != QLatin1String("failed"))
            continue;
        rows.append({row.value(QStringLiteral("downloadSize")).toDouble(), row});
    }
    if (rows.isEmpty())
        return false;

    // Two Flip Studios installing the same packs would write the same .part files.
    m_bulkLock = std::make_unique<QLockFile>(bulkLockPath());
    m_bulkLock->setStaleLockTime(0);
    if (!m_bulkLock->tryLock(0)) {
        m_bulkLock.reset();
        setStatus(tr("Another Flip Studio window is already installing the extras."));
        return false;
    }

    // Smallest first: most of the list is ready within a minute, the big AI models come last.
    std::stable_sort(rows.begin(), rows.end(), [](const auto &a, const auto &b) { return a.first < b.first; });
    m_bulkQueue.clear();
    m_bulkActive.clear();
    m_bulkIds.clear();
    m_bulkSize.clear();
    m_bulkFraction.clear();
    m_bulkName.clear();
    m_bulkFailedNames.clear();
    m_bulkInstalled = 0;
    m_bulkBytesTotal = 0.0;
    m_bulkBytesSettled = 0.0;
    for (const auto &[size, row] : rows) {
        const QString id = row.value(QStringLiteral("id")).toString();
        m_bulkQueue.append(id);
        m_bulkIds.insert(id);
        m_bulkSize.insert(id, size);
        m_bulkName.insert(id, row.value(QStringLiteral("name")).toString());
        m_bulkBytesTotal += size;
    }
    m_bulkTotal = int(m_bulkQueue.size());
    m_bulkRunning = true;
    savePendingBulk();
    pumpBulk();
    emitBulkChanged(true);
    return true;
}

void AddonManager::pumpBulk()
{
    while (m_bulkRunning && m_bulkActive.size() < kBulkParallel && !m_bulkQueue.isEmpty()) {
        const QString id = m_bulkQueue.takeFirst();
        m_bulkActive.append(id);
        m_bulkFraction.insert(id, 0.0);
        if (!m_transfers.contains(id))
            install(id);
    }
    if (m_bulkRunning && m_bulkActive.isEmpty() && m_bulkQueue.isEmpty())
        endBulk(false);
}

void AddonManager::settleBulk(const QString &id, bool ok)
{
    if (!m_bulkRunning || !m_bulkActive.contains(id))
        return;
    m_bulkActive.removeAll(id);
    m_bulkFraction.remove(id);
    m_bulkBytesSettled += m_bulkSize.value(id);
    if (ok)
        ++m_bulkInstalled;
    else
        m_bulkFailedNames.append(m_bulkName.value(id, id));
    savePendingBulk();
    pumpBulk();
    emitBulkChanged(true);
}

void AddonManager::cancelInstallAll()
{
    if (!m_bulkRunning)
        return;
    m_bulkQueue.clear();
    const QStringList active = std::exchange(m_bulkActive, {});
    for (const QString &id : active)
        cancel(id);
    endBulk(true);
}

void AddonManager::endBulk(bool cancelled)
{
    if (!m_bulkRunning)
        return;
    m_bulkRunning = false;
    m_bulkQueue.clear();
    m_bulkActive.clear();
    QSettings().remove(pendingBulkKey());
    if (m_bulkLock) {
        m_bulkLock->unlock();
        m_bulkLock.reset();
    }
    emitBulkChanged(true);
    emit bulkFinished(m_bulkInstalled, int(m_bulkFailedNames.size()), m_bulkFailedNames, cancelled);

    if (!m_background)
        return;
    // The window was closed: say how it went from the tray, then finish the quit.
    QString message;
    if (cancelled)
        message = tr("Installing the extras was cancelled.");
    else if (m_bulkFailedNames.isEmpty())
        message = tr("Done: %n extra(s) installed.", "", m_bulkInstalled);
    else
        message = tr("%n installed, ", "", m_bulkInstalled)
                  + tr("%n failed: %1", "", int(m_bulkFailedNames.size())).arg(m_bulkFailedNames.join(QStringLiteral(", ")));
#if defined(FLIP_HAS_TRAY)
    if (m_tray && !cancelled) {
        m_tray->setToolTip(message);
        m_tray->showMessage(QStringLiteral("Flip Studio"), message,
                            m_bulkFailedNames.isEmpty() ? QSystemTrayIcon::Information : QSystemTrayIcon::Warning,
                            8000);
        // Long enough for the notification to be read before the icon (and the process) goes.
        QTimer::singleShot(8000, qApp, [] { QCoreApplication::quit(); });
        return;
    }
#endif
    QTimer::singleShot(0, qApp, [] { QCoreApplication::quit(); });
}

QVariantMap AddonManager::bulk() const
{
    double done = m_bulkBytesSettled;
    for (auto it = m_bulkFraction.constBegin(); it != m_bulkFraction.constEnd(); ++it)
        done += it.value() * m_bulkSize.value(it.key());
    const QString current = m_bulkActive.isEmpty() ? QString() : m_bulkName.value(m_bulkActive.first());
    return QVariantMap{
        {QStringLiteral("active"), m_bulkRunning},
        {QStringLiteral("total"), m_bulkTotal},
        {QStringLiteral("done"), m_bulkInstalled + int(m_bulkFailedNames.size())},
        {QStringLiteral("installed"), m_bulkInstalled},
        {QStringLiteral("failed"), int(m_bulkFailedNames.size())},
        {QStringLiteral("failedNames"), m_bulkFailedNames},
        {QStringLiteral("current"), current},
        {QStringLiteral("bytesDone"), qMin(done, m_bulkBytesTotal)},
        {QStringLiteral("bytesTotal"), m_bulkBytesTotal},
    };
}

bool AddonManager::isBulkItem(const QString &id) const
{
    return m_bulkIds.contains(id);
}

void AddonManager::savePendingBulk() const
{
    QStringList pending = m_bulkActive + m_bulkQueue;
    QSettings settings;
    if (pending.isEmpty())
        settings.remove(pendingBulkKey());
    else
        settings.setValue(pendingBulkKey(), pending);
}

QStringList AddonManager::pendingInstallAll() const
{
    if (m_bulkRunning)
        return {};
    const QStringList saved = QSettings().value(pendingBulkKey()).toStringList();
    if (saved.isEmpty())
        return {};
    QStringList still;
    for (const QVariant &value : catalog()) {
        const QVariantMap row = value.toMap();
        const QString id = row.value(QStringLiteral("id")).toString();
        const QString state = row.value(QStringLiteral("state")).toString();
        if (saved.contains(id)
            && (state == QLatin1String("available") || state == QLatin1String("update-available")
                || state == QLatin1String("failed")))
            still.append(id);
    }
    return still;
}

void AddonManager::forgetPendingInstallAll()
{
    QSettings().remove(pendingBulkKey());
}

void AddonManager::emitBulkChanged(bool force)
{
    // Download progress ticks many times a second; the strip and the tray need a few.
    if (!force && m_bulkEmitClock.isValid() && m_bulkEmitClock.elapsed() < 250)
        return;
    m_bulkEmitClock.restart();
    emit bulkChanged();
    updateTray();
}

void AddonManager::updateTray()
{
#if defined(FLIP_HAS_TRAY)
    if (!m_tray || !m_bulkRunning)
        return;
    const QVariantMap state = bulk();
    m_tray->setToolTip(tr("Installing extras: %1 of %2").arg(qMin(state.value(QStringLiteral("done")).toInt() + 1, m_bulkTotal))
                           .arg(m_bulkTotal));
#endif
}

void AddonManager::continueInBackground()
{
    if (!m_bulkRunning) {
        QCoreApplication::quit();
        return;
    }
    m_background = true;
    // Hiding the window is not closing it, but nothing else may quit the app under the queue.
    QGuiApplication::setQuitOnLastWindowClosed(false);
#if defined(FLIP_HAS_TRAY)
    if (!m_tray && QSystemTrayIcon::isSystemTrayAvailable()) {
        m_tray = new QSystemTrayIcon(QApplication::windowIcon());
        auto *menu = new QMenu;
        menu->addAction(tr("Open Flip Studio"), this, [this] {
            m_background = false;
            QGuiApplication::setQuitOnLastWindowClosed(true);
            if (m_tray)
                m_tray->hide();
            emit showWindowRequested();
        });
        menu->addAction(tr("Cancel and quit"), this, [this] {
            cancelInstallAll(); // m_background is still set: this quits
        });
        m_tray->setContextMenu(menu);
        connect(m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
            if (reason == QSystemTrayIcon::DoubleClick || reason == QSystemTrayIcon::Trigger) {
                m_background = false;
                QGuiApplication::setQuitOnLastWindowClosed(true);
                if (m_tray)
                    m_tray->hide();
                emit showWindowRequested();
            }
        });
        // The manager is a static that outlives QApplication; the icon and its menu must not.
        connect(qApp, &QCoreApplication::aboutToQuit, this, [this] {
            if (!m_tray)
                return;
            delete m_tray->contextMenu();
            delete m_tray;
            m_tray = nullptr;
        });
    }
    if (m_tray) {
        m_tray->show();
        updateTray();
        m_tray->showMessage(QStringLiteral("Flip Studio"),
                            tr("Flip Studio will finish installing the extras and then close by itself."),
                            QSystemTrayIcon::Information, 5000);
    }
#endif
}
