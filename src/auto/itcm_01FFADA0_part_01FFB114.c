/* Split from itcm_01FFADA0.c; original range 0x01FFB114–0x01FFB3D0. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

static inline s16 SearchMovementFlags(s8 *state) { return M2C_FIELD(state,s16*,0x22); }
static inline u8 *SearchPlayerRecords(void *map) { return (u8*)map+0x67a4; }
static inline s32 RejectSearchCell(s8 *state,u8 *map,s32 x,s32 y) {
s32 index;u32 cell;s32 owner;u8 *unit;u16 unitFlags;
if(M2C_FIELD(state,s16*,0x22)&13){
index=x+M2C_FIELD(map+y*2,u16*,0x3758);cell=map[index];
if(cell){
if(M2C_FIELD(state,s16*,0x22)&2){if(!((u8)(M2C_FIELD(map+((u32)index>>3),u8*,0x5160)&(1<<(index&7))))){
if(!((u32)(M2C_FIELD(map+cell*14,u8*,0x59af)<<25)>>31))return 0;
}}
owner=((s32)cell>>6)+1;
if((u8)state[0x26]==M2C_FIELD(SearchPlayerRecords(map)+owner*140,u8*,0x26))return 0;
unit=map+0x59a4+cell*14;unitFlags=M2C_FIELD(unit,u16*,4);
if(unitFlags&32){
if((unitFlags&128)&&(M2C_FIELD(SearchPlayerRecords(map)+M2C_FIELD(map,u16*,0x52b6)*140,u8*,0x1f)&2))goto unit_checks;
if(!(unitFlags&64))return 0;
if(!(M2C_FIELD(SearchPlayerRecords(map)+M2C_FIELD(map,u16*,0x52b6)*140,u8*,0x1f)&1))return 0;
}
unit_checks:
if((M2C_FIELD(state,s16*,0x22)&1)||M2C_FIELD(map,u16*,0x52a4)!=owner)return 1;
if((M2C_FIELD(state,s16*,0x22)&4)&&(unitFlags&1))return 1;
if((M2C_FIELD(state,s16*,0x22)&8)&&((u32)(unit[10]<<24)>>31))return 1;
}}

return 0;
}
typedef struct PlayerArmyBits { u32 army : 8; u32 rest : 24; } PlayerArmyBits;

/* Flood-fill the tiles a unit of `kind` at (x,y) can reach within the cost
 * budget `value`: seed the two ping-pong search queues, write the accumulated
 * cost into the map's per-cell score layer and expand each node into its
 * neighbours. `moveRange` carries the search's behaviour flags. */
void FloodFillUnitRange(s32 x, s32 y, s32 kind, s32 value, s32 moveRange);

void func_01ffb114(s32 arg0,s32 arg1,s32 arg2) {
extern void *gMoveSearchCurrent,*gMoveSearchWrite;extern s8 *gMoveSearchState;extern void **gCurrentMap;extern s8 data_ov000_021b55c0[];extern s32 gMoveSearchCount;
s32 IsPropertyOwnedByTeam(s32,s32,s32);
s16 cost;
u32 qx=((MoveSearchNode*)gMoveSearchCurrent)->x,qy=((MoveSearchNode*)gMoveSearchCurrent)->y;
s8 *initState=gMoveSearchState; s8 *state;u8 *map,*unit;s32 index;u32 cell;s32 owner,kind; s32 flags;u16 unitFlags;
arg1=(u8)(arg1+qx);arg2=(u8)(arg2+qy);
if((u32)arg1>=(u8)initState[0x24]||(u32)arg2>=(u8)initState[0x25])return;
map=*gCurrentMap;flags=M2C_FIELD(initState,s16*,0x22);
kind=M2C_FIELD(map+(arg1+M2C_FIELD(map+arg2*2,u16*,0x3758)),u8*,0x1420)&31;
cost=(s16)(M2C_FIELD(map+qy*4,s8**,0x52e8)[qx]+(u8)initState[kind]);
if((flags&16)&&data_ov000_021b55c0[kind] && !IsPropertyOwnedByTeam(M2C_FIELD(map,u16*,0x52b6),arg1,arg2))cost=255;
map=*gCurrentMap;
if(cost>=M2C_FIELD(map+arg2*4,u8**,0x52e8)[arg1])return;
state=gMoveSearchState;
if(M2C_FIELD(state,s16*,0x22)&13){
index=arg1+M2C_FIELD(map+arg2*2,u16*,0x3758);cell=map[index];
if(cell){
if(M2C_FIELD(state,s16*,0x22)&2){if(!((u8)(M2C_FIELD(map+((u32)index>>3),u8*,0x5160)&(1<<(index&7))))){
if(!((u32)(M2C_FIELD(map+cell*14,u8*,0x59af)<<25)>>31))goto enqueue;
}}
owner=((s32)cell>>6)+1;
if((u8)state[0x26]==M2C_FIELD(SearchPlayerRecords(map)+owner*140,u8*,0x26))goto enqueue;
unit=map+0x59a4+cell*14;unitFlags=M2C_FIELD(unit,u16*,4);
if(unitFlags&32){
if((unitFlags&128)&&(M2C_FIELD(SearchPlayerRecords(map)+M2C_FIELD(map,u16*,0x52b6)*140,u8*,0x1f)&2))goto unit_checks;
if(!(unitFlags&64))goto enqueue;
if(!(M2C_FIELD(SearchPlayerRecords(map)+M2C_FIELD(map,u16*,0x52b6)*140,u8*,0x1f)&1))goto enqueue;
}
unit_checks:
if((M2C_FIELD(state,s16*,0x22)&1)||M2C_FIELD(map,u16*,0x52a4)!=owner)return;
if((M2C_FIELD(state,s16*,0x22)&4)&&(unitFlags&1))return;
if((M2C_FIELD(state,s16*,0x22)&8)&&((u32)(unit[10]<<24)>>31))return;
}}
enqueue:
if(cost>M2C_FIELD(state,s16*,0x20)||gMoveSearchCount>=349)return;
gMoveSearchCount++;
((MoveSearchNode*)gMoveSearchWrite)->x=arg1;((MoveSearchNode*)gMoveSearchWrite)->y=arg2;((MoveSearchNode*)gMoveSearchWrite)->dir=arg0;M2C_FIELD(gMoveSearchWrite,s8*,3)=cost;
gMoveSearchWrite=(u8*)gMoveSearchWrite+4;
M2C_FIELD((u8*)*gCurrentMap+arg2*4,u8**,0x52e8)[arg1]=cost;
}

/* Fill every cell of the map's grid value layer (MAP_GRID) with `value`. */
void FillMapLayer(s8 value);

/* Copy the 32 per-terrain movement costs unit kind `kind` pays under the
 * active player's army and weather into the movement search's cost table.
 * Maps that leave army-specific movement off use army 0's table. */
void LoadUnitMovementCosts(s32 kind);

#pragma opt_peephole off
/* Fill the movement search's per-terrain cost table for a unit kind outside the
 * normal range: cost 1 for the terrains gSpecialMoveTerrain flags, 255 (blocked)
 * for every other.  Every such kind shares this one table, so `kind` is unused. */
void LoadSpecialMovementCosts(s32 kind);
#pragma opt_peephole reset
/* Point the movement search at a per-cell byte layer of the map: MAP_GRID's row
 * pointers (+0x52e8, one s32 per row) are set to `layer` plus the map's per-row
 * offsets (MAP_ROW_OFFSETS, +0x3758, one u16 per row), and the search state
 * records the map's width and height. */
void SelectMapLayer(s32 layer);

void FillMapGridDiamondByRows(s32 cx,s32 cy,s32 radius,s8 value);

#pragma common_subs off
void func_01ffb734(int cx,int cy,int radius,s8 value);
#pragma common_subs reset
/* Write `value` along the line an order covers, downward from (x, y) in the map's
 * selected cell layer: direction 0 steps down-left, 2 down-right, 1 and 3 straight
 * down; it stops at the map's left/right or bottom edge. */
void FillMapLine(s32 x, s32 y, s32 direction, s8 value);

/* Paint `value` down every row of the map's selected cell layer in the column
 * band centred on x: three columns wide, five when `wide` is set, clamped to the
 * map's width.  y and right are ignored. */
void FillMapColumn(s32 x,s32 y,s32 right,s8 value,u8 wide);

/* Paint `mark` onto every still-unvisited (negative) orthogonal neighbour of a
   cell that already holds a non-negative value other than `mark` itself. */
void MarkAdjacentCells(s8 mark);

/* Extend the movement-range overlay: for every cell the flood fill reached, bump
 * its four neighbours into the range and flag them taken; then drop every cell
 * that was not flagged (set it to -1, impassable). */
void MarkUnitMoveRangeCells(void);

