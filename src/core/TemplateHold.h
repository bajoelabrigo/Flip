#pragma once

#include "core/Project.h"

namespace drift {

// A template that stays on screen before its exit (Clip::holdAtUs / holdUs).

// When the template starts to leave, in its nested timeline: the end of the last stretch in which nothing moves and
// its layers are up. A template without an exit gives its last frame; one that never rests, its quietest moment.
TimeUs templateExitUs(const QList<Track> &tracks);

// Whether anything in the nested timeline can be heard.
bool sequenceSounds(const Project &project, const QString &sequenceId);

// After the clip's source range changed from `oldSrcOut`: what is past the nested timeline (`cycleUs`) is the hold's
// when the clip is held, else another pass of the template.
void settleTemplateStretch(Clip &clip, TimeUs oldSrcOut, TimeUs cycleUs);

// Whether a video is playing in the nested timeline at the hold, so that runVideosThroughHold has work to do.
bool videoRunsThroughHold(const Project &project, const QList<Track> &tracks, const Clip &clip);
// The nested timeline as it is seen `elapsedUs` into the hold: the videos in it play on instead of freezing, as far
// as their file goes.
void runVideosThroughHold(const Project &project, QList<Track> &tracks, const Clip &clip, TimeUs elapsedUs);

// The nested timeline as it is heard, with the hold in it: what plays at that moment plays on as far as its file
// goes, and what comes later is heard that much later.
void openHoldForAudio(const Project &project, QList<Track> &tracks, const Clip &clip);

} // namespace drift
