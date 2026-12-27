#include "mcp/McpSession.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QStandardPaths>

namespace drift::mcp {
namespace {

QString defaultSessionDir()
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation);
    if (base.isEmpty())
        base = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    // Its own folder, so a Drift running alongside never shares (or overwrites) this file.
    return QDir(base).filePath(QStringLiteral("flip-studio"));
}

} // namespace

QString sessionFilePath()
{
    const QString override = qEnvironmentVariable("DRIFT_MCP_SESSION_PATH");
    if (!override.isEmpty())
        return override;
    return QDir(defaultSessionDir()).filePath(QStringLiteral("mcp-session.json"));
}

bool writeSessionFile(quint16 port, const QString &token)
{
    const QString path = sessionFilePath();
    const QString dir = QFileInfo(path).absolutePath();
    if (!QDir().mkpath(dir))
        return false;

    const QJsonObject body{
        {QStringLiteral("port"), static_cast<int>(port)},
        {QStringLiteral("url"), QStringLiteral("http://127.0.0.1:%1/mcp").arg(port)},
        {QStringLiteral("token"), token},
        {QStringLiteral("pid"), QCoreApplication::applicationPid()},
    };

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    file.write(QJsonDocument(body).toJson(QJsonDocument::Compact));
    file.write("\n");
    file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    return true;
}

void removeSessionFile()
{
    QFile::remove(sessionFilePath());
}

bool readSessionFile(quint16 *port, QString *token, QString *error)
{
    QFile file(sessionFilePath());
    if (!file.exists()) {
        if (error) {
            *error = QStringLiteral(
                "Flip Studio MCP is off. Open Flip Studio and enable Agent access in Settings.");
        }
        return false;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        if (error)
            *error = QStringLiteral("Could not read the Flip Studio MCP session file.");
        return false;
    }
    const auto doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        if (error)
            *error = QStringLiteral("Flip Studio MCP session file is invalid.");
        return false;
    }
    const QJsonObject o = doc.object();
    const int p = o.value(QStringLiteral("port")).toInt();
    const QString t = o.value(QStringLiteral("token")).toString();
    if (p <= 0 || p > 65535 || t.isEmpty()) {
        if (error)
            *error = QStringLiteral("Flip Studio MCP session file is incomplete.");
        return false;
    }
    if (port)
        *port = static_cast<quint16>(p);
    if (token)
        *token = t;
    return true;
}

QString accessRequestPath()
{
    return QFileInfo(sessionFilePath()).dir().filePath(QStringLiteral("mcp-request.json"));
}

bool writeAccessRequest(const QString &client)
{
    const QString path = accessRequestPath();
    if (!QDir().mkpath(QFileInfo(path).absolutePath()))
        return false;
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    const QJsonObject body{{QStringLiteral("client"), client.left(60)}};
    return file.write(QJsonDocument(body).toJson(QJsonDocument::Compact)) > 0;
}

bool accessRequestPending()
{
    const QFileInfo info(accessRequestPath());
    return info.exists() && info.lastModified().secsTo(QDateTime::currentDateTime()) < 180;
}

bool takeAccessRequest(QString *client)
{
    const bool fresh = accessRequestPending();
    QFile file(accessRequestPath());
    if (fresh && client && file.open(QIODevice::ReadOnly)) {
        *client = QJsonDocument::fromJson(file.read(4096)).object().value(QStringLiteral("client")).toString().left(60);
        file.close();
    }
    file.remove();
    return fresh;
}

static QString accessDeniedPath()
{
    return QFileInfo(sessionFilePath()).dir().filePath(QStringLiteral("mcp-denied.json"));
}

void writeAccessDenied()
{
    QFile file(accessDeniedPath());
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        file.write("{}");
}

bool takeAccessAnswer()
{
    return QFile::remove(accessDeniedPath());
}

static QString editorLockPath()
{
    return QFileInfo(sessionFilePath()).dir().filePath(QStringLiteral("mcp-editor.lock"));
}

void holdEditorLock()
{
    if (!QDir().mkpath(QFileInfo(editorLockPath()).absolutePath()))
        return;
    static QLockFile lock(editorLockPath());
    lock.setStaleLockTime(0); // a dead process is still noticed; a long session is not «stale»
    lock.tryLock(300);        // a second window goes without it: the first one answers
}

bool editorIsOpen()
{
    QLockFile lock(editorLockPath());
    lock.setStaleLockTime(0);
    return !lock.tryLock(0) && lock.error() == QLockFile::LockFailedError;
}

} // namespace drift::mcp
