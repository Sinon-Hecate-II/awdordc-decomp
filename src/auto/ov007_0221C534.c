/* 9 functions from 0x0221C534 to 0x0221D008 (ov007), found by ds-decomp. */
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
void func_ov007_0221c534(void) {
M2C_UNK SetMapViewPositionToTileCentered(u32,u32); M2C_UNK SetMapCursorTargetTile(s16,s16);
M2C_UNK RefreshMapView(); M2C_UNK RefreshMapEditor();
M2C_UNK MapEditor_SetMapModified(M2C_UNK); M2C_UNK MapEditor_FitPreviewToMap();
extern void **gCurrentMap;
M2C_UNK LoadMapById(M2C_UNK); M2C_UNK GetSlotForPlayerId(M2C_UNK);
M2C_UNK RemapUnitGroups(M2C_UNK,M2C_UNK,M2C_UNK,M2C_UNK);
M2C_UNK Map_ReassignPropertyOwners(M2C_UNK,M2C_UNK,M2C_UNK,M2C_UNK);
M2C_UNK ResetPlayerOrder();
s32 slot1,slot2,slot3,slot1b,slot2b,slot3b; u32 viewX,viewY; void *state;
LoadMapById(M2C_FIELD(*gCurrentMap,u16 *,0x5142));
slot1=GetSlotForPlayerId(1);slot2=GetSlotForPlayerId(2);slot3=GetSlotForPlayerId(3);
RemapUnitGroups(slot1,slot2,slot3,GetSlotForPlayerId(4));
slot1b=GetSlotForPlayerId(1);slot2b=GetSlotForPlayerId(2);slot3b=GetSlotForPlayerId(3);
Map_ReassignPropertyOwners(slot1b,slot2b,slot3b,GetSlotForPlayerId(4));
ResetPlayerOrder(); RefreshMapView(); RefreshMapEditor(); MapEditor_FitPreviewToMap();
state=*gCurrentMap;
viewX=(u32)M2C_FIELD(state,u16 *,0x5144)>>1;
viewY=(u32)M2C_FIELD(state,u16 *,0x5146)>>1;
SetMapCursorTargetTile((s16)viewX,(s16)viewY);SetMapViewPositionToTileCentered(viewX,viewY);MapEditor_SetMapModified(0);
}

/* Reload the map the editor shows: spawn the transition screen (class
 * gMapEditorReloadScreenClass) on the default sprite layer; its script holds the
 * map view, closes the map menu, waits out its message and then rebuilds the map
 * scene (MapEditor_InitMapScene) before releasing the hold. */
void MapEditor_ReloadMap(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapEditorReloadScreenClass;
    CreateSpriteFromClass(&gMapEditorReloadScreenClass, 7);
}

/* Prepare the map the editor opens on: a campaign map record is loaded with
 * its saved settings, its unit groups and its properties handed to the four
 * players; any other map starts out blank at the default 20x20 size. */
void MapEditor_LoadMapData(s32 mapId) {
    void MapSettings_Capture(s32);
    void MapSettings_Apply(s32);
    s32 GetMapRecordSettings(s32);
    s32 IsCampaignMapRecordValid(s32);
    s32 LoadMapById(s32);
    void ResizeMap(s32, s32);
    M2C_UNK RemapUnitGroups(s32, s32, s32, s32);
    M2C_UNK Map_ReassignPropertyOwners(s32, s32, s32, s32);
    M2C_UNK ResetPlayerOrder();
    s32 GetSlotForPlayerId(s32);
    s32 mapSettings;
    s32 slot1, slot2, slot3;

    if (IsCampaignMapRecordValid(mapId) == 0) {
        ResizeMap(0x14, 0x14);
        return;
    }
    mapSettings = GetMapRecordSettings(mapId);
    LoadMapById(mapId);
    MapSettings_Apply(mapSettings);
    MapSettings_Capture(0);
    slot1 = GetSlotForPlayerId(1);
    slot2 = GetSlotForPlayerId(2);
    slot3 = GetSlotForPlayerId(3);
    RemapUnitGroups(slot1, slot2, slot3, GetSlotForPlayerId(4));
    slot1 = GetSlotForPlayerId(1);
    slot2 = GetSlotForPlayerId(2);
    slot3 = GetSlotForPlayerId(3);
    Map_ReassignPropertyOwners(slot1, slot2, slot3, GetSlotForPlayerId(4));
    ResetPlayerOrder();
}

#pragma opt_strength_reduction off
void MapEdit_UpdateObjectLabel(void *self){
extern void *gKeyState;
extern void *gTouchState;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineMain;
extern void *g3DSpriteEngineSub;
extern u32 data_ov007_0222076c;
extern u32 data_ov007_02220ab8;
s32 GetFocusedSpriteSlotId(void);
void MI_CpuCopy32(const void*,void*,u32);
void Mb_StringCopy(void*,u32);
int IsLeadByte(void*);
int MeasureStringWidth(void*);
int RectContainsPoint(u16,u16,void*);
M2C_UNK SetTileRectPalette(s32,s32,s32,s32);
void *old,*state;u32 pressed; s16 rect[4];u32 copy[17];s32 screen,kind,index,i,width,oldIndex;u32 text,*table,*cursor;u8 ok;
pressed=M2C_FIELD(gKeyState,u16 *,6)&1;old=gCur3DSpriteEngine;state=M2C_FIELD(self,void * *,0x10);
for(screen=0;screen<2;screen++){
gCur3DSpriteEngine=screen==0?g3DSpriteEngineMain:g3DSpriteEngineSub;
if(M2C_FIELD(self,u8 *,2)==0&&gCur3DSpriteEngine!=g3DSpriteEngineMain)continue;
if(M2C_FIELD(self,u8 *,2)==1&&gCur3DSpriteEngine!=g3DSpriteEngineSub)continue;
if(M2C_FIELD(self,u8 *,2)==3&&gCur3DSpriteEngine!=old)continue;
if(!M2C_FIELD(self,u8 *,1))continue;
rect[0]=M2C_FIELD(self,s16 *,0x14);rect[1]=M2C_FIELD(self,s16 *,0x16);rect[2]=M2C_FIELD(self,s16 *,0x18);rect[3]=M2C_FIELD(self,s16 *,0x1a);
kind=M2C_FIELD(self,u8 *,0);if((s32)kind<0)kind=GetFocusedSpriteSlotId();
if(kind<0||kind>99)ok=1;else{
table=M2C_FIELD(state,u32 * *,0x34);text=table[kind];oldIndex=M2C_FIELD(state,s8 *,0x3c);
if(Mb_StringCompare(text,&data_ov007_0222076c)==0){index=FindTextIndex(state);if(index<0){ok=0;goto checked;}SetTextIndex(state,M2C_FIELD(state,s8 *,0x3c)-1);
table=M2C_FIELD(state,u32 * *,0x34);
if(Mb_StringCompare(gMapEditObjectList+M2C_FIELD(state,s8 *,0x3c),(void*)table[index+75])==0){SetTextIndex(state,oldIndex);ok=0;goto checked;}
text=table[index+75];}
else if(Mb_StringCompare(text,&data_ov007_02220ab8)==0){index=FindTextIndex(state);if(index<0){ok=0;goto checked;}SetTextIndex(state,M2C_FIELD(state,s8 *,0x3c)-1);
table=M2C_FIELD(state,u32 * *,0x34);
if(Mb_StringCompare(gMapEditObjectList+M2C_FIELD(state,s8 *,0x3c),(void*)table[index+150])==0){SetTextIndex(state,oldIndex);ok=0;goto checked;}
text=table[index+150];}
if(M2C_FIELD(state,s8 *,0x3c)>=16){SetTextIndex(state,oldIndex);ok=0;goto checked;}
MI_CpuCopy32(gMapEditObjectList,copy,0x44);
copy[M2C_FIELD(state,s8 *,0x3c)]=0;
Mb_StringCopy(copy+M2C_FIELD(state,s8 *,0x3c),text);
width=0;cursor=copy;
if(*cursor){do{if(!IsLeadByte(cursor)&&width)width++;width+=MeasureStringWidth(cursor);cursor++;}while(*cursor);}
width=(s16)width;SetTextIndex(state,oldIndex);ok=width<=64;
}
checked:
if(!ok){SetTileRectPalette((s32)((u8*)M2C_FIELD(gCur3DSpriteEngine,void * *,0x24)+(M2C_FIELD(self,s16 *,0x14)>>3)*2+(M2C_FIELD(self,s16 *,0x16) >>3)*64),(u16)(M2C_FIELD(self,s16 *,0x18)>>3),(u16)(M2C_FIELD(self,s16 *,0x1a)>>3),6);}else{
if((M2C_FIELD(gTouchState,u8 *,0x12)&&RectContainsPoint(M2C_FIELD(gTouchState,u16 *,0),M2C_FIELD(gTouchState,u16 *,2),rect))||(M2C_FIELD(self,u8 *,0)==GetFocusedSpriteSlotId()&&pressed)){SetTileRectPalette((s32)((u8*)M2C_FIELD(gCur3DSpriteEngine,void * *,0x24)+(M2C_FIELD(self,s16 *,0x14)>>3)*2+(M2C_FIELD(self,s16 *,0x16) >>3)*64),(u16)(M2C_FIELD(self,s16 *,0x18)>>3),(u16)(M2C_FIELD(self,s16 *,0x1a)>>3),7);}else{SetTileRectPalette((s32)((u8*)M2C_FIELD(gCur3DSpriteEngine,void * *,0x24)+(M2C_FIELD(self,s16 *,0x14)>>3)*2+(M2C_FIELD(self,s16 *,0x16) >>3)*64),(u16)(M2C_FIELD(self,s16 *,0x18)>>3),(u16)(M2C_FIELD(self,s16 *,0x1a)>>3),5);}
}
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
}
gCur3DSpriteEngine=old;
}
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

