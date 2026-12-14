#pragma once

#include <QJsonObject>
#include <QString>

class AppController;

namespace drift::mcp {

// The app's own voice (Chatterbox Multilingual, Audio > Voice) for agents (0.33.1): free and
// offline, unlike tts_generate's cloud voices. Ops: local_voice_status, list_local_voices,
// local_tts_generate, local_tts_place, local_tts_discard. `handled` is false for any other tool.
QJsonObject localVoiceOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled);

} // namespace drift::mcp
