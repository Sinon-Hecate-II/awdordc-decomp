/* Split from ov000_02171774.c; original range 0x021725C8–0x02172754. */
#include "common.h"
#include "ds3dsprite.h"
static inline void InitEntry724dc(void *q) {
s32 j;void *t;
M2C_FIELD(q,s32 *,0)=0; M2C_FIELD(q,s32 *,4)=0; M2C_FIELD(q,s32 *,8)=0; M2C_FIELD(q,s32 *,12)=0;
M2C_FIELD(q,s32 *,0x28)=1; M2C_FIELD(q,s32 *,0x2c)=0;
M2C_FIELD(q,u8 *,0x30)=0; M2C_FIELD(q,u8 *,0x31)=0; M2C_FIELD(q,u8 *,0x33)=0;
j=0; M2C_FIELD(q,u8 *,0x34)=0;
inner: t=(u8*)q+(j<<2); j++; M2C_FIELD(t,s32 *,0x10)=0; if(j<6) goto inner;

}

void func_ov000_02171774(void *p);

#pragma opt_strength_reduction off
void func_ov000_02171a68(void *arg0);
#pragma opt_strength_reduction reset
/* Tear down the rule_confirm window: clear its two overlay layers on the current
 * engine, mark both dirty so the engine uploads them empty, and play the close
 * sound. */
void UnloadRuleConfirmWindow(void);

/* Update callback that lets a sprite's animation continue as soon as the player
 * presses B (the "press B to skip" handler). */
void ResumeAnimationOnB(void *sprite);

/* Open the map info screen from the map menu: start the layer-7 script that
 * holds the map view still, loads the players' army graphics, draws the map's
 * rule/income information and waits for B before releasing the map. */
void OpenMapInfoScreen(void);

/* Intentionally empty; nothing references it (a stray no-op placed just after
 * OpenMapInfoScreen). */
void OpenMapInfoScreenNoOp(void);

/* Intentionally empty; nothing references it (a stray map-info-screen no-op just
 * after OpenMapInfoScreenNoOp). */
void OpenMapInfoScreenNoOp2(void);

/* Return the terrain info context singleton passed to the terrain-definition
 * accessors (which currently ignore it). */
M2C_UNK *GetTerrainInfoContext(void);

/* Tile graphic id of terrain kind `terrainId`, the "graphic" field (+0x00) of its
 * 0x20-byte entry in the terrain-definition table. `context` (the terrain info
 * context) is not used here. */
s32 GetTerrainGraphic(void *context, s32 terrainId);

/* The icon id of terrain kind `terrainId`: the icon field of its 0x20-byte
 * terrain-definition record.  Zero when the terrain has no icon.  The context
 * argument is unused. */
s32 GetTerrainIcon(void *context, s32 terrainId);

/* Palette pointer for terrain kind `terrainId`'s info banner, from the terrain
 * definition table's palette field, for the default map tilesets (0,5,7,8,9).
 * `context` (the terrain info context) is unused. */
s32 GetTerrainNamePalette(void *context, s32 terrainId);

/* The terrain palette used by tileset kinds 3, 4 and 6: the alternate palette
 * field of terrain kind `terrainId`'s 0x20-byte terrain-definition record.  The
 * context argument is unused. */
s32 GetTerrainPaletteAlt(void *context, s32 terrainId);

/* Palette pointer for terrain kind `terrainId`'s info banner, from the terrain
 * definition table's palette field, for map tileset 1. `context` is unused. */
s32 GetTerrainNamePaletteTileset1(void *context, s32 terrainId);

/* Palette pointer for terrain kind `terrainId`'s info banner, from the terrain
 * definition table's palette field, for map tileset 2. `context` is unused. */
s32 GetTerrainNamePaletteTileset2(void *context, s32 terrainId);

/* Index of a terrain kind's name graphic in the terrain-definition table, or -1
 * when the terrain has no name graphic. The definitions are 0x20 bytes apart, so
 * this s16 field runs through the table with a stride of 16 elements. */
s16 GetTerrainNameGraphicIndex(void *context, s32 terrainId);

/* The localized-name text id of terrain kind `terrainId`: the name id field of
 * its 0x20-byte terrain-definition record, drawn by DrawTerrainInfoBanner.  The
 * context argument is unused. */
s32 GetTerrainNameId(void *context, s32 terrainId);

#pragma opt_strength_reduction off
void *Ov000_InfoPanel_Create(void *arg0);
#pragma opt_strength_reduction reset

/* Free the heap-backed entries pointer at offset 0x18 and return the original information panel object. */
void *Ov000_InfoPanel_FreeEntries(void *arg0) {
    M2C_UNK MemFree(s32);
    MemFree(M2C_FIELD(arg0, s32 *, 0x18));
    return arg0;
}

/* Start a redraw of the info panel: clear the sub screen's three 3D sprite
   layers so the panel is rebuilt from scratch, mark layer 1 dirty and put the
   panel into its redraw state (2) with its counter cleared. */
void Ov000_InfoPanel_Refresh(void *panel) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Clear3DSpriteLayer(2);
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(0);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_LAYER1);
    M2C_FIELD(panel, s32 *, 4) = 2;
    M2C_FIELD(panel, s32 *, 8) = 0;
    gCur3DSpriteEngine = savedEngine;
}

/* Entry thunk: remove the live map-view sprites (forwards to the main module). */
void RemoveMapViewSpritesEntry(void) {
    M2C_UNK RemoveMapViewSprites();
    RemoveMapViewSprites();
}

/* Update an entry's state machine: handle pending states, refresh data, re-evaluate readiness. */
void Ov000_InfoPanel_Update(void *entry) {
    extern void *g3DSpriteEngineSub;
    switch (M2C_FIELD(entry, s32 *, 4)) {
    case 0:
        break;
    case 1:
        RemoveMapViewSprites(entry);
        ClearTileRect(M2C_FIELD(g3DSpriteEngineSub, void **, 0x24), 32, 32);
        RedrawTerrainInfoPanel(entry);
        DrawMapInfoWindow(entry);
        M2C_FIELD(entry, s32 *, 8) = 0;
        M2C_FIELD(entry, s32 *, 12) = 0;
        M2C_FIELD(entry, s32 *, 4) = 0;
        break;
    case 2:
        RedrawTerrainInfoPanel(entry);
        DrawMapInfoWindow(entry);
        M2C_FIELD(entry, s32 *, 8) = 0;
        M2C_FIELD(entry, s32 *, 12) = 0;
        M2C_FIELD(entry, s32 *, 4) = 0;
        break;
    }
    func_ov000_02173468(entry);
    if (!GetTerrainIcon(GetTerrainInfoContext(), *M2C_FIELD(entry, s32 **, 0x18))
        && !M2C_FIELD(entry, u8 *, 0x15)) {
        func_ov000_02172dc0(entry);
    }
    func_ov000_02172e90(entry);
    if (Ov000_InfoPanel_UpdateData(entry)) {
        M2C_FIELD(entry, s32 *, 4) = 1;
    }
}

/* Show `terrainId` in the info panel: store it as the terrain of the panel's
 * record block, refresh the panel's data and, when the panel is idle, queue its
 * redraw (draw mode 1). */
void Ov000_InfoPanel_SetTerrain(void *panel, s32 terrainId) {
    M2C_UNK Ov000_InfoPanel_UpdateData(void *);
    *M2C_FIELD(panel, s32 **, OV000_INFO_PANEL_RECORDS) = terrainId;
    Ov000_InfoPanel_UpdateData(panel);
    if (M2C_FIELD(panel, s32 *, OV000_INFO_PANEL_DRAW_MODE) == 0) {
        M2C_FIELD(panel, s32 *, OV000_INFO_PANEL_DRAW_MODE) = 1;
    }
}

