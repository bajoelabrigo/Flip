#include "mcp/McpServer.h"
#include "core/SecretStore.h"
#include "mcp/McpCatalog.h"
#include "mcp/McpDispatcher.h"
#include "mcp/McpHttp.h"
#include "mcp/McpJson.h"
#include "mcp/McpProtocol.h"
#include "mcp/McpSession.h"
#include "models/AppController.h"
#include "models/ClaudeConnector.h"
#include "models/McpController.h"

#include <QEventLoop>
#include <QMetaObject>
#include <QRandomGenerator>
#include <QSettings>
#include <QThread>
#include <QTimer>

namespace drift::mcp {

McpServer::McpServer(AppController *controller, QObject *parent)
    : QObject(parent)
    , m_controller(controller)
    , m_dispatcher(std::make_unique<McpDispatcher>(controller))
{
}

McpServer::~McpServer()
{
    stop();
}

QString McpServer::url() const
{
    if (!m_running || m_port == 0)
        return {};
    return QStringLiteral("http://127.0.0.1:%1/mcp").arg(m_port);
}

QString McpServer::cursorSnippet() const
{
    if (!m_running)
        return {};
    return QStringLiteral(
               "{\n"
               "  \"mcpServers\": {\n"
               "    \"drift\": {\n"
               "      \"url\": \"%1\",\n"
               "      \"headers\": {\n"
               "        \"Authorization\": \"Bearer %2\"\n"
               "      }\n"
               "    }\n"
               "  }\n"
               "}\n")
        .arg(url(), m_token);
}

QString McpServer::claudeCommand() const
{
    if (!m_running)
        return {};
    // The program itself rather than an address with a key: it opens Flip Studio when it is closed (0.39).
    return QStringLiteral("claude mcp add --scope user flip -- \"%1\" --mcp-stdio").arg(ClaudeConnector::command());
}

QString McpServer::makeToken() const
{
    QString token;
    token.reserve(64);
    auto *rng = QRandomGenerator::system();
    for (int i = 0; i < 32; ++i)
        token += QString::number(rng->bounded(256), 16).rightJustified(2, QLatin1Char('0'));
    return token;
}

// A token that changed on every launch meant re-pasting the Cursor/Claude setup each
// session, so the first generated one is kept until rotateToken().
QString McpServer::persistedToken() const
{
    QSettings settings;
    const QString key = QStringLiteral("mcp/token");
    QString token = drift::secrets::readSecret(settings, key);
    if (token.isEmpty()) {
        token = makeToken();
        drift::secrets::writeSecret(settings, key, token);
    }
    return token;
}

void McpServer::rotateToken()
{
    const QString token = makeToken();
    QSettings settings;
    drift::secrets::writeSecret(settings, QStringLiteral("mcp/token"), token);
    if (!m_running)
        return;
    m_token = token;
    // m_http reads its token on its own thread.
    QMetaObject::invokeMethod(
        m_http, [this, token]() { m_http->setToken(token); }, Qt::BlockingQueuedConnection);
    if (m_wroteSessionFile)
        writeSessionFile(m_port, m_token);
    emit tokenChanged();
}

bool McpServer::start()
{
    if (m_running)
        return true;

    m_error.clear();
    m_token = m_fixedToken.isEmpty() ? persistedToken() : m_fixedToken;

    m_thread = new QThread(this);
    m_http = new McpHttp;
    m_http->setToken(m_token);
    m_http->setRpcHandler([this](const QString &toolbox, const QJsonValue &body) {
        QJsonValue result;
        QMetaObject::invokeMethod(
            this,
            [this, toolbox, body, &result]() { result = handleRpc(toolbox, body); },
            Qt::BlockingQueuedConnection);
        return result;
    });
    m_http->moveToThread(m_thread);

    QObject::connect(
        m_http, &McpHttp::failed, this,
        [this](const QString &error) {
            m_error = error;
            emit errorChanged();
            stop();
        },
        Qt::QueuedConnection);

    m_thread->start();

    bool ok = false;
    quint16 port = 0;
    QEventLoop loop;
    QMetaObject::Connection listeningConn = QObject::connect(
        m_http, &McpHttp::listening, this, [&](quint16 p) {
            ok = true;
            port = p;
            loop.quit();
        });
    QMetaObject::Connection failedConn = QObject::connect(
        m_http, &McpHttp::failed, this, [&](const QString &error) {
            m_error = error;
            loop.quit();
        });
    QTimer::singleShot(3000, &loop, &QEventLoop::quit);
    QMetaObject::invokeMethod(
        m_http, [this]() { m_http->listen(m_requestedPort); }, Qt::QueuedConnection);
    loop.exec();
    QObject::disconnect(listeningConn);
    QObject::disconnect(failedConn);

    if (!ok) {
        if (m_error.isEmpty())
            m_error = QStringLiteral("Could not bind 127.0.0.1");
        emit errorChanged();
        stop();
        return false;
    }
    m_port = port;
    m_wroteSessionFile = writeSessionFile(port, m_token);
    m_running = true;
    emit runningChanged();
    return true;
}

void McpServer::stop()
{
    if (m_wroteSessionFile) {
        removeSessionFile();
        m_wroteSessionFile = false;
    }
    if (m_http) {
        McpHttp *http = m_http;
        m_http = nullptr;
        QMetaObject::invokeMethod(
            http,
            [http]() {
                http->close();
                delete http;
            },
            Qt::BlockingQueuedConnection);
    }
    if (m_thread) {
        m_thread->quit();
        m_thread->wait(2000);
        delete m_thread;
        m_thread = nullptr;
    }
    const bool wasRunning = m_running;
    m_running = false;
    m_port = 0;
    m_token.clear();
    if (wasRunning)
        emit runningChanged();
}

QJsonValue McpServer::handleRpc(const QString &toolbox, const QJsonValue &body)
{
    const QJsonObject request = body.toObject();
    if (request.value(QStringLiteral("method")).toString() == QLatin1String("initialize")) {
        const QString client = request.value(QStringLiteral("params")).toObject().value(QStringLiteral("clientInfo")).toObject()
                                   .value(QStringLiteral("name")).toString().left(60);
        // «Test the connection» is not an assistant.
        if (client != QLatin1String("flip-studio-check"))
            m_client = client;
    }
    const QString sender = request.value(QStringLiteral("params")).toObject().value(QStringLiteral("_meta")).toObject()
                               .value(QStringLiteral("flipstudio/client")).toString().left(60);
    if (!sender.isEmpty())
        m_client = sender;
    return handleJsonRpc(body, toolbox, [this](const QString &name, const QJsonObject &args) {
        return dispatchTool(name, args);
    });
}

QJsonObject McpServer::dispatchTool(const QString &name, const QJsonObject &args)
{
    // Shown in the editor while it lasts; after Stop nothing more is done (0.39).
    McpController *mcp = m_controller->mcp();
    static const QStringList looking{QStringLiteral("catalog"), QStringLiteral("toolbox"), QStringLiteral("search")};
    const bool counts = mcp && !looking.contains(name);
    if (counts) {
        if (mcp->agentStopped())
            return textResult(err("stopped_by_user",
                                  QStringLiteral("The user pressed Stop in Flip Studio. Do nothing more: end your turn and ask them. To "
                                                 "go on, they press «Let it continue» in Flip Studio.")),
                              true);
        mcp->agentCallStarted(m_client, name, args);
    }
    const QJsonObject result = runTool(name, args);
    if (counts)
        mcp->agentCallEnded();
    return result;
}

QJsonObject McpServer::runTool(const QString &name, const QJsonObject &args)
{
    if (name == QLatin1String("catalog"))
        return textResult(catalogPayload(args));
    if (name == QLatin1String("toolbox")) {
        QStringList only;
        for (const QJsonValue &v : args.value(QStringLiteral("ops")).toArray())
            only.append(v.toString());
        return textResult(toolboxPayload(args.value(QStringLiteral("name")).toString(), only));
    }
    if (name == QLatin1String("search")) {
        return textResult(searchOps(args.value(QStringLiteral("q")).toString(),
                                    args.value(QStringLiteral("limit")).toInt(8),
                                    args.value(QStringLiteral("schema")).toBool()));
    }
    if (name == QLatin1String("inspect"))
        return textResult(m_dispatcher->inspect(args));
    if (name == QLatin1String("apply")) {
        QString alone;
        QJsonObject aloneArgs;
        if (McpDispatcher::aloneInApply(args, &alone, &aloneArgs))
            return runTool(alone, aloneArgs);
        return textResult(m_dispatcher->apply(args));
    }
    if (name == QLatin1String("capture"))
        return m_dispatcher->capture(args);
    if (name == QLatin1String("frames"))
        return m_dispatcher->frames(args);
    if (name == QLatin1String("activity"))
        return textResult(m_dispatcher->activity(args));
    const QJsonObject result = m_dispatcher->applyOne(name, args);
    return isRawResult(result) ? result : textResult(result);
}

} // namespace drift::mcp
