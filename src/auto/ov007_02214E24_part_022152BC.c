/* Split from ov007_02214E24.c; original range 0x022152BC–0x022156A4. */
#include "common.h"
#include "battle_map.h"
typedef struct { u16 x,y; } Point15A0C;
#pragma opt_common_subs off
#pragma opt_propagation off
static inline volatile Point15A0C *PointZero15A0C(volatile Point15A0C *p) { ((volatile u16 *)p)[0]=0;((volatile u16 *)p)[1]=0;return p; }
#pragma opt_common_subs reset
#pragma opt_propagation reset
typedef struct Map14E24 { u8 pad[0xa10]; u16 cells[(0x3758-0xa10)/2]; u16 rows[32]; u8 pad3798[0x5144-0x3798];u16 width,height; } Map14E24;
extern s32 *gCurrentMap;
extern u8 gMapMarkerGrid[800];

/* Clear the map generator's marker grid and reserve its border: every cell of the
   map's outline is marked as reserved so the generator keeps it free. */
void Map_InitMarkerGrid(void);

/* Mark each unit standing on a tile of the tactical map (value 2 in the
   30-wide unit grid gMapMarkerGrid) as "moved" (1) and clear value 2
   from its four orthogonal neighbours; returns 1 if any unit was found. */
s32 Map_MarkUnitsMoved(void);

/* Count how many of the four orthogonal neighbours of a cell are `tile`, or 0 when the
 * cell is already marked in the generator's marker grid. */
s32 Map_CountTileNeighbors(s32 x,s32 y,s32 tile);

/* Whether a tile of terrain kind `terrainId` grows to its next stage: roll a die
 * sized for that kind and succeed (1) when the roll is at or below the stage's
 * threshold, so later stages are more likely; stage 0 never grows. */
s32 Map_RollTerrainGrowth(s32 stage,s32 terrainId);

/* Set the tile id of the map cell at (x,y) and refresh its terrain value from that tile. */
void Map_SetCellTile(s32 x, s32 y, s32 tile);

s32 Map_ScoreNeighborPattern(s32 x,s32 y){
s32 Map_IsWastelandTile(s32,s32);
s32 vertical=0,horizontal=0,n;
Map14E24 *m;
if(Map_IsWastelandTile(x-1,y)) {
if(Map_IsWastelandTile(x,y-1) && !Map_IsWastelandTile(x-1,y-1)) return -1;
if(Map_IsWastelandTile(x,y+1) && !Map_IsWastelandTile(x-1,y+1)) return -1;
horizontal++;
}
if(Map_IsWastelandTile(x+1,y)) {
if(Map_IsWastelandTile(x,y-1) && !Map_IsWastelandTile(x+1,y-1)) return -1;
if(Map_IsWastelandTile(x,y+1) && !Map_IsWastelandTile(x+1,y+1)) return -1;
horizontal++;
}
if(Map_IsWastelandTile(x,y-1)) {
if(Map_IsWastelandTile(x-1,y) && !Map_IsWastelandTile(x-1,y-1)) return -1;
if(Map_IsWastelandTile(x+1,y) && !Map_IsWastelandTile(x+1,y-1)) return -1;
vertical++;
}
if(Map_IsWastelandTile(x,y+1)) {
if(Map_IsWastelandTile(x-1,y) && !Map_IsWastelandTile(x-1,y+1)) return -1;
if(Map_IsWastelandTile(x+1,y) && !Map_IsWastelandTile(x+1,y+1)) return -1;
vertical++;
}
if(!horizontal || !vertical)return -1;
switch(horizontal+vertical){
case 0:case 1:case 4:return -1;
case 2:m=(Map14E24 *)*gCurrentMap;n=0;
if(m->cells[x-1+m->rows[y]]==34)n++;
if(m->cells[x+1+m->rows[y]]==34)n++;
if(m->cells[x+m->rows[y-1]]==34)n++;
if(m->cells[x+m->rows[y+1]]==34)n++;
return n;
case 3:n=0;
if(((Map14E24 *)*gCurrentMap)->cells[x-1+((Map14E24 *)*gCurrentMap)->rows[y]]==34 && Map_IsWastelandTile(x+1,y)==1)n++;
if(((Map14E24 *)*gCurrentMap)->cells[x+1+((Map14E24 *)*gCurrentMap)->rows[y]]==34 && Map_IsWastelandTile(x-1,y)==1)n++;
if(((Map14E24 *)*gCurrentMap)->cells[x+((Map14E24 *)*gCurrentMap)->rows[y-1]]==34 && Map_IsWastelandTile(x,y+1)==1)n++;
if(((Map14E24 *)*gCurrentMap)->cells[x+((Map14E24 *)*gCurrentMap)->rows[y+1]]==34 && Map_IsWastelandTile(x,y-1)==1)n++;
return n;default:return -1;}}

/* Whether every cell of the 3x3 block centred on (x,y) is a wasteland tile. */
s32 Map_IsWastelandArea(s32 x, s32 y);

/* Places value 36 at (x,y) if it sits in an open straight corridor
   (left+right or up+down tiles passable with no unit in between). */
s32 Map_PlaceStraightCorridor(s32 x, s32 y);

#pragma push
#pragma opt_common_subs on
/* Marks (x,y) with the base tile of a side and scatters its radius and distance
 * decoration tiles on random plain tiles within two cells of it. */
Point15A0C Map_PlaceSideBase(s32 x, s32 y, s32 side, s32 radius, s32 distance);
#pragma pop
/* Place a side base (headquarters + its radius/distance decoration tiles) at a
   random map location: picks a random tile and retries until its 3x3
   neighbourhood is fully in bounds and contains no owned/variant terrain (the
   0xe0 bits of the packed terrain value), clears that neighbourhood to plain
   tile 1, then places the base there. Returns (0,0) after 100 failed tries. */
Point15A0C func_ov007_02215a0c(s32 side,s32 radius,s32 distance);
#pragma opt_common_subs reset
/* Pick a random map cell whose terrain tile id equals tileId: roll a random x
   and y (up to 100 tries) until the cell under them has that tile id. Returns 1
   when a cell was found, 0 when the rolls ran out. */
s32 Map_PickRandomTileOfValue(s32 *x, s32 *y, s32 tileId);

/* Pick a random non-border tile whose 3x3 neighbourhood all equals tileValue, at least Map_MinDistanceThreshold(50) Manhattan distance from avoidPoint when given; retry up to 100 times. Returns 1 on success, 0 otherwise. */
s32 Map_PickRandomInteriorTile(s32 *outX, s32 *outY, s32 tileValue, s16 *avoidPoint);

