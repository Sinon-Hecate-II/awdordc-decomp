/* Split from ov000_02185360.c; original range 0x02185360–0x021854E0. */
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
void MarkAiThreatRange(s32 x,s32 y,s32 player,s32 range){
s32 left,bottom,xx;
u8 *cell;
s32 dy,yy,top,right,dist;
s32 IsTerrainExcludedForPlayer(u8,u8);
left=x-range;if(left<0)left=0;
top=y-range;if(top<0)top=0;
right=M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH)-1;if(x+range<right)right=x+range;
bottom=M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT)-1;if(y+range<bottom)bottom=y+range;
for(yy=top;yy<=bottom;yy++){
xx=left;
if (xx <= right) {
dy = y - yy;
cell = &gAiRangeLayer[xx];
do {
dist=0;
if(x-xx>0)dist+=x-xx;else dist+=xx-x;
if(dy>0)dist+=dy;else dist+=yy-y;
if(dist>=0 && dist<=range){
if(dist<=1 || !IsTerrainExcludedForPlayer(player,M2C_FIELD((u8 *)*gCurrentMap+xx+((u16 *)*gCurrentMap)[yy+MAP_ROW_OFFSETS_WORD],u8 *,MAP_CELL_TERRAIN)))cell[yy*M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH)]=1;
}
cell++;
xx++;
} while(xx<=right);
}
}
}

void func_ov000_021854e0(s32 x,s32 y,s32 radius,s32 offset);

#pragma optimization_level 3
void BuildAiThreatMap(void);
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

