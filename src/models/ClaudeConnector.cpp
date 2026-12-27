#include "ClaudeConnector.h"

#include "McpController.h"
#include "mcp/McpGuides.h"

#include <QClipboard>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkProxy>
#include <QNetworkReply>
#include <QProcess>
#include <QSaveFile>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>

#include <memory>

#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <appmodel.h>
#endif

namespace {

// The names in .claude-plugin/marketplace.json and plugin.json: the same as on GitHub, so connecting takes over an
// installation made from there instead of adding a second one.
const QString kPlugin = QStringLiteral("flip-studio@flipstudio-plugins");
const QString kConnectedKey = QStringLiteral("mcp/claudeConnected");

bool isPackaged()
{
#ifdef Q_OS_WIN
    UINT32 length = 0;
    return GetCurrentPackageFullName(&length, nullptr) != APPMODEL_ERROR_NO_PACKAGE;
#else
    return false;
#endif
}

QString findClaude()
{
    const QString home = QDir::homePath();
    QStringList places{home + QStringLiteral("/.local/bin"), home + QStringLiteral("/.claude/local")};
#ifdef Q_OS_WIN
    places << qEnvironmentVariable("APPDATA") + QStringLiteral("/npm");
    places << qEnvironmentVariable("LOCALAPPDATA") + QStringLiteral("/Microsoft/WinGet/Links");
#else
    places << QStringLiteral("/opt/homebrew/bin") << QStringLiteral("/usr/local/bin");
#endif
    const QString onPath = QStandardPaths::findExecutable(QStringLiteral("claude"));
    return onPath.isEmpty() ? QStandardPaths::findExecutable(QStringLiteral("claude"), places) : onPath;
}

QByteArray readAll(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

bool writeIfChanged(const QString &path, const QByteArray &data)
{
    if (QFileInfo(path).isFile() && readAll(path) == data)
        return true;
    QSaveFile file(path);
    return QDir().mkpath(QFileInfo(path).absolutePath()) && file.open(QIODevice::WriteOnly)
           && file.write(data) == data.size() && file.commit();
}

} // namespace

ClaudeConnector::ClaudeConnector(McpController *mcp)
    : QObject(mcp)
    , m_mcp(mcp)
    , m_connected(QSettings().value(kConnectedKey, false).toBool())
{
}

bool ClaudeConnector::allGood() const
{
    for (const QVariant &row : m_checks) {
        if (!row.toMap().value(QStringLiteral("ok")).toBool())
            return false;
    }
    return !m_checks.isEmpty();
}

void ClaudeConnector::look()
{
    if (m_busy)
        return;
    m_program = findClaude();
    emit changed();
}

void ClaudeConnector::lookForMusic()
{
    auto *network = new QNetworkAccessManager(this);
    network->setProxy(QNetworkProxy::NoProxy);
    QNetworkRequest request(QUrl(QStringLiteral("http://127.0.0.1:8188/object_info/CheckpointLoaderSimple")));
    request.setTransferTimeout(5000);
    QNetworkReply *reply = network->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, network, reply]() {
        const bool ready = reply->error() == QNetworkReply::NoError && reply->readAll().toLower().contains("ace_music");
        network->deleteLater();
        if (ready == m_musicReady)
            return;
        m_musicReady = ready;
        emit changed();
    });
}

QString ClaudeConnector::folder()
{
    // Not AppData: a Store copy's AppData is private to it, and Claude has to read this.
    return QDir::homePath() + QStringLiteral("/.flip-studio/claude");
}

QString ClaudeConnector::command()
{
#ifdef Q_OS_WIN
    // The folder of a Store copy changes with every update; its alias does not.
    if (isPackaged()) {
        const QString alias = qEnvironmentVariable("LOCALAPPDATA") + QStringLiteral("/Microsoft/WindowsApps/flipstudio.exe");
        return QDir::fromNativeSeparators(alias);
    }
#endif
    return QCoreApplication::applicationFilePath();
}

QString ClaudeConnector::writeFolder(const QString &source, const QString &target, const QString &command)
{
    if (source.isEmpty())
        return tr("The plugin folder is missing from this installation");
    const QString plugin = target + QStringLiteral("/plugin/flip-studio");
    QSet<QString> kept;
    bool ok = true;
    const QDir from(source);
    QDirIterator it(source, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString relative = from.relativeFilePath(it.next());
        kept.insert(relative);
        if (relative != QLatin1String(".mcp.json"))
            ok = writeIfChanged(plugin + QLatin1Char('/') + relative, readAll(it.filePath())) && ok;
    }
    const auto text = [](const QJsonObject &object) { return QJsonDocument(object).toJson(QJsonDocument::Indented); };
    const QJsonObject server{{QStringLiteral("command"), command},
                             {QStringLiteral("args"), QJsonArray{QStringLiteral("--mcp-stdio"), QStringLiteral("--no-prompts")}}};
    kept.insert(QStringLiteral(".mcp.json"));
    ok = writeIfChanged(plugin + QStringLiteral("/.mcp.json"),
                        text({{QStringLiteral("mcpServers"), QJsonObject{{QStringLiteral("flip"), server}}}})) && ok;
    const QJsonObject entry{{QStringLiteral("name"), QStringLiteral("flip-studio")},
                            {QStringLiteral("source"), QStringLiteral("./plugin/flip-studio")},
                            {QStringLiteral("description"), QStringLiteral("Flip Studio")}};
    ok = writeIfChanged(target + QStringLiteral("/.claude-plugin/marketplace.json"),
                        text({{QStringLiteral("name"), QStringLiteral("flipstudio-plugins")},
                              {QStringLiteral("description"), QStringLiteral("Flip Studio")},
                              {QStringLiteral("owner"), QJsonObject{{QStringLiteral("name"), QStringLiteral("Flip Studio")},
                                                                    {QStringLiteral("url"), QStringLiteral("https://getflipstudio.com")}}},
                              {QStringLiteral("plugins"), QJsonArray{entry}}})) && ok;
    if (!ok)
        return tr("Could not write in %1").arg(QDir::toNativeSeparators(target));
    // A guide that no longer ships would stay in Claude's menu.
    const QDir to(plugin);
    QStringList old;
    QDirIterator written(plugin, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
    while (written.hasNext()) {
        const QString path = written.next();
        if (!kept.contains(to.relativeFilePath(path)))
            old.append(path);
    }
    for (const QString &path : old)
        QFile::remove(path);
    return {};
}

void ClaudeConnector::refreshFolder()
{
    if (m_connected)
        writeFolder(drift::mcp::pluginDir(), folder(), command());
}

void ClaudeConnector::check(const QString &text, bool ok, const QString &detail)
{
    m_checks.append(QVariantMap{{QStringLiteral("text"), text}, {QStringLiteral("ok"), ok}, {QStringLiteral("detail"), detail}});
    emit changed();
}

void ClaudeConnector::finish()
{
    m_busy = false;
    emit changed();
}

void ClaudeConnector::run(const QStringList &args, Done done)
{
    auto *process = new QProcess(this);
    process->setProcessChannelMode(QProcess::MergedChannels);
    process->setWorkingDirectory(QDir::homePath());
    process->setStandardInputFile(QProcess::nullDevice());
#ifdef Q_OS_WIN
    process->setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *a) { a->flags |= CREATE_NO_WINDOW; });
#endif
    auto answered = std::make_shared<bool>(false);
    const auto answer = [process, answered, done](bool ok) {
        if (*answered)
            return;
        *answered = true;
        const QString output = QString::fromUtf8(process->readAll()).trimmed();
        process->deleteLater();
        done(ok, output);
    };
    connect(process, &QProcess::finished, this,
            [answer](int code, QProcess::ExitStatus status) { answer(status == QProcess::NormalExit && code == 0); });
    connect(process, &QProcess::errorOccurred, this, [answer](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart)
            answer(false);
    });
    QTimer::singleShot(90000, process, [process]() { process->kill(); });
    process->start(m_program, args);
}

void ClaudeConnector::connectNow()
{
    if (m_busy)
        return;
    m_program = findClaude();
    m_checks.clear();
    if (m_program.isEmpty()) {
        emit changed();
        return;
    }
    m_busy = true;
    emit changed();
    // Asked for by pressing the button that says so: from now on Claude can open and use this editor.
    m_mcp->setEnabled(true);
    m_mcp->setStartOnLaunch(m_mcp->running());
    if (!m_mcp->running()) {
        check(tr("Agent access"), false, m_mcp->error());
        finish();
        return;
    }
    const QString problem = writeFolder(drift::mcp::pluginDir(), folder(), command());
    if (!problem.isEmpty()) {
        check(tr("The Flip Studio plugin"), false, problem);
        finish();
        return;
    }
    run({QStringLiteral("plugin"), QStringLiteral("marketplace"), QStringLiteral("add"), folder()}, [this](bool ok, const QString &said) {
        if (!ok) {
            check(tr("The Flip Studio plugin"), false, said.right(300));
            finish();
            return;
        }
        run({QStringLiteral("plugin"), QStringLiteral("install"), kPlugin}, [this](bool installed, const QString &answer) {
            if (!installed) {
                check(tr("The Flip Studio plugin"), false, answer.right(300));
                finish();
                return;
            }
            m_connected = true;
            QSettings().setValue(kConnectedKey, true);
            m_busy = false;
            test();
        });
    });
}

void ClaudeConnector::test()
{
    if (m_busy)
        return;
    m_program = findClaude();
    m_checks.clear();
    m_busy = true;
    m_mcp->resumeAgent();
    check(tr("Agent access"), m_mcp->running(), m_mcp->running() ? QString() : tr("It is off: turn it on below."));
    if (m_program.isEmpty()) {
        check(tr("Claude Code"), false, tr("It is not installed on this computer."));
        testProgram();
        return;
    }
    run({QStringLiteral("plugin"), QStringLiteral("list"), QStringLiteral("--json")}, [this](bool ok, const QString &said) {
        bool there = false;
        bool on = false;
        const QJsonArray plugins = QJsonDocument::fromJson(said.mid(qMax(0, int(said.indexOf(QLatin1Char('['))))).toUtf8()).array();
        for (const QJsonValue &v : plugins) {
            const QJsonObject plugin = v.toObject();
            if (!plugin.value(QStringLiteral("id")).toString().startsWith(QLatin1String("flip-studio@")))
                continue;
            there = true;
            on = on || plugin.value(QStringLiteral("enabled")).toBool();
        }
        check(tr("The Flip Studio plugin"), ok && on,
              !ok    ? said.right(300)
              : on   ? QString()
              : there ? tr("It is switched off in Claude: press Connect again.")
                      : tr("Claude does not have it: press Connect."));
        testProgram();
    });
}

// The very program Claude will start, asked for something small.
void ClaudeConnector::testProgram()
{
    auto *process = new QProcess(this);
#ifdef Q_OS_WIN
    process->setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *a) { a->flags |= CREATE_NO_WINDOW; });
#endif
    auto over = std::make_shared<bool>(false);
    auto heard = std::make_shared<QByteArray>();
    const auto end = [this, process, over](bool ok, const QString &detail) {
        if (*over)
            return;
        *over = true;
        process->closeWriteChannel();
        QTimer::singleShot(2000, process, [process]() { process->kill(); });
        connect(process, &QProcess::finished, process, &QObject::deleteLater);
        if (process->state() == QProcess::NotRunning)
            process->deleteLater();
        check(tr("Claude and Flip Studio talk to each other"), ok, detail);
        finish();
    };
    connect(process, &QProcess::readyReadStandardOutput, this, [process, heard, end]() {
        *heard += process->readAllStandardOutput();
        for (const QByteArray &line : heard->split('\n')) {
            const QJsonObject reply = QJsonDocument::fromJson(line).object();
            if (reply.value(QStringLiteral("id")).toInt() == 2) {
                const QJsonObject result = reply.value(QStringLiteral("result")).toObject();
                const bool ok = !result.isEmpty() && !result.value(QStringLiteral("isError")).toBool();
                end(ok, ok ? QString() : QString::fromUtf8(line.left(300)));
                return;
            }
        }
    });
    connect(process, &QProcess::errorOccurred, this, [process, end](QProcess::ProcessError) { end(false, process->errorString()); });
    connect(process, &QProcess::finished, this, [end]() { end(false, tr("It closed without answering.")); });
    QTimer::singleShot(20000, process, [end]() { end(false, tr("It did not answer in time.")); });
    if (!m_mcp->running()) {
        end(false, tr("Agent access is off."));
        return;
    }
    process->start(command(), {QStringLiteral("--mcp-stdio")});
    process->write("{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"initialize\",\"params\":{\"protocolVersion\":\"2025-03-26\","
                   "\"capabilities\":{},\"clientInfo\":{\"name\":\"flip-studio-check\",\"version\":\"1\"}}}\n"
                   "{\"jsonrpc\":\"2.0\",\"id\":2,\"method\":\"tools/call\",\"params\":{\"name\":\"catalog\",\"arguments\":{\"brief\":true}}}\n");
}

void ClaudeConnector::disconnectNow()
{
    if (m_busy)
        return;
    m_program = findClaude();
    m_checks.clear();
    m_connected = false;
    QSettings().remove(kConnectedKey);
    m_mcp->setEnabled(false);
    if (m_program.isEmpty()) {
        emit changed();
        return;
    }
    m_busy = true;
    emit changed();
    run({QStringLiteral("plugin"), QStringLiteral("uninstall"), kPlugin}, [this](bool, const QString &) { finish(); });
}

bool ClaudeConnector::canOpen() const
{
#ifdef Q_OS_WIN
    return QSettings(QStringLiteral("HKEY_CLASSES_ROOT\\claude-cli"), QSettings::NativeFormat).contains(QStringLiteral("URL Protocol"));
#else
    return false;
#endif
}

bool ClaudeConnector::send(const QString &request)
{
    if (QClipboard *clip = QGuiApplication::clipboard())
        clip->setText(request);
    // Long addresses are cut on the way; the text is in the clipboard anyway.
    if (!canOpen() || request.size() > 1500)
        return false;
    return QDesktopServices::openUrl(QUrl(QStringLiteral("claude-cli://open?q=") + QString::fromLatin1(QUrl::toPercentEncoding(request)), QUrl::StrictMode));
}
