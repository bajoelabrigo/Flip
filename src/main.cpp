#include "engine/AudioFileWriter.h"
#include "engine/EmojiCatalog.h"
#include "engine/FontCatalog.h"
#include "engine/TextStyleCatalog.h"
#include "engine/GpuDevice.h"
#include "engine/GpuPreference.h"
#include "engine/HwAccel.h"
#include "engine/ReverseProxyCache.h"
#ifndef Q_OS_ANDROID
#include "HeadlessApp.h"
#include "mcp/McpSession.h"
#include "mcp/McpStdio.h"
#include "mcp/McpUiRecorder.h"
#endif
#include "models/AddonManager.h"
#include "models/AppController.h"
#include "models/AssetLibrary.h"
#include "models/EditorState.h"
#include "models/FileDialogs.h"
#include "models/Haptics.h"
#include "models/PointerDevices.h"
#include "models/LayoutStore.h"
#include "models/MarketClient.h"
#include "models/AccountController.h"
#include "models/InstallStats.h"
#include "models/DriftAssetStore.h"
#include "models/SfxLibrary.h"
#include "models/UpdateChecker.h"
#include "engine/VaapiZeroCopy.h"
#include "ClipPreviewImageProvider.h"
#include "DriftImageProvider.h"
#include "MulticamImageProvider.h"
#include "SegmentImageProvider.h"
#include "ShapePreviewImageProvider.h"
#include "TextStylePreviewImageProvider.h"
#include "LottiePreviewImageProvider.h"
#include "playback/PerfLog.h"
#include "preview/PreviewItem.h"
#include "timeline/TimelineTrackItem.h"
#include "timeline/TimelineViewState.h"

// QApplication (not QGuiApplication) is required so QFileDialog can use the
// native platform file picker, which routes through xdg-desktop-portal.
#include <QApplication>
#include <QSessionManager>
#include <QCoreApplication>
#include <QEvent>
#include <QFileOpenEvent>
#include <QIcon>
#include <QImageReader>
#include <QLoggingCategory>
#include <QMessageBox>
#include <QOffscreenSurface>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QNetworkAccessManager>
#include <QNetworkDiskCache>
#include <QQmlApplicationEngine>
#include <QQmlNetworkAccessManagerFactory>
#include <QStandardPaths>
#include <QStringList>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QQuickItem>
#include <QKeyEvent>
#include <QKeySequence>
#include <QMouseEvent>
#include <QPointer>
#include <QSurfaceFormat>
#include <QtQml/qqml.h>
#include <QFile>
#include <QUrl>

#include <condition_variable>
#include <QElapsedTimer>
#include <QTimer>
#include <memory>
#include <mutex>
#include <thread>

#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#ifdef Q_OS_ANDROID
#include "core/Project.h"
#include "engine/FrameCompositor.h"

#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJniEnvironment>
#include <QJniObject>
#include <QStandardPaths>
#endif

extern "C" {
#include <libavutil/log.h>
}

#ifdef Q_OS_WIN
// Exports NVIDIA Optimus and AMD PowerXpress look up in the executable: 1 asks for the discrete
// GPU. Variables rather than constants so main() can set them from the stored preference before
// anything loads a graphics driver — Qt loads OpenGL lazily, at the first context. Zero leaves
// the choice to the driver's own profile, which is also what an absent export means.
extern "C" {
__declspec(dllexport) unsigned long NvOptimusEnablement = 0;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 0;
}
#endif

namespace {

bool verboseLoggingRequested(int argc, char *argv[])
{
    if (qEnvironmentVariableIntValue("DRIFT_VERBOSE") != 0)
        return true;
    for (int i = 1; i < argc; ++i) {
        if (qstrcmp(argv[i], "--verbose") == 0)
            return true;
    }
    return false;
}

// Qt only writes messages to stderr when it thinks a console is attached — a
// controlling TTY on Unix, a console window on Windows. Everywhere else it hands
// them to the platform's own sink instead: journald on Linux, OutputDebugString on
// Windows. So `drift > log.txt 2>&1`, which is exactly what someone does to collect
// a log for a bug report, produced an empty file and every qWarning went to the
// journal unnoticed. Send them to stderr always.
//
// Not on Android: there the platform sink is logcat, which *is* the way to read an
// Android app's log, and a GUI app's stderr goes to /dev/null. Forcing it there
// would throw the logs away rather than redirect them.
//
// QT_LOGGING_TO_CONSOLE would also work but is deprecated in Qt 6 and prints a
// warning about itself on every launch. Anything the user set already wins.
void forceStderrLogging()
{
#ifndef Q_OS_ANDROID
    if (qEnvironmentVariableIsEmpty("QT_FORCE_STDERR_LOGGING")
        && qEnvironmentVariableIsEmpty("QT_ASSUME_STDERR_HAS_CONSOLE")
        && qEnvironmentVariableIsEmpty("QT_LOGGING_TO_CONSOLE")) {
        qputenv("QT_FORCE_STDERR_LOGGING", "1");
    }
#endif
}

// FFmpeg logs at INFO and Qt prints every qDebug/qInfo, which buries the failures worth acting on
// under per-frame filtergraph chatter. qWarning is this codebase's failure channel, so it stays on
// either way. QT_LOGGING_RULES is applied after these (EnvironmentRules outrank ApiRules), so it
// still overrides them.
void applyLogLevel(bool verbose)
{
    QLoggingCategory::setFilterRules(verbose
                                         ? QStringLiteral("*.debug=true\n"
                                                          "*.info=true\n"
                                                          "qt.*.debug=false")
                                         : QStringLiteral("*.debug=false\n"
                                                          "*.info=false"));
    av_log_set_level(verbose ? AV_LOG_VERBOSE : AV_LOG_ERROR);
}

// QML's Image loads through the engine's own QNetworkAccessManager, not through any that a
// model owns, and by default that one has no cache at all — so a server's Cache-Control was
// ignored and every remote image was refetched whenever its decoded pixmap fell out of Qt's
// in-memory cache. Scrolling the marketplace grid re-downloaded thumbnails it had already
// fetched, and a restart refetched all of them.
//
// create() is documented as callable from more than one thread, so it must not hand out
// shared state; each manager gets its own cache object over the same directory, which is how
// QNetworkDiskCache is meant to be used.
class CachedNetworkAccessManagerFactory : public QQmlNetworkAccessManagerFactory
{
public:
    QNetworkAccessManager *create(QObject *parent) override
    {
        auto *manager = new QNetworkAccessManager(parent);
        auto *cache = new QNetworkDiskCache(manager);
        cache->setCacheDirectory(QStandardPaths::writableLocation(QStandardPaths::CacheLocation)
                                 + QStringLiteral("/qml-http"));
        cache->setMaximumCacheSize(256LL * 1024 * 1024);
        manager->setCache(cache);
        return manager;
    }
};

// FLIP_TRACE_CLICKS=1 (0.29): every press and release on a window, with the item stack under the
// pointer, the item that had the keyboard and the one the release goes to. To find who swallows a
// click (the first click in the inspector was lost after the selection changed) on a real build.
class ClickTracer : public QObject
{
public:
    using QObject::QObject;

protected:
    static QString describe(const QObject *o)
    {
        if (!o)
            return QStringLiteral("-");
        QString name = QString::fromLatin1(o->metaObject()->className());
        if (!o->objectName().isEmpty())
            name += QLatin1Char('#') + o->objectName();
        return name;
    }
    static QString stackAt(QQuickItem *root, QPointF scenePos)
    {
        QStringList chain;
        QQuickItem *item = root;
        while (item && chain.size() < 40) {
            chain.append(describe(item));
            QQuickItem *next = nullptr;
            const QList<QQuickItem *> kids = item->childItems();
            for (int i = kids.size() - 1; i >= 0; --i) {
                QQuickItem *k = kids.at(i);
                if (!k->isVisible() || k->opacity() <= 0.0)
                    continue;
                if (k->contains(k->mapFromScene(scenePos))) {
                    next = k;
                    break;
                }
            }
            item = next;
        }
        return chain.join(QStringLiteral(" > "));
    }
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        const QEvent::Type t = event->type();
        if (t != QEvent::MouseButtonPress && t != QEvent::MouseButtonRelease)
            return false;
        auto *window = qobject_cast<QQuickWindow *>(watched);
        if (!window)
            return false;
        auto *mouse = static_cast<QMouseEvent *>(event);
        const QPointF pos = mouse->scenePosition();
        if (t == QEvent::MouseButtonPress) {
            qInfo().noquote() << "[click] press" << pos << "focus:" << describe(window->activeFocusItem())
                              << "\n  under:" << stackAt(window->contentItem(), pos);
            // Who took it, once the press has been delivered.
            QPointer<QQuickWindow> w(window);
            QTimer::singleShot(0, window, [w, pos] {
                if (!w)
                    return;
                qInfo().noquote() << "[click]   after press: grabber"
                                  << describe(w->mouseGrabberItem()) << "focus:" << describe(w->activeFocusItem());
            });
        } else {
            QStringList chain;
            for (QQuickItem *i = window->mouseGrabberItem(); i && chain.size() < 10; i = i->parentItem())
                chain.append(describe(i));
            qInfo().noquote() << "[click] release" << pos << "grabber:" << chain.join(QStringLiteral(" < "));
        }
        return false;
    }
};

class FileOpenFilter : public QObject
{
public:
    explicit FileOpenFilter(AppController *controller, MarketClient *market, QObject *parent = nullptr)
        : QObject(parent)
        , m_controller(controller)
        , m_market(market)
    {
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::FileOpen) {
            const auto *open = static_cast<QFileOpenEvent *>(event);
            if (m_market && m_market->handleIncomingUrl(open->url()))
                return true;
            m_controller->projectFile()->queueExternalProject(open->url());
            return true;
        }
        return QObject::eventFilter(watched, event);
    }

private:
    AppController *m_controller = nullptr;
    MarketClient *m_market = nullptr;
};

// After Effects' [ and ] (move the layer so it starts or ends at the playhead) and Alt+[ / Alt+] on
// keyboards that type them with Shift or AltGr (0.30, tests #13: Latin American Spanish has [ on
// Shift, Spain's on AltGr, which Windows sends as Ctrl+Alt), so the key arrived as Shift+[ or
// Ctrl+Alt+[ and no shortcut matched. A key that produced "[" or "]" runs the action bound to it,
// with Alt when Alt was held on its own, as a shortcut would. Text fields keep it («[pausa 1s]»).
class AltGrShortcutFilter : public QObject
{
public:
    AltGrShortcutFilter(AppController *controller, QQmlApplicationEngine *engine, QObject *parent)
        : QObject(parent)
        , m_controller(controller)
        , m_engine(engine)
    {
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() != QEvent::KeyPress)
            return QObject::eventFilter(watched, event);
        const auto *key = static_cast<QKeyEvent *>(event);
        if (key->isAutoRepeat())
            return QObject::eventFilter(watched, event);
        // Ctrl+[ / Ctrl+] and with Shift (0.30, bring a layer forward or back) go by where the keys are, as in
        // After Effects: the two keys to the right of P, whatever they print. On a Latin American keyboard [ and
        // ] are Shift+{ and Shift+}, so Ctrl+[ and Ctrl+Shift+[ were the same keys (Jorge could not use them).
        // Windows' scan codes are the place on the keyboard; text fields keep their keys.
        if ((key->modifiers() & Qt::ControlModifier) && !(key->modifiers() & Qt::AltModifier)
            && key->key() != Qt::Key_BracketLeft && key->key() != Qt::Key_BracketRight) {
            const quint32 scan = key->nativeScanCode() & 0xff;
            if (scan == 0x1a || scan == 0x1b) {
                int combo = int(Qt::CTRL) | (scan == 0x1a ? Qt::Key_BracketLeft : Qt::Key_BracketRight);
                if (key->modifiers() & Qt::ShiftModifier)
                    combo |= int(Qt::SHIFT);
                if (runActionFor(QKeySequence(combo)))
                    return true;
            }
        }
        const Qt::KeyboardModifiers altGr = Qt::ControlModifier | Qt::AltModifier;
        const QString text = key->text();
        if ((text != QLatin1String("[") && text != QLatin1String("]")) || key->isAutoRepeat())
            return QObject::eventFilter(watched, event);
        Qt::KeyboardModifiers mods = key->modifiers() & ~(Qt::ShiftModifier | Qt::KeypadModifier);
        if ((mods & altGr) == altGr)
            mods &= ~altGr;
        if (mods != Qt::NoModifier && mods != Qt::AltModifier)
            return QObject::eventFilter(watched, event);
        const QString chord = mods == Qt::AltModifier ? QStringLiteral("Alt+") + text : text;
        if (QObject *focus = QGuiApplication::focusObject();
            focus && (focus->inherits("QQuickTextInput") || focus->inherits("QQuickTextEdit")))
            return QObject::eventFilter(watched, event);
        QString action;
        for (const QVariant &v : m_controller->actions()) {
            const QVariantMap map = v.toMap();
            if (map.value(QStringLiteral("shortcut")).toString() == chord)
                action = map.value(QStringLiteral("id")).toString();
        }
        if (action.isEmpty() || m_engine->rootObjects().isEmpty())
            return QObject::eventFilter(watched, event);
        QObject *host = m_engine->rootObjects().constFirst()->property("host").value<QObject *>();
        if (!host || !QMetaObject::invokeMethod(host, "dispatchAction", Q_ARG(QVariant, action)))
            return QObject::eventFilter(watched, event);
        return true;
    }

private:
    // The action whose shortcut is `wanted`, run as its Shortcut would; false when there is none or a text
    // field has the keys.
    bool runActionFor(const QKeySequence &wanted)
    {
        if (QObject *focus = QGuiApplication::focusObject();
            focus && (focus->inherits("QQuickTextInput") || focus->inherits("QQuickTextEdit")))
            return false;
        QString action;
        for (const QVariant &v : m_controller->actions()) {
            const QVariantMap map = v.toMap();
            if (QKeySequence::fromString(map.value(QStringLiteral("shortcut")).toString(), QKeySequence::PortableText)
                == wanted)
                action = map.value(QStringLiteral("id")).toString();
        }
        if (action.isEmpty() || m_engine->rootObjects().isEmpty())
            return false;
        QObject *host = m_engine->rootObjects().constFirst()->property("host").value<QObject *>();
        return host && QMetaObject::invokeMethod(host, "dispatchAction", Q_ARG(QVariant, action));
    }

    AppController *m_controller = nullptr;
    QQmlApplicationEngine *m_engine = nullptr;
};

#ifdef Q_OS_ANDROID
// On-device render check. With <AppDataLocation>/selftest.json in place, composite one frame and
// write selftest.png beside it instead of starting the UI. This is tools/renderframe moved onto
// the device: it exercises FFmpeg decode, the GLES offscreen context, the shader translation and
// package discovery with no QML, no preview item and no clock in the way.
bool runSelfTest()
{
    QString dir;
    QString projectPath;
    const QStringList candidates =
        QStandardPaths::standardLocations(QStandardPaths::AppDataLocation);
    for (const QString &candidate : candidates) {
        const QString path = QDir(candidate).filePath(QStringLiteral("selftest.json"));
        if (QFile::exists(path)) {
            dir = candidate;
            projectPath = path;
            break;
        }
    }

    if (projectPath.isEmpty()) {
        qWarning("selftest: no selftest.json in any of: %s",
                 qPrintable(candidates.join(QLatin1String(", "))));
        return false;
    }

    qWarning("selftest: loading %s", qPrintable(projectPath));

    QFile file(projectPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("selftest: cannot open %s", qPrintable(projectPath));
        return true;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        qWarning("selftest: not a JSON object");
        return true;
    }

    QString error;
    drift::Project project = drift::Project::fromJson(doc.object(), &error);
    if (!error.isEmpty()) {
        qWarning("selftest: project load failed: %s", qPrintable(error));
        return true;
    }

    const drift::TimeUs timeUs = qEnvironmentVariableIntValue("DRIFT_SELFTEST_TIME_US");

    FrameCompositor compositor;
    compositor.setProject(&project);
    const QImage frame = compositor.compositeAt(timeUs);
    if (frame.isNull()) {
        qWarning("selftest: compositor returned an empty frame at %lld us",
                 static_cast<long long>(timeUs));
        return true;
    }

    const QString outPath = QDir(dir).filePath(QStringLiteral("selftest.png"));
    if (!frame.save(outPath))
        qWarning("selftest: failed to write %s", qPrintable(outPath));
    else
        qWarning("selftest: wrote %s (%dx%d)", qPrintable(outPath), frame.width(), frame.height());

    return true;
}
#endif // Q_OS_ANDROID

#ifndef Q_OS_ANDROID
// Creates a throwaway context in `format`. On success reports what the driver
// actually handed back, which is not always what was asked for.
bool probeOpenGl(const QSurfaceFormat &format, QSurfaceFormat *obtained = nullptr,
                 QString *renderer = nullptr, QString *vendor = nullptr)
{
    QOffscreenSurface surface;
    surface.setFormat(format);
    surface.create();
    if (!surface.isValid())
        return false;

    QOpenGLContext ctx;
    ctx.setFormat(format);
    if (!ctx.create())
        return false;
    if (obtained)
        *obtained = ctx.format();
    if ((renderer || vendor) && ctx.makeCurrent(&surface)) {
        if (QOpenGLFunctions *fn = ctx.functions()) {
            if (renderer) {
                if (const char *name = reinterpret_cast<const char *>(fn->glGetString(GL_RENDERER)))
                    *renderer = QString::fromUtf8(name);
            }
            if (vendor) {
                if (const char *name = reinterpret_cast<const char *>(fn->glGetString(GL_VENDOR)))
                    *vendor = QString::fromUtf8(name);
            }
        }
        // While a context is current: on EGL this is what names the DRM device Qt draws
        // through, which is finer-grained than the vendor string and the only way to tell two
        // GPUs of the same vendor apart.
        drift::gpu::probeRenderDrmNode();
        ctx.doneCurrent();
    }
    return true;
}

// Qt Quick asks for QSurfaceFormat::defaultFormat() and calls qFatal() when it
// cannot have it, so on a driver below OpenGL 3.3 Drift aborts before there is a
// window to put an error in — the app simply vanishes. Say why first.
void warnIfNoOpenGl()
{
    // Probe exactly what Qt Quick will ask for — and check what came *back*, not
    // just that creation succeeded. Both WGL and GLX quietly clamp the request to
    // whatever the driver can do rather than failing it, so a machine that tops out
    // at 3.0 hands back a valid 3.0 context and only the version reveals it. That
    // clamp is the whole of issue #139: Qt Quick is content, and the compositor's
    // 3.3 floor is what breaks.
    auto atLeast33 = [](const QSurfaceFormat &f) {
        return f.majorVersion() > 3 || (f.majorVersion() == 3 && f.minorVersion() >= 3);
    };

    QSurfaceFormat obtained;
    QString renderer;
    QString vendor;
    bool haveGl = probeOpenGl(QSurfaceFormat::defaultFormat(), &obtained, &renderer, &vendor);
    // Tell the decoder which GPU will be drawing, while this is the only context that has
    // existed. Decoding on a card that is not the one compositing costs a PCIe round trip per
    // previewed frame, and a reader keeps whichever backend it opened with, so this has to be
    // known before the first clip does — not whenever the compositor happens to come up.
    drift::hwaccel::setRenderVendor(vendor);
    if (haveGl && atLeast33(obtained))
        return;

    // The 3.3 request did not give us 3.3. The two platforms disagree about how it
    // fails — WGL clamps and hands back a valid older context, GLX refuses outright
    // — so ask again for the bare minimum. That is what reveals the driver's real
    // ceiling, and it is the difference between "your driver is too old" and "you
    // have no driver", which are very different things to tell someone.
    if (!haveGl)
        haveGl = probeOpenGl(QSurfaceFormat(), &obtained, &renderer, &vendor);
    if (!vendor.isEmpty())
        drift::hwaccel::setRenderVendor(vendor);

    const QString driver =
        renderer.isEmpty() ? QCoreApplication::translate("main", "unknown") : renderer;

    QString title;
    QString body;
    if (!haveGl) {
        title = QCoreApplication::translate("main", "No OpenGL driver");
        body = QCoreApplication::translate(
            "main",
            "Flip Studio could not create an OpenGL context, so it cannot draw its interface "
            "or render the preview.\n\nInstall or update your graphics driver.");
    } else if (atLeast33(obtained)) {
        // New enough, so it is the 3.3 *core profile* that could not be had — a
        // driver or session quirk, not old hardware. Do not tell someone their GPU
        // is too old when it is not.
        title = QCoreApplication::translate("main", "OpenGL context unavailable");
        body = QCoreApplication::translate(
                   "main",
                   "Flip Studio could not create an OpenGL 3.3 core profile context, though "
                   "this driver reports OpenGL %1.%2 (%3).\n\nThe video preview cannot "
                   "render. Updating your graphics driver may help.")
                   .arg(obtained.majorVersion())
                   .arg(obtained.minorVersion())
                   .arg(driver);
    } else {
        title = QCoreApplication::translate("main", "Graphics driver is too old");
        // Deliberately does not promise what happens next: below 3.3 the preview
        // cannot render on any platform, and on some Drift cannot start at all.
        body = QCoreApplication::translate(
                   "main",
                   "Flip Studio needs OpenGL 3.3, but this graphics driver only provides "
                   "OpenGL %1.%2 (%3).\n\nThe video preview cannot render, and Flip Studio may "
                   "not start at all. Update your graphics driver, or run Flip Studio on a "
                   "machine with a newer GPU.")
                   .arg(obtained.majorVersion())
                   .arg(obtained.minorVersion())
                   .arg(driver);
    }

    // Also to the log: the dialog cannot be read from a terminal or a bug report.
    qCritical("%s: %s", qUtf8Printable(title), qUtf8Printable(body));
    QMessageBox::critical(nullptr, title, body);
}

// warnIfNoOpenGl() only sees what the driver claims. A driver can hand out a valid 3.3 core
// context and still never get a frame to the screen: an outdated AMD driver on an RX 580 left the
// window black with no error at all (#220). By then the GUI thread may itself be stuck waiting on
// the render thread, so the clock runs on a thread of its own rather than a QTimer.
class FirstFrameWatchdog : public QObject
{
public:
    explicit FirstFrameWatchdog(QQuickWindow *window)
        : QObject(window)
        , m_state(std::make_shared<State>())
    {
        // Translated here, on the GUI thread, not by the watchdog thread when it fires.
        m_state->title = QCoreApplication::translate("main", "Flip Studio is not drawing its window");
        m_state->body = QCoreApplication::translate(
                            "main",
                            "Flip Studio has been running for %1 seconds but its window has not drawn "
                            "anything yet.\n\nIf the window is blank or black, your graphics "
                            "driver is most likely outdated or faulty. Update it from your GPU "
                            "vendor's website (AMD, NVIDIA or Intel) and start Flip Studio again.")
                            .arg(kTimeout.count());

        window->installEventFilter(this);
        auto state = m_state;
        connect(window, &QQuickWindow::frameSwapped, this, [state] { state->set(&State::framed); },
                static_cast<Qt::ConnectionType>(Qt::DirectConnection | Qt::SingleShotConnection));
        std::thread([state] { watch(state); }).detach();
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        // Timed from the first expose, not from launch: a window that starts minimized or on
        // another workspace has no reason to draw yet.
        if (event->type() == QEvent::Expose && static_cast<QWindow *>(watched)->isExposed()) {
            watched->removeEventFilter(this);
            m_state->set(&State::exposed);
        }
        return false;
    }

private:
    static constexpr std::chrono::seconds kTimeout{15};

    struct State
    {
        std::mutex mutex;
        std::condition_variable cv;
        bool exposed = false;
        bool framed = false;
        QString title;
        QString body;

        void set(bool State::*flag)
        {
            {
                std::lock_guard lock(mutex);
                this->*flag = true;
            }
            cv.notify_all();
        }
    };

    static void watch(std::shared_ptr<State> state)
    {
        std::unique_lock lock(state->mutex);
        state->cv.wait(lock, [&] { return state->exposed || state->framed; });
        if (state->cv.wait_for(lock, kTimeout, [&] { return state->framed; }))
            return;
        lock.unlock();

        qCritical("%s: %s", qUtf8Printable(state->title), qUtf8Printable(state->body));
#ifdef Q_OS_WIN
        // A native box has its own message loop, so it shows even when the GUI thread is the
        // thing that is stuck.
        MessageBoxW(nullptr, reinterpret_cast<LPCWSTR>(state->body.utf16()),
                    reinterpret_cast<LPCWSTR>(state->title.utf16()),
                    MB_OK | MB_ICONWARNING | MB_TOPMOST | MB_SETFOREGROUND);
#else
        QMetaObject::invokeMethod(
            qApp, [state] { QMessageBox::warning(nullptr, state->title, state->body); },
            Qt::QueuedConnection);
#endif
    }

    std::shared_ptr<State> m_state;
};
#endif

} // namespace

int main(int argc, char *argv[])
{
    forceStderrLogging();
    applyLogLevel(verboseLoggingRequested(argc, argv));
    // Per-frame polish/sync/render/swap from Qt's own render loop, next to DriftPerf's figures.
    if (drift::perf::enabled() && qEnvironmentVariableIsEmpty("QT_LOGGING_RULES"))
        qputenv("QT_LOGGING_RULES", "qt.scenegraph.time.renderloop.debug=true");

#ifndef Q_OS_ANDROID
    // --headless is checked first: it also accepts --mcp-stdio, as the transport to serve
    // rather than as a request to attach to an editor running elsewhere.
    for (int i = 1; i < argc; ++i) {
        if (qstrcmp(argv[i], "--headless") == 0)
            return drift::runHeadless(argc, argv);
    }
    for (int i = 1; i < argc; ++i) {
        if (qstrcmp(argv[i], "--mcp-stdio") == 0) {
            QCoreApplication app(argc, argv);
            QCoreApplication::setApplicationName("Flip Studio");
            QCoreApplication::setOrganizationName("Flip Studio");
            bool prompts = true;
            for (int k = 1; k < argc; ++k)
                prompts = prompts && qstrcmp(argv[k], "--no-prompts") != 0;
            return drift::mcp::runStdioAttach(prompts);
        }
    }
#endif

#ifdef Q_OS_ANDROID
    // Android is GLES-only; the desktop 3.3 core profile the engine asks for cannot be created
    // here at all. Both contexts that matter — the Qt Quick scene graph's and the compositor's
    // offscreen one in GlRuntime — must agree on the version before they can share textures.
    QSurfaceFormat androidFormat;
    androidFormat.setRenderableType(QSurfaceFormat::OpenGLES);
    androidFormat.setVersion(3, 0);
    // Qt Quick draws opaque items front to back against the depth buffer and clips rotated items
    // with the stencil. With neither, a flat opaque item lost to whatever opaque item sat behind
    // it (the start screen's background showed the editor through).
    androidFormat.setDepthBufferSize(24);
    androidFormat.setStencilBufferSize(8);
    QSurfaceFormat::setDefaultFormat(androidFormat);
#else
    // On NVIDIA/Wayland, leaving the API unspecified makes EGL interpret 3.3
    // as an invalid GLES version and fail with EGL_BAD_MATCH. Start from the
    // default format to retain the platform-selected window-buffer attributes.
    QSurfaceFormat format = QSurfaceFormat::defaultFormat();
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);
#endif

    // Keep Qt Quick on OpenGL and create its global share context before the
    // application, enabling zero-copy texture handoff from the compositor.
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);

#ifdef Q_OS_WIN
    // Before allowing desktop OpenGL, Qt looks the GPU up in a blacklist keyed on
    // the vendor and device id it gets from Direct3D 9. When that probe fails the
    // ids come back 0x0000, which matches the list's "Standard VGA" entry, and Qt
    // silently loads opengl32sw.dll instead — Mesa llvmpipe, OpenGL 3.0 at best.
    // Qt Quick runs on 3.0, so the window looks fine while the compositor's 3.3
    // floor fails and the preview stays black on cards that would have run it.
    // The list also still bans a set of pre-2015 Intel parts outright. Skip the id
    // lookup and let context creation decide: Qt's own testDesktopGL() still runs,
    // so a machine that genuinely cannot do desktop GL still falls back.
    // Anything the user set — including a custom buglist — still wins.
    if (qEnvironmentVariableIsEmpty("QT_NO_OPENGL_BUGLIST")
        && qEnvironmentVariableIsEmpty("QT_OPENGL")
        && qEnvironmentVariableIsEmpty("QT_OPENGL_BUGLIST")) {
        qputenv("QT_NO_OPENGL_BUGLIST", "1");
    }
#endif

    // Names must be set before reading QSettings for ui/scale, and QT_SCALE_FACTOR
    // must be in the environment before QApplication is constructed.
    QCoreApplication::setApplicationName("Flip Studio");
    QCoreApplication::setOrganizationName("Flip Studio");
#ifndef Q_OS_ANDROID
    drift::mcp::holdEditorLock();
#endif
    PreferencesController::applyStoredUiScale();
    // Qt's xcb plugin defaults to GLX, so eglGetCurrentDisplay() is null and
    // zero-copy sticky-disables. Only force EGL when the user opted in — default
    // X11 behaviour stays byte-identical. An explicit QT_XCB_GL_INTEGRATION still wins.
    drift::applyVaapiZeroCopyXcbEgl();

#ifdef Q_OS_WIN
    // Before QApplication, while no graphics driver is loaded and the GPU is still unchosen. The
    // registry preference and the exports each cover drivers that ignore the other.
    if (drift::gpu::applyStoredPreference() == drift::gpu::Preference::HighPerformance) {
        NvOptimusEnablement = 1;
        AmdPowerXpressRequestHighPerformance = 1;
    }
#endif

#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    // The AppImage bundles no gtk3/kde theme plugin (and cannot load the host's), so file dialogs
    // fall back to Qt's own. The portal plugin is bundled but Qt only picks it inside Flatpak/Snap.
    // linuxdeploy's AppRun hook sets "gtk2" on GNOME/XFCE, which is never bundled, so replace that too.
    if (qEnvironmentVariableIsSet("APPIMAGE")) {
        const QByteArray theme = qgetenv("QT_QPA_PLATFORMTHEME");
        if (theme.isEmpty() || theme == "gtk2")
            qputenv("QT_QPA_PLATFORMTHEME", "xdgdesktopportal");
    }
#endif

    QApplication app(argc, argv);
    // A missing image plugin is silent everywhere else: the reader just returns a null QImage,
    // so the bin card is blank and the clip renders as nothing with no hint why. On a released
    // APK this line is the only way to tell that from a corrupt file, over adb logcat.
    {
        const QList<QByteArray> formats = QImageReader::supportedImageFormats();
        if (!formats.contains("svg")) {
            qWarning("SVG icons will not display: Qt's SVG image plugin is missing or built "
                     "for a different Qt version than this binary. Install a matching qt6-svg "
                     "(same version as qt6-base).");
        }
        QStringList missing;
        for (const char *format : {"webp", "tiff"}) {
            if (!formats.contains(QByteArray(format)))
                missing.append(QString::fromLatin1(format));
        }
        if (!missing.isEmpty()) {
            qWarning("Qt ImageFormats plugins missing (%s): those stills will not decode. "
                     "Install qt6-imageformats, or add qtimageformats to the Qt kit this was "
                     "built against.",
                     qPrintable(missing.join(QStringLiteral(", "))));
        }
    }
    // Associates the window with the installed .desktop entry so shells (notably
    // Wayland) can find its icon and app metadata.
    QGuiApplication::setDesktopFileName(QStringLiteral("io.github.bajoelabrigo.FlipStudio"));
    // Title bar / taskbar icon when no desktop entry is available (Windows, and
    // Linux runs from the build tree). The .exe still needs the Windows .rc icon
    // for Explorer and pinned-taskbar identity.
#ifndef Q_OS_MACOS
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/app/drift.png")));
#endif

    // qsTr/tr resolve when the QML engine loads, so translators must be installed first.
    // Protocol strings under src/mcp/ are excluded from the catalog; they stay English.
    PreferencesController::installUiTranslators();

#ifndef Q_OS_ANDROID
    // The whole UI is a Qt Quick scene graph on OpenGL, so with no OpenGL at all
    // there is no window to put an error in — the app would just appear not to
    // start. That is reachable on Windows, where the packages no longer carry Qt's
    // software rasterizer as a fallback. Deliberately narrow: this asks for no
    // particular version, so it fires only when a context cannot be created at
    // all. A driver that is merely too old still starts, and the preview explains
    // itself in the panel instead.
    warnIfNoOpenGl();
#endif

    // Registering the bundled fonts needs a QGuiApplication, and must happen before the compositor
    // thread starts touching QFontDatabase.
    reloadFontCatalog();
    reloadTextStyleCatalog();
    reloadUserFonts();
    reloadEmojiCatalog();

    // Noise-removal A/B snippets are scratch. Anything still here is from a previous session that
    // did not get to clean up after itself.
    drift::sweepDenoisePreviews();

#ifdef Q_OS_ANDROID
    // Every content:// write is staged through <cache>/staged and unlinked once the copy into the
    // document finishes, so a file still here is debris from an encode that was killed.
    {
        QDir staged(QStandardPaths::writableLocation(QStandardPaths::CacheLocation)
                    + QStringLiteral("/staged"));
        const QFileInfoList leftovers = staged.entryInfoList(QDir::Files);
        for (const QFileInfo &file : leftovers)
            QFile::remove(file.absoluteFilePath());
    }

    qWarning("app data locations: %s",
             qPrintable(QStandardPaths::standardLocations(QStandardPaths::AppDataLocation)
                            .join(QLatin1String(", "))));
    if (runSelfTest())
        return 0;
#endif

    // Reversed proxies are a pure cache: dropping one only costs the clip its smooth playback, so
    // they are pruned to a budget rather than kept forever the way mattes are.
    drift::ReverseProxyCache::instance().load();
    drift::ReverseProxyCache::instance().sweep(drift::ReverseProxyCache::kDefaultMaxBytes);

    qmlRegisterType<PreviewItem>("Drift", 1, 0, "PreviewItem");
    qmlRegisterType<TimelineViewState>("Drift", 1, 0, "TimelineViewState");
    qmlRegisterType<TimelineTrackItem>("Drift", 1, 0, "TimelineTrackClips");
    TimelineTrackItem::installAccessibility();

    static AssetLibrary assetLibrary;
    static EditorState editorState(&assetLibrary);
    static FileDialogs fileDialogs;
    static AddonManager addonManager;
    static MarketClient marketClient;
    static AccountController account;
    static InstallStats installStats(&account);
    static UpdateChecker updateChecker;
    static LayoutStore layoutStore;
    static drift::Haptics haptics;
    static drift::PointerDevices pointerDevices;
    editorState.setAddonManager(&addonManager);
    marketClient.setAssetLibrary(&assetLibrary);
    marketClient.setAccount(&account);
    editorState.setMarketClient(&marketClient);
    static DriftAssetStore driftAssets(&marketClient, &assetLibrary, &editorState);
    static SfxLibrary sfxLibrary(&marketClient, &assetLibrary);
    qmlRegisterSingletonInstance("Drift", 1, 0, "AssetLibrary", &assetLibrary);
    qmlRegisterSingletonInstance("Drift", 1, 0, "BinFolderModel", editorState.bin()->folderModel());
    qmlRegisterSingletonInstance("Drift", 1, 0, "EditorState", &editorState);
    qmlRegisterSingletonInstance("Drift", 1, 0, "AppController", &editorState);
    qmlRegisterSingletonInstance("Drift", 1, 0, "FileDialogs", &fileDialogs);
    qmlRegisterSingletonInstance("Drift", 1, 0, "Addons", &addonManager);
    qmlRegisterSingletonInstance("Drift", 1, 0, "Market", &marketClient);
    qmlRegisterSingletonInstance("Drift", 1, 0, "DriftAssets", &driftAssets);
    qmlRegisterSingletonInstance("Drift", 1, 0, "Sfx", &sfxLibrary);
    qmlRegisterSingletonInstance("Drift", 1, 0, "Updates", &updateChecker);
    qmlRegisterSingletonInstance("Drift", 1, 0, "Account", &account);
    qmlRegisterSingletonInstance("Drift", 1, 0, "UsageStats", &installStats);
    installStats.start();
    qmlRegisterSingletonInstance("Drift", 1, 0, "LayoutMemory", &layoutStore);
    qmlRegisterSingletonInstance("Drift", 1, 0, "Haptics", &haptics);
    qmlRegisterSingletonInstance("Drift", 1, 0, "PointerDevices", &pointerDevices);

    app.installEventFilter(new FileOpenFilter(&editorState, &marketClient, &app));
    if (qEnvironmentVariableIsSet("FLIP_TRACE_CLICKS"))
        app.installEventFilter(new ClickTracer(&app));
    {
        // Hoisted deliberately: QCoreApplication::arguments() rebuilds and returns a QStringList
        // BY VALUE on every call, so `const QString &arg = app.arguments().at(i)` bound a
        // reference into a temporary that died at the end of the statement. Appending it then
        // read freed memory — heap corruption that only surfaced when something else happened to
        // reuse the block, which made it look intermittent and unrelated to this loop.
        const QStringList args = app.arguments();
        QStringList forwarded = {args.constFirst()};
        for (int i = 1; i < args.size(); ++i) {
            const QString &arg = args.at(i);
            const QUrl url(arg);
            if (!url.scheme().isEmpty() && marketClient.handleIncomingUrl(url))
                continue;
            forwarded.append(arg);
        }
        editorState.projectFile()->queueExternalProject(ProjectFileController::startupProjectUrlFromArguments(forwarded));
    }

    QQmlApplicationEngine engine;
    static CachedNetworkAccessManagerFactory networkFactory;
    engine.setNetworkAccessManagerFactory(&networkFactory);
    QObject::connect(editorState.preferences(), &PreferencesController::uiLanguageChanged,
                     &engine, &QQmlEngine::retranslate);
    engine.addImageProvider(QStringLiteral("drift"), new DriftImageProvider());
    engine.addImageProvider(QStringLiteral("segment"), new SegmentImageProvider());
    engine.addImageProvider(QStringLiteral("clippreview"), new ClipPreviewImageProvider());
    engine.addImageProvider(QStringLiteral("multicam"), new MulticamImageProvider());
    engine.addImageProvider(QStringLiteral("textstyle"), new TextStylePreviewImageProvider());
    engine.addImageProvider(QStringLiteral("shape"), new ShapePreviewImageProvider());
    engine.addImageProvider(QStringLiteral("textanim"), new TextAnimPreviewImageProvider());
    engine.addImageProvider(QStringLiteral("textlook"), new TextLookPreviewImageProvider());
    engine.addImageProvider(QStringLiteral("lottie"), new LottiePreviewImageProvider());
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app, [] { QGuiApplication::exit(-1); }, Qt::QueuedConnection);
    // Shell.qml builds Main.qml (desktop) or AndroidMain.qml (touch) once, at startup. Resolved
    // here in one place, in a fixed precedence: explicit argument, then environment, then the
    // Settings choice (ui/shell), then platform default.
    const QStringList shellArgs = app.arguments();
    const QString envShell = qEnvironmentVariable("DRIFT_SHELL");
    QString shellPreference = PreferencesController::storedInterfaceShell();
    if (shellArgs.contains(QStringLiteral("--shell=mobile")))
        shellPreference = QStringLiteral("mobile");
    else if (shellArgs.contains(QStringLiteral("--shell=desktop")))
        shellPreference = QStringLiteral("desktop");
    else if (envShell == QLatin1String("mobile") || envShell == QLatin1String("desktop"))
        shellPreference = envShell;
#if !defined(Q_OS_ANDROID)
    // A desktop app: the phone layout stays for development (--shell=mobile, DRIFT_SHELL), but a
    // stored choice from the old "Switch to mobile layout" item is ignored. It did not answer the
    // mouse, and someone new could not find the way back (Jorge, 0.27).
    if (shellPreference == QLatin1String("mobile") && !shellArgs.contains(QStringLiteral("--shell=mobile"))
        && envShell != QLatin1String("mobile"))
        shellPreference = QStringLiteral("desktop");
#endif
    PreferencesController::setAppliedShell(shellPreference);

    // Resolved, not the raw preference: "auto" has to mean the same thing here as in Settings,
    // which counts tablets and DeX as desktop.
    const QString resolvedShell = PreferencesController::resolveInterfaceShell(shellPreference);
#ifdef Q_OS_ANDROID
    if (resolvedShell == QLatin1String("desktop")) {
        QJniObject::callStaticMethod<void>("org/cutwire/drift/DesktopMode", "lockLandscape",
                                           "(Landroid/content/Context;)V",
                                           QNativeInterface::QAndroidApplication::context().object());
        QJniEnvironment().checkAndClearExceptions();
    }
#endif
    engine.setInitialProperties({{QStringLiteral("shellPreference"), resolvedShell}});
    engine.loadFromModule("Drift", "Shell");
    // MCP start_ui_recording records this window (0.33).
    drift::mcp::installUiRecorder();
    app.installEventFilter(new AltGrShortcutFilter(&editorState, &engine, &app));
    drift::perf::install();
    if (drift::perf::enabled()) {
        // Frame pacing: the interval between swaps is the frame time the user sees. Windows are
        // created lazily by the shell, so look for new ones periodically. Emitted on the render
        // thread; gaps past half a second are idle time, not frames.
        auto *hookTimer = new QTimer(&app);
        QObject::connect(hookTimer, &QTimer::timeout, &app, [] {
            for (QWindow *window : QGuiApplication::topLevelWindows()) {
                auto *quick = qobject_cast<QQuickWindow *>(window);
                if (!quick || quick->property("_driftPerfHooked").toBool())
                    continue;
                quick->setProperty("_driftPerfHooked", true);
                // Sync blocks the GUI thread; render is the render thread's own work. Together
                // with the swap interval they say which thread a slow frame belongs to.
                auto sync = std::make_shared<QElapsedTimer>();
                auto render = std::make_shared<QElapsedTimer>();
                QObject::connect(quick, &QQuickWindow::beforeSynchronizing, quick,
                                 [sync] { sync->start(); }, Qt::DirectConnection);
                QObject::connect(quick, &QQuickWindow::afterSynchronizing, quick, [sync] {
                    drift::perf::record("frame.sync", double(sync->nsecsElapsed()) / 1'000'000.0);
                }, Qt::DirectConnection);
                QObject::connect(quick, &QQuickWindow::beforeRendering, quick,
                                 [render] { render->start(); }, Qt::DirectConnection);
                QObject::connect(quick, &QQuickWindow::afterRendering, quick, [render] {
                    drift::perf::record("frame.render", double(render->nsecsElapsed()) / 1'000'000.0);
                }, Qt::DirectConnection);
                auto last = std::make_shared<QElapsedTimer>();
                QObject::connect(quick, &QQuickWindow::frameSwapped, quick, [last] {
                    if (last->isValid()) {
                        const double ms = double(last->nsecsElapsed()) / 1'000'000.0;
                        if (ms < 500.0)
                            drift::perf::record("frame", ms);
                    }
                    last->start();
                }, Qt::DirectConnection);
            }
        });
        hookTimer->start(1000);
    }

#ifndef Q_OS_ANDROID
    // Shell.qml is not a window itself; the shell window it builds is its host.
    if (!engine.rootObjects().isEmpty()) {
        auto *host = engine.rootObjects().constFirst()->property("host").value<QObject *>();
        if (auto *window = qobject_cast<QQuickWindow *>(host))
            new FirstFrameWatchdog(window);
    }
#endif

#if !defined(Q_OS_ANDROID) && QT_CONFIG(sessionmanager)
    // Windows logging off or shutting down: the editor window's X normally goes back to the home
    // screen (Main.qml onClosing), which would hold the session up. Marked as a real quit instead,
    // so it closes as before (asking about unsaved changes).
    QObject::connect(&app, &QGuiApplication::commitDataRequest, &app, [&engine](QSessionManager &) {
        if (engine.rootObjects().isEmpty())
            return;
        if (QObject *host = engine.rootObjects().constFirst()->property("host").value<QObject *>())
            host->setProperty("quitRequested", true);
    });
#endif

    return app.exec();
}
