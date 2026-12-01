#include "common.h"
#include "ds3dsprite.h"
s32 *RecordsMenu_GetRecord(s32);

/* Translate a text script's sound index into the sound-effect id that
 * PlaySoundEffect plays (the script's sound table holds 8 ids). */
s32 GetScriptSoundId(s32 soundIndex) {
    extern s32 gScriptSoundIds[];
    return gScriptSoundIds[soundIndex];
}
