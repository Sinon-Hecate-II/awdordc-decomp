#include "common.h"
#include "ds3dsprite.h"
s32 *RecordsMenu_GetRecord(s32);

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
