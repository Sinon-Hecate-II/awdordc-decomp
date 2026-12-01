/* Split from ov007_02213150.c; original range 0x02213554–0x02213CF4. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "ov007_map_editor.h"
#include "sound.h"
static inline void SyncSprite13554(s32 p) {
s32 GetUnitSpriteWidth(s32);s32 GetUnitSpriteHeight(s32);
void SpriteCellListSetCellRect(s32,s32,s32,s32,s32,s32);
s16 y,x;s32 w;
if((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)){
y=M2C_FIELD(p,s16*,0x52);x=M2C_FIELD(p,s16*,0x50);w=GetUnitSpriteWidth(p);
SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
}
}

/* Refreshes 8 sprites for the current mode, then runs mode post-processing. */
void MapEditor_SlideInButtonSprites(void);

/* Slide out every visible button sprite of the map editor's palette panel. */
void MapEditor_SlideOutButtonSprites(void);

/* Switch the map editor between its terrain and unit palette pages (the keyboard
 * shortcut): the page toggles, the tool resets to the paint tool, the editor's
 * graphics refresh and the tab-change sound plays. */
void MapEditor_TogglePage(void);

/* Spawn the scripted sprite that holds the map view while toggling the palette page. */
void MapEditor_ShowPageToggleSprite(void);

/* Whether the map open in the editor is a custom map rather than a campaign
 * map: its map id has no valid campaign map record. */
u8 MapEditor_IsCustomMap(void);

/* Number of palette pages the map editor switches between: terrain and units. */
s32 MapEditor_GetPageCount(void);

/* Tail-call thunk: spawn the map-start sprite (MapStart_SpawnSprite) from the map
 * editor's action table. */
void MapStart_SpawnSpriteEntry(void);

// Tail-call entry thunk: rebuilds the map editor screen after a map reload.
void MapEditor_ReloadMapEntry(void);

/* Confirm the map editor's map-fill menu: paint every cell from the preset the
 * fill dialog was opened with (stored at +0x5C by MapEditor_OpenFillDialog), refresh
 * the map view and the editor, fit the preview to the new map, mark the map as
 * edited and play the fill sound. */
void MapEditor_ApplyFillPreset(void *dialog);

/* Open the map editor's fill dialog: show its prompt text and record the terrain
 * preset that confirming the dialog fills the map with. */
void MapEditor_OpenFillDialog(s32 messageId, s32 preset);

/* Ask to fill the whole map with sea: show the sea prompt and arm the fill dialog
 * with the sea preset. */
void MapEditor_FillWithSea(void);

/* Ask to fill the whole map with plain ground: show the plain prompt and arm
 * the fill dialog with the plain terrain preset. */
void MapEditor_FillWithPlain(void);

/* Ask to fill the whole map with woods: show the woods prompt and arm the fill
 * dialog with the woods terrain preset. */
void MapEditor_FillWithWoods(void);

/* Ask to fill the whole map with mountains: show the mountain prompt and arm
 * the fill dialog with the mountain terrain preset. */
void MapEditor_FillWithMountain(void);

/* Ask to empty the map: show the clear prompt and arm the fill dialog with the
 * clear preset (-1, which makes FillMapTerrain blank every cell). */
void MapEditor_ClearMap(void);

/* Close the map editor's fill menu: restore the parent (carried-unit) menu at
 * `selection` and drop the map menu's sprites. */
void CloseMapEditorFillMenu(M2C_UNK menu, s32 selection);

/* Opens the map editor's map-fill menu: saves the carried-unit menu, hides the
   map's menu sprites and the editor's sprite layer and refreshes the map view,
   then builds the menu from the fill-preset entries at its saved selection. */
void OpenMapEditorFillMenu(void);

/* Apply the map size chosen in the map-size panel (request->38 width,
 * request->3C height): rebuild the editor map, refresh both views, center the
 * map view on the new map and update the view's zoom colours. */
void MapEditor_ApplyMapSize(void *request);

/* Start a deferred map resize to width x height: create the resize sprite and
 * store the requested size in it.  The sprite's script holds the map view,
 * applies the new size and releases the view over its animation steps. */
void MapEditor_StartMapResize(s32 width, s32 height);

#pragma push
#pragma opt_propagation off
void func_ov007_02213554(void *arg0) {
    M2C_UNK SetFileDirectory(M2C_UNK);
    void *GetLocalizedFileName(M2C_UNK);
    void OpenNarcArchive(M2C_UNK);
    void LoadNarcFileDecompressed(M2C_UNK, M2C_UNK);
    void CloseNarcArchive(void);
    void LoadFileToSpriteBuffer(M2C_UNK, M2C_UNK, M2C_UNK);
    void *CreateFrameBorderSprite(M2C_UNK);
    void LoadFrameBorderSpriteDefaultPattern(void*);
    M2C_UNK LoadSpriteResource(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void *CreateUnitSprite(M2C_UNK);
    void InitUnitSprite(M2C_UNK, u8, u16, u8, u8);
    void Set3DSpriteSlideTargetAndStart(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GetUnitSpriteWidth(M2C_UNK);
    M2C_UNK GetUnitSpriteHeight(M2C_UNK);
    void SpriteCellListSetCellRect(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void CreateUnitSpriteButtonTask(M2C_UNK, M2C_UNK);
    void Show3DSpriteSlide(M2C_UNK);
    extern M2C_UNK data_ov007_0221fdb0, data_ov007_0221fdbc, data_ov007_0221fdcc, data_ov007_0221fdd8, data_ov007_0221fde4;
    extern void *gCur3DSpriteEngine;
    extern void **gCurrentMap;

    void *r4 = arg0;
    u16 tile;
    s16 y,x;
    s32 w, p;

    SetFileDirectory(&data_ov007_0221fdb0);
    M2C_FIELD(*(void **) gCur3DSpriteEngine, u16 *, 0x3A) = 0;
    M2C_FIELD(*(void **) gCur3DSpriteEngine, u16 *, 0x42) = 0;
    OpenNarcArchive(GetLocalizedFileName(&data_ov007_0221fdbc));
    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov007_0221fdcc), M2C_FIELD(gCur3DSpriteEngine, void **, 0x10));
    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov007_0221fdd8), M2C_FIELD(gCur3DSpriteEngine, void **, 0x24));
    CloseNarcArchive();
    LoadFileToSpriteBuffer(&data_ov007_0221fde4, 0, 0x20);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    M2C_FIELD(r4, s32 *, 0x34) = M2C_FIELD(*gCurrentMap, u16 *, 0x5144);
    M2C_FIELD(r4, s32 *, 0x38) = M2C_FIELD(*gCurrentMap, u16 *, 0x5146);
    M2C_FIELD(r4, s32 *, 0x3C) = 0;
    LoadFrameBorderSpriteDefaultPattern(CreateFrameBorderSprite(r4));
    {void *engine=gCur3DSpriteEngine;LoadSpriteResource(1, 0, 3, M2C_FIELD(engine,s32*,0x1C)+0x6B80);}
    {void *engine=gCur3DSpriteEngine;LoadSpriteResource(1, 2, 0, M2C_FIELD(engine,s32*,0x30)+0x360);}
    tile=0x39c;{void *engine=gCur3DSpriteEngine;LoadSpriteResource(0, 2, 0x47, M2C_FIELD(engine,s32*,0x30)+0x260);}
M2C_FIELD(r4,void**,64)=CreateUnitSprite(r4);InitUnitSprite(M2C_FIELD(r4,void**,64),8,tile,3,0);{s32 p=M2C_FIELD(r4,s32*,64);Set3DSpriteSlideTargetAndStart(p,88,80,88,80);if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }M2C_FIELD(p,s16*,0x34)=88;M2C_FIELD(p,s16*,0x36)=80;if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }}CreateUnitSpriteButtonTask(M2C_FIELD(r4,s32*,64),0);tile=(u16)(tile+8);M2C_FIELD(r4,void**,68)=CreateUnitSprite(r4);InitUnitSprite(M2C_FIELD(r4,void**,68),9,tile,3,0);{s32 p=M2C_FIELD(r4,s32*,68);Set3DSpriteSlideTargetAndStart(p,88,112,88,112);if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }M2C_FIELD(p,s16*,0x34)=88;M2C_FIELD(p,s16*,0x36)=112;if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }}CreateUnitSpriteButtonTask(M2C_FIELD(r4,s32*,68),0);tile=(u16)(tile+8);M2C_FIELD(r4,void**,72)=CreateUnitSprite(r4);InitUnitSprite(M2C_FIELD(r4,void**,72),8,tile,3,0);{s32 p=M2C_FIELD(r4,s32*,72);Set3DSpriteSlideTargetAndStart(p,136,80,136,80);if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }M2C_FIELD(p,s16*,0x34)=136;M2C_FIELD(p,s16*,0x36)=80;if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }}CreateUnitSpriteButtonTask(M2C_FIELD(r4,s32*,72),0);tile=(u16)(tile+8);M2C_FIELD(r4,void**,76)=CreateUnitSprite(r4);InitUnitSprite(M2C_FIELD(r4,void**,76),9,tile,3,0);{s32 p=M2C_FIELD(r4,s32*,76);Set3DSpriteSlideTargetAndStart(p,136,112,136,112);if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }M2C_FIELD(p,s16*,0x34)=136;M2C_FIELD(p,s16*,0x36)=112;if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }}CreateUnitSpriteButtonTask(M2C_FIELD(r4,s32*,76),0);tile=(u16)(tile+8);{p=(s32)CreateUnitSprite(r4);InitUnitSprite(p,0,tile,3,0);Set3DSpriteSlideTargetAndStart(p,192,160,256,160);if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }CreateUnitSpriteButtonTask(p,1);Show3DSpriteSlide(p);}{p=(s32)CreateUnitSprite(r4);InitUnitSprite(p,2,(u16)(tile+16),3,0);Set3DSpriteSlideTargetAndStart(p,224,160,256,160);if ((u8)(M2C_FIELD(M2C_FIELD(p,void**,0x64),u8*,0x12)!=0)) {
        y = M2C_FIELD(p,s16*,0x52);
        x = M2C_FIELD(p,s16*,0x50);
        w = GetUnitSpriteWidth(p);
        SpriteCellListSetCellRect(M2C_FIELD(p,s32*,0x64),1,x,y,(u16)w,(u16)GetUnitSpriteHeight(p));
    }CreateUnitSpriteButtonTask(p,2);Show3DSpriteSlide(p);}}
#pragma pop
/* Clear sprite layer 1 of the current 3D sprite engine and mark that layer dirty
 * so the engine re-uploads its tiles. */
void MapEditor_ClearSpriteLayer1(void);

/* Configures the 3D sprite engine for the requested unit selection mode (arg0->0x3c, 0 or 1), then draws a tile-selection panel sprite via DrawTextSprite. */
void func_ov007_02213d1c(void *obj);

