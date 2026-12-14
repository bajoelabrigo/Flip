#include "mcp/McpUiRecorder.h"

#include "mcp/McpJson.h"

namespace drift::mcp {
namespace {

UiRecorderBackend &backend()
{
    static UiRecorderBackend instance;
    return instance;
}

QJsonObject noWindow()
{
    return err("no_window", QStringLiteral("UI recording needs the editor window (not available headless)"));
}

} // namespace

void setUiRecorderBackend(const UiRecorderBackend &b)
{
    backend() = b;
}

QJsonObject startUiRecording(const QJsonObject &args)
{
    return backend().start ? backend().start(args) : noWindow();
}

QJsonObject stopUiRecording()
{
    return backend().stop ? backend().stop() : noWindow();
}

QJsonObject uiRecordingStatus()
{
    if (backend().status)
        return backend().status();
    return ok({{QStringLiteral("recording"), false}, {QStringLiteral("available"), false}});
}

void noteUiRecordingOp(const QString &op)
{
    if (backend().note)
        backend().note(op);
}

} // namespace drift::mcp
