/* Split from ov000_02172754.c; original range 0x02173058–0x02173468. */
#include "common.h"
#include "battle_map.h"
typedef struct PaletteIndices { u8 values[6]; } PaletteIndices;
typedef struct ArmyInfoCoStatus {
    u32 face : 8;
    u32 : 13;
    u32 power : 11;
} ArmyInfoCoStatus;
static inline u16 *ScenePalette(u32 n) { extern void *gCur3DSpriteEngine; return (u16 *)(M2C_FIELD(gCur3DSpriteEngine,u8 **,0x30)+((n<<5)&~1)); }
extern s32 data_ov000_021b976c, data_ov000_021b9bec, data_ov000_021bb06c, data_ov000_021b9c6c, data_ov000_021b99ec, data_ov000_021bb1ec;
extern void *g3DSpriteEngineSub;
extern void *gCur3DSpriteEngine;
extern void **gCurrentMap;extern M2C_UNK gInfoFrameGfxUnset, gInfoFrameGfxEnglish, gInfoFrameGfxFrench, gInfoFrameGfxGerman, gInfoFrameGfxItalian, gInfoFrameGfxSpanish;
extern M2C_UNK data_ov000_021d841c, data_ov000_021b8f5c;

#pragma opt_strength_reduction off
s32 Ov000_InfoPanel_UpdateData(void *arg0);
#pragma opt_strength_reduction reset
/* Uploads the info window's frame graphics for the window's language
   (LANGUAGE_*) into the sub screen's tile buffer. */
void DrawInfoWindowFrame(void *unused);

/* Draw the selected terrain's banner: its graphic, the tileset-specific tiles
   and its localized name. */
void DrawTerrainInfoBanner(void *entry);

/* Draw the selected terrain's icon into the info window's tile layer 1: the
 * window flag picks the tile base (0x52 or 1) and the icon is drawn in palette
 * bank 4, but only when the terrain has an icon. */
void DrawTerrainInfoIcon(void *window);

void func_ov000_02172dc0(void *p);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov000_02172e90(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Uploads the selected terrain's name graphic into the sub screen's name tile
 * buffer. The graphic index comes from the terrain definition table; -1 means
 * the terrain has no name graphic. */
void DrawTerrainInfoNameGraphic(void *panel) {
    s32 GetTerrainInfoContext();
    s32 GetTerrainNameGraphicIndex(s32, s32);
    s32 GetNameGraphicFile(s32);
    void MI_CpuCopy32(s32, s32, u32);
    s32 dest;
    void *saved;
    s32 index;
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    index = GetTerrainNameGraphicIndex(GetTerrainInfoContext(), *M2C_FIELD(panel, s32 **, 0x18));
    dest = M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0x2880;
    if (index != -1) MI_CpuCopy32(GetNameGraphicFile(2) + (s16)index * 0x4e0, dest, 0x4e0);
    gCur3DSpriteEngine = saved;
}

#pragma opt_strength_reduction off
/* Draws one row per active player in the map info window: the player's army
 * emblem sprite (its table chosen by the info window's view) followed by the
 * player's army label element. */
void DrawPlayerArmyList(void *info) {
    M2C_UNK Clear3DSpriteLayer(s32);
    M2C_UNK DrawTilemapBlock(s32, s32, u16, s32);
    void FillFaceTileMap(u32, s32, s32, s32, u16, u16, u8);
    u32 GetInfoWindowLanguage();
    extern u8 gArmyPaletteIndices[12];
    extern u16 gPlayerLabelTiles[4];
    extern M2C_UNK gArmyIconSprite0, gArmyIconSprite1, gArmyIconSprite2, gArmyIconSprite3, gArmyIconSprite4, gArmyIconSprite5;

    void *saved;
    u8 paletteIndices[6];
    M2C_UNK *sprite;
    s32 player;
    s32 dst;
    M2C_UNK *playerState;
    s32 stateOff;
    s32 rowOff;
    s32 row;

    paletteIndices[0] = gArmyPaletteIndices[0];
    paletteIndices[1] = gArmyPaletteIndices[1];
    paletteIndices[2] = gArmyPaletteIndices[2];
    paletteIndices[3] = gArmyPaletteIndices[3];
    paletteIndices[4] = gArmyPaletteIndices[4];
    paletteIndices[5] = gArmyPaletteIndices[5];
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Clear3DSpriteLayer(0);
    player = 0;
    stateOff = 0;
    rowOff = 0;
    row = 2;
    do {
        playerState = (M2C_UNK *)((player + 1) * MAP_PLAYER_STRIDE + ((s32)*gCurrentMap + MAP_PLAYER_STATES));
        if (M2C_FIELD(M2C_FIELD(info, s32 *, 0x18) + stateOff, u8 *, 0x6f) != 0) {
            dst = M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28) + 0xac + rowOff * 2;
            switch (GetInfoWindowLanguage()) {
            case 0: sprite = &gArmyIconSprite0; break;
            case 1: sprite = &gArmyIconSprite1; break;
            case 2: sprite = &gArmyIconSprite2; break;
            case 3: sprite = &gArmyIconSprite3; break;
            case 4: sprite = &gArmyIconSprite4; break;
            case 5: sprite = &gArmyIconSprite5; break;
            default: sprite = &gArmyIconSprite0; break;
            }
            DrawTilemapBlock((s32)sprite, dst, (u16)(M2C_FIELD(playerState, u8 *, PLAYER_REC_ARMY_STATE) << 5), paletteIndices[M2C_FIELD(playerState, u8 *, PLAYER_REC_ARMY_INDEX)]);
            FillFaceTileMap(0, 0x1a, row, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20), gPlayerLabelTiles[player], (u16)player, 0);
            rowOff += 0xa0;
            row += 5;
        }
        stateOff += 0x38;
        player++;
    } while (player < 4);
    gCur3DSpriteEngine = saved;
}
#pragma opt_strength_reduction reset
/* Redraw the map info panel's terrain name graphic and, when a terrain is
 * selected, its banner; then flip the panel's two-way display selector for the
 * next redraw. */
void RedrawTerrainInfoPanel(void *panel) {
    void DrawTerrainInfoBanner(void *);
    void DrawTerrainInfoNameGraphic();
    DrawTerrainInfoNameGraphic();
    if (M2C_FIELD(panel, u8 *, OV000_INFO_PANEL_NO_TERRAIN) != 0) {
        return;
    }
    DrawTerrainInfoBanner(panel);
    M2C_FIELD(panel, s32 *, 0) = (s32) (1 - M2C_FIELD(panel, s32 *, 0));
}

/* Draws the map info window on the lower screen: first the window frame, then
 * either the selected terrain's icon or the map overview (cleared preview area,
 * terrain preview centred with its name drawn below), then one row per player. */
void DrawMapInfoWindow(void *window) {
    void ClearTileRect(M2C_UNK, s32, s32);
    s32 DrawTextLine(s32, s32, s32, s32, s32, s32);
    void DrawMapPreview(M2C_UNK, M2C_UNK, s32, s32);
    void SetFrameRect(s32, s32, s32, s32);
    s32 GetCurrentMapName(void);
    void DrawInfoWindowFrame(void *);
    void DrawTerrainInfoIcon(void *);
    void DrawPlayerArmyList(void *);
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern void **gCurrentMap;

    void *savedEngine;
    void **map;
    s32 previewWidth;
    s32 previewHeight;
    u32 left;
    u32 top;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    M2C_FIELD(M2C_FIELD(g3DSpriteEngineSub, void **, 0), s16 *, 0x38) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), s16 *, 0x40) = 0;
    DrawInfoWindowFrame(window);
    if (M2C_FIELD(window, u8 *, 0x15) == 0) {
        DrawTerrainInfoIcon(window);
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), s16 *, 0x3A) = 0;
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), s16 *, 0x42) = 0;
    } else {
        ClearTileRect(M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x28) + 0x80, 0x18, 0x14);
        map = *gCurrentMap;
        previewWidth = M2C_FIELD(map, u16 *, MAP_WIDTH) * 4;
        previewHeight = M2C_FIELD(map, u16 *, MAP_HEIGHT) * 4;
        left = 0x58 - (previewWidth / 2);
        top = 0x60 - (previewHeight / 2);
        DrawMapPreview(M2C_FIELD(gCur3DSpriteEngine, M2C_UNK *, 0x10), M2C_FIELD(gCur3DSpriteEngine, M2C_UNK *, 0x24), 1, 10);
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), s16 *, 0x3A) = (s16) (0 - left);
        M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), s16 *, 0x42) = (s16) (0 - top);
        SetFrameRect(left, top, 0x60, 7);
        DrawTextLine(1, 2, 2, GetCurrentMapName(), 0xF000, 0x340);
    }
    DrawPlayerArmyList(window);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 4);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 1);
    gCur3DSpriteEngine = savedEngine;
}

