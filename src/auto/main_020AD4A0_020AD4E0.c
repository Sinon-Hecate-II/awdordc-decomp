#include "common.h"
#include "ds3dsprite.h"
s32 *RecordsMenu_GetRecord(s32);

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
