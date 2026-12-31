#include "SceneRenderer.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QHostAddress>
#include <QJsonDocument>
#include <QMap>
#include <QPointer>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QThread>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>

#include <algorithm>
#include <cmath>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace drift {
namespace {

constexpr qint64 kMaxHeader = 64 * 1024;
constexpr qint64 kMaxBody = 96LL * 1024 * 1024;
constexpr qint64 kMaxAssetBytes = 256LL * 1024 * 1024;
constexpr int kMaxLogLines = 40;

const QHash<QString, QByteArray> &mimeTypes()
{
    static const QHash<QString, QByteArray> types{
        {QStringLiteral("html"), "text/html; charset=utf-8"},
        {QStringLiteral("js"), "text/javascript; charset=utf-8"},
        {QStringLiteral("png"), "image/png"},
        {QStringLiteral("jpg"), "image/jpeg"},
        {QStringLiteral("jpeg"), "image/jpeg"},
        {QStringLiteral("webp"), "image/webp"},
        {QStringLiteral("gif"), "image/gif"},
        {QStringLiteral("svg"), "image/svg+xml"},
        {QStringLiteral("hdr"), "application/octet-stream"},
        {QStringLiteral("glb"), "model/gltf-binary"},
        {QStringLiteral("gltf"), "model/gltf+json"},
        {QStringLiteral("bin"), "application/octet-stream"},
        {QStringLiteral("ttf"), "font/ttf"},
        {QStringLiteral("otf"), "font/otf"},
        {QStringLiteral("woff2"), "font/woff2"},
        {QStringLiteral("mp3"), "audio/mpeg"},
        {QStringLiteral("wav"), "audio/wav"},
        {QStringLiteral("m4a"), "audio/mp4"},
        {QStringLiteral("ogg"), "audio/ogg"},
        {QStringLiteral("flac"), "audio/flac"},
    };
    return types;
}

// What a scene may be given. No text, JSON or documents: those go in `data`, in plain sight.
bool assetKindAllowed(const QString &suffix)
{
    return mimeTypes().contains(suffix) && suffix != QLatin1String("html") && suffix != QLatin1String("js");
}

struct Reply
{
    int status = 200;
    QByteArray type = "application/json";
    QByteArray body;
};

// Ends the browser and everything it started, also when the app itself is killed.
class ProcessLeash
{
public:
    explicit ProcessLeash(QProcess &process)
        : m_process(process)
    {
    }

    void attach()
    {
#ifdef Q_OS_WIN
        m_job = CreateJobObjectW(nullptr, nullptr);
        if (!m_job)
            return;
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION info{};
        info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(m_job, JobObjectExtendedLimitInformation, &info, sizeof(info));
        if (HANDLE handle = OpenProcess(PROCESS_SET_QUOTA | PROCESS_TERMINATE, FALSE, DWORD(m_process.processId()))) {
            AssignProcessToJobObject(m_job, handle);
            CloseHandle(handle);
        }
#endif
    }

    ~ProcessLeash()
    {
#ifdef Q_OS_WIN
        if (m_job) {
            TerminateJobObject(m_job, 0);
            CloseHandle(m_job);
        }
#endif
        if (m_process.state() != QProcess::NotRunning) {
            m_process.kill();
            m_process.waitForFinished(5000);
        }
    }

private:
    QProcess &m_process;
#ifdef Q_OS_WIN
    HANDLE m_job = nullptr;
#endif
};

// The moments worth a look when nobody named them: just after each thing that happens, and between them the
// middle of the longest gaps. Always near the start and the end.
QList<double> chosenMoments(const QJsonArray &events, double seconds, int count)
{
    if (!(seconds > 0.0) || !std::isfinite(seconds))
        seconds = 6.0;
    const double first = std::min(0.4, seconds / 4.0);
    const double last = seconds - std::min(0.15, seconds / 8.0);
    QList<double> out{first, last};
    const auto roomFor = [&out](double t, double apart) {
        return std::none_of(out.cbegin(), out.cend(), [&](double o) { return std::abs(o - t) < apart; });
    };
    for (const QJsonValue &v : events) {
        const double t = v.toObject().value(QStringLiteral("t")).toDouble() + 0.1;
        if (out.size() < count && t > first && t < last && roomFor(t, seconds / (count * 2.0)))
            out.append(t);
    }
    std::sort(out.begin(), out.end());
    while (out.size() < count) {
        int widest = 0;
        for (int i = 1; i + 1 < out.size(); ++i)
            if (out.at(i + 1) - out.at(i) > out.at(widest + 1) - out.at(widest))
                widest = i;
        out.insert(widest + 1, (out.at(widest) + out.at(widest + 1)) / 2.0);
    }
    return out;
}

class SceneSession
{
public:
    SceneSession(const SceneRequest &request,
                 const std::function<bool(int, double, const QImage &)> &onFrame,
                 const std::function<bool(double)> &onProgress)
        : m_request(request)
        , m_times(request.times)
        , m_onFrame(onFrame)
        , m_onProgress(onProgress)
    {
    }

    SceneResult run();

private:
    void accept();
    void read(QTcpSocket *socket);
    Reply answer(const QByteArray &method, const QUrl &url, const QByteArray &body);
    Reply pageReply(const QString &call, const QUrlQuery &query, const QByteArray &body);
    Reply fileReply(const QString &path);
    Reply nextFrame();
    void send(QTcpSocket *socket, const Reply &reply);
    void fail(const char *code, const QString &message);
    void flushFrames();
    QString partPath(int i) const;

    const SceneRequest &m_request;
    QList<double> m_times;
    const std::function<bool(int, double, const QImage &)> &m_onFrame;
    const std::function<bool(double)> &m_onProgress;
    QTcpServer m_server;
    QEventLoop m_loop;
    QElapsedTimer m_quiet; // since the scene last got anywhere
    QString m_token;
    SceneResult m_result;
    bool m_over = false;
    bool m_ready = false;
    int m_total = 0;
    int m_next = 0;
    int m_written = 0;
    QMap<int, QImage> m_waiting;
};

void SceneSession::fail(const char *code, const QString &message)
{
    if (m_over)
        return;
    m_over = true;
    m_result.ok = false;
    m_result.code = QString::fromLatin1(code);
    m_result.message = message;
    m_loop.quit();
}

void SceneSession::accept()
{
    while (QTcpSocket *socket = m_server.nextPendingConnection()) {
        QObject::connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
        QObject::connect(socket, &QTcpSocket::readyRead, socket, [this, socket] { read(socket); });
        read(socket);
    }
}

void SceneSession::read(QTcpSocket *socket)
{
    // One request per connection at a time; the whole request is kept in the socket's buffer
    // until it is complete.
    for (;;) {
        const QByteArray head = socket->peek(kMaxHeader);
        const int end = head.indexOf("\r\n\r\n");
        if (end < 0) {
            if (head.size() >= kMaxHeader)
                socket->abort();
            return;
        }
        const QList<QByteArray> lines = head.left(end).split('\n');
        const QList<QByteArray> request = lines.first().trimmed().split(' ');
        qint64 length = 0;
        for (const QByteArray &line : lines.mid(1)) {
            const int colon = line.indexOf(':');
            if (colon > 0 && line.left(colon).trimmed().toLower() == "content-length")
                length = line.mid(colon + 1).trimmed().toLongLong();
        }
        if (request.size() < 2 || length < 0 || length > kMaxBody) {
            socket->abort();
            return;
        }
        if (socket->bytesAvailable() < end + 4 + length)
            return;
        socket->skip(end + 4);
        const QByteArray body = socket->read(length);
        const QPointer<QTcpSocket> alive(socket);
        send(socket, answer(request.at(0), QUrl::fromEncoded(request.at(1)), body));
        if (!alive || socket->bytesAvailable() == 0)
            return;
    }
}

Reply SceneSession::answer(const QByteArray &method, const QUrl &url, const QByteArray &body)
{
    // The browser sends us everything, since we are its proxy. Whatever is not this scene's own
    // address (another site, another port of this computer, a CONNECT) stops here.
    const bool ours = url.scheme() == QLatin1String("http") && url.host() == QLatin1String("127.0.0.1")
                      && url.port() == m_server.serverPort();
    const bool relative = url.scheme().isEmpty() && url.host().isEmpty();
    const QString prefix = QLatin1Char('/') + m_token + QLatin1Char('/');
    if ((method != "GET" && method != "POST") || (!ours && !relative) || !url.path().startsWith(prefix))
        return {403, "text/plain", "blocked"};
    const QString path = url.path().mid(prefix.size());
    if (method == "POST")
        return pageReply(path, QUrlQuery(url), body);
    return fileReply(path);
}

Reply SceneSession::fileReply(const QString &path)
{
    QString file;
    if (path == QLatin1String("scene.js"))
        return {200, mimeTypes().value(QStringLiteral("js")), m_request.code};
    if (path == QLatin1String("request.js")) {
        QJsonArray inspect;
        for (double t : m_request.inspect)
            inspect.append(t);
        const QJsonObject request{{QStringLiteral("width"), m_request.size.width()},
                                  {QStringLiteral("height"), m_request.size.height()},
                                  {QStringLiteral("fps"), m_request.fps},
                                  {QStringLiteral("captions"), m_request.captions},
                                  {QStringLiteral("transparent"), m_request.transparent},
                                  {QStringLiteral("draft"), m_request.draft},
                                  {QStringLiteral("mode"), m_request.check ? QStringLiteral("check") : QStringLiteral("draw")},
                                  {QStringLiteral("brand"), m_request.brand.isEmpty() ? QJsonValue() : QJsonValue(m_request.brand)},
                                  {QStringLiteral("voice"), m_request.voice.isEmpty() ? QJsonValue() : QJsonValue(m_request.voice)},
                                  {QStringLiteral("track"), m_request.track.isEmpty() ? QJsonValue() : QJsonValue(m_request.track)},
                                  {QStringLiteral("inspect"), inspect},
                                  {QStringLiteral("slice"), m_request.slice >= 0.0 ? QJsonValue(m_request.slice) : QJsonValue()},
                                  {QStringLiteral("sliceRow"), m_request.sliceRow},
                                  {QStringLiteral("data"), m_request.data}};
        return {200, mimeTypes().value(QStringLiteral("js")),
                "export default " + QJsonDocument(request).toJson(QJsonDocument::Compact) + ";"};
    }
    if (path.startsWith(QLatin1String("assets/"))) {
        file = m_request.assets.value(path.mid(7));
    } else {
        const QString base = QDir(m_request.kitDir).canonicalPath();
        const QString inside = QFileInfo(QDir(base).filePath(path)).canonicalFilePath();
        if (!base.isEmpty() && inside.startsWith(base + QLatin1Char('/')))
            file = inside;
    }
    QFile in(file);
    if (file.isEmpty() || in.size() > kMaxAssetBytes || !in.open(QIODevice::ReadOnly))
        return {404, "text/plain", "not found"};
    return {200, mimeTypes().value(QFileInfo(file).suffix().toLower(), "application/octet-stream"), in.readAll()};
}

QString SceneSession::partPath(int i) const
{
    if (m_request.partsDir.isEmpty() || !m_request.times.isEmpty() || m_request.moments > 0)
        return {};
    return QDir(m_request.partsDir).filePath(QStringLiteral("%1.%2").arg(i, 6, 10, QLatin1Char('0'))
                                                 .arg(m_request.transparent ? QStringLiteral("png") : QStringLiteral("jpg")));
}

Reply SceneSession::nextFrame()
{
    // Frames an earlier, stopped render of the same scene left behind. The page draws one at a time, so here
    // nothing is waiting: each goes straight to the video.
    while (!m_over && m_next < m_total && m_next == m_written) {
        const QString path = partPath(m_next);
        if (path.isEmpty() || !QFileInfo::exists(path))
            break;
        const QImage kept(path);
        if (kept.size() != m_request.size) {
            QFile::remove(path);
            break;
        }
        m_waiting.insert(m_next++, kept);
        ++m_result.reused;
        flushFrames();
        m_quiet.restart();
    }
    if (m_over || m_next >= m_total)
        return {200, "application/json", "{\"done\":true}"};
    const int i = m_next++;
    const double t = m_times.isEmpty() ? m_request.from + i / m_request.fps : m_times.at(i);
    return {200, "application/json",
            QJsonDocument(QJsonObject{{QStringLiteral("i"), i}, {QStringLiteral("t"), t}}).toJson(QJsonDocument::Compact)};
}

Reply SceneSession::pageReply(const QString &call, const QUrlQuery &query, const QByteArray &body)
{
    if (call == QLatin1String("log")) {
        if (m_result.log.size() < kMaxLogLines)
            m_result.log.append(QString::fromUtf8(body.left(600)));
        return {200, "application/json", "{}"};
    }
    if (call == QLatin1String("error")) {
        fail("scene_error", QString::fromUtf8(body.left(3000)));
        return {200, "application/json", "{}"};
    }
    if (call == QLatin1String("sound")) {
        // Written to a file later, so nothing but a plain WAV gets in.
        if (!m_ready && body.size() > 44 && body.startsWith("RIFF") && body.mid(8, 8) == "WAVEfmt ")
            m_result.sound = body;
        return {200, "application/json", "{}"};
    }
    if (call == QLatin1String("ready")) {
        m_quiet.restart();
        if (!m_ready) {
            const QJsonObject scene = QJsonDocument::fromJson(body).object();
            const double own = scene.value(QStringLiteral("duration")).toDouble();
            m_result.seconds = m_request.seconds > 0 ? m_request.seconds : own - m_request.from;
            if (m_request.times.isEmpty() && m_request.moments <= 0 && !(m_result.seconds > 0 && m_result.seconds <= 600)) {
                fail("scene_error", QStringLiteral("The scene must return a duration in seconds, up to 600"));
                return {200, "application/json", "{}"};
            }
            for (const QJsonValue &v : scene.value(QStringLiteral("events")).toArray()) {
                const QJsonObject event = v.toObject();
                const double t = event.value(QStringLiteral("t")).toDouble(-1.0) - m_request.from;
                const QString what = event.value(QStringLiteral("what")).toString().left(60);
                const double until = event.value(QStringLiteral("until")).toDouble(-1.0) - m_request.from;
                if (t < 0.0 || what.isEmpty() || m_result.events.size() >= 200)
                    continue;
                QJsonObject kept{{QStringLiteral("t"), std::round(t * 1000.0) / 1000.0}, {QStringLiteral("what"), what}};
                if (until > t)
                    kept.insert(QStringLiteral("until"), std::round(until * 1000.0) / 1000.0);
                const QString sound = event.value(QStringLiteral("sound")).toString().left(60);
                if (!sound.isEmpty())
                    kept.insert(QStringLiteral("sound"), sound);
                if (event.value(QStringLiteral("gain")).isDouble())
                    kept.insert(QStringLiteral("gain"), std::clamp(event.value(QStringLiteral("gain")).toDouble(), 0.0, 2.0));
                if (event.value(QStringLiteral("accent")).toBool())
                    kept.insert(QStringLiteral("accent"), true);
                m_result.events.append(kept);
            }
            if (m_times.isEmpty() && m_request.moments > 0)
                m_times = chosenMoments(m_result.events, own, m_request.moments);
            // A stretch keeps no sound: the scene's own is for the whole of it.
            if (m_request.from > 0.0 || (m_request.seconds > 0.0 && m_request.seconds < own - 0.05))
                m_result.sound.clear();
            m_total = m_times.isEmpty() ? std::max(1, int(std::lround(m_result.seconds * m_request.fps))) : int(m_times.size());
            m_ready = true;
        }
        return nextFrame();
    }
    if (call == QLatin1String("report") && m_request.check) {
        m_result.report = QJsonDocument::fromJson(body).object();
        if (m_result.report.isEmpty()) {
            fail("internal", QStringLiteral("The check came back empty"));
        } else if (!m_over) {
            m_over = true;
            m_result.ok = true;
            m_loop.quit();
        }
        return {200, "application/json", "{}"};
    }
    if (call == QLatin1String("frame")) {
        const int i = query.queryItemValue(QStringLiteral("i")).toInt();
        if (m_over || !m_ready || i < m_written || i >= m_next || m_waiting.contains(i))
            return {200, "application/json", "{\"done\":true}"};
        const QImage image = QImage::fromData(body, m_request.transparent ? "PNG" : "JPEG");
        if (image.isNull()) {
            fail("scene_error", QStringLiteral("Frame %1 came back empty").arg(i));
            return {200, "application/json", "{\"done\":true}"};
        }
        const QString part = m_quiet.elapsed() >= m_request.partsAfterMs && image.size() == m_request.size ? partPath(i) : QString();
        if (!part.isEmpty()) {
            QSaveFile keep(part);
            if (keep.open(QIODevice::WriteOnly) && keep.write(body) == body.size())
                keep.commit();
        }
        m_quiet.restart();
        m_waiting.insert(i, image.size() == m_request.size
                                ? image
                                : image.scaled(m_request.size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
        flushFrames();
        return nextFrame();
    }
    return {404, "text/plain", "not found"};
}

void SceneSession::flushFrames()
{
    while (!m_over && m_waiting.contains(m_written)) {
        const QImage image = m_waiting.take(m_written);
        const double t = m_times.isEmpty() ? m_request.from + m_written / m_request.fps : m_times.at(m_written);
        if (m_onFrame && !m_onFrame(m_written, t, image)) {
            fail("internal", QStringLiteral("The frame could not be written"));
            return;
        }
        ++m_written;
        if (m_onProgress && !m_onProgress(double(m_written) / m_total)) {
            fail("cancelled", QStringLiteral("Cancelled"));
            return;
        }
    }
    if (!m_over && m_written == m_total) {
        m_over = true;
        m_result.ok = true;
        m_loop.quit();
    }
}

void SceneSession::send(QTcpSocket *socket, const Reply &reply)
{
    // `sandbox` without allow-same-origin makes the page's origin opaque, so its requests to us
    // are cross-origin: hence the open CORS header, which only this browser can reach.
    static const QByteArray policy =
        "default-src 'none'; script-src 'self' 'unsafe-inline' 'unsafe-eval' 'wasm-unsafe-eval'; style-src 'unsafe-inline'; "
        "img-src 'self' data: blob:; font-src 'self' data:; connect-src 'self' data: blob:; "
        "worker-src blob:; base-uri 'none'; form-action 'none'; frame-ancestors 'none'; sandbox allow-scripts";
    QByteArray head = "HTTP/1.1 " + QByteArray::number(reply.status) + (reply.status == 200 ? " OK" : " Refused")
                      + "\r\nContent-Type: " + reply.type + "\r\nContent-Length: "
                      + QByteArray::number(reply.body.size())
                      + "\r\nAccess-Control-Allow-Origin: *\r\nCache-Control: no-store"
                        "\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer"
                        "\r\nPermissions-Policy: camera=(), microphone=(), geolocation=(), clipboard-read=(), "
                        "display-capture=(), usb=(), serial=(), hid=()"
                        "\r\nContent-Security-Policy: "
                      + policy + "\r\nConnection: keep-alive\r\n\r\n";
    socket->write(head);
    socket->write(reply.body);
}

SceneResult SceneSession::run()
{
    const QString browser = sceneBrowserPath();
    if (browser.isEmpty()) {
        fail("no_browser", QStringLiteral("Drawing scenes needs Microsoft Edge or Google Chrome installed"));
        return m_result;
    }
    if (m_request.kitDir.isEmpty() || !QFileInfo::exists(QDir(m_request.kitDir).filePath(QStringLiteral("frame.html")))) {
        fail("internal", QStringLiteral("The scene kit is missing from this installation"));
        return m_result;
    }
    QTemporaryDir profile;
    if (!profile.isValid() || !m_server.listen(QHostAddress::LocalHost)) {
        fail("internal", QStringLiteral("Could not prepare the scene's sandbox"));
        return m_result;
    }
    quint32 random[4];
    QRandomGenerator::system()->fillRange(random);
    m_token = QString::fromLatin1(QByteArray(reinterpret_cast<const char *>(random), sizeof(random)).toHex());
    QObject::connect(&m_server, &QTcpServer::newConnection, &m_loop, [this] { accept(); });

    const QString origin = QStringLiteral("127.0.0.1:%1").arg(m_server.serverPort());
    QStringList args{
        QStringLiteral("--headless=new"),
        QStringLiteral("--user-data-dir=") + QDir::toNativeSeparators(profile.path()),
        QStringLiteral("--proxy-server=http://") + origin,
        QStringLiteral("--proxy-bypass-list=<-loopback>"),
        QStringLiteral("--force-webrtc-ip-handling-policy=disable_non_proxied_udp"),
        QStringLiteral("--webrtc-ip-handling-policy=disable_non_proxied_udp"),
        QStringLiteral("--disable-quic"),
        // Private mode is not optional: a normal new profile makes Edge import the user's saved
        // logins from the real one, even with --no-first-run (seen with Edge, 2026-12).
        QFileInfo(browser).fileName().contains(QLatin1String("edge"), Qt::CaseInsensitive)
            ? QStringLiteral("--inprivate")
            : QStringLiteral("--incognito"),
        QStringLiteral("--no-first-run"),
        QStringLiteral("--no-default-browser-check"),
        QStringLiteral("--disable-extensions"),
        QStringLiteral("--disable-sync"),
        QStringLiteral("--disable-background-networking"),
        QStringLiteral("--disable-component-update"),
        QStringLiteral("--disable-breakpad"),
        QStringLiteral("--disable-speech-api"),
        QStringLiteral("--disable-background-timer-throttling"),
        QStringLiteral("--disable-backgrounding-occluded-windows"),
        QStringLiteral("--disable-renderer-backgrounding"),
        QStringLiteral("--mute-audio"),
        QStringLiteral("--ignore-gpu-blocklist"),
        QStringLiteral("--force-color-profile=srgb"),
        QStringLiteral("--window-size=640,480"),
    };
#ifdef Q_OS_WIN
    // Light followed by formulas (kit/film.js, kit/trace.js) takes minutes to compile in Direct3D and a second in Vulkan.
    // There the browser must not draw its own (never seen) window with the card: Edge and Chrome lose the
    // scene's context a second after they open, most of the times.
    if (m_request.code.contains("flip/film.js") || m_request.code.contains("flip/trace.js"))
        args << QStringLiteral("--use-angle=vulkan") << QStringLiteral("--disable-gpu-compositing");
    else
        args << QStringLiteral("--use-angle=d3d11");
#endif
    // One page only: a headless browser given two addresses quits at once.
    args << QStringLiteral("http://%1/%2/frame.html").arg(origin, m_token);

    QProcess process;
    process.setProcessChannelMode(QProcess::MergedChannels);
    process.setStandardOutputFile(QProcess::nullDevice());
    // The browser's own temporary files go where they are deleted with the profile.
    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    for (const char *name : {"TMP", "TEMP", "TMPDIR"})
        environment.insert(QLatin1String(name), QDir::toNativeSeparators(profile.path()));
    process.setProcessEnvironment(environment);
    ProcessLeash leash(process);
    process.start(browser, args);
    if (!process.waitForStarted(15000)) {
        fail("no_browser", QStringLiteral("The browser did not start: %1").arg(process.errorString()));
        return m_result;
    }
    leash.attach();
    QObject::connect(&process, &QProcess::finished, &m_loop, [this] {
        fail("internal", QStringLiteral("The browser closed before the scene was finished"));
    });

    m_quiet.start();
    QTimer watch;
    QObject::connect(&watch, &QTimer::timeout, &m_loop, [this] {
        if (m_onProgress && !m_onProgress(m_total > 0 ? double(m_written) / m_total : 0.0))
            fail("cancelled", QStringLiteral("Cancelled"));
        else if (m_quiet.elapsed() > (m_ready ? m_request.frameTimeoutMs : m_request.readyTimeoutMs))
            fail("timeout", m_ready ? QStringLiteral("A frame took too long; the scene may be looping").append(
                                          QStringLiteral(" (frame %1 of %2)").arg(m_written).arg(m_total))
                                    : QStringLiteral("The scene did not finish loading in time"));
    });
    watch.start(200);
    if (!m_over)
        m_loop.exec();
    m_over = true;
    m_result.frames = m_written;
    process.disconnect();
    m_server.close();
    const QList<QTcpSocket *> sockets = m_server.findChildren<QTcpSocket *>();
    for (QTcpSocket *socket : sockets) {
        socket->disconnect();
        socket->abort();
    }
    return m_result;
}

} // namespace

QString sceneAssetProblem(const QString &name, const QString &path)
{
    static const QRegularExpression safe(QStringLiteral("^[A-Za-z0-9_-][A-Za-z0-9_.-]*(/[A-Za-z0-9_-][A-Za-z0-9_.-]*)*$"));
    if (!safe.match(name).hasMatch())
        return QStringLiteral("asset name \"%1\": use letters, digits, _ - . and /").arg(name);
    const QFileInfo info(path);
    if (!info.isAbsolute() || !info.isFile())
        return QStringLiteral("asset \"%1\" is not a file with an absolute path: %2").arg(name, path);
    if (!assetKindAllowed(info.suffix().toLower()) || !assetKindAllowed(QFileInfo(name).suffix().toLower()))
        return QStringLiteral("asset \"%1\": only images, .hdr, .glb/.gltf/.bin models, fonts and sounds can be given to a "
                              "scene; pass other values in data").arg(name);
    if (info.size() > kMaxAssetBytes)
        return QStringLiteral("asset \"%1\" is larger than 256 MB").arg(name);
    return {};
}

QString sceneKitDir()
{
    const QString forced = qEnvironmentVariable("DRIFT_SCENE_KIT_DIR");
    if (!forced.isEmpty())
        return forced;
    const QDir app(QCoreApplication::applicationDirPath());
    for (const char *place : {"scene-kit", "../Resources/scene-kit"}) {
        const QString dir = QDir::cleanPath(app.filePath(QLatin1String(place)));
        if (QFileInfo::exists(QDir(dir).filePath(QStringLiteral("frame.html"))))
            return dir;
    }
    return {};
}

QString sceneBrowserPath()
{
    const QString forced = qEnvironmentVariable("DRIFT_SCENE_BROWSER");
    if (!forced.isEmpty())
        return QFileInfo(forced).isFile() ? forced : QString();
    QStringList places;
#if defined(Q_OS_WIN)
    for (const char *root : {"ProgramFiles(x86)", "ProgramFiles", "LOCALAPPDATA"}) {
        const QString base = qEnvironmentVariable(root);
        if (!base.isEmpty())
            places << base + QStringLiteral("/Microsoft/Edge/Application/msedge.exe");
    }
    for (const char *root : {"ProgramFiles", "ProgramFiles(x86)", "LOCALAPPDATA"}) {
        const QString base = qEnvironmentVariable(root);
        if (!base.isEmpty())
            places << base + QStringLiteral("/Google/Chrome/Application/chrome.exe");
    }
#elif defined(Q_OS_MACOS)
    places << QStringLiteral("/Applications/Google Chrome.app/Contents/MacOS/Google Chrome")
           << QStringLiteral("/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge")
           << QStringLiteral("/Applications/Chromium.app/Contents/MacOS/Chromium");
#elif !defined(Q_OS_ANDROID)
    for (const char *name : {"google-chrome", "google-chrome-stable", "chromium", "chromium-browser", "microsoft-edge"})
        places << QStandardPaths::findExecutable(QLatin1String(name));
#endif
    for (const QString &place : std::as_const(places)) {
        if (!place.isEmpty() && QFileInfo(place).isFile())
            return QDir::cleanPath(place);
    }
    return {};
}

SceneResult renderScene(const SceneRequest &request,
                        const std::function<bool(int, double, const QImage &)> &onFrame,
                        const std::function<bool(double)> &onProgress)
{
    return SceneSession(request, onFrame, onProgress).run();
}

} // namespace drift
