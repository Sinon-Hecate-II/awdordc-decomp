/* Split from ov007_0221C534.c; original range 0x0221C534–0x0221C718. */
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
void MapEdit_UpdateObjectLabel(void *self);
#pragma opt_strength_reduction reset
/* Class-script action thunk: forward the object-name label in r0 to its
 * per-frame update. */
void MapEdit_UpdateObjectLabelEntry(void *label);

/* Show the map editor's softkey bar in the region the softkey button selected: store that
 * region's layout table in the editor list, then load its softkey_<region>.sc graphics into
 * the 3D sprite layer, refresh the bar and play the click. */
void ApplySoftKeyLayout(void *softKey);

/* Cursor input for the map editor's soft-key bar. Slots 100/101/102 are the
 * three keyboard layouts (US/EU/JP); up moves them to the row above (60..62),
 * down to the row below (0..2) and left/right cycle through the layouts
 * (wrapping 100 -> 106 and 102 -> 103). A applies the layout. Only the initial
 * press of a direction moves a layout slot (auto-repeat would skip past). */
void HandleSoftKeyCursorInput(u8 *selection);

/* Map editor callback: play the sound for a changed or chosen list entry. */
void MapEditor_PlaySelectSound(void);

/* Class-script action thunk: update the map-edit object label by forwarding the
 * label sprite to MapEdit_UpdateObjectLabel. */
void MapEdit_UpdateObjectLabelEntry2(void *label);

