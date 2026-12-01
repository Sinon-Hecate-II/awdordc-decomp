/* Split from ov000_02175310.c; original range 0x021759B8–0x02175ED8. */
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

void func_ov000_02175ed8(void *arg0);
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
