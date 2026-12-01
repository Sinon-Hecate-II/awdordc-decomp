/* Split from ov000_02175310.c; original range 0x02175310–0x02175878. */
#include "common.h"
typedef struct { u8 value : 6; } UnitKind75310;
typedef struct { u32 value : 8; } UnitByte75310;
typedef struct { s16 v[10]; } Tiles75a20;
typedef struct { s16 v[6]; } TeamTiles75a20;
extern const Tiles75a20 data_ov000_021ae2b2;

/* Initializes a unit entry's nested battle state from a character template and stat table. */
#pragma push
#pragma optimization_level 4
/* Fills the unit info/status struct at entry->0x10 from a live unit pointer:
 * owner, template, selected state, attack availability and all displayed stats. */
void FillUnitInfo(void *arg0, void *arg1) {
    extern s32 *gCurrentMap;
    void *entry = arg0;
    void *unit = arg1;
    s32 kind;
    s32 owner, tmp2, value;
    void *unusedState;

    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x8) = GetMapUnitKind(unit);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x50) = GetUnitOwner(unit);
    owner = GetUnitOwner(unit);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x0) = (s32)M2C_FIELD((owner * 0x8C) + *gCurrentMap, u8 *, 0x67CD);
    if (IsUnitSelected(unit) != 0) {
        tmp2 = GetUnitOwner(unit);
        M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0xC) = (s32)((UnitByte75310 *)((tmp2 * 0x8C) + *gCurrentMap + 0x6810))->value;
    } else {
        M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0xC) = -1;
    }
    owner = GetMoveRangeCommanderId(M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x50), M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    if (owner != -1) M2C_FIELD(M2C_FIELD(entry, void **, 0x10), u8 *, 0x49) = 1;
    else M2C_FIELD(M2C_FIELD(entry, void **, 0x10), u8 *, 0x49) = 0;

    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x10) = Main_GetUnitAmmo(unit);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x14) = GetUnitMaxAmmo(unit);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x18) = GetUnitFuel(unit);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x1C) = GetUnitMaxFuel(unit);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x20) = GetUnitStatDamageBonus(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x24) = GetUnitAttackPowerStatBonus(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    kind = ((UnitKind75310 *)unit)->value;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x28) = GetUnitKindMoveRange((s32)kind);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x2C) = GetUnitMoveBonus(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    kind = ((UnitKind75310 *)unit)->value;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x30) = GetUnitKindMinAttackRange((s32)kind);
    kind = ((UnitKind75310 *)unit)->value;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x34) = GetUnitKindMaxAttackRangeThunk((s32)kind);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x38) = GetUnitAttackRangeBonus(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x3C) = GetUnitOwnerGroup(unit);
    kind = ((UnitKind75310 *)unit)->value;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x40) = GetUnitKindByte0((s32)kind);
    value = GetUnitTerrainBonus(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    tmp2 = GetUnitTerrainPenalty(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2));
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x44) = value + tmp2;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x4C) = GetUnitHealth(unit);
    kind = ((UnitKind75310 *)unit)->value;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x54) = GetUnitKindMoveType((s32)kind);

    value = GetPlayerArmyVariantIfSet(GetUnitOwner(unit));
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s8 *, 0x48) = (s8)value;
    owner = M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x50);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x60) = (s32)M2C_FIELD((owner * 0x8C) + *gCurrentMap, u8 *, 0x67C1);
    kind = ((UnitKind75310 *)unit)->value;
    BuildUnitRecommendations(entry, (s32)kind);
    if (M2C_FIELD(entry, s32 *, 4) == 0) {
        M2C_FIELD(entry, s32 *, 4) = 1;
    }
}
#pragma pop
/* Populate the unit information panel from a unit-kind template and the selected player record: ammo, fuel, movement, attack range, movement type, and recommended units. */
void FillUnitKindInfo(void *entry, s32 templateIndex, s32 statIndex) {
    s32 GetUnitKindByte0(s32);
    s32 GetUnitKindMoveRange(s32);
    s32 GetUnitKindMaxAttackRangeThunk(s32);
    s32 GetUnitKindMinAttackRange(s32);
    s32 GetUnitKindMaxFuel(s32);
    s32 GetUnitKindMaxAmmo(s32);
    s32 GetUnitKindMoveType(s32);
    M2C_UNK BuildUnitRecommendations(void *, s32);
    extern s32 *gCurrentMap;
    void *state;

    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 8) = statIndex;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x50) = templateIndex;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0) = (s32) M2C_FIELD(((templateIndex * 0x8C) + *gCurrentMap), u8 *, 0x67CD);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0xC) = -1;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s8 *, 0x49) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x10) = GetUnitKindMaxAmmo(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x14) = GetUnitKindMaxAmmo(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x18) = GetUnitKindMaxFuel(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x1C) = GetUnitKindMaxFuel(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x20) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x24) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x28) = GetUnitKindMoveRange(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x2C) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x30) = GetUnitKindMinAttackRange(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x34) = GetUnitKindMaxAttackRangeThunk(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x38) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x3C) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x40) = GetUnitKindByte0(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x44) = 0;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x4C) = 0x63;
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 0x54) = GetUnitKindMoveType(statIndex);
    M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s8 *, 0x48) = 0;
    state = M2C_FIELD(entry, void **, 0x10);
    M2C_FIELD(state, s32 *, 0x60) = (s32) M2C_FIELD(((M2C_FIELD(state, s32 *, 0x50) * 0x8C) + *gCurrentMap), u8 *, 0x67C1);
    BuildUnitRecommendations(entry, statIndex);
    if (M2C_FIELD(entry, s32 *, 4) == 0) {
        M2C_FIELD(entry, s32 *, 4) = 1;
    }
}

/* Draws the info window panel backdrop: decompresses the graphics set for the
   window's current mode into the sub engine's tile buffer, recolours it, and adds
   the two extra unit-type icons when the entry's stat index asks for them. */
void DrawInfoPanelBackdrop(void *entry) {
    M2C_UNK OffsetTileIndices(s32, s32, s32);
    M2C_UNK LoadGraphicsBlock(M2C_UNK *, s32);
    M2C_UNK FillTileRect(s32, s32, s32, u16, s32);
    M2C_UNK SetTileRectPalette(s32, s32, s32, s32);
    u32 GetInfoWindowLanguage();
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK data_ov000_021ae2d0;
    extern M2C_UNK gInfoPanelGfx5;
    extern M2C_UNK gInfoPanelGfx3;
    extern M2C_UNK gInfoPanelGfx2;
    extern M2C_UNK gInfoPanelGfx4;
    extern M2C_UNK gInfoPanelGfx1;
    extern M2C_UNK gInfoPanelGfx0;
    void *savedEngine;
    s32 panelTiles;
    M2C_UNK *gfxRes;

    panelTiles = M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x28);
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    switch (GetInfoWindowLanguage()) {
    case 0:
        gfxRes = &gInfoPanelGfx0;
        break;
    case 1:
        gfxRes = &gInfoPanelGfx1;
        break;
    case 2:
        gfxRes = &gInfoPanelGfx2;
        break;
    case 3:
        gfxRes = &gInfoPanelGfx3;
        break;
    case 4:
        gfxRes = &gInfoPanelGfx4;
        break;
    case 5:
        gfxRes = &gInfoPanelGfx5;
        break;
    default:
        gfxRes = &gInfoPanelGfx0;
        break;
    }
    LoadGraphicsBlock(gfxRes, panelTiles);
    OffsetTileIndices(panelTiles, 0x800, 0x180);
    SetTileRectPalette(panelTiles, 0x20, 0x18, 0xB);
    if (M2C_FIELD(&data_ov000_021ae2d0, u32 *, M2C_FIELD(M2C_FIELD(entry, void **, 0x10), s32 *, 8) * 0xC) == 1) {
        FillTileRect(panelTiles + 0x220, 4, 1, 0x304, 0xB);
        FillTileRect(panelTiles + 0x260, 4, 1, 0x324, 0xB);
    }
    gCur3DSpriteEngine = savedEngine;
}

#pragma push
#pragma optimization_level 4
void func_ov000_02175878(void *arg0);
#pragma pop
/* Fill the 9x9 tile frame around the unit's portrait on the sub engine: tile 0x52
 * when the entry's flag is set, plain tile 1 otherwise. */
void DrawInfoPanelUnitFrame(s32 *entry);

void func_ov000_02175ed8(void *arg0);
#pragma opt_strength_reduction off
/* Draws the per-unit status panel of the map info window: picks the graphics set
 * for the window's current mode, uploads the gauge tiles, then draws the stat
 * bar and number, the unit-type icon and the team-coloured tiles for `entry`. */
void Ov000Info_DrawUnitPanel(void *entry);
#pragma opt_strength_reduction reset
