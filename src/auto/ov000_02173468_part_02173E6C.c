/* Split from ov000_02173468.c; original range 0x02173E6C–0x021743F0. */
#include "common.h"
typedef struct EngineFlags_02173f78 { u8 unk_0[0x46]; u8 bg0:1,bg1:1,bg2:1,unk:5; } EngineFlags_02173f78;
typedef struct SpriteEngine_02173f78 { u8 unk_0[0x1c]; u8 *tiles; u8 unk_20[0x10]; u8 *sprites; } SpriteEngine_02173f78;
typedef struct PlayerUI_02173f78 { u8 unk_0[0x6c]; u32 sprite:8; u32 unk_6c:24; } PlayerUI_02173f78;
typedef struct { s32 values[8]; } StatsOrder1734;
typedef struct { s32 values[6]; } StatsDigits1734;
typedef struct { s32 first, second, hp, ammo; StatsDigits1734 digits; s32 count, other; u8 flags[5]; } StatsRecord1734;

#pragma push
#pragma optimization_level 4
void func_ov000_02173468(void *arg0);
#pragma pop
/* Whether the info panel draws its button-hint tiles: a unit's info must be
 * shown, the map view must not be held and no map input mode may be active. */
u8 Ov000_InfoPanel_ShouldShowHints(void *panel) {
    s32 GetMapViewHoldCount();
    s32 GetMapInputState();
    u8 showHints;

    if (M2C_FIELD(panel, u8 *, OV000_INFO_PANEL_HAS_UNIT) == 0) {
        return 0U;
    }
    if (GetMapViewHoldCount() != 0) {
        return 0U;
    }
    if (GetMapInputState() == 0) {
        showHints = 1;
    } else {
        showHints = 0;
    }
    return showHints;
}

/* Allocate the ov000 map info window's two panels (the unit-statistics window
 * and the terrain/unit info panel), put the window in the idle state and record
 * the language it was created with. */
Ov000InfoMenu *Ov000_InfoWindow_Init(Ov000InfoMenu *menu) {
    void *MemAlloc(s32);
    void *Ov000_StatsWindow_Create(void *);
    void *Ov000_InfoPanel_Create(void *);
    s32 GetLanguage(void);
    void *p;

    menu->statsWindow = 0;
    menu->panel = 0;
    menu->state = OV000_INFO_IDLE;
    menu->pendingState = 0;
    menu->refresh = 0;
    menu->trigger = 1;
    menu->pressed = 0;
    menu->hasUnit = 0;
    menu->prevMode = 0;
    menu->cursorX = -1;
    menu->cursorY = -1;
    *(u8 *)&menu->animFrame = 255; /* -1: the cursor does not blink yet */
    p = MemAlloc(20);
    if (p) p = Ov000_StatsWindow_Create(p);
    menu->statsWindow = p;
    p = MemAlloc(28);
    if (p) p = Ov000_InfoPanel_Create(p);
    menu->panel = p;
    menu->language = GetLanguage();
    return menu;
}

/* Free both panels of the ov000 map info window: the unit-statistics window's
 * panel descriptor and then the terrain/unit info panel's entry table, leaving
 * the window object itself to its caller. */
void *Ov000_InfoWindow_FreePanels(Ov000InfoMenu *menu) {
    M2C_UNK MemFree(s32);
    M2C_UNK Ov000_InfoPanel_FreeEntries(s32);
    M2C_UNK Ov000_StatsWindow_FreePanel(s32);
    s32 statsWindow;
    s32 panel;

    statsWindow = (s32)menu->statsWindow;
    if (statsWindow != 0) {
        Ov000_StatsWindow_FreePanel(statsWindow);
        MemFree(statsWindow);
    }
    panel = (s32)menu->panel;
    if (panel != 0) {
        Ov000_InfoPanel_FreeEntries(panel);
        MemFree(panel);
    }
    return menu;
}

#pragma opt_if-conversion on
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Loads and wires up all the graphics of the ov000 unit/terrain info window: it
 * points the window's sprite engine at the loaded sub engine and configures its
 * display and background layers, loads the four players' face textures and
 * palettes, then opens the cg_group archive and stages its faces, tiles, palettes
 * and name sheets before starting the open-screen transition. */
void Ov000_InfoWindow_LoadAssets(void *infoWindow) {
    M2C_UNK MI_CpuFill32(M2C_UNK, s32, M2C_UNK);
    M2C_UNK MI_CpuCopy32(s32, s32, s32);
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK LoadFileToAddress(M2C_UNK *, s32);
    M2C_UNK LoadFileToSpriteBuffer(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK OpenNarcArchive();
    M2C_UNK CloseNarcArchive();
    M2C_UNK LoadNarcFileDecompressed(s32, s32);
    M2C_UNK Apply3DSpriteLayout(M2C_UNK *);
    M2C_UNK Load3DSpritePattern(M2C_UNK, M2C_UNK, s32, M2C_UNK);
    M2C_UNK LoadScenePanelPalette(M2C_UNK);
    M2C_UNK LoadFaceTexture(u8, s32, s32);
    M2C_UNK LoadFacePalette(u8, M2C_UNK, M2C_UNK, u16, s32);
    s32 GetUnitIconTileTable();
    s32 GetUnitIconTileCount();
    M2C_UNK LoadSpriteResource(M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK CreateScreenTransitions(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 GetUiColor(M2C_UNK);
    M2C_UNK CreateMapModeSubWallpaperSprite(M2C_UNK, M2C_UNK);
    s32 GetLocalizedFileName(M2C_UNK *);
    extern void **gCurrentMap;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK gOv000FaceTileOffsets;
    extern M2C_UNK gOv000InfoSpriteLayout;
    extern M2C_UNK gOv000InfoDir;
    extern M2C_UNK gOv000CgGroupNarc;
    extern M2C_UNK gOv000MapInfoCg;
    extern M2C_UNK gOv000UnitInfoCg;
    extern M2C_UNK gOv000InfoObjCg;
    extern M2C_UNK gOv000MiniButtonXCg;
    extern M2C_UNK gOv000MapInfoTiles;
    extern M2C_UNK gOv000UnitInfoPalette;
    extern M2C_UNK gOv000MapInfoPalette;
    extern M2C_UNK gOv000MiniButtonPalette;
    extern M2C_UNK gOv000TerrainNameCl;
    extern M2C_UNK gOv000UnitNameCl;
    extern M2C_UNK gOv000WeaponNameCl;
    extern M2C_UNK gOv000DangerUnitCl;
    u16 *volatile ctl1C;
    u16 *volatile ctl18;
    u16 *volatile ctl14;
    u16 *volatile ctl10;
    u16 *volatile ctlC;
    u16 *volatile ctl8;
    void *savedEngine;
    register s32 copyDest;
    register s32 copyBytes;
        u16 *dispReg;
    u16 *dispReg2;
    u16 *dispReg3;
    u16 *dispReg4;
    u16 *dispReg5;
    u16 *dispReg6;
    register s32 player;
register s32 playerRecord;
    register u8 faceSpriteId;
    u8 paletteFlags;
    register s32 tiles;
    register s32 palette;

    M2C_FIELD(infoWindow, s32 *, 8) = 1;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Apply3DSpriteLayout(&gOv000InfoSpriteLayout);
    dispReg = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    ctl1C = dispReg;
    *ctl1C = *ctl1C & ~0x10;
    dispReg2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    ctl18 = dispReg2;
    *ctl18 = *ctl18 & ~0x20;
    dispReg3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    ctl14 = dispReg3;
    *ctl14 = *ctl14 & ~0x40;
    dispReg4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    ctl10 = dispReg4;
    *ctl10 = *ctl10 | 0x80;
    dispReg5 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    ctlC = dispReg5;
    *ctlC = *ctlC & ~0x100;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3C) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x44) = 0;
    dispReg6 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    ctl8 = (u16 *)((u8 *)dispReg6 + 0x12);
    *ctl8 = *ctl8 & ~0xC0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x51) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x52) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x53) = 0;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 1;
    ((EngineFlags_02173f78 *)gCur3DSpriteEngine)->bg1 = 1;
    ((EngineFlags_02173f78 *)gCur3DSpriteEngine)->bg2 = 1;
    CreateMapModeSubWallpaperSprite(3, 0xE);
    MI_CpuFill32(0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xC), 0x40);
    player = 0;
    do {
        playerRecord = ((player + 1) * 0x8C) + ((s32)*gCurrentMap + 0x67A4);
        if (M2C_FIELD(playerRecord, u8 *, 0x1E) != 0) {
            faceSpriteId = ((PlayerUI_02173f78 *)playerRecord)->sprite;
            LoadFaceTexture(faceSpriteId, 0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xC) + (M2C_FIELD(&gOv000FaceTileOffsets,u16 *,player*2) << 6));
            if (M2C_FIELD(playerRecord, u8 *, 0x1C) != 0) {
                paletteFlags = 8;
            } else {
                paletteFlags = 0;
            }
            LoadFacePalette(faceSpriteId, 0, 2, player, (paletteFlags & 0xFF));
        }
        player += 1;
    } while ((s32) player < 4);
    SetFileDirectory(&gOv000InfoDir);
    GetLocalizedFileName(&gOv000CgGroupNarc);
    OpenNarcArchive();
    LoadNarcFileDecompressed(GetLocalizedFileName(&gOv000MapInfoCg), M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x14));
    LoadNarcFileDecompressed(GetLocalizedFileName(&gOv000UnitInfoCg), M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x14) + 0x3000);
    Load3DSpritePattern(0x800, 1, GetUiColor(9), 2);
    tiles = (s32)((SpriteEngine_02173f78 *)gCur3DSpriteEngine)->tiles;
    LoadSpriteResource(1, 0, 0, tiles + 0x1000);
    tiles = (s32)((SpriteEngine_02173f78 *)gCur3DSpriteEngine)->tiles;
    LoadSpriteResource(1, 0, 2, tiles + 0x1180);
    LoadNarcFileDecompressed(GetLocalizedFileName(&gOv000InfoObjCg), (s32)((SpriteEngine_02173f78 *)gCur3DSpriteEngine)->tiles + 0x1400);
    LoadFileToAddress(&gOv000MiniButtonXCg, (s32)((SpriteEngine_02173f78 *)gCur3DSpriteEngine)->tiles + 0x2800);
    copyBytes = GetUnitIconTileCount() << 5;
    copyDest = M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0xE0;
    tiles = GetUnitIconTileTable();
    MI_CpuCopy32(tiles, copyDest + 0x3000, copyBytes);
    CloseNarcArchive();
    LoadFileToSpriteBuffer(&gOv000MapInfoTiles, 0, 0x80);
    LoadFileToSpriteBuffer(&gOv000UnitInfoPalette, 0x160, 0x20);
    LoadScenePanelPalette(0xF);
    LoadFileToSpriteBuffer(&gOv000MapInfoPalette, 0x2C0, 0x20);
    palette = M2C_FIELD(gCur3DSpriteEngine, s32 volatile *, 0x30);
    LoadSpriteResource(1,2,1,palette+0x300);
    palette = M2C_FIELD(gCur3DSpriteEngine, s32 volatile *, 0x30);
    LoadSpriteResource(1,2,2,palette+0x340);
    LoadFileToSpriteBuffer(&gOv000MiniButtonPalette, 0x360, 0x20);
    LoadFileToSpriteBuffer(&gOv000TerrainNameCl, 0x380, 0x20);
    LoadFileToSpriteBuffer(&gOv000UnitNameCl, 0x3A0, 0x20);
    LoadFileToSpriteBuffer(&gOv000WeaponNameCl, 0x3C0, 0x20);
    LoadFileToSpriteBuffer(&gOv000DangerUnitCl, 0x3E0, 0x20);
    gCur3DSpriteEngine = savedEngine;
    CreateScreenTransitions(0, 0x10, 1, 7);
}
/* Intentionally empty map-info-window teardown hook, run by
 * Ov000_InfoWindow_Destroy before the panels are freed; does nothing here. */
void Ov000_InfoWindow_DestroyNoOp(void *infoWindow) {

}
