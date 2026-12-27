#pragma once

#include <QJsonObject>
#include <QString>

class AppController;

namespace drift::mcp {

// Songs made on the user's own computer by the ComfyUI they have open (0.39), with the ACE Music V1 Flash model:
// music_status, music_generate. Only talks to 127.0.0.1. `handled` is false for any other tool.
QJsonObject musicOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled);

// The ComfyUI graph for one song (the tests read it).
QJsonObject musicGraph(const QString &checkpoint, const QString &style, const QString &lyrics, double seconds,
                       qint64 seed, bool canLower);

} // namespace drift::mcp
