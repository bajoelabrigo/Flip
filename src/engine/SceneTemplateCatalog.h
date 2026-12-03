#pragma once

#include "core/Time.h"

#include <QList>
#include <QPair>
#include <QRectF>
#include <QHash>
#include <QString>
#include <QStringList>

// Scene templates: a whole little edit (photo slots, titles, motion, music) that goes onto the
// timeline as one composition, as in CapCut's templates. Each package is a folder:
//
//   template.json   manifest (below)
//   project.json    the content, as a Flip project document (Project::toJson); asset paths are
//                   relative to the package folder
//   thumbnail.png   card picture; preview.mp4 optional
//   media/…         pictures, music and anything else the project refers to
//
// template.json: {id, displayName, names{<locale>: name}, category, order, width, height,
// durationSec, cutSec, artBox, slots, texts, premium, tags[]}. `slots` and `texts` are counts for the card; the
// slots themselves are the clips in project.json that carry a placeholderId.
struct SceneTemplateEntry
{
    QString id;
    QString displayName; // already in the UI language when the package names it
    QString category;
    int order = 0;
    int width = 1080;
    int height = 1920;
    drift::TimeUs durationUs = 0;
    // "cutSec" (0.32.2): for a transition template, the moment (from its start) when it covers the most of the frame,
    // where the cut between the two clips goes. -1 when the package does not say (sceneTemplateCutUs: the middle).
    drift::TimeUs cutUs = -1;
    // "artBox": [x, y, w, h] in template px (0.32.3): the part of the canvas its drawing (titles and logos too) really
    // takes over the whole piece, for a Stock VFX drawn in one shape clip as big as the canvas. Placed in a video of
    // another shape, that box is what is fitted (a lower third on the lower part, the rest at its size). Empty when
    // the package does not say.
    QRectF artBox;
    int slotCount = 0;
    int textCount = 0;
    bool premium = false;
    // "passThrough": true in template.json (0.32): placed as a Pass Through composite, so its adjustment layers
    // reach the video under it (Clip::passThrough).
    bool passThrough = false;
    // "slotFromTimeline": "<placeholderId>" (0.32.4): the slot is the user's own video (the YouTube page ones: the
    // video shrinks into the page and grows back). Placed over a video on the timeline, it takes that video from the
    // playhead on, silent, instead of a stand-in to fill and trim by hand.
    QString slotFromTimeline;
    // "user" for one saved from a composition in this app ("My templates"); empty for ours.
    QString origin;
    QStringList tags;
    // "sampleTexts" (0.32.3, Jorge: every user sees the sample texts in their own language): each sample text of the
    // package, as it is in project.json, and what it says in the UI language ("es_CO", then "es"). A title drawn
    // letter by letter is keyed by its word. Empty when the package has none for this language.
    QHash<QString, QString> localizedTexts;
    QString packageDir;
    QString projectPath;
    QString thumbnailPath;
    QString previewPath;
};

const QList<SceneTemplateEntry> &sceneTemplateCatalog();

// A liquid / VFX transition (category "transition", or Stock › VFX › Transitions' tag "vfx:transiciones"): drawn over
// transparent and placed on a cut, like a transition (0.32.2). The kits' "kit:transiciones" are whole scenes and are
// not (their category is "transiciones").
bool sceneTemplateIsTransition(const SceneTemplateEntry &entry);
// Whether it can be deleted (0.32.2): one installed from Stock or made here, i.e. inside userSceneTemplatesDir(); the
// ones bundled with the app cannot.
bool sceneTemplateDeletable(const SceneTemplateEntry &entry);
// Where the cut goes, from the template's start: cutSec, or half its length.
drift::TimeUs sceneTemplateCutUs(const SceneTemplateEntry &entry);
const SceneTemplateEntry *sceneTemplateForId(const QString &id);

// {id, label} in catalog order, for the category chips.
QList<QPair<QString, QString>> sceneTemplateCategories();
QString sceneTemplateCategoryLabel(const QString &categoryId);

void reloadSceneTemplateCatalog(const QStringList &packageRoots = {});
QStringList defaultSceneTemplateSearchPaths();

// Where templates got from Stock live: AppData/scene-templates. Searched before the bundled copies,
// so a newer version of a bundled template wins.
QString userSceneTemplatesDir();
// Unpacks a template package (.zip of the folder, at its root or inside one top folder) into
// userSceneTemplatesDir()/<id>, replacing an older copy, and reloads the catalog. Returns the
// template id, or empty with *error set.
QString installSceneTemplatePackage(const QString &zipPath, QString *error = nullptr);
