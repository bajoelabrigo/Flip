#pragma once

#include <QJsonObject>
#include <QString>

class AppController;

namespace drift::mcp {

class McpDispatcher;

// Editing ops built from the plain ones (0.35), so an edit by what is said, or the same change on many
// clips, is one call: find_words, fix_transcript, for_each_clip, add_music_bed, review_timeline and
// list_credits. `handled` is false for any other tool.
QJsonObject editingOp(McpDispatcher &dispatcher, AppController *controller, const QString &tool,
                      const QJsonObject &args, bool *handled);

// In McpReview.cpp.
QJsonObject reviewTimeline(AppController *controller, const QJsonObject &args);
QJsonObject listCredits(AppController *controller);

// The op an agent means by another common name ("get_keyframes" for list_keyframes), or `tool` itself.
QString canonicalOpName(const QString &tool);

// Moves arguments sent under another obvious name ("seconds" for `at`) to the one `schema` has, and turns
// at_words into `at`. An error when the words are not said, or said more than once; empty when fine.
QJsonObject settleArgs(AppController *controller, const QJsonObject &schema, QJsonObject &args);

// What follows insert_template({id}): start, length, texts and photos in one go. `clipId` is the new clip.
QJsonObject dressTemplate(McpDispatcher &dispatcher, AppController *controller, const QString &clipId,
                          const QJsonObject &args);

// template_info's texts in the order they are read: scene by scene, then top to bottom, left to right.
void orderTemplateTexts(QJsonObject &info);

// A slow push over a clip's whole length, keyed on its box: in (grows) or out (settles).
void addSlowZoom(AppController *controller, int track, int clip, bool in, double scale);

} // namespace drift::mcp
