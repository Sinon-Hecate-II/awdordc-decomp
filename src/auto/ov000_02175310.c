/* 7 functions from 0x02175310 to 0x02175FB0 (ov000), found by ds-decomp. */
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
void DrawInfoPanelUnitFrame(s32 *entry) {
    M2C_UNK FillTileRect(s32, s32, s32, u16, s32);
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedEngine;
    s32 tileBase;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    tileBase = M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x24);
    FillTileRect(tileBase + 0xC6, 9, 9, (u16)(M2C_FIELD(entry, s32 *, 0) ? 0x52 : 1), 0xC);
    gCur3DSpriteEngine = savedEngine;
}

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
void Ov000Info_DrawUnitPanel(void *entry){
M2C_UNK LoadGraphicsBlock(M2C_UNK *,s32); M2C_UNK FillTileRect(s32,s32,s32,u16,s32); s32 HeapAllocBlock(s32); void HeapFreeBlock(s32); void Clear3DSpriteLayer(s32); u32 GetInfoWindowLanguage();
extern void *gCur3DSpriteEngine; extern void *g3DSpriteEngineSub;
extern M2C_UNK gInfoPanelGfx0,gInfoPanelGfx1,gInfoPanelGfx2,gInfoPanelGfx3,gInfoPanelGfx4,gInfoPanelGfx5;
extern u16 data_ov000_021deb10[]; extern u8 data_ov000_021ae2a0[]; extern s8 data_ov000_021dede4[];
Tiles75a20 first; TeamTiles75a20 second; void *saved; u16 tile; s32 temp; s32 i,base; s16 index; s32 gfx,step; M2C_UNK *table;
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
gfx=M2C_FIELD(gCur3DSpriteEngine,s32 *,0x28);
tile=(u16)(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x3c)*3+0x280);base=gfx+0x520;
temp=HeapAllocBlock(0x800);index=(s16)(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x50)-1);
Clear3DSpriteLayer(0);
switch(GetInfoWindowLanguage()){case 0:table=&gInfoPanelGfx0;break;case 1:table=&gInfoPanelGfx1;break;case 2:table=&gInfoPanelGfx2;break;case 3:table=&gInfoPanelGfx3;break;case 4:table=&gInfoPanelGfx4;break;case 5:table=&gInfoPanelGfx5;break;default:table=&gInfoPanelGfx0;break;}
LoadGraphicsBlock(table,temp);CopyTileRect(base,16,2,temp+0x520);
for(i=0,step=0;i<2;i++,step+=32)OffsetTileIndices(base+step*2,32,384);
SetTileRectPalette(base,16,2,11);HeapFreeBlock(temp);
if(M2C_FIELD(M2C_FIELD(entry,void **,16),u8 *,0x48)){
if(M2C_FIELD(entry,s32 *,8)<40)FillTileRect(base,10,2,0x2e0,11);
FillFaceTileMap(0,26,20,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),data_ov000_021deb10[index],(u16)index,0);
}else if(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,12)>=0){
if(M2C_FIELD(entry,s32 *,8)<40)FillTileRect(base,10,2,0x2c0,11);
FillFaceTileMap(0,26,20,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),data_ov000_021deb10[index],(u16)index,0);
}else if(M2C_FIELD(M2C_FIELD(entry,void **,16),u8 *,0x49)){
if(M2C_FIELD(entry,s32 *,8)<40)FillTileRect(base,10,2,0x2a0,11);
FillFaceTileMap(0,26,20,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),data_ov000_021deb10[index],(u16)index,0);
}else ClearTileRect(base,16,2);
if(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x3c))FillTileRect(gfx+32,3,1,tile,11);
if(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,32)>0){
if(M2C_FIELD(entry,s32 *,8)<40){FillTileRect(gfx+38,3,1,0x28c,11);FillTileRect(gfx+44,2,1,0x292,11);}else FillTileRect(gfx+38,3,1,0x28c,11);}
if(M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,36)>0){
if(M2C_FIELD(entry,s32 *,8)<40){FillTileRect(gfx+48,3,1,0x28f,11);FillTileRect(gfx+54,2,1,0x292,11);}else FillTileRect(gfx+48,3,1,0x28f,11);}
first=data_ov000_021ae2b2;
FillTileRect(gfx+0x308,4,1,(u16)(first.v[M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,0x54)]*4+0x260),11);
second=*(TeamTiles75a20 *)(data_ov000_021ae2a0+6);
FillTileRect(gfx+0x314,4,1,(u16)(second.v[data_ov000_021dede4[M2C_FIELD(M2C_FIELD(entry,void **,16),s32 *,4)]]*4+0x240),11);
gCur3DSpriteEngine=saved;
}
#pragma opt_strength_reduction reset
