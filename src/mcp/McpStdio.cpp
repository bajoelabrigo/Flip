#include "mcp/McpStdio.h"
#include "mcp/McpJson.h"
#include "mcp/McpProtocol.h"
#include "mcp/McpSession.h"

#include <QByteArray>
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QProcess>
#include <QTcpSocket>
#include <QThread>

#include <cstdio>
#include <string>

#ifdef Q_OS_WIN
#include <fcntl.h>
#include <io.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <appmodel.h>
#endif

namespace drift::mcp {
namespace {

// The id to echo on a reply. Undefined means there is nobody to reply to — a
// notification, or a batch whose failures cannot be attributed to one request.
QJsonValue requestId(const QByteArray &message)
{
    const QJsonDocument doc = QJsonDocument::fromJson(message);
    if (!doc.isObject())
        return QJsonValue::Undefined;
    return doc.object().value(QStringLiteral("id"));
}

void writeRpcError(const QJsonValue &id, int code, const QString &message)
{
    // JSON-RPC forbids responding to a notification, and a client cannot match an
    // id-less error to anything it is waiting on. stderr already carried the reason.
    if (id.isUndefined())
        return;

    const QJsonObject body{
        {QStringLiteral("jsonrpc"), QStringLiteral("2.0")},
        {QStringLiteral("id"), id},
        {QStringLiteral("error"),
         QJsonObject{{QStringLiteral("code"), code}, {QStringLiteral("message"), message}}},
    };
    writeStdioMessage(stdout, QJsonDocument(body).toJson(QJsonDocument::Compact));
}

int httpStatus(const QByteArray &response)
{
    const int nl = response.indexOf('\n');
    const QByteArray line = nl < 0 ? response : response.left(nl);
    const auto parts = line.split(' ');
    return parts.size() >= 2 ? parts.at(1).toInt() : 0;
}

// `connected` stays false when nobody listens there: only then may the message be sent again.
QByteArray postJson(quint16 port, const QString &token, const QByteArray &body, QString *error,
                    int *statusOut, bool *connected = nullptr)
{
    QTcpSocket socket;
    socket.connectToHost(QStringLiteral("127.0.0.1"), port);
    if (!socket.waitForConnected(2000)) {
        if (error)
            *error = QStringLiteral(
                "Could not connect to Flip Studio. Is the editor open with Agent access enabled?");
        return {};
    }
    if (connected)
        *connected = true;

    QByteArray req;
    req += "POST /mcp HTTP/1.1\r\n";
    req += "Host: 127.0.0.1\r\n";
    req += "Content-Type: application/json\r\n";
    req += "Authorization: Bearer ";
    req += token.toUtf8();
    req += "\r\nContent-Length: ";
    req += QByteArray::number(body.size());
    req += "\r\nConnection: close\r\n\r\n";
    req += body;
    socket.write(req);
    socket.waitForBytesWritten(2000);

    QByteArray response;
    // As long as the longest op that waits on purpose (get_job and export_video with wait, 600 s): the
    // editor closing the connection, or closing itself, ends this at once (0.35).
    while (socket.waitForReadyRead(660'000) || socket.bytesAvailable() > 0)
        response += socket.readAll();

    const int sep = response.indexOf("\r\n\r\n");
    if (sep < 0) {
        if (error)
            *error = QStringLiteral("Empty response from Flip Studio MCP.");
        return {};
    }
    if (statusOut)
        *statusOut = httpStatus(response);
    return response.mid(sep + 4);
}

// Opens the editor the way a double click would. Never as our own child: an assistant from the Store runs us in
// its private copy of the user's settings, and ends everything it started when it closes.
void openEditor()
{
    const QString self = QDir::toNativeSeparators(QCoreApplication::applicationFilePath());
#ifdef Q_OS_WIN
    if (qEnvironmentVariableIsEmpty("DRIFT_MCP_SESSION_PATH")) {
        QString target = self;
        UINT32 length = 0;
        if (GetCurrentApplicationUserModelId(&length, nullptr) == ERROR_INSUFFICIENT_BUFFER) {
            std::wstring id(length, L'\0');
            if (GetCurrentApplicationUserModelId(&length, id.data()) == ERROR_SUCCESS)
                target = QStringLiteral("shell:AppsFolder\\") + QString::fromWCharArray(id.c_str());
        }
        if (QProcess::startDetached(QStringLiteral("explorer.exe"), {target}))
            return;
    }
#endif
    QProcess::startDetached(self, {});
}

bool someoneListens()
{
    quint16 port = 0;
    if (!readSessionFile(&port, nullptr, nullptr))
        return false;
    QTcpSocket socket;
    socket.connectToHost(QStringLiteral("127.0.0.1"), port);
    return socket.waitForConnected(500);
}

// An assistant called and Flip Studio is closed, or open with Agent access off: opens it if needed and waits
// until the user has let the assistant in. Empty when it is ready; otherwise what to tell the assistant.
QString bringEditor(const QString &client)
{
    takeAccessAnswer();
    if (!writeAccessRequest(client))
        return QStringLiteral("Flip Studio is closed. Ask the user to open it and turn on Agent access.");

    QElapsedTimer clock;
    clock.start();
    bool opened = false;
    while (clock.elapsed() < 110000) {
        QThread::msleep(250);
        if (someoneListens()) {
            takeAccessRequest(nullptr);
            return {};
        }
        if (takeAccessAnswer())
            return QStringLiteral("The user answered No when Flip Studio asked to let you in. Do not try again unless they ask.");
        // One that is open takes the request as soon as it has loaded.
        if (!opened && clock.elapsed() > 1500 && accessRequestPending() && !editorIsOpen()) {
            fprintf(stderr, "Opening Flip Studio\n");
            openEditor();
            opened = true;
        }
    }
    return QStringLiteral("Flip Studio is asking the user whether to let you in. Tell them to press Allow in its window, then try again.");
}

QByteArray toolError(const QJsonValue &id, const QString &text)
{
    return QJsonDocument(QJsonObject{{QStringLiteral("jsonrpc"), QStringLiteral("2.0")},
                                     {QStringLiteral("id"), id},
                                     {QStringLiteral("result"), textResult(err("not_connected", text), true)}})
        .toJson(QJsonDocument::Compact);
}

// The body of a Content-Length framed message, once its header block has been read.
QByteArray readBody(std::FILE *in, int length)
{
    QByteArray body;
    body.resize(length);
    int got = 0;
    while (got < length) {
        const int n = static_cast<int>(
            std::fread(body.data() + got, 1, static_cast<size_t>(length - got), in));
        if (n <= 0)
            break;
        got += n;
    }
    body.truncate(got);
    return body;
}

} // namespace

QByteArray readStdioMessage(std::FILE *in)
{
    int contentLength = -1;
    QByteArray line;
    for (;;) {
        const int ch = std::fgetc(in);
        if (ch != EOF && ch != '\n') {
            line.append(static_cast<char>(ch));
            continue;
        }
        if (ch == EOF && line.isEmpty())
            return {};

        // A BOM can only lead the stream, but stripping it from every line costs nothing
        // and saves tracking which line is the first. Windows clients do emit them.
        if (line.startsWith("\xEF\xBB\xBF"))
            line.remove(0, 3);
        if (line.endsWith('\r'))
            line.chop(1);

        // Newline-delimited JSON: the line is the whole message. Checked before anything
        // else so a leading blank line or BOM cannot push a valid request into the
        // header-block branch below, where it would wait for a blank line that a
        // newline-delimited client never sends.
        if (line.startsWith('{') || line.startsWith('['))
            return line;

        // A blank line closes a Content-Length header block; anywhere else it is filler.
        if (line.isEmpty() && contentLength > 0)
            return readBody(in, contentLength);

        const int at = line.toLower().indexOf("content-length:");
        if (at >= 0)
            contentLength = line.mid(at + 15).trimmed().toInt();
        // Any other header — Content-Type, say — is ignored.

        if (ch == EOF)
            return {};
        line.clear();
    }
}

void writeStdioMessage(std::FILE *out, const QByteArray &json)
{
    // Recompacting is what enforces the one-line invariant: a newline inside a string
    // comes back escaped, and any indentation collapses.
    const QByteArray line = QJsonDocument::fromJson(json).toJson(QJsonDocument::Compact).trimmed();
    std::fwrite(line.constData(), 1, static_cast<size_t>(line.size()), out);
    std::fputc('\n', out);
    std::fflush(out);
}

int runStdioAttach(bool prompts)
{
#ifdef Q_OS_WIN
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif

    QByteArray hello; // the client's initialize, for an editor that opens after it
    QString client;
    QString greeted; // the session that has had it

    for (;;) {
        QByteArray message = readStdioMessage(stdin);
        if (message.isEmpty())
            return 0; // stdin closed

        const QJsonDocument doc = QJsonDocument::fromJson(message);
        const QJsonValue id = requestId(message);
        const QString method = doc.object().value(QStringLiteral("method")).toString();
        if (method == QLatin1String("initialize")) {
            hello = message;
            client = doc.object().value(QStringLiteral("params")).toObject().value(QStringLiteral("clientInfo")).toObject()
                         .value(QStringLiteral("name")).toString();
        }
        // Several assistants may share one editor: each order says whose it is, or the window would show the last to connect.
        if (method == QLatin1String("tools/call") && !client.isEmpty()) {
            QJsonObject order = doc.object();
            QJsonObject params = order.value(QStringLiteral("params")).toObject();
            QJsonObject meta = params.value(QStringLiteral("_meta")).toObject();
            meta.insert(QStringLiteral("flipstudio/client"), client);
            params.insert(QStringLiteral("_meta"), meta);
            order.insert(QStringLiteral("params"), params);
            message = QJsonDocument(order).toJson(QJsonDocument::Compact);
        }
        // The plugin already brings the guides as its own commands.
        if (!prompts && method == QLatin1String("prompts/list")) {
            writeStdioMessage(stdout, QJsonDocument(QJsonObject{{QStringLiteral("jsonrpc"), QStringLiteral("2.0")},
                                                                {QStringLiteral("id"), id},
                                                                {QStringLiteral("result"), QJsonObject{{QStringLiteral("prompts"), QJsonArray{}}}}})
                                          .toJson(QJsonDocument::Compact));
            continue;
        }

        for (bool again = true; again;) {
            again = false;
            // Re-read per request rather than once at startup: the token rotates every time
            // Agent access is toggled, and the old bridge died with HTTP 401 for the rest of
            // its life the first time that happened.
            quint16 port = 0;
            QString token;
            QString error;
            int status = 0;
            bool connected = false;
            QByteArray reply;
            if (readSessionFile(&port, &token, &error)) {
                const QString session = QString::number(port) + token;
                if (!hello.isEmpty() && greeted != session && method != QLatin1String("initialize"))
                    postJson(port, token, hello, nullptr, nullptr);
                reply = postJson(port, token, message, &error, &status, &connected);
                if (connected)
                    greeted = session;
            }
            if (!connected) {
                // Nobody there. What the program knows by itself is answered here, so the assistant finds the tools
                // even with Flip Studio closed; a tool call opens it.
                if (method == QLatin1String("tools/call")) {
                    const QString problem = bringEditor(client);
                    if (problem.isEmpty()) {
                        again = true;
                        continue;
                    }
                    fprintf(stderr, "%s\n", qPrintable(problem));
                    if (!id.isUndefined())
                        writeStdioMessage(stdout, toolError(id, problem));
                    break;
                }
                const QJsonValue own = handleJsonRpc(doc.isArray() ? QJsonValue(doc.array()) : QJsonValue(doc.object()), {}, {});
                if (own.isObject())
                    writeStdioMessage(stdout, QJsonDocument(own.toObject()).toJson(QJsonDocument::Compact));
                else if (own.isArray())
                    writeStdioMessage(stdout, QJsonDocument(own.toArray()).toJson(QJsonDocument::Compact));
                break;
            }
            if (reply.isEmpty() && !error.isEmpty()) {
                fprintf(stderr, "%s\n", qPrintable(error));
                writeRpcError(id, -32000, error);
                break;
            }
            if (status > 0 && (status < 200 || status >= 300)) {
                const QString msg = QStringLiteral("Flip Studio MCP HTTP %1").arg(status);
                fprintf(stderr, "%s\n", qPrintable(msg));
                writeRpcError(id, -32000, msg);
                break;
            }
            // JSON-RPC notifications (no id) must not get a response. The HTTP server
            // answers those with 202 and an empty body — forwarding that would break
            // stdio clients after `notifications/initialized`.
            if (status == 202 || reply.trimmed().isEmpty())
                break;
            writeStdioMessage(stdout, reply);
        }
    }
}

} // namespace drift::mcp
