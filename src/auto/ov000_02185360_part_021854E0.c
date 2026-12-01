/* Split from ov000_02185360.c; original range 0x021854E0–0x02185A74. */
#include "common.h"
#include "battle_map.h"
static inline void ScanVisibilityRow(s32 ty,s32 player) {
extern void **gCurrentMap; extern s8 gTerrainPropertyFlags[];
s32 GetTerrainThreatRadius(s32,s32); void func_ov000_0218500c(s32,s32,s32,s32); s32 IsCellOwnedByOtherArmy(s16,s16,s16);
s32 tx,t,kind;u8 *map;
for(tx=0;tx<M2C_FIELD(*gCurrentMap,u16*,0x5144);tx++){
map=*gCurrentMap;t=M2C_FIELD(map+tx+M2C_FIELD(map+(u32)ty*2,u16*,0x3758),u8*,0x1420);kind=t&31;
if(kind==26)func_ov000_0218500c(tx,ty,t,GetTerrainThreatRadius(t,player));
if(gTerrainPropertyFlags[kind] && IsCellOwnedByOtherArmy(M2C_FIELD(*gCurrentMap,s16*,0x52a8),(s16)tx,(s16)ty))func_ov000_0218500c(tx,ty,t,GetTerrainThreatRadius(t,player));
}
}
#pragma optimization_level 0
static inline s32 TerrainMarkable(s32 kind) { extern s8 gTerrainPropertyFlags[]; return gTerrainPropertyFlags[kind]; }
static inline void RevealTerrain(s32 x,s32 y,s32 terrain,s32 player) { s32 GetTerrainThreatRadius(s32,s32); void func_ov000_0218500c(s32,s32,s32,s32); s32 value=GetTerrainThreatRadius(terrain,player); func_ov000_0218500c(x,y,terrain,value); }
#pragma optimization_level reset
extern void **gCurrentMap;
extern u8 data_ov000_021e0550[];
extern s8 gAiRangeLayer[];

/* Mark every cell within `range` Manhattan tiles of (x, y) in the AI range layer
   for a unit of `player`: the cell itself and its neighbours are always marked,
   farther cells only when their terrain is not excluded for that player.  The
   scanned window is clamped to the map. */
void MarkAiThreatRange(s32 x,s32 y,s32 player,s32 range);

void func_ov000_021854e0(s32 x,s32 y,s32 radius,s32 offset){
extern void **gCurrentMap; extern u8 data_ov000_021e0550[];
s32 left,right,xx,yy,bottom,top,dist,width,height;
left=offset+(x-radius); if(left<0) left=0;
top=offset+(y-radius); if(top<0) top=0;
width=offset+(x+radius);
right=M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH)-1;
right=width<right ? width : right;
height=M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT)-1;
bottom=height;
if(offset+(y+radius)<bottom) bottom=offset+(y+radius);
for(yy=top;yy<=bottom;yy++){
for(xx=left;xx<=right;xx++){
dist=0;
if(x-xx>0) dist+=x-xx; else dist+=xx-x;
if(y-yy>0) dist+=y-yy; else dist+=yy-y;
if(dist>=0 && dist<=radius+offset) data_ov000_021e0550[xx+yy*M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH)]=255;
}
}
}

#pragma optimization_level 3
void BuildAiThreatMap(void) {
extern u8 *gAiCommandState; extern s8 gTerrainPropertyFlags[];
void MI_CpuFill8(void*,s32,s32); s32 GetTerrainThreatRadius(s32,s32);
void func_ov000_0218500c(s32,s32,s32,s32); s32 IsCellOwnedByOtherArmy(s16,s16,s16);
s32 IsUnitOnCurrentTeam(s32); s32 IsCarrierUnitKind(u32); s32 GetUnitMoveScore(void*,s32,s32,s32);
void func_ov000_021851b8(s32,s32,s32,s32); s32 GetUnitMoveRange(s32,u32);
void FloodFillUnitRangeForPlayer(u16,s32,s32,u32,s32,s32);
s32 t;
s32 player=gAiCommandState[13];
s32 sx,sy,x,y;
u8 *unit;
s32 radius,n;
s32 tx,ty,kind,i,offset;
u8 *map;
if(!M2C_FIELD(*gCurrentMap,u8*,0x5156) && player!=2){MI_CpuFill8(data_ov000_021e0550,255,1288);return;}
MI_CpuFill8(data_ov000_021e0550,0,1288);
{
for(ty=0;ty<M2C_FIELD(*gCurrentMap,u16*,0x5146);ty++)for(tx=0;tx<M2C_FIELD(*gCurrentMap,u16*,0x5144);tx++){
map=*gCurrentMap;
t=M2C_FIELD(map+tx+M2C_FIELD((short)map+(u32)ty*2,u16*,0x3758),u8*,0x1420);kind=t&31;
if(kind==26)func_ov000_0218500c(tx,ty,t,GetTerrainThreatRadius(t,player));
if(gTerrainPropertyFlags[kind]){
if(IsCellOwnedByOtherArmy(M2C_FIELD(*gCurrentMap,s16*,0x52a8),(s16)tx,(s16)ty)){
s32 r=GetTerrainThreatRadius(t,player);
func_ov000_0218500c(tx,ty,t,r);
}
}
}
}
for(i=1,offset=14;i<256;i++,offset+=14){
unit=(u8*)*gCurrentMap+0x59a4+offset;
if(!((u32)(unit[0]<<26)>>26))continue;
if(IsUnitOnCurrentTeam(i)==1)continue;
if(M2C_FIELD(unit,u16*,4)&8){
map=*gCurrentMap;
if(!IsCarrierUnitKind((u32)(M2C_FIELD(map+14*M2C_FIELD(map+unit[1]+M2C_FIELD(map+unit[2]*2,u16*,0x3758),u8*,0x508),u8*,0x59a4)<<26)>>26))continue;
}
if(unit){if(!unit)n=0;else n=(unit-((u8*)*gCurrentMap+(unsigned short)0x59a4))/14;n=(n>>6)+1;}else n=0;
radius=GetUnitMoveScore(unit,unit[1],unit[2],player);
func_ov000_021851b8(unit[1],unit[2],n,radius);
MI_CpuFill8(gAiRangeLayer,0,1288);
FloodFillUnitRangeForPlayer((u16)n,unit[1],unit[2],(u32)(unit[0]<<26)>>26,GetUnitMoveRange(n,(u32)(unit[0]<<26)>>26),4);
M2C_FIELD((u8*)*gCurrentMap+unit[2]*4,s8**,0x52e8)[unit[1]]=-1;
for(y=0;y<M2C_FIELD(*gCurrentMap,u16*,0x5146);y++)for(x=0;x<M2C_FIELD(*gCurrentMap,u16*,0x5144);x++){
if(M2C_FIELD((u8*)*gCurrentMap+(u32)y*4,s8**,0x52e8)[x]>=0)MarkAiThreatRange(x,y,n,radius);
}
for(sy=0;sy<M2C_FIELD(*gCurrentMap,u16*,0x5146);sy++)for(sx=0;sx<M2C_FIELD(*gCurrentMap,u16*,0x5144);sx++){
if((s8)gAiRangeLayer[sx+sy*M2C_FIELD(*gCurrentMap,u16*,0x5144)] && (data_ov000_021e0550[sx+sy*M2C_FIELD(*gCurrentMap,u16*,0x5144)]&127)!=127)
data_ov000_021e0550[sx+sy*M2C_FIELD(*gCurrentMap,u16*,0x5144)]++;
}
if(((u32)(unit[0]<<26)>>26)==5)func_ov000_021854e0(unit[1],unit[2],5,2);
}
}
#pragma optimization_level reset
/* Expand one node of the movement-range search: start from the current node's
   tile, step one cell in direction dir (0/1 = stay, 2/3 = down/up, 4/5 =
   left/right), reject off-map tiles, impassable cells (grid value < 0 or > 110)
   and cells whose range layer is already at most this cell's cost, then store
   the cost and enqueue (x, y, dir) as the next search node while the queue has
   room (349 nodes). */
void ExpandAiRangeNode(u32 dir);

/* Flood-fills the AI range layer with the movement cost from tile (x,y) to
 * every tile of the map: the start tile takes its grid value and, when that
 * holds a unit, its cheapest neighbour's value plus one; the search then
 * expands every node's neighbours (never straight back the way it came) while
 * they would be reached more cheaply.  The start tile ends at -1, so a unit
 * never scores the tile it stands on. */
void FloodFillRangeFromTile(s32 x,s32 y);

/* Cheap pre-check of the AI threat maps: true when unit `unit` could reach the
 * cell at `cell` (Manhattan distance within the unit kind's range plus
 * `extraRange`).  `cell` and `unit` are 14-byte unit records: [1]/[2] tile x/y,
 * [0] low 6 bits the kind. */
s32 IsWithinAttackRange(u8 *cell, u8 *unit, s32 extraRange);

/* Mark the units of `player` that can attack `target`: for each eligible unit
 * draw its attack marker, then fold that unit's range map into the current
 * map's danger/score layer (keeping the smallest value per cell). */
void MarkPlayerThreatsToUnit(u8 player, s32 target);

