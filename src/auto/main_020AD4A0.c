/* 37 functions from 0x020AC7DC to 0x020AD78C (main), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"

s32 *RecordsMenu_GetRecord(s32);

/* Plays a display transition on the screen that is not the active one: unless the
 * transition is instant (length 0, which applies the mode at once), create its
 * sprite on `layer` there, animating `mode` for `length` frames. */

/* Starts the screen-change transition on the screen the active 3D-sprite engine
 * draws to: a transition object slides the screen sideways (mode 0/1) or splits
 * it (mode 2) over `duration` frames.  A zero duration applies the mode at once
 * instead, and nothing is created when the screen is already set up for the
 * other kind of transition. */

/* Creates a screen-change transition sprite on the screen that is not active,
 * attached as a child of `parent`: the parent's child count is incremented so it
 * is not updated and outlives the transition (the transition's destructor
 * releases it again).  A zero length applies the mode at once instead, and
 * nothing is created when the screen is already set up for the other kind of
 * transition. */

/* Starts a screen fade attached to a parent sprite (it counts as one of the
 * parent's children, so the parent waits for it): on the screen the active
 * 3D-sprite engine does NOT draw to, fades `mode` over `duration` frames.  A zero
 * duration applies the mode at once instead, and nothing is created when the
 * screen is already set up for a fade. */

/* Starts a screen transition on the main screen, the sub screen, both screens
 * or whichever screen is active: switches gCur3DSpriteEngine to each engine in
 * turn and creates the transition sprite on the selected ones, then puts the
 * previous engine back. */

/* Starts a screen fade on the main screen, the sub screen, both screens or
 * whichever screen is active: switches gCur3DSpriteEngine to each engine in
 * turn and creates the fade on the selected ones, then puts the previous engine
 * back. */

/* Creates a screen transition on the main screen, the sub screen, both screens
 * or whichever screen is active, each one attached as a child of `parent`
 * (unlike CreateScreenTransitions, the transition follows that sprite): switches
 * gCur3DSpriteEngine to each engine in turn and creates the transition sprite on
 * the selected ones, then puts the previous engine back. */

/* Starts a screen fade on the main screen, the sub screen, both screens or
 * whichever screen is active, each one attached as a child of `parent` (unlike
 * StartScreenFades, the fade follows that sprite): switches gCur3DSpriteEngine to
 * each engine in turn and creates the fade on the selected ones, then puts the
 * previous engine back. */

/* Build the localized "...<base>.cg" graphics file name of map background
 * `background`: copy the background's base name, append the ".cg" extension and
 * localize the result into the shared buffer. */
void BuildMapBackgroundCgName(s32 background) {
 M2C_UNK StringCopy(M2C_UNK *, s32);
 M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
 M2C_UNK LocalizeMapBackgroundFileName(s32, M2C_UNK *);
 extern s32 gMapBackgroundNames[];
 extern M2C_UNK gCgFileExtension, gMapBackgroundCgName;
 StringCopy(&gMapBackgroundCgName, gMapBackgroundNames[background]);
 StringAppend(&gMapBackgroundCgName, &gCgFileExtension);
 LocalizeMapBackgroundFileName(background, &gMapBackgroundCgName);
}

/* Build map background `background`'s .sc file name: start from the background's
 * base name, append the ".sc" extension, then replace it with the localized name
 * for the two special backgrounds that have one. */
void BuildMapBackgroundScName(s32 background) {
 M2C_UNK StringCopy(M2C_UNK *, s32);
 M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
 M2C_UNK LocalizeMapBackgroundFileName(s32, M2C_UNK *);
 extern s32 gMapBackgroundNames[];
 extern M2C_UNK gScFileExtension, gMapBackgroundScName;
 StringCopy(&gMapBackgroundScName, gMapBackgroundNames[background]);
 StringAppend(&gMapBackgroundScName, &gScFileExtension);
 LocalizeMapBackgroundFileName(background, &gMapBackgroundScName);
}

/* Build map background `background`'s .cl file name: start from the background's
 * base name, append the ".cl" extension, then replace it with the localized name
 * for the two special backgrounds that have one. */
void BuildMapBackgroundClName(s32 background) {
 M2C_UNK StringCopy(M2C_UNK *, s32);
 M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
 M2C_UNK LocalizeMapBackgroundFileName(s32, M2C_UNK *);
 extern s32 gMapBackgroundNames[];
 extern M2C_UNK gClFileExtension, gMapBackgroundClName;
 StringCopy(&gMapBackgroundClName, gMapBackgroundNames[background]);
 StringAppend(&gMapBackgroundClName, &gClFileExtension);
 LocalizeMapBackgroundFileName(background, &gMapBackgroundClName);
}

/* Translate a text script's sound index into the sound-effect id that
 * PlaySoundEffect plays (the script's sound table holds 8 ids). */
s32 GetScriptSoundId(s32 soundIndex) {
    extern s32 gScriptSoundIds[];
    return gScriptSoundIds[soundIndex];
}

/* Return the records screen's music-list entry at `index` (see RecordTrack); the
 * callers read its trackId at +0, colour at +4 and length at +8. */
s32 *RecordsMenu_GetRecord(s32 index) {
    extern RecordTrack gRecordTracks[];
    return (s32 *) &gRecordTracks[index];
}
