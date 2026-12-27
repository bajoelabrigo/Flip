#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>

#include <functional>

class McpController;

// «Connect with Claude» (0.39): installs our plugin in the user's Claude Code from a folder this program writes, so
// there is nothing to type, no GitHub and no PATH. Everything goes through Claude's own `claude plugin` commands.
// Reached from QML as EditorState.mcp.claude.
class ClaudeConnector : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool found READ found NOTIFY changed)
    Q_PROPERTY(bool connected READ connected NOTIFY changed)
    Q_PROPERTY(bool musicReady READ musicReady NOTIFY changed) // music_generate would work
    Q_PROPERTY(bool busy READ busy NOTIFY changed)
    // What the last connect or test did: [{text, ok, detail}].
    Q_PROPERTY(QVariantList checks READ checks NOTIFY changed)
    Q_PROPERTY(bool allGood READ allGood NOTIFY changed)

public:
    explicit ClaudeConnector(McpController *mcp);

    bool found() const { return !m_program.isEmpty(); }
    bool connected() const { return m_connected; }
    bool musicReady() const { return m_musicReady; }
    Q_INVOKABLE void lookForMusic();
    bool busy() const { return m_busy; }
    QVariantList checks() const { return m_checks; }
    bool allGood() const;

    Q_INVOKABLE void look(); // is Claude Code on this computer
    Q_INVOKABLE void connectNow();
    Q_INVOKABLE void test();
    Q_INVOKABLE void disconnectNow();
    // Copies `request`, and opens Claude Code with it written when it can. False: only copied.
    Q_INVOKABLE bool send(const QString &request);
    Q_INVOKABLE bool canOpen() const;

    // Once per launch: an update or a moved portable changes the guides or where the program is.
    void refreshFolder();

    // Writes the marketplace `target` from the shipped plugin; empty, or what went wrong. Untouched files keep
    // their dates. (Static for the tests.)
    static QString writeFolder(const QString &source, const QString &target, const QString &command);
    static QString folder();
    static QString command(); // how another program starts this one

signals:
    void changed();

private:
    using Done = std::function<void(bool ok, const QString &output)>;
    void run(const QStringList &args, Done done);
    void check(const QString &text, bool ok, const QString &detail = {});
    void testProgram();
    void finish();

    McpController *m_mcp = nullptr;
    QString m_program;
    QVariantList m_checks;
    bool m_connected = false;
    bool m_busy = false;
    bool m_musicReady = false;
};
