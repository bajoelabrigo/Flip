#include "mcp/McpUiRecorder.h"

#include "engine/MatteWriter.h"
#include "mcp/McpJson.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QQuickWindow>
#include <QStandardPaths>
#include <QTimer>
#include <QWindow>

#include <algorithm>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <thread>

namespace drift::mcp {
namespace {

constexpr int kMaxEventsInReply = 200;
constexpr int kMaxQueuedFrames = 90; // ~3 s at 30 fps before frames are dropped rather than queued

// Encodes on its own thread so a slow frame never stalls the editor the video is showing.
class FrameEncoder
{
public:
    bool open(const QString &path, const QSize &size, int fps, QString *error)
    {
        if (!m_writer.open(path, size, fps, 1, error, MatteWriter::Mode::Colour))
            return false;
        m_thread = std::thread([this] { run(); });
        return true;
    }

    // False when the queue is full and the frame was dropped.
    bool push(const QImage &frame)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (static_cast<int>(m_queue.size()) >= kMaxQueuedFrames)
            return false;
        m_queue.push_back(frame);
        m_wake.notify_one();
        return true;
    }

    bool finish(QString *error)
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_closing = true;
            m_wake.notify_one();
        }
        if (m_thread.joinable())
            m_thread.join();
        if (!m_error.isEmpty()) {
            m_writer.abort();
            *error = m_error;
            return false;
        }
        return m_writer.finish(error);
    }

    void abort()
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_closing = true;
            m_queue.clear();
            m_wake.notify_one();
        }
        if (m_thread.joinable())
            m_thread.join();
        m_writer.abort();
    }

    ~FrameEncoder() { abort(); }

private:
    void run()
    {
        for (;;) {
            QImage frame;
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_wake.wait(lock, [this] { return m_closing || !m_queue.empty(); });
                if (m_queue.empty())
                    return;
                frame = m_queue.front();
                m_queue.pop_front();
            }
            QString error;
            if (m_error.isEmpty() && !m_writer.writeFrame(frame, &error))
                m_error = error.isEmpty() ? QStringLiteral("Could not write a frame") : error;
        }
    }

    MatteWriter m_writer;
    std::thread m_thread;
    std::mutex m_mutex;
    std::condition_variable m_wake;
    std::deque<QImage> m_queue;
    bool m_closing = false;
    QString m_error; // written by the encoder thread only, read after join
};

QQuickWindow *editorWindow()
{
    QQuickWindow *best = nullptr;
    qint64 bestArea = 0;
    for (QWindow *window : QGuiApplication::topLevelWindows()) {
        auto *quick = qobject_cast<QQuickWindow *>(window);
        if (!quick || !quick->isVisible())
            continue;
        const qint64 area = qint64(quick->width()) * quick->height();
        if (area > bestArea) {
            best = quick;
            bestArea = area;
        }
    }
    return best;
}

QString defaultRecordingPath()
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QString dir = QDir(base).filePath(QStringLiteral("recordings"));
    QDir().mkpath(dir);
    return QDir(dir).filePath(QStringLiteral("ui-%1.mp4").arg(
        QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss"))));
}

class UiRecorder : public QObject
{
public:
    explicit UiRecorder(QObject *parent)
        : QObject(parent)
    {
        m_timer.setTimerType(Qt::PreciseTimer);
        connect(&m_timer, &QTimer::timeout, this, [this] { tick(); });
    }

    bool recording() const { return m_encoder != nullptr; }

    QJsonObject start(const QJsonObject &args)
    {
        if (recording())
            return err("busy", QStringLiteral("A recording is already running; stop_ui_recording first"));
        QQuickWindow *window = editorWindow();
        if (!window)
            return err("no_window", QStringLiteral("No editor window to record (headless?)"));

        m_fps = std::clamp(args.value(QStringLiteral("fps")).toInt(30), 10, 60);
        m_scale = std::clamp(args.value(QStringLiteral("scale")).toDouble(1.0), 0.25, 2.0);
        m_maxMs = qint64(std::clamp(args.value(QStringLiteral("max_seconds")).toDouble(120.0), 1.0, 600.0) * 1000.0);
        m_cursor = args.value(QStringLiteral("cursor")).toBool(false);
        m_path = args.value(QStringLiteral("path")).toString().trimmed();
        if (m_path.isEmpty())
            m_path = defaultRecordingPath();
        if (!m_path.endsWith(QLatin1String(".mp4"), Qt::CaseInsensitive))
            return err("bad_args", QStringLiteral("path must end in .mp4"));
        QDir().mkpath(QFileInfo(m_path).absolutePath());

        const QImage first = window->grabWindow();
        if (first.isNull())
            return err("capture_failed", QStringLiteral("The window could not be grabbed"));
        // Fixed for the whole file: a later resize is scaled into it.
        m_size = QSize(qRound(first.width() * m_scale), qRound(first.height() * m_scale));
        m_size = QSize((m_size.width() + 1) & ~1, (m_size.height() + 1) & ~1);

        auto encoder = std::make_unique<FrameEncoder>();
        QString error;
        if (!encoder->open(m_path, m_size, m_fps, &error))
            return err("export_failed", error);
        m_encoder = std::move(encoder);
        m_window = window;
        m_window->installEventFilter(this);
        m_events = QJsonArray();
        m_frames = 0;
        m_dropped = 0;
        m_lastResult = {};
        m_pointer = QPointF(-1, -1);
        m_pressAtMs = -1;
        m_lastMoveMs = -1000;
        m_clock.start();
        writeFrame(first);
        m_timer.start(std::max(1, 1000 / m_fps));
        return ok({{QStringLiteral("path"), m_path},
                   {QStringLiteral("fps"), m_fps},
                   {QStringLiteral("w"), m_size.width()},
                   {QStringLiteral("h"), m_size.height()},
                   {QStringLiteral("max_seconds"), m_maxMs / 1000.0}});
    }

    QJsonObject stop()
    {
        if (!recording()) {
            if (!m_lastResult.isEmpty()) {
                QJsonObject out = m_lastResult; // stopped on its own at max_seconds
                m_lastResult = {};
                return out;
            }
            return err("not_recording", QStringLiteral("No recording is running"));
        }
        m_timer.stop();
        if (m_window)
            m_window->removeEventFilter(this);
        const double seconds = m_clock.elapsed() / 1000.0;
        QString error;
        const bool done = m_encoder->finish(&error);
        m_encoder.reset();
        if (!done)
            return err("export_failed", error);

        const QString eventsPath = QFileInfo(m_path).dir().filePath(QFileInfo(m_path).completeBaseName()
                                                                    + QStringLiteral(".events.json"));
        QFile file(eventsPath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            file.write(QJsonDocument(QJsonObject{{QStringLiteral("video"), m_path},
                                                 {QStringLiteral("fps"), m_fps},
                                                 {QStringLiteral("w"), m_size.width()},
                                                 {QStringLiteral("h"), m_size.height()},
                                                 {QStringLiteral("events"), m_events}})
                           .toJson(QJsonDocument::Indented));
        }
        QJsonArray shown;
        for (int i = 0; i < std::min<int>(m_events.size(), kMaxEventsInReply); ++i)
            shown.append(m_events.at(i));
        QJsonObject out = ok({{QStringLiteral("path"), m_path},
                              {QStringLiteral("events_path"), file.isOpen() ? eventsPath : QString()},
                              {QStringLiteral("seconds"), std::round(seconds * 100.0) / 100.0},
                              {QStringLiteral("frames"), recording() ? m_frames : 0},
                              {QStringLiteral("dropped"), m_dropped},
                              {QStringLiteral("w"), m_size.width()},
                              {QStringLiteral("h"), m_size.height()},
                              {QStringLiteral("events"), shown},
                              {QStringLiteral("n_events"), m_events.size()}});
        return out;
    }

    QJsonObject status() const
    {
        return ok({{QStringLiteral("recording"), recording()},
                   {QStringLiteral("seconds"), recording() ? m_clock.elapsed() / 1000.0 : 0.0},
                   {QStringLiteral("frames"), recording() ? m_frames : 0},
                   {QStringLiteral("path"), recording() ? m_path : QString()}});
    }

    void noteOp(const QString &op)
    {
        if (recording())
            log({{QStringLiteral("type"), QStringLiteral("op")}, {QStringLiteral("op"), op}});
    }

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (watched != m_window || !recording())
            return false;
        switch (event->type()) {
        case QEvent::MouseButtonPress:
        case QEvent::MouseButtonRelease:
        case QEvent::MouseButtonDblClick: {
            const auto *mouse = static_cast<QMouseEvent *>(event);
            const QPointF p = toFrame(mouse->position());
            m_pointer = p;
            if (event->type() != QEvent::MouseButtonRelease)
                m_pressAtMs = m_clock.elapsed();
            const char *type = event->type() == QEvent::MouseButtonRelease ? "release"
                               : event->type() == QEvent::MouseButtonDblClick ? "double_click" : "click";
            log({{QStringLiteral("type"), QLatin1String(type)},
                 {QStringLiteral("x"), qRound(p.x())},
                 {QStringLiteral("y"), qRound(p.y())},
                 {QStringLiteral("button"), mouse->button() == Qt::RightButton ? QStringLiteral("right")
                                                                                : QStringLiteral("left")}});
            break;
        }
        case QEvent::MouseMove:
        case QEvent::HoverMove: {
            const QPointF p = toFrame(static_cast<QSinglePointEvent *>(event)->position());
            m_pointer = p;
            // A path, not every pixel: one point every 50 ms is enough to animate a cursor along.
            if (m_clock.elapsed() - m_lastMoveMs >= 50) {
                m_lastMoveMs = m_clock.elapsed();
                log({{QStringLiteral("type"), QStringLiteral("move")},
                     {QStringLiteral("x"), qRound(p.x())},
                     {QStringLiteral("y"), qRound(p.y())}});
            }
            break;
        }
        case QEvent::Wheel:
            log({{QStringLiteral("type"), QStringLiteral("wheel")},
                 {QStringLiteral("x"), qRound(m_pointer.x())},
                 {QStringLiteral("y"), qRound(m_pointer.y())}});
            break;
        default:
            break;
        }
        return false;
    }

private:
    QPointF toFrame(const QPointF &windowPos) const
    {
        if (!m_window || m_window->width() <= 0 || m_window->height() <= 0)
            return windowPos;
        return QPointF(windowPos.x() * m_size.width() / m_window->width(),
                       windowPos.y() * m_size.height() / m_window->height());
    }

    void log(QJsonObject event)
    {
        event.insert(QStringLiteral("t"), std::round(m_clock.elapsed() / 10.0) / 100.0);
        m_events.append(event);
    }

    void tick()
    {
        if (!m_window) { // the window went away under us
            m_lastResult = stop();
            return;
        }
        if (m_clock.elapsed() >= m_maxMs) {
            m_lastResult = stop();
            return;
        }
        QImage grabbed = m_window->grabWindow();
        if (!grabbed.isNull())
            writeFrame(withDialogs(grabbed));
    }

    // The app's own dialogs (Recortar sujeto, Exportar…) are windows of their own: painted over the editor where
    // they sit, so a tutorial shows the step instead of a greyed editor (0.36, viral reels).
    QImage withDialogs(QImage frame) const
    {
        const QRect main = m_window->geometry();
        const double dpr = m_window->devicePixelRatio();
        QPainter painter;
        for (QWindow *w : QGuiApplication::topLevelWindows()) {
            auto *dialog = qobject_cast<QQuickWindow *>(w);
            if (!dialog || dialog == m_window || !dialog->isVisible() || dialog->windowState() == Qt::WindowMinimized)
                continue;
            const QRect at = dialog->geometry();
            if (!at.intersects(main))
                continue;
            const QImage picture = dialog->grabWindow();
            if (picture.isNull())
                continue;
            if (!painter.isActive())
                painter.begin(&frame);
            const QPointF topLeft = QPointF(at.topLeft() - main.topLeft()) * dpr;
            painter.drawImage(QRectF(topLeft, QSizeF(at.size()) * dpr), picture);
        }
        return frame;
    }

    // Keeps the file in real time: when a grab came late, the frame fills the slots it missed.
    void writeFrame(const QImage &grabbed)
    {
        QImage frame = grabbed.size() == m_size
                           ? grabbed
                           : grabbed.scaled(m_size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        if (m_cursor)
            drawCursor(&frame);
        const qint64 due = m_clock.elapsed() * m_fps / 1000 + 1;
        int copies = 0;
        while (m_frames < due && copies < m_fps) {
            if (m_encoder->push(frame))
                ++m_frames;
            else {
                ++m_dropped;
                ++m_frames; // keep the timing; the encoder fell behind
            }
            ++copies;
        }
    }

    // An arrow at the pointer and a ring that grows from it for a third of a second after a press.
    void drawCursor(QImage *frame) const
    {
        if (m_pointer.x() < 0)
            return;
        if (frame->format() != QImage::Format_ARGB32_Premultiplied && frame->format() != QImage::Format_RGB32)
            *frame = frame->convertToFormat(QImage::Format_ARGB32_Premultiplied);
        QPainter painter(frame);
        painter.setRenderHint(QPainter::Antialiasing);
        const double s = std::max(1.0, m_size.width() / 1920.0) * 1.4;
        const qint64 since = m_pressAtMs < 0 ? -1 : m_clock.elapsed() - m_pressAtMs;
        if (since >= 0 && since < 350) {
            const double k = since / 350.0;
            painter.setPen(QPen(QColor(255, 255, 255, int(220 * (1.0 - k))), 3.0 * s));
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(m_pointer, (8.0 + 22.0 * k) * s, (8.0 + 22.0 * k) * s);
        }
        QPainterPath arrow;
        const QPointF o = m_pointer;
        arrow.moveTo(o);
        arrow.lineTo(o + QPointF(0, 17 * s));
        arrow.lineTo(o + QPointF(4.5 * s, 13 * s));
        arrow.lineTo(o + QPointF(8 * s, 20 * s));
        arrow.lineTo(o + QPointF(10.5 * s, 19 * s));
        arrow.lineTo(o + QPointF(7 * s, 12 * s));
        arrow.lineTo(o + QPointF(12.5 * s, 12 * s));
        arrow.closeSubpath();
        painter.setPen(QPen(Qt::black, 1.2 * s));
        painter.setBrush(Qt::white);
        painter.drawPath(arrow);
    }

    QPointer<QQuickWindow> m_window;
    std::unique_ptr<FrameEncoder> m_encoder;
    QTimer m_timer;
    QElapsedTimer m_clock;
    QJsonArray m_events;
    QJsonObject m_lastResult;
    QString m_path;
    QSize m_size;
    QPointF m_pointer{-1, -1};
    qint64 m_pressAtMs = -1;
    qint64 m_lastMoveMs = -1000;
    qint64 m_maxMs = 120000;
    qint64 m_frames = 0;
    qint64 m_dropped = 0;
    int m_fps = 30;
    double m_scale = 1.0;
    bool m_cursor = false;
};

UiRecorder *recorder()
{
    static QPointer<UiRecorder> instance;
    if (!instance)
        instance = new UiRecorder(QCoreApplication::instance());
    return instance;
}

} // namespace

void installUiRecorder()
{
    setUiRecorderBackend(UiRecorderBackend{
        [](const QJsonObject &args) { return recorder()->start(args); },
        [] { return recorder()->stop(); },
        [] { return recorder()->status(); },
        [](const QString &op) {
            if (QCoreApplication::instance())
                recorder()->noteOp(op);
        }});
}

} // namespace drift::mcp
