#pragma once

#include <QString>

namespace drift::mcp {

// Runtime session file written only while the in-process MCP server is listening.
// Contains port, url, token, and pid so `drift --mcp-stdio` can attach.
QString sessionFilePath();
bool writeSessionFile(quint16 port, const QString &token);
void removeSessionFile();
bool readSessionFile(quint16 *port, QString *token, QString *error);

// Left by `--mcp-stdio` when an assistant calls and nobody is listening (0.39): the open editor, or the one
// the bridge starts, takes it and asks the user. It grants nothing by itself. Older than a few minutes = gone.
QString accessRequestPath();
bool writeAccessRequest(const QString &client);
bool accessRequestPending();
// True once: removes the request and says who asked.
bool takeAccessRequest(QString *client);
// The user said no. The bridge waiting for them takes it (true once).
void writeAccessDenied();
bool takeAccessAnswer();
// Held by the editor from its first instant until it closes, so the bridge never opens a second window while the
// first one is still loading or busy.
void holdEditorLock();
bool editorIsOpen();

} // namespace drift::mcp
