/* Split from ov007_0221C534.c; original range 0x0221CD5C–0x0221D008. */
#include "common.h"
#include "sound.h"
#include "mapedit.h"

extern u32 gMapEditObjectList[];
int Mb_StringCompare(const void*,const void*);
static inline void SetTextIndex(void *p,s8 n) {
if(n<0 || n>=17)return;
if(n<17 && gMapEditObjectList[n]!=0) goto valid;
if(n<=0)return;
if(gMapEditObjectList[n-1]==0)return;
valid: M2C_FIELD(p,s8 *,0x3c)=n;
}
static inline int FindTextIndex(void *p) {
s32 result,i;u32 *needle;u32 *table;
if(M2C_FIELD(p,s8 *,0x3c)==0)return -1;
table=M2C_FIELD(p,u32 **,0x34);needle=gMapEditObjectList+(M2C_FIELD(p,s8 *,0x3c)-1);result=-1;
for(i=0;i<75;i++)if(Mb_StringCompare(needle,(void*)table[i])==0){result=i;break;}
return result;
}


/* Initialize the map scene: load map data, fill tile slots, and center the viewport. */
void func_ov007_0221c534(void);

/* Reload the map the editor shows: spawn the transition screen (class
 * gMapEditorReloadScreenClass) on the default sprite layer; its script holds the
 * map view, closes the map menu, waits out its message and then rebuilds the map
 * scene (MapEditor_InitMapScene) before releasing the hold. */
void MapEditor_ReloadMap(void);

/* Prepare the map the editor opens on: a campaign map record is loaded with
 * its saved settings, its unit groups and its properties handed to the four
 * players; any other map starts out blank at the default 20x20 size. */
void MapEditor_LoadMapData(s32 mapId);

#pragma opt_strength_reduction off
void MapEdit_UpdateObjectLabel(void *self);
#pragma opt_strength_reduction reset
/* Class-script action thunk: forward the object-name label in r0 to its
 * per-frame update. */
void MapEdit_UpdateObjectLabelEntry(void *label) {
    void MapEdit_UpdateObjectLabel(void *);
    MapEdit_UpdateObjectLabel(label);
}

/* Show the map editor's softkey bar in the region the softkey button selected: store that
 * region's layout table in the editor list, then load its softkey_<region>.sc graphics into
 * the 3D sprite layer, refresh the bar and play the click. */
void ApplySoftKeyLayout(void *softKey) {
M2C_UNK SetFileDirectory(M2C_UNK *);
M2C_UNK SetTileRectPalette(s32,s32,s32,s32);
M2C_UNK OpenNarcArchive();
M2C_UNK CloseNarcArchive();
M2C_UNK LoadNarcFileDecompressed(s32,s32);
s32 GetLocalizedFileNameDefault(M2C_UNK *);
M2C_UNK PlaySoundEffect(s32);
extern void *g3DSpriteEngineMain;
extern void *gCur3DSpriteEngine;
extern M2C_UNK gMapEditPath;
extern s32 gSoftKeyLayouts[];
extern M2C_UNK gSoftKeyNarcName;
extern M2C_UNK gSoftKeyEuFileName;
extern M2C_UNK gSoftKeyUsFileName;
extern M2C_UNK gSoftKeyJpFileName;
s32 mode;
void *list;
void *savedEngine;
s32 oldLayout;
mode=M2C_FIELD(softKey,u8 *,0);
list=M2C_FIELD(softKey,void **,0x10);
oldLayout=M2C_FIELD(list,s32 *,0x34);
if((s32)mode>=SOFTKEY_MODE_US && (s32)mode<SOFTKEY_MODE_JP+1) M2C_FIELD(list,s32 *,0x34)=gSoftKeyLayouts[mode-SOFTKEY_MODE_US];
if(oldLayout==M2C_FIELD(list,s32 *,0x34))return;
SetFileDirectory(&gMapEditPath);
savedEngine=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
GetLocalizedFileNameDefault(&gSoftKeyNarcName);
OpenNarcArchive();
switch(mode){
case SOFTKEY_MODE_JP:LoadNarcFileDecompressed(GetLocalizedFileNameDefault(&gSoftKeyJpFileName),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24));break;
case SOFTKEY_MODE_US:LoadNarcFileDecompressed(GetLocalizedFileNameDefault(&gSoftKeyUsFileName),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24));break;
case SOFTKEY_MODE_EU:LoadNarcFileDecompressed(GetLocalizedFileNameDefault(&gSoftKeyEuFileName),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24));break;
}
CloseNarcArchive();
SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24),32,24,5);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
gCur3DSpriteEngine=savedEngine;
PlaySoundEffect(0x10011);
}

/* Cursor input for the map editor's soft-key bar. Slots 100/101/102 are the
 * three keyboard layouts (US/EU/JP); up moves them to the row above (60..62),
 * down to the row below (0..2) and left/right cycle through the layouts
 * (wrapping 100 -> 106 and 102 -> 103). A applies the layout. Only the initial
 * press of a direction moves a layout slot (auto-repeat would skip past). */
void HandleSoftKeyCursorInput(u8 *selection) {
M2C_UNK FocusSpriteSlotById(u8);
extern void *gKeyState;
u16 repeat,pressed;
u8 slot,oldSlot;
oldSlot=*selection;
pressed=M2C_FIELD(gKeyState,u16 *,0);
slot=oldSlot;
repeat=M2C_FIELD(gKeyState,u16 *,2);
if(pressed&1){ApplySoftKeyLayout(selection);return;}
if(repeat&0x40){
switch(oldSlot){
case 100:if(repeat==pressed)slot=60;break;
case 101:if(repeat==pressed)slot=61;break;
case 102:if(repeat==pressed)slot=62;break;
}
if(slot>=100U){ if(slot>=103U){} else goto horizontal; }
}else if(repeat&0x80){
switch(oldSlot){
case 100:if(repeat==pressed)slot=0;break;
case 101:if(repeat==pressed)slot=1;break;
case 102:if(repeat==pressed)slot=2;break;
}
if(slot>=100U && slot<103U)goto horizontal;
}else{
horizontal:
if(repeat&0x20){
switch(slot){
case 101:case 102:slot--;break;
case 100:if(repeat==pressed)slot=106;break;
}
if(slot>=100U && slot<103U)goto done;
}else if(repeat&0x10){
switch(slot){
case 100:case 101:slot++;break;
case 102:slot=103;break;
}
}
}
done:
if(oldSlot==slot)return;
FocusSpriteSlotById(slot);
}

/* Map editor callback: play the sound for a changed or chosen list entry. */
void MapEditor_PlaySelectSound(void) {
    M2C_UNK PlaySoundEffect(s32);
    PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Class-script action thunk: update the map-edit object label by forwarding the
 * label sprite to MapEdit_UpdateObjectLabel. */
void MapEdit_UpdateObjectLabelEntry2(void *label) {
    void MapEdit_UpdateObjectLabel(void *);
    MapEdit_UpdateObjectLabel(label);
}

