/* Split from main_020CD8A8.c; original range 0x020CE150–0x020CE434. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma push
#pragma opt_propagation off
/* At the start of a turn, decide which side (team) each player fights for
 * (PLAYER_SIDE_OFF). All sides are cleared first; the active player's side comes
 * from gSideByControlKind looked up by its control kind (a CPU is team A, a human
 * team A with the human flag), and its same-army allies inherit it. Once the
 * remaining humans all share one team the other armies get the opposite side.
 * Finally the two team slots (MAP_TEAM_A_PLAYER / MAP_TEAM_B_PLAYER) are reset to
 * players 0 and 1, the players whose army lists the two teams share. */
void SetupPlayerTeams(void);
#pragma pop
void SetAllyTeamColor(s32 a, s32 b);
#pragma scheduling reset
/* For a CPU player, checks that every active human player shares one army: the
 * first human not on the CPU player's army fixes the team, and every other human
 * must be on that team or on the CPU player's army.  A human player always fails. */
s32 HumansShareOneTeam(s32 activePlayer);

#pragma opt_strength_reduction off
/* Walk every map cell within Manhattan distance `radius` of (originX,originY)
 * and, for each unit found, preview the battle against the selected unit.  When
 * the preview produced a result the cell is painted with `gridValue` in the
 * map's overlay grid (0 marks a reachable attack tile, -1 the dead zone closer
 * than an indirect unit's minimum range). */
void MarkAttackRangeCells(s32 originX,s32 originY,s16 radius,s32 gridValue);
#pragma opt_strength_reduction reset
/* Mark attackable cells through the maximum range, then clear cells inside the minimum range for indirect fire. */
void MarkUnitAttackRange(s32 x, s32 y, u8 *unit);

/* Clear the cursor-direction marker (MAP_GRID cell value) on each neighbour of
 * (x, y) whose direction bit is set in the mask (MAP_DIR_UP/DOWN/LEFT/RIGHT),
 * removing that tile from the directional-cursor options. */
void ClearMapCursorOptionCells(s32 x, s32 y, s32 dirMask);

// Clears the walkable-flag (sets to 0) of each in-bounds neighbor of (x,y) that the given unit can enter.
void func_020cdfec(s32 unit, s32 x, s32 y);

/* Whether player `player`'s terrain marks leave out the cell whose terrain byte
 * is `terrain`: true for the special terrain kinds in data_ov000_021b5540, and
 * for an ownable property that is unowned or held by another team.  Plain ground
 * and the player's own properties are not excluded. */
s32 IsTerrainExcludedForPlayer(s32 player, s32 terrain);

#pragma push
#pragma opt_common_subs off
void MarkThreatCells(s32 a,s32 b,s32 c,u8 d,s32 e,s32 f) {
s32 IsTerrainExcludedForPlayer(s32,s32);
s32 IsUnitKindClass3Or4(s32);
extern void **gCurrentMap;
extern s8 data_ov000_021b5680[];
s32 offset;
s32 rowdist;
s16 x,y,dy;
s32 xmin,xmax,ymax,negdist;
u32 index;
u8 *map;
u8 *bitmap;
u8 unit;
s32 distance; s32 row; s32 absrow;
if(c==0){
map=*gCurrentMap;
bitmap=map+0x5160+d*0xa1;
index=a+M2C_FIELD(map+b*2,u16 *,0x3758);
bitmap[index>>3]|=1<<(index&7);
return;
}
dy=-c;
y=b-c;
ymax=b+c;
if(y>ymax)return;
offset=d*0xa1;
xmin=a-c;
xmax=a+c;
do {
if(y<0||y>=M2C_FIELD(*gCurrentMap,u16 *,0x5146))goto nextrow;
x=xmin+(dy<0?-dy:dy);
rowdist=y-b;
negdist=-rowdist;
for(;x<=xmax-(dy<0?-dy:dy);x=(s16)(x+1)){
if(x<0||x>=M2C_FIELD(*gCurrentMap,u16 *,0x5144))continue;
map=*gCurrentMap;
row=M2C_FIELD(map+y*2,u16 *,0x3758);
index=x+row;
if((u8)(M2C_FIELD(offset+map+(index>>3),u8 *,0x5160)&(1<<(index&7))))continue;
if(f!=2){
absrow=rowdist<0?negdist:rowdist;
distance=x-a;if(distance<0)distance=-distance;
if(distance+absrow<=1){
if(f!=1)goto mark;
if(!IsTerrainExcludedForPlayer(e,M2C_FIELD(row+(map+x),u8 *,0x1420)))goto mark;
}
map=*gCurrentMap;
unit=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0x508);
if(unit==0)continue;
if(!IsUnitKindClass3Or4((u32)(M2C_FIELD(map+unit*14,u8 *,0x59a4)<<26)>>26))continue;
map=*gCurrentMap;
if(data_ov000_021b5680[M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0x1420)&31])continue;
}
mark:
map=*gCurrentMap;
index=x+M2C_FIELD(map+y*2,u16 *,0x3758);
bitmap=map+offset+(index>>3);
M2C_FIELD(bitmap,u8 *,0x5160)|=1<<(index&7);
}
nextrow:
y=(s16)(y+1);dy=(s16)(dy+1);
}while(y<=ymax);
}
#pragma pop
/* Mark the threat range of a unit of the given radius at tile (x,y) into the
 * threat bitmap of the side's team: team A marks its own bitmap, team B the
 * other, and SIDE_HUMAN marks both.  owner and mark are handed to the cell
 * marker; an unaligned side marks nothing. */
void MarkThreatBitmap(M2C_UNK x,M2C_UNK y,M2C_UNK radius,u32 side,u8 owner,u8 mark);

/* Mark the threat range of map unit `unit` as if it stood on tile (x,y): the radius
 * is the unit's threat range for the current weather, and the owner's side picks which
 * threat bitmap it is marked into.  Units that are mid-action are skipped, and a unit
 * whose commander may use its kind gets the stricter marker. */
void MarkUnitThreatAt(void *unit,s32 x,s32 y);

/* Mark a map unit's threat range at the tile it currently stands on. */
void MarkUnitThreatRange(void *unit);

/* Marks the cursor unit's threat range on every tile of a movement path: walks
 * the path's direction codes from (startX, startY) and marks each tile the path
 * enters, so a map highlight shows where an enemy along the way could strike. */
void MarkPathThreatRange(s16 startX, s16 startY, s8 *path);

/* Danger-zone radius around a terrain cell: 5 for a radar or the special threat
 * tile (kind 26), 2 for an owned property, none otherwise.  The second argument is
 * the weather, reused here as the terrain kind after the snow test: snow (2) turns
 * every terrain radius off. */
s32 GetTerrainThreatRadius(s32 cell, s32 kind);

