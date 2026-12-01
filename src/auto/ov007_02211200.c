/* 41 functions from 0x02211200 to 0x02212200 (ov007), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ov007_map_editor.h"
#include "sound.h"

/* Starts the map editor for the map gCurrentMap points at: resets the map and
 * player state, gives the map a name (its saved name, or a default "%s%02d"
 * built from the map slot), resets the editor palette and opens the editor scenes. */
void MapEditor_StartMap(void *editor) {
    extern void **gCurrentMap;
    extern u8 gMapNameFormat[];
    void SetMapEditorMode(s32);
    void SetMapEditorTool(s32);
    void SetMapEditorUnitKind(s32);
    void SetMapEditorUnitOwner(s32);
    void SetMapEditorUnitFlags(s32);
    void SetMapEditorTerrainKind(s32);
    void SetMapEditorTerrainOwner(s32);
    void RefreshMapEditor(void);
    void MapEditor_SetMapModified(s32);
    void MapEditor_LoadExplosionSprite(void);
    void SetMapCursorTargetTile(s16, s16);
    void *map;
    s32 text;
    s32 centerX, centerY;
    void (*callback)(void);

    ResetBattleMap();
    MapEditorStartNoOp();
    M2C_FIELD(*gCurrentMap, u8 *, MAP_PLAYER_COUNT) = 4;
    MapSettings_CopyToGameSettings(0);
    ResetPlayerSetupTables();
    MapSettings_SetDefaults(0);
    if (!GetCampaignMapPlayerCount(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID))) {
        map = *gCurrentMap;
        text = GetLocalizedText(0xc00002eb);
        StringFormat((u8 *)map + MAP_NAME, gMapNameFormat, text, GetCampaignMapIndex(M2C_FIELD(map, u16 *, MAP_ID)) + 1);
    } else {
        map = *gCurrentMap;
        text = GetMapName(M2C_FIELD(map, u16 *, MAP_ID));
        StringCopy((u8 *)map + MAP_NAME, text);
    }
    InitPlayerStates();
    InitMapPlayers();
    M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER) = 0;
    M2C_FIELD(*gCurrentMap, u8 *, 0x5155) = 0;
    M2C_FIELD(*gCurrentMap, u16 *, 0x52b0) = 0;
    LoadMapTileset();
    LoadUiGraphicsBank(4);
    RefreshMapCursorCellCache();
    ResetMapUnits();
    ResetMapOrders();
    ResetPlayerTurnBonuses();
    BeginPlayerPhase();
    InitPlayerTurnState();
    MapEditor_LoadMapData(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID));
    SetDefaultMapView();
    callback = M2C_FIELD(gCurrentMap[1], void (**)(void), 0x50);
    if (callback) callback();
    ResetMapViewCamera((u8 *)*gCurrentMap + 0x6ef8);
    InitBattleMapPresentation();
    map = *gCurrentMap;
    centerX = (u32)M2C_FIELD(map, u16 *, MAP_WIDTH) >> 1;
    centerY = (u32)M2C_FIELD(map, u16 *, MAP_HEIGHT) >> 1;
    SetMapCursorTargetTile((s16)centerX, (s16)centerY);
    SetMapViewPositionToTileCentered(centerX, centerY);
    SetMapEditorMode(0);
    SetMapEditorTool(0);
    SetMapEditorUnitKind(1);
    SetMapEditorUnitOwner(1);
    SetMapEditorUnitFlags(0);
    SetMapEditorTerrainKind(1);
    SetMapEditorTerrainOwner(0);
    RefreshMapEditor();
    MapEditor_SpawnButtonScreen();
    MapEditor_SlideInButtonSprites();
    MapEditor_SpawnScene();
    MapEditor_SetMapModified(0);
    M2C_FIELD(editor, u8 *, MAP_EDITOR_INPUT_LATCH) = 1;
    MapEditor_LoadExplosionSprite();
}

/* Map editor entry: the first time the editor opens (event flag 0x20), create a
 * text layer owned by `owner`, render the editor's intro message (0x46000025)
 * into it and arm its panel refresh timer. */
void MapEditor_ShowIntroMessage(M2C_UNK owner) {
    M2C_UNK SetEventFlagMid(M2C_UNK, M2C_UNK);
    s32 IsEventFlagMidSet(M2C_UNK);
    M2C_UNK RenderTextLayerMessageDefault(void *, M2C_UNK, s32);
    void *CreateTextLayer(M2C_UNK);
    void *layer;

    if (IsEventFlagMidSet(0x20) != 0) {
        return;
    }
    SetEventFlagMid(0x20, 1);
    layer = CreateTextLayer(owner);
    RenderTextLayerMessageDefault(layer, 2, 0x46000025);
    M2C_FIELD(layer, s32 *, TEXT_LAYER_PANEL_STATE) = (s32) ((M2C_FIELD(layer, s32 *, TEXT_LAYER_PANEL_STATE) & ~TEXT_LAYER_PANEL_REFRESH_TIMER) | 0x01000000);
}

/* Leave the map editor: free its graphics bank and sprite objects, shut the
 * battle-map presentation and sub-screen UI down, and put the game settings
 * back over the ones the map editor used while it was open. */
void MapEditor_EndMap(void) {
    M2C_UNK FreeUiGraphicsBank(M2C_UNK);
    M2C_UNK DeleteAllAnimatedSpriteObjects();
    M2C_UNK HideAllSpriteSlots();
    M2C_UNK MapSettings_CopyFromGameSettings(M2C_UNK);
    M2C_UNK RebuildBattleScene();
    M2C_UNK MapEditor_DeleteButtonScreen();
    M2C_UNK MapEditor_DespawnScene();
    FreeUiGraphicsBank(4);
    MapEditor_DeleteButtonScreen();
    HideAllSpriteSlots();
    MapEditor_DespawnScene();
    RebuildBattleScene();
    DeleteAllAnimatedSpriteObjects();
    MapSettings_CopyFromGameSettings(0);
}

/* Build the map editor's display-refresh sprite owned by `owner` (the editor
 * scene): its script calls MapEditor_RefreshGraphics and RefreshTeamVisibility,
 * re-rendering the editor's palette graphics and team sight overlay after an edit. */
void MapEditor_SpawnGraphicsRefreshSprite(M2C_UNK owner) {
    void CreateSpriteFromClass(void *, s32);
    extern M2C_UNK gMapEditorGraphicsRefreshClass;
    CreateSpriteFromClass(&gMapEditorGraphicsRefreshClass, owner);
}

/* Map editor unit brush: places the editor's selected unit kind, owner and flags
 * on cell (x, y).  On success it refreshes the map and cursor, marks the map
 * modified and plays the placement sound; a refused placement plays the error
 * sound when `playErrorSound` is set. */
void MapEditor_PlaceSelectedUnit(M2C_UNK editor, s32 x, s32 y, s32 playErrorSound) {
    s32 GetMapEditorUnitKind();
    s32 GetMapEditorUnitOwner();
    s32 GetMapEditorUnitFlags();
    s32 MapEditor_PlaceUnit(s32, s32, s32, s32, s32);
    M2C_UNK RefreshMapCellUnits();
    void RefreshMapEditor(void);
    void MapEditor_SetMapModified(s32);
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    s32 result;
    s32 owner;
    s32 unitKind;
    unitKind = GetMapEditorUnitKind();
    owner = GetMapEditorUnitOwner();
    result = MapEditor_PlaceUnit(x, y, unitKind, owner, GetMapEditorUnitFlags());
    switch (result) {
    case 1:
        RefreshMapCellUnits();
        RefreshMapEditor();
        MapEditor_SetMapModified(1);
        MapEditor_SpawnGraphicsRefreshSprite(editor);
        SpawnSoundEffectAtTile(0x119, x, y, 1);
        return;
    case 0:
        if (playErrorSound == 0) return;
        PlaySoundEffect(SOUND_MENU_DENIED);
        return;
    }
}

/* Map editor pick tool: copies the unit standing on cell (x, y) into the editor's
 * brush (its kind, owner and state) and refreshes the palette; an empty cell plays
 * the error sound when `playErrorSound` is set. */
void MapEditor_PickUnit(M2C_UNK editor, s32 x, s32 y, s32 playErrorSound) {
    s32 MapEditor_GetUnitKindAt(s32, s32);
    s32 MapEditor_GetUnitOwnerAt(s32, s32);
    s32 MapEditor_GetUnitStateAt(s32, s32);
    void SetMapEditorUnitKind(s32);
    void SetMapEditorUnitOwner(s32);
    void SetMapEditorUnitFlags(s32);
    void RefreshMapEditor(void);
    M2C_UNK MapEditor_RefreshGraphics();
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    s32 state;
    s32 owner;
    s32 unitKind;
    unitKind = MapEditor_GetUnitKindAt(x, y);
    owner = MapEditor_GetUnitOwnerAt(x, y);
    state = MapEditor_GetUnitStateAt(x, y);
    if (unitKind >= 0) {
        SetMapEditorUnitKind(unitKind);
        SetMapEditorUnitOwner(owner);
        SetMapEditorUnitFlags(state);
        RefreshMapEditor();
        MapEditor_RefreshGraphics();
        SpawnSoundEffectAtTile(0x11B, x, y, 1);
        return;
    }
    if (playErrorSound == 0) return;
    PlaySoundEffect(SOUND_MENU_DENIED);
}

/* Unit-page erase tool: destroys the unit on the cell under the cursor; on success
   refreshes the cells and editor, marks the map modified, spawns the editor's cursor
   sprite and the unit-erase explosion at the cell, otherwise plays the error sound
   when `sound` is set. */
void MapEditor_EraseUnit(M2C_UNK editor, s32 x, s32 y, s32 sound) {
    s32 MapEditor_DestroyUnitAt(s32, s32);
    M2C_UNK RefreshMapCellUnits();
    void RefreshMapEditor(void);
    void MapEditor_SetMapModified(s32);
    M2C_UNK CreateAnimatedMapSprite(M2C_UNK *, s32, s32, s32, s32, s32, M2C_UNK);
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    extern M2C_UNK gUnitEraseEffect;
    if (MapEditor_DestroyUnitAt(x, y) != 0) {
        RefreshMapCellUnits();
        RefreshMapEditor();
        MapEditor_SetMapModified(1);
        MapEditor_SpawnGraphicsRefreshSprite(editor);
        CreateAnimatedMapSprite(&gUnitEraseEffect, x, y, 0x50, 0, 0, editor);
        SpawnSoundEffectAtTile(0x8A, x, y, 1);
        return;
    }
    if (sound == 0) return;
    PlaySoundEffect(SOUND_MENU_DENIED);
}

/* Map-editor select tool (unit page): open the AI-order menu of the unit on the
 * cursor's cell; when the cell holds no unit, play the error sound if
 * `playErrorSound` is set. */
void MapEditor_OpenCellMenu(M2C_UNK editor, s32 x, s32 y, s32 playErrorSound) {
    M2C_UNK PlaySoundEffect(s32);
    s32 MapEditor_OpenUnitAiMenu(s32, s32);
    if (MapEditor_OpenUnitAiMenu(x, y) != 0) {
        return;
    }
    if (playErrorSound == 0) {
        return;
    }
    PlaySoundEffect(SOUND_MENU_DENIED);
}

/* Paint the cell at (x, y) with the map editor's current terrain brush: on
 * success mark the map modified, refresh the editor and spawn the tile's paint
 * sound effect (a different one for water and road terrain), otherwise play the
 * error sound when `sound` is set. */
void PaintMapTerrain(M2C_UNK a, s32 x, s32 y, s32 sound) {
    u8 GetMapEditorTerrainKind();
    u8 GetMapEditorTerrainOwner();
    s32 Map_PaintTile(s32, s32, s32, s32, s32);
    M2C_UNK RefreshMapCellUnits();
    void RefreshMapEditor(void);
    void MapEditor_SetMapModified(s32);
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    s32 kind = GetMapEditorTerrainKind();
    s32 owner = GetMapEditorTerrainOwner();

    switch (Map_PaintTile(x, y, kind, owner, 1)) {
    case 1:
        RefreshMapCellUnits();
        RefreshMapEditor();
        MapEditor_SetMapModified(1);
        MapEditor_SpawnGraphicsRefreshSprite(a);
        switch (kind) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            SpawnSoundEffectAtTile(0x11a, x, y, 1);
            break;
        default:
            SpawnSoundEffectAtTile(0x119, x, y, 1);
            break;
        }
        break;
    case 0:
        if (sound == 0) return;
        PlaySoundEffect(SOUND_MENU_DENIED);
        break;
    }
}

/* Map editor terrain pick tool: copies the terrain kind and owner of cell (x, y)
 * into the editor's brush, refreshes the editor and its graphics, and plays the
 * pick sound. */
void MapEditor_PickTerrain(M2C_UNK editor, s32 x, s32 y) {
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    void SetMapEditorTerrainKind(s32);
    void SetMapEditorTerrainOwner(s32);
    void RefreshMapEditor(void);
    M2C_UNK MapEditor_RefreshGraphics();
    s32 Map_GetCellTerrainKind(s32, s32);
    s32 Map_GetCellTerrainOwner(s32, s32);
    s32 terrainOwner;
    s32 terrainKind;

    terrainKind = Map_GetCellTerrainKind(x, y);
    terrainOwner = Map_GetCellTerrainOwner(x, y);
    SetMapEditorTerrainKind(terrainKind);
    SetMapEditorTerrainOwner(terrainOwner);
    RefreshMapEditor();
    MapEditor_RefreshGraphics();
    SpawnSoundEffectAtTile(0x11B, x, y, 1);
}

/* Terrain-page erase tool: repaints the cell under the cursor as plain ground,
 * or wasteland where the old tile was destructible, marks the map modified and
 * spawns the editor's explosion effect; plays the error sound when the cell
 * cannot be erased and `sound` is set. */
void MapEditor_EraseTerrain(M2C_UNK editor, s32 x, s32 y, s32 sound) {
    s32 Map_IsWastelandTile(s32, s32);
    s32 Map_PaintTile(s32, s32, s32, s32, s32);
    M2C_UNK RefreshMapCellUnits();
    void RefreshMapEditor(void);
    void MapEditor_SetMapModified(s32);
    M2C_UNK CreateAnimatedMapSprite(M2C_UNK *, s32, s32, s32, s32, s32, M2C_UNK);
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    extern M2C_UNK gTerrainEraseEffect;
    s32 terrain = MAP_TERRAIN_PLAIN;
    if (Map_IsWastelandTile(x, y)) terrain = MAP_TERRAIN_WASTELAND;
    if (Map_PaintTile(x, y, terrain, 0, 1) == 1) {
        RefreshMapCellUnits();
        RefreshMapEditor();
        MapEditor_SetMapModified(1);
        MapEditor_SpawnGraphicsRefreshSprite(editor);
        CreateAnimatedMapSprite(&gTerrainEraseEffect, x, y, 0x50, 0, 0, editor);
        SpawnSoundEffectAtTile(0x8a, x, y, 1);
        return;
    }
    if (sound == 0) return;
    PlaySoundEffect(SOUND_MENU_DENIED);
}

/* Map editor terrain brush with a region repaint: try to paint the selected
 * terrain at (x, y), then refresh the view, editor and graphics and play the
 * paint sound; on refusal play the error sound when playErrorSound is set. */
void MapEditor_TryPaintTerrain(M2C_UNK unused, s32 x, s32 y, s32 playErrorSound) {
    M2C_UNK SpawnSoundEffectAtTile(s32, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK RefreshMapView();
    u8 GetMapEditorTerrainKind(void);
    u8 GetMapEditorTerrainOwner(void);
    void RefreshMapEditor(void);
    void MapEditor_SetMapModified(s32);
    M2C_UNK MapEditor_RefreshGraphics();
    s32 Map_TryPaintTile(s32, s32, s32, s32);
    s32 result;
    s32 terrainKind;

    terrainKind = GetMapEditorTerrainKind();
    result = Map_TryPaintTile(x, y, terrainKind, GetMapEditorTerrainOwner());
    switch (result) {
    case 1:
        RefreshMapView();
        RefreshMapEditor();
        MapEditor_RefreshGraphics();
        MapEditor_SetMapModified(1);
        SpawnSoundEffectAtTile(0x11C, x, y, 1);
        return;
    case 0:
        if (playErrorSound == 0) return;
        PlaySoundEffect(SOUND_MENU_DENIED);
        return;
    }
}

/* Returns 0 if cell (x,y) is usable for the current action, else a nonzero status code (4/5). */
s32 MapEditor_GetCursorType(s32 x, s32 y) {
    extern void **gCurrentMap;
    u8 GetMapEditorMode(void); u8 GetMapEditorTool(void);
    s32 GetMapEditorUnitKind(void); s32 GetMapEditorUnitOwner(void); s32 GetMapEditorUnitFlags(void);
    u8 GetMapEditorTerrainKind(void); u8 GetMapEditorTerrainOwner(void);
    s32 MapEditor_CanPlaceUnit(s32, s32, s32, s32, s32);
    s32 Map_CanPlaceTile(s32, s32, s32, s32); s32 IsPropertyTerrainKind(s32);
    s32 a, b; void *p;
    switch (GetMapEditorMode()) {
    case 1:
        switch (GetMapEditorTool()) {
        case 0:
            a = GetMapEditorUnitKind();
            b = GetMapEditorUnitOwner();
            if (!MapEditor_CanPlaceUnit(x, y, a, b, GetMapEditorUnitFlags()))
                return 5;
            break;
        case 2:
            return 4;
        case 1:
        case 3:
            p = *gCurrentMap;
            if (!M2C_FIELD(p, u8 *, x + M2C_FIELD((u8 *)p + y * 2, u16 *, 0x3758)))
                return 5;
            break;
        }
        break;
    case 0:
        switch (GetMapEditorTool()) {
        case 0:
        case 1:
            a = GetMapEditorTerrainKind();
            if (!Map_CanPlaceTile(x, y, a, GetMapEditorTerrainOwner()))
                return 5;
            break;
        case 2:
            return 4;
        case 3:
            a = GetMapEditorTerrainKind();
            if (!Map_CanPlaceTile(x, y, a, GetMapEditorTerrainOwner()))
                return 5;
            if (IsPropertyTerrainKind(GetMapEditorTerrainKind()))
                return 5;
            break;
        }
        break;
    }
    return 0;
}

#pragma optimization_level 3
/* Per-frame map editor handler: folds the touch screen into the key state, steps
 * the map cursor toward the cell it points at, opens the menus bound to R (map
 * menu), L (palette panel), START (options) and SELECT, and, while the cursor is
 * idle, applies the active tool to the cursor's cell on the terrain or unit page. */
void MapEditor_Update(M2C_UNK editor) {
    extern KeyState *gKeyState;
    extern u8 *gTouchState;
    extern void **gCurrentMap;
    s32 GetMapViewHoldCount(void);
    s32 IsAnyUnitSpritePressed(void);
    void StepMapCursorTargetFromInput(s32);
    void func_0207a7a4(s32, s32);
    s32 MapEditor_GetCursorType(s32, s32);
    void MapCursor_StepTowardTarget(s32);
    void CreateMapMenu(void);
    void MapEditor_SpawnPanel(void);
    void OpenMapEditorOptionsMenu(void);
    void MapEditor_ShowPageToggleSprite(void);
    u8 GetMapEditorMode(void);
    u8 GetMapEditorTool(void);
    void MapEditor_PlaceSelectedUnit(M2C_UNK, s32, s32, s32);
    void PaintMapTerrain(M2C_UNK, s32, s32, s32);
    void MapEditor_PickUnit(M2C_UNK, s32, s32, s32);
    void MapEditor_PickTerrain(M2C_UNK, M2C_UNK, M2C_UNK);
    void MapEditor_EraseUnit(M2C_UNK, s32, s32, s32);
    void MapEditor_EraseTerrain(M2C_UNK, s32, s32, s32);
    void MapEditor_OpenCellMenu(M2C_UNK, s32, s32, s32);
    void MapEditor_TryPaintTerrain(M2C_UNK, s32, s32, s32);
    s32 keyPressed;
    s32 keyHeld;
    u8 *touch;
    s32 cursorX;
    s32 cursorY;
    s16 cursorType;
    s32 tool;
    u8 page;
    s32 mask;
    keyPressed = gKeyState->pressed;
    keyHeld = gKeyState->held;
    if (GetMapViewHoldCount()) {
        M2C_FIELD(editor, u8 *, MAP_EDITOR_INPUT_LATCH) = 1;
        return;
    }
    touch = gTouchState;
    if (touch[TOUCH_ACTIVE]) keyHeld |= KEY_A;
    if (touch[TOUCH_STARTED]) keyPressed |= KEY_A;
    if (M2C_FIELD(editor, u8 *, MAP_EDITOR_INPUT_LATCH)) {
        keyHeld = keyPressed;
        if (keyPressed) M2C_FIELD(editor, u8 *, MAP_EDITOR_INPUT_LATCH) = 0;
    }
    if (!IsAnyUnitSpritePressed()) {
        StepMapCursorTargetFromInput(0x1001b);
        func_0207a7a4(1, 4);
    }
    cursorX = M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_X);
    cursorY = M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_Y);
    cursorType = MapEditor_GetCursorType(cursorX, cursorY);
    MapCursor_StepTowardTarget(cursorType);

    if (keyPressed & KEY_R) { CreateMapMenu(); return; }
    if (keyPressed & KEY_L) { MapEditor_SpawnPanel(); return; }
    if (keyPressed & KEY_START) { OpenMapEditorOptionsMenu(); return; }
    if (keyPressed & KEY_SELECT) { MapEditor_ShowPageToggleSprite(); return; }
    if (!gTouchState[TOUCH_ACTIVE]) goto L_b4c;
    if (IsAnyUnitSpritePressed()) return;
    tool = GetMapEditorTool();
    switch (tool) {
    case MAP_EDITOR_TOOL_PAINT:
        if (!(keyHeld & KEY_A)) return;
        page = GetMapEditorMode();
        if (page == MAP_EDITOR_PAGE_TERRAIN) goto L_c0;
        if (page != MAP_EDITOR_PAGE_UNIT) return;
        MapEditor_PlaceSelectedUnit(editor, cursorX, cursorY, keyPressed & KEY_A);
        return;
    L_c0:
        PaintMapTerrain(editor, cursorX, cursorY, keyPressed & KEY_A);
        return;
    case MAP_EDITOR_TOOL_PICK:
        if (!(keyPressed & KEY_A)) return;
        keyPressed &= KEY_A;
        page = GetMapEditorMode();
        if (page == MAP_EDITOR_PAGE_TERRAIN) goto L_c1;
        if (page != MAP_EDITOR_PAGE_UNIT) return;
        MapEditor_PickUnit(editor, cursorX, cursorY, keyPressed);
        return;
    L_c1:
        ((void (*)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK))MapEditor_PickTerrain)(editor, cursorX, cursorY, keyPressed);
        return;
    case MAP_EDITOR_TOOL_ERASE:
        if (!(keyHeld & KEY_A)) return;
        page = GetMapEditorMode();
        if (page == MAP_EDITOR_PAGE_TERRAIN) goto L_c2;
        if (page != MAP_EDITOR_PAGE_UNIT) return;
        MapEditor_EraseUnit(editor, cursorX, cursorY, keyPressed & KEY_A);
        return;
    L_c2:
        MapEditor_EraseTerrain(editor, cursorX, cursorY, keyPressed & KEY_A);
        return;
    case MAP_EDITOR_TOOL_SELECT:
        if (!(keyPressed & KEY_A)) return;
        keyPressed &= KEY_A;
        page = GetMapEditorMode();
        if (page == MAP_EDITOR_PAGE_TERRAIN) goto L_c3;
        if (page != MAP_EDITOR_PAGE_UNIT) return;
        MapEditor_OpenCellMenu(editor, cursorX, cursorY, keyPressed);
        return;
    L_c3:
        MapEditor_TryPaintTerrain(editor, cursorX, cursorY, keyPressed);
        return;
    }
    goto Done;
L_b4c:
    page = GetMapEditorMode();
    if (page == MAP_EDITOR_PAGE_TERRAIN) goto L_be4;
    if (page != MAP_EDITOR_PAGE_UNIT) return;
    if (keyHeld & KEY_A) { MapEditor_PlaceSelectedUnit(editor, cursorX, cursorY, keyPressed & KEY_A); return; }
    mask = keyPressed & KEY_B;
    if (mask) { MapEditor_PickUnit(editor, cursorX, cursorY, mask); return; }
    if (gKeyState->held & KEY_X) { MapEditor_EraseUnit(editor, cursorX, cursorY, keyPressed & KEY_X); return; }
    mask = keyPressed & KEY_Y;
    if (mask) { MapEditor_OpenCellMenu(editor, cursorX, cursorY, mask); return; }
    return;
L_be4:
    if (keyHeld & KEY_A) { PaintMapTerrain(editor, cursorX, cursorY, keyPressed & KEY_A); return; }
    mask = keyPressed & KEY_B;
    if (mask) { ((void (*)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK))MapEditor_PickTerrain)(editor, cursorX, cursorY, mask); return; }
    if (keyHeld & KEY_X) { MapEditor_EraseTerrain(editor, cursorX, cursorY, keyPressed & KEY_X); return; }
    mask = keyPressed & KEY_Y;
    if (mask) { MapEditor_TryPaintTerrain(editor, cursorX, cursorY, mask); return; }
Done:
    return;
}
#pragma optimization_level reset
/* Spawn the map editor scene object (a child sprite of `owner`): the object's
 * script runs MapEditor_StartMap, MapEditor_Update and MapEditor_EndMap. */
void MapEditor_CreateObject(M2C_UNK owner) {
    void CreateSpriteObject(void *, s32);
    extern M2C_UNK gMapEditorClass;
    CreateSpriteObject(&gMapEditorClass, owner);
}

/* Resume the map editor object's animation, if the editor object is alive. */
void MapEditor_ResumeAnimation(void) {
    M2C_UNK Sprite_ResumeAnimation();
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gMapEditorClass;
    s32 editor;

    editor = FindObjectByClass(&gMapEditorClass);
    if (editor == 0) {
        return;
    }
    Sprite_ResumeAnimation(editor);
}

/* Select the map editor's palette page and put the battle map's input mode into
 * the matching state: the terrain page parks the cursor in the settling mode
 * (unit status icons hidden) and the unit page uses the normal cursor mode. */
void SetMapEditorMode(s32 page) {
    extern u8 gMapEditorState;
    extern void **gCurrentMap;
    gMapEditorState = page;
    switch (page) {
    case MAP_EDITOR_PAGE_TERRAIN:
        M2C_FIELD(*gCurrentMap, s16 *, MAP_MODE) = MAP_MODE_CURSOR_SETTLE;
        return;
    case MAP_EDITOR_PAGE_UNIT:
        M2C_FIELD(*gCurrentMap, s16 *, MAP_MODE) = MAP_MODE_CURSOR;
        return;
    }
}

/* Return the currently selected palette page in the map editor. */
u8 GetMapEditorMode(void) {
    extern u8 gMapEditorState;
    return gMapEditorState;
}

/* Select the tool the map editor applies to the cursor's cell (one of
 * MAP_EDITOR_TOOL_*). */
void SetMapEditorTool(s32 tool) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_TOOL) = tool;
}

/* The tool the map editor currently applies to the cursor's cell (MAP_EDITOR_TOOL_*). */
u8 GetMapEditorTool(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_TOOL);
}

/* The unit kind the map editor's unit brush places (MAP_EDITOR_UNIT_KIND). */
s32 GetMapEditorUnitKind(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_UNIT_KIND);
}

/* The 1-based owner the map editor's unit brush places units for
 * (MAP_EDITOR_UNIT_OWNER). */
s32 GetMapEditorUnitOwner(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_UNIT_OWNER);
}

/* The unit flags (the low nibble of the placed unit record's byte 0x0b) the map
 * editor's unit brush places (MAP_EDITOR_UNIT_FLAGS). */
s32 GetMapEditorUnitFlags(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_UNIT_FLAGS);
}

/* Select the unit kind the map editor's unit brush places
 * (MAP_EDITOR_UNIT_KIND). */
void SetMapEditorUnitKind(s32 unitKind) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_UNIT_KIND) = unitKind;
}

/* Select the 1-based owner the map editor's unit brush places units for
 * (MAP_EDITOR_UNIT_OWNER). */
void SetMapEditorUnitOwner(s32 unitOwner) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_UNIT_OWNER) = unitOwner;
}

/* Select the unit state (the low nibble of the placed unit record's byte 0x0b)
 * the map editor's unit brush places (MAP_EDITOR_UNIT_FLAGS). */
void SetMapEditorUnitFlags(s32 unitFlags) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_UNIT_FLAGS) = unitFlags;
}

/* The terrain kind the map editor's terrain brush paints (MAP_EDITOR_TERRAIN_KIND). */
u8 GetMapEditorTerrainKind(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_TERRAIN_KIND);
}

/* The owner (bits 5..7) the map editor's terrain brush paints
 * (MAP_EDITOR_TERRAIN_OWNER). */
u8 GetMapEditorTerrainOwner(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_TERRAIN_OWNER);
}

/* Select the terrain kind (bits 0..4) the map editor's terrain brush paints
 * (MAP_EDITOR_TERRAIN_KIND). */
void SetMapEditorTerrainKind(s32 terrainKind) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_TERRAIN_KIND) = terrainKind;
}

/* Select the owner (bits 5..7) the map editor's terrain brush paints
 * (MAP_EDITOR_TERRAIN_OWNER). */
void SetMapEditorTerrainOwner(s32 terrainOwner) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_TERRAIN_OWNER) = terrainOwner;
}

/* Snapshot every player's live unit count (PLAYER_REC_UNIT_COUNT) into the
 * editor's per-player cache, so the editor can tell what the map holds. */
void CachePlayerUnitCounts(void) {
    u8 GetPlayerUnitCount(s32);
    extern M2C_UNK gPlayerUnitCounts;
    s32 player;
    s8 *cachedCount;
    s8 unitCount;

    cachedCount = (s8 *)&gPlayerUnitCounts;
    player = 0;
    do {
        unitCount = GetPlayerUnitCount(player);
        player += 1;
        *cachedCount = unitCount;
        cachedCount += 1;
    } while (player < MAX_PLAYERS);
}

/* Unit count cached for player `player` by CachePlayerUnitCounts (per-player
 * snapshot of the map's live unit counts, used while editing a map). */
s32 GetCachedPlayerUnitCount(s32 player) {
    extern M2C_UNK gPlayerUnitCounts;
    return M2C_FIELD(&gPlayerUnitCounts, u8 *, player);
}

/* Recount the map's properties into the per-owner grid (gEditorUnitCounts) and
 * cache the total property count in the map editor state. */
void CacheEditorPropertyCount(void) {
    s8 CountMapProperties(M2C_UNK *);
    extern M2C_UNK gEditorUnitCounts;
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_PROPERTY_COUNT) = CountMapProperties(&gEditorUnitCounts);
}

/* Number of map-editor units in category `categoryIndex` owned by `playerBand`
 * (a negative band sums the category over all five player bands). */
s32 GetEditorUnitCategoryCount(s32 categoryIndex, s32 playerBand) {
    M2C_UNK GetUnitCategoryCount(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK gEditorUnitCounts;
    return GetUnitCategoryCount(&gEditorUnitCounts, categoryIndex, playerBand);
}

/* Total owned properties on the edited map, cached by CacheEditorPropertyCount. */
u8 MapEditor_GetPropertyCount(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_PROPERTY_COUNT);
}

/* Assign the map editor's players to sides: every player slot starts unassigned
 * with its own id, players that have any units (of any category) are put on team
 * 1, and the number of players on team 1 is cached in the editor state. */
void AssignPlayerTeams(void) {
    void SetPlayerTeam(s32, s32);
    void SetPlayerIdForSlot(s32, s32);
    s32 GetPlayerTeam(s32);
    s32 GetCachedPlayerUnitCount(s32);
    s32 GetEditorUnitCategoryCount(s32, s32);
    extern u8 gMapEditorState;
    s32 player;

    for (player = 0; player < MAX_PLAYERS; player++) {
        SetPlayerTeam(player, 0);
        SetPlayerIdForSlot(player, player);
    }
    for (player = 1; player < MAX_PLAYERS; player++) {
        if (GetCachedPlayerUnitCount(player) > 0) SetPlayerTeam(player, 1);
        if (GetEditorUnitCategoryCount(2, player) > 0) SetPlayerTeam(player, 1);
        if (GetEditorUnitCategoryCount(3, player) > 0) SetPlayerTeam(player, 1);
        if (GetEditorUnitCategoryCount(4, player) > 0) SetPlayerTeam(player, 1);
    }
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_PLAYER_COUNT) = 0;
    for (player = 0; player < MAX_PLAYERS; player++) {
        if (GetPlayerTeam(player) == 1) M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_PLAYER_COUNT)++;
    }
}

/* Whether a player is on a team: for players 1..4, whether that player's team is
 * set; for the special player -1, whether the edited map has a team at all, i.e.
 * at least MAP_EDITOR_TEAM_MIN_PLAYERS players in use. */
u8 MapEditor_PlayerHasTeam(s32 player) {
    s32 GetPlayerTeam();
    extern u8 gMapEditorState;
    u8 onTeam;
    u8 hasTeam;

    if (player < 0) {
        if ((u32) M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_PLAYER_COUNT) >= MAP_EDITOR_TEAM_MIN_PLAYERS) {
            hasTeam = 1;
        } else {
            hasTeam = 0;
        }
        return hasTeam;
    }
    if (GetPlayerTeam(player) != 0) {
        onTeam = 1;
    } else {
        onTeam = 0;
    }
    return onTeam;
}

/* Recompute the map editor's cached per-player unit and property counts and
 * reassign the players' teams from them. */
void RefreshMapEditor(void) {
    void CachePlayerUnitCounts(void);
    void AssignPlayerTeams(void);
    void CacheEditorPropertyCount(void);
    CachePlayerUnitCounts();
    CacheEditorPropertyCount();
    AssignPlayerTeams();
}

/* Whether the map being edited differs from the one it was loaded from
 * (MAP_EDITOR_MODIFIED). */
u8 MapEditor_IsMapModified(void) {
    extern u8 gMapEditorState;
    return M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_MODIFIED);
}

/* Mark the map as edited, or clear the flag once the edit has been saved
 * (MAP_EDITOR_MODIFIED). */
void MapEditor_SetMapModified(s32 modified) {
    extern u8 gMapEditorState;
    M2C_FIELD(&gMapEditorState, u8 *, MAP_EDITOR_MODIFIED) = modified;
}

/* Load the map editor's explosion sprite sheet: reset the effect sprite pool,
 * then load the "bakuhatu_edit" sheet into palette slot 0. */
void MapEditor_LoadExplosionSprite(void) {
    void ResetEffectSpritePool(void);
    void LoadEffectSpriteSheet(void *sheetName, s32 paletteSlot);
    extern u8 gMapEditorExplosionName[];

    ResetEffectSpritePool();
    LoadEffectSpriteSheet(gMapEditorExplosionName, 0);
}

