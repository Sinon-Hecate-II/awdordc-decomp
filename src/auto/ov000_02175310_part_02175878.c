/* Split from ov000_02175310.c; original range 0x02175878–0x021759B8. */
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
void FillUnitInfo(void *arg0, void *arg1);
#pragma pop
void FillUnitKindInfo(void *entry, s32 templateIndex, s32 statIndex);

/* Draws the info window panel backdrop: decompresses the graphics set for the
   window's current mode into the sub engine's tile buffer, recolours it, and adds
   the two extra unit-type icons when the entry's stat index asks for them. */
void DrawInfoPanelBackdrop(void *entry);

#pragma push
#pragma optimization_level 4
void func_ov000_02175878(void *arg0) {
    void CopyToObjPaletteShadow(void *, s32, s32);
    M2C_UNK LoadGraphicsBlock(M2C_UNK *, s32);
    void DrawLocalizedText(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, u16, u16);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    extern u8 data_ov000_021ae2a0[];
    extern u8 *data_ov000_021dec34[][4];
    extern s32 data_ov000_021debc8[];
    u8 local[6];
    u8 flag;
    u8 idx;
    s32 palette;
    void *saved;
    s32 color;
    s32 base;
    u8 *graphics;

    local[0] = data_ov000_021ae2a0[0];
    local[1] = data_ov000_021ae2a0[1];
    local[2] = data_ov000_021ae2a0[2];
    local[3] = data_ov000_021ae2a0[3];
    local[4] = data_ov000_021ae2a0[4];
    local[5] = data_ov000_021ae2a0[5];
    palette = local[M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x60)] << 5;
    color = M2C_FIELD(arg0, s32 *, 0) ? 0xA3 : 0x103;
    flag = M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0) != 0;
    idx = palette;
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    graphics = data_ov000_021dec34[M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 4)][flag + 2];
    base = M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x10);
    if (M2C_FIELD(arg0, s32 *, 0)) {
        base += 0x20;
    } else {
        base += 0xA40;
    }
    LoadGraphicsBlock((M2C_UNK *)graphics, base);
    CopyToObjPaletteShadow(data_ov000_021dec34[M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 4)][flag] + idx, 0x180, 0x20);
    DrawLocalizedText(2, 0xD, 1, data_ov000_021debc8[M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 4)], 0xF000, color);
    gCur3DSpriteEngine = saved;
}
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
