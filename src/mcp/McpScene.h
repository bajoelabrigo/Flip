#pragma once

#include <QJsonObject>
#include <QString>

class AppController;

namespace drift::mcp {

// Videos drawn by code (0.38): the agent writes a Three.js or canvas scene and Flip renders it,
// shut in as SceneRenderer.h describes. Ops: scene_guide (how to write one, per style),
// preview_scene (a few moments as one picture) and render_scene (the video, a background job).
// `handled` is false for any other tool.
QJsonObject brandOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled);
QJsonObject sceneOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled);

} // namespace drift::mcp
