#pragma once

#include "core/Clip.h"

#include <QJsonObject>
#include <QRectF>
#include <QString>

class AppController;

namespace drift::mcp {

// Where the apps draw their own buttons, captions and headers over a vertical video (0.33).
// Margins in canvas pixels for the given canvas, scaled from 1080x1920 figures. They are
// approximate (reverse-engineered from the apps' current layouts) and kept on the generous side.
struct SafeMargins
{
    double top = 0, bottom = 0, left = 0, right = 0;
};

// "tiktok", "reels", "shorts" or "all" (the strictest of the three). Unknown names give "all".
SafeMargins safeMarginsFor(const QString &platform, int canvasWidth, int canvasHeight);
// The rectangle that stays clear for that platform.
QRectF safeRect(const SafeMargins &margins, int canvasWidth, int canvasHeight);

// check_safe_zones: the safe rect for the canvas plus every visible text, caption, sticker or
// picture whose drawn area leaves it, with which edges it crosses and when.
QJsonObject checkSafeZones(const AppController *controller, const QJsonObject &args);

// The area a clip draws at timeline time `at`, canvas px: the letters' ink for texts and captions, else
// its placed box. Empty when it draws nothing then.
QRectF clipInkRect(const Clip &clip, TimeUs at, int canvasWidth, int canvasHeight);

} // namespace drift::mcp
