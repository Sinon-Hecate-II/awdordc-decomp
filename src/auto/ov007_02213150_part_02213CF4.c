/* Split from ov007_02213150.c; original range 0x02213CF4–0x02213E88. */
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
void func_ov007_02213554(void *arg0);
#pragma pop
/* Clear sprite layer 1 of the current 3D sprite engine and mark that layer dirty
 * so the engine re-uploads its tiles. */
void MapEditor_ClearSpriteLayer1(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    extern void *gCur3DSpriteEngine;
    Clear3DSpriteLayer(1);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER1);
}

/* Configures the 3D sprite engine for the requested unit selection mode (arg0->0x3c, 0 or 1), then draws a tile-selection panel sprite via DrawTextSprite. */
void func_ov007_02213d1c(void *obj) {
    void *FindFrameBorderSprite(void);
    extern u8 gHeapObjectVTable[];
    u32 sp[11];
    void *engine = FindFrameBorderSprite();
    switch (M2C_FIELD(obj, s32 *, 0x3c)) {
    case 0:
        M2C_FIELD(engine, s16 *, 0x34) = 0x5c;
        M2C_FIELD(engine, s16 *, 0x36) = 0x60;
        M2C_FIELD(engine, s32 *, 0x40) = (M2C_FIELD(engine, s32 *, 0x40) & ~0x1ff) | 0x18;
        M2C_FIELD(engine, s32 *, 0x40) = (M2C_FIELD(engine, s32 *, 0x40) & 0xfffc01ff) | 0x2000;
        break;
    case 1:
        M2C_FIELD(engine, s16 *, 0x34) = 0x8c;
        M2C_FIELD(engine, s16 *, 0x36) = 0x60;
        M2C_FIELD(engine, s32 *, 0x40) = (M2C_FIELD(engine, s32 *, 0x40) & ~0x1ff) | 0x18;
        M2C_FIELD(engine, s32 *, 0x40) = (M2C_FIELD(engine, s32 *, 0x40) & 0xfffc01ff) | 0x2000;
        break;
    }
    M2C_FIELD(sp, void **, 0) = gHeapObjectVTable;
    M2C_FIELD(sp, u8 *, 4) = 0;
    M2C_FIELD(sp, u8 *, 0x14) = 8;
    M2C_FIELD(sp, u8 *, 0x15) = 8;
    M2C_FIELD(sp, u8 *, 0x16) = 1;
    M2C_FIELD(sp, u8 *, 0x17) = 8;
    M2C_FIELD(sp, u8 *, 0x18) = 8;
    M2C_FIELD(sp, u8 *, 0x20) = ((u8)((u8)(M2C_FIELD(sp, u8 *, 0x20) & ~1) & ~0x1e) & ~0xe0) | 0x40;
    M2C_FIELD(sp, u32 *, 0x24) = 0;
    M2C_FIELD(sp, u8 *, 0x29) = 0;
    M2C_FIELD(sp, u16 *, 0x12) = 0x35c;
    M2C_FIELD(sp, u8 *, 0x21) = 11;
    M2C_FIELD(sp, u8 *, 0x28) = ((u8)(M2C_FIELD(sp, u8 *, 0x28) & ~0xe0) & ~0x1f) | 0x11;
    SetTextSpriteFont(sp, 3);
    SetTextSpriteValue(sp, M2C_FIELD(obj, s32 *, 0x34));
    M2C_FIELD(sp, s16 *, 6) = 0x75;
    M2C_FIELD(sp, s16 *, 8) = 0x60;
    DrawTextSprite(sp);
    SetTextSpriteValue(sp, M2C_FIELD(obj, s32 *, 0x38));
    M2C_FIELD(sp, s16 *, 6) = 0xa5;
    M2C_FIELD(sp, s16 *, 8) = 0x60;
    DrawTextSprite(sp);
}

