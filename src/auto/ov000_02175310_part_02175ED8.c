/* Split from ov000_02175310.c; original range 0x02175ED8–0x02175FB0. */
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
void func_ov000_02175878(void *arg0);
#pragma pop
/* Fill the 9x9 tile frame around the unit's portrait on the sub engine: tile 0x52
 * when the entry's flag is set, plain tile 1 otherwise. */
void DrawInfoPanelUnitFrame(s32 *entry);

void func_ov000_02175ed8(void *arg0) {
    M2C_UNK MI_CpuCopy32(s32, s32);
    s32 GetNameGraphicFile(M2C_UNK);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    extern s16 data_ov000_021deb46[];
    void *temp_r4;
    s16 temp_r6;
    s32 source;

    temp_r4 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    temp_r6 = data_ov000_021deb46[M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x4)];
    if (temp_r6 != -1) {
        source=GetNameGraphicFile(3);
        MI_CpuCopy32(source + temp_r6 * 0x4E0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0x2880);
    }
    source=GetNameGraphicFile(4);
    MI_CpuCopy32(source + 0x1C0 * M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), volatile s32 *, 0x58), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0x2D60);
    source=GetNameGraphicFile(4);
    MI_CpuCopy32(source + 0x1C0 * M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), volatile s32 *, 0x5C), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0x2F20);
    gCur3DSpriteEngine = temp_r4;
}
#pragma opt_strength_reduction off
/* Draws the per-unit status panel of the map info window: picks the graphics set
 * for the window's current mode, uploads the gauge tiles, then draws the stat
 * bar and number, the unit-type icon and the team-coloured tiles for `entry`. */
void Ov000Info_DrawUnitPanel(void *entry);
#pragma opt_strength_reduction reset
