#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

namespace drift::mcp {

// The how-to guides of plugin/flip-studio, shipped beside the program (0.39), so an assistant works as well without
// the plugin: as MCP prompts (the client's own menu) and through how_to.
QString pluginDir(); // empty when the folder is missing
QJsonArray guidePrompts();
QJsonObject guidePrompt(const QString &name, const QJsonObject &arguments); // empty: no such guide
QJsonObject howTo(const QString &topic);

} // namespace drift::mcp
