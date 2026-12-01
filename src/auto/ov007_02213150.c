/* 22 functions from 0x02213150 to 0x02213E88 (ov007), found by ds-decomp. */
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
void MapEditor_SlideInButtonSprites(void) {
    M2C_UNK Start3DSpriteSlideIn(s32, M2C_UNK);
    M2C_UNK func_ov007_02212dcc();
    void MapEditor_SlideOutButtonSprites();
    extern M2C_UNK gMapEditorButtonSprites;
    s32 mode;

    MapEditor_SlideOutButtonSprites();
    mode = GetMapEditorMode();
    if (mode != 0) {
        if (mode == 1) {
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 8), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 4), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0xC), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x10), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x14), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x18), 6);
            Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x1C), 6);
        }
    } else {
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 8), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 4), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x20), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x24), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x28), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x2C), 6);
        Start3DSpriteSlideIn(M2C_FIELD(&gMapEditorButtonSprites, s32 *, 0x30), 6);
    }
    func_ov007_02212dcc();
}

/* Slide out every visible button sprite of the map editor's palette panel. */
void MapEditor_SlideOutButtonSprites(void) {
    M2C_UNK Start3DSpriteSlideOut(s32, M2C_UNK);
    s32 Is3DSpriteVisible(s32);
    extern M2C_UNK gMapEditorButtonSprites;
    s32 i;
    i = 0;
    do {
        if (Is3DSpriteVisible(((s32 *)&gMapEditorButtonSprites)[i]) != 0)
            Start3DSpriteSlideOut(((s32 *)&gMapEditorButtonSprites)[i], 4);
        i++;
    } while (i < 13);
}

/* Switch the map editor between its terrain and unit palette pages (the keyboard
 * shortcut): the page toggles, the tool resets to the paint tool, the editor's
 * graphics refresh and the tab-change sound plays. */
void MapEditor_TogglePage(void) {
    s32 GetMapEditorMode();
    void SetMapEditorMode(s32);
    void SetMapEditorTool(s32);
    void MapEditor_RefreshGraphics(void);
    s32 page;

    page = GetMapEditorMode();
    if (page != 0) {
        if (page == 1) {
            SetMapEditorMode(MAP_EDITOR_PAGE_TERRAIN);
            SetMapEditorTool(MAP_EDITOR_TOOL_PAINT);
        }
    } else {
        SetMapEditorMode(MAP_EDITOR_PAGE_UNIT);
        SetMapEditorTool(MAP_EDITOR_TOOL_PAINT);
    }
    MapEditor_RefreshGraphics();
    PlaySoundEffect(SOUND_MENU_TAB);
}

/* Spawn the scripted sprite that holds the map view while toggling the palette page. */
void MapEditor_ShowPageToggleSprite(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapEditorPageToggleSpriteClass;
    CreateSpriteFromClass(&gMapEditorPageToggleSpriteClass, DS3D_SPRITE_DEFAULT_LAYER);
}

/* Whether the map open in the editor is a custom map rather than a campaign
 * map: its map id has no valid campaign map record. */
u8 MapEditor_IsCustomMap(void) {
    s32 IsCampaignMapRecordValid(u16);
    extern void **gCurrentMap;
    u8 custom;

    if (IsCampaignMapRecordValid(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID)) == 0) {
        custom = 1;
    } else {
        custom = 0;
    }
    return custom;
}

/* Number of palette pages the map editor switches between: terrain and units. */
s32 MapEditor_GetPageCount(void) {
    return MAP_EDITOR_PAGE_COUNT;
}

/* Tail-call thunk: spawn the map-start sprite (MapStart_SpawnSprite) from the map
 * editor's action table. */
void MapStart_SpawnSpriteEntry(void) {
    M2C_UNK MapStart_SpawnSprite();
    MapStart_SpawnSprite();
}

// Tail-call entry thunk: rebuilds the map editor screen after a map reload.
void MapEditor_ReloadMapEntry(void) {
    M2C_UNK MapEditor_ReloadMap();
    MapEditor_ReloadMap();
}

/* Confirm the map editor's map-fill menu: paint every cell from the preset the
 * fill dialog was opened with (stored at +0x5C by MapEditor_OpenFillDialog), refresh
 * the map view and the editor, fit the preview to the new map, mark the map as
 * edited and play the fill sound. */
void MapEditor_ApplyFillPreset(void *dialog) {
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK RefreshMapView();
    M2C_UNK RefreshMapEditor();
    M2C_UNK MapEditor_SetMapModified(M2C_UNK);
    M2C_UNK FillMapTerrain(s32);
    M2C_UNK MapEditor_FitPreviewToMap();

    FillMapTerrain(M2C_FIELD(dialog, s32 *, MAP_EDITOR_FILL_PRESET));
    RefreshMapView();
    RefreshMapEditor();
    MapEditor_FitPreviewToMap();
    MapEditor_SetMapModified(1);
    PlaySoundEffect(0x11D);
}

/* Open the map editor's fill dialog: show its prompt text and record the terrain
 * preset that confirming the dialog fills the map with. */
void MapEditor_OpenFillDialog(s32 messageId, s32 preset) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void SetUiMessageText(s32);
    extern M2C_UNK gMapEditorFillDialogClass;
    SetUiMessageText(messageId);
    M2C_FIELD(CreateSpriteFromClass(&gMapEditorFillDialogClass, 7), s32 *, MAP_EDITOR_FILL_PRESET) = preset;
}

/* Ask to fill the whole map with sea: show the sea prompt and arm the fill dialog
 * with the sea preset. */
void MapEditor_FillWithSea(void) {
    MapEditor_OpenFillDialog(MAP_EDITOR_FILL_MESSAGE_SEA, MAP_EDITOR_FILL_SEA);
}

/* Ask to fill the whole map with plain ground: show the plain prompt and arm
 * the fill dialog with the plain terrain preset. */
void MapEditor_FillWithPlain(void) {
    MapEditor_OpenFillDialog(MAP_EDITOR_FILL_MESSAGE_PLAIN, MAP_TERRAIN_PLAIN);
}

/* Ask to fill the whole map with woods: show the woods prompt and arm the fill
 * dialog with the woods terrain preset. */
void MapEditor_FillWithWoods(void) {
    MapEditor_OpenFillDialog(MAP_EDITOR_FILL_MESSAGE_WOODS, MAP_TERRAIN_WOODS);
}

/* Ask to fill the whole map with mountains: show the mountain prompt and arm
 * the fill dialog with the mountain terrain preset. */
void MapEditor_FillWithMountain(void) {
    MapEditor_OpenFillDialog(MAP_EDITOR_FILL_MESSAGE_MOUNTAIN, MAP_TERRAIN_MOUNTAIN);
}

/* Ask to empty the map: show the clear prompt and arm the fill dialog with the
 * clear preset (-1, which makes FillMapTerrain blank every cell). */
void MapEditor_ClearMap(void) {
    MapEditor_OpenFillDialog(MAP_EDITOR_FILL_MESSAGE_CLEAR, -1);
}

/* Close the map editor's fill menu: restore the parent (carried-unit) menu at
 * `selection` and drop the map menu's sprites. */
void CloseMapEditorFillMenu(M2C_UNK menu, s32 selection) {
    void SetCarriedUnitMenuSelection(s32);
    void PopCarriedUnitMenuState();

    SetCarriedUnitMenuSelection(selection);
    DeleteMapMenuSprites();
    PopCarriedUnitMenuState();
}

/* Opens the map editor's map-fill menu: saves the carried-unit menu, hides the
   map's menu sprites and the editor's sprite layer and refreshes the map view,
   then builds the menu from the fill-preset entries at its saved selection. */
void OpenMapEditorFillMenu(void) {
    M2C_UNK PushCarriedUnitMenuState();
    M2C_UNK DeleteMapMenuSprites();
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK RefreshMapView();
    s32 GetCarriedUnitMenuSelection();
    M2C_UNK func_020c0634(M2C_UNK *, s32, s32, u16, s32);
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK gMapEditorFillMenuEntries;
    PushCarriedUnitMenuState();
    DeleteMapMenuSprites();
    Clear3DSpriteLayer(1);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER1;
    RefreshMapView();
    func_020c0634(&gMapEditorFillMenuEntries, 0x60, 0x30, (u16)GetCarriedUnitMenuSelection(), 0x50);
}

/* Apply the map size chosen in the map-size panel (request->38 width,
 * request->3C height): rebuild the editor map, refresh both views, center the
 * map view on the new map and update the view's zoom colours. */
void MapEditor_ApplyMapSize(void *request) {
    M2C_UNK LoadMapFromExport(s32, s32);
    M2C_UNK SetMapViewPositionToTileCentered(u32, u32);
    M2C_UNK UpdateViewForZoom(void *);
    extern void **gCurrentMap;
    void *map;

    LoadMapFromExport(M2C_FIELD(request, s32 *, 0x38), M2C_FIELD(request, s32 *, 0x3C));
    RefreshMapView();
    RefreshMapEditor();
    MapEditor_FitPreviewToMap();
    MapEditor_SetMapModified(1);
    map = *gCurrentMap;
    SetMapViewPositionToTileCentered((u32)M2C_FIELD(map, u16 *, MAP_WIDTH) >> 1, (u32)M2C_FIELD(map, u16 *, MAP_HEIGHT) >> 1);
    UpdateViewForZoom((u8 *)*gCurrentMap + MAP_VIEW_ZOOM);
    PlaySoundEffect(0x11D);
}

/* Start a deferred map resize to width x height: create the resize sprite and
 * store the requested size in it.  The sprite's script holds the map view,
 * applies the new size and releases the view over its animation steps. */
void MapEditor_StartMapResize(s32 width, s32 height) {
    extern M2C_UNK gMapResizeSpriteClass;
    void *resizeSprite;

    resizeSprite = CreateSpriteFromClass(&gMapResizeSpriteClass, 7);
    M2C_FIELD(resizeSprite, s32 *, 0x38) = width;
    M2C_FIELD(resizeSprite, s32 *, 0x3C) = height;
}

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

