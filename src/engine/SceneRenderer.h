#pragma once

#include <QByteArray>
#include <QHash>
#include <QImage>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QSize>
#include <QString>

#include <functional>

namespace drift {

// Draws a scene written as a JavaScript module (Three.js or plain canvas) frame by frame (0.38).
//
// The scene is code somebody else wrote, usually an AI, so it runs in the system's Edge or Chrome,
// inside that browser's own sandbox, and is shut in further:
//   - a throwaway browser profile: no cookies, history or accounts of the user;
//   - every connection, loopback included, goes to this renderer's own server acting as proxy, and
//     that server refuses anything that is not one of the scene's own files: no internet;
//   - a sandboxed, opaque origin with a strict content policy: no downloads, pop-ups or storage;
//   - only the files named in `assets` are served, and only of the listed media kinds;
//   - a time limit per frame, and the browser dies with the render (and with the app).
//
// Runs on a worker thread and blocks it. Nothing here touches the project.
struct SceneRequest
{
    QByteArray code;                // module whose default export builds the scene
    QJsonObject data;               // handed to the scene as `data`
    QHash<QString, QString> assets; // name the scene asks for -> absolute path
    QString kitDir;                 // folder with frame.html, vendor/, kit/, fonts/
    QSize size{1080, 1920};
    double fps = 30.0;
    double seconds = 0.0;           // 0: the scene's own duration
    double from = 0.0;              // starts here instead of at 0 (0.42): a stretch of the scene
    QList<double> times;            // non-empty: just these moments, not the whole scene
    int moments = 0;                // without times: this many, chosen from its events and its length (0.42)
    bool draft = false;             // the kit draws with few exposures (0.42)
    bool captions = true;           // handed to the scene as `captions`
    bool transparent = false;       // frames keep their alpha (0.41); handed over as `transparent`
    bool check = false;             // no frames: the page looks at its own scene and answers `report` (0.41)
    QJsonObject brand;              // {name, colors, font, tone, logo}: the user's brand, or empty
    QJsonObject voice;              // {duration, rate, levels, words}: what a character says, or empty
    QJsonObject track;              // {duration, rate, points: [[x, y, w, h, turn]...]}, parts of the picture: where a clip is (0.42)
    QList<double> inspect;          // check: also every text and named thing at these moments (0.42)
    double slice = -1.0;            // check: one column of the picture at every frame, side by side, instead (0.42)
    bool sliceRow = false;          // ... a row instead of a column
    QString partsDir;               // frames that took long are kept here, so that a stopped render goes on where it was (0.43)
    int partsAfterMs = 700;         // ... those that took at least this; the quick ones are drawn again
    int readyTimeoutMs = 60000;
    int frameTimeoutMs = 60000;
};

struct SceneResult
{
    bool ok = false;
    QString code;    // no_browser, bad_args, scene_error, timeout, cancelled, internal
    QString message;
    QStringList log; // what the scene wrote to the console, errors first
    double seconds = 0.0;
    int frames = 0;
    int reused = 0; // of those, the ones taken from partsDir
    QJsonArray events; // {t, what, until?, sound?, gain?, accent?}: moments the scene declares, for its sounds
    QByteArray sound; // the WAV file the scene made for itself (`audio`), or empty
    QJsonObject report; // SceneRequest::check: {seconds, texts, problems}, or {slice: a picture as a data address}
};

// onFrame gets frames in order; false stops the render (write error). onProgress: 0..1, false cancels.
SceneResult renderScene(const SceneRequest &request,
                        const std::function<bool(int index, double t, const QImage &frame)> &onFrame,
                        const std::function<bool(double)> &onProgress);

// Edge, then Chrome or Chromium; DRIFT_SCENE_BROWSER overrides. Empty when there is none.
QString sceneBrowserPath();
// The folder shipped beside the app (DRIFT_SCENE_KIT_DIR overrides). Empty when it is missing.
QString sceneKitDir();
// Empty when the name and the kind of file may be handed to a scene; otherwise why not.
QString sceneAssetProblem(const QString &name, const QString &path);

} // namespace drift
