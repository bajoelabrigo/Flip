#pragma once

#include <QJsonObject>
#include <QString>

#include <functional>

namespace drift::mcp {

// Records Flip's own editor window to an MP4 (0.33), for demo and promo videos made through the
// MCP. Only the window's pixels are taken (QQuickWindow::grabWindow), never the desktop, so
// nothing else on screen can end up in the video. Clicks and pointer moves on the window, and
// the MCP ops run while recording, are logged with their time so the edit can add an animated
// cursor, zooms and callouts afterwards. Needs the editor window: fails no_window when headless.

// start_ui_recording: {path?, fps=30, scale=1, max_seconds=120, cursor=false}.
QJsonObject startUiRecording(const QJsonObject &args);
// stop_ui_recording: finishes the file; {path, events_path, seconds, frames, w, h, events}.
QJsonObject stopUiRecording();
// ui_recording_status: {recording, seconds, frames, path}.
QJsonObject uiRecordingStatus();
// Logged into a running recording's events as {t, type:"op", op}; a no-op otherwise.
void noteUiRecordingOp(const QString &op);

// The functions above forward to a backend. The editor installs the real one (McpUiRecorder.cpp,
// which needs Qt Quick) with installUiRecorder(); without it (headless, tests) they answer no_window.
struct UiRecorderBackend
{
    std::function<QJsonObject(const QJsonObject &)> start;
    std::function<QJsonObject()> stop;
    std::function<QJsonObject()> status;
    std::function<void(const QString &)> note;
};
void setUiRecorderBackend(const UiRecorderBackend &backend);
// Defined in McpUiRecorder.cpp, which only the editor links.
void installUiRecorder();

} // namespace drift::mcp
