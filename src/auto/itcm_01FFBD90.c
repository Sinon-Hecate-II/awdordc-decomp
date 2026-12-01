/* 10 functions from 0x01FFBD90 to 0x01FFC778 (itcm), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Fill a diamond (Manhattan circle) of the given radius centered at (x,y)
   in the map occupancy grid with value. */
#pragma opt_strength_reduction off
/* Mark, for the unit arg0, every cell its attack can reach: for each cell holding
   no unit (or the cursor's 0x40 marker) the cells within the kind's attack range
   (and at least its minimum range) get their grid value incremented and flagged
   0x40 (taken); every unflagged cell is then reset to -1 (unreachable). */
void MarkUnitAttackRangeCells(u8 *arg0) {
 extern void **gCurrentMap;
 extern u8 gUnitKindStats[];
 s32 GetUnitAttackRangeMax(u8 *);
 s16 x,y;
 s32 left,top,right,bottom,xx,yy,d,range;
 u16 *bounds;
 for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT);y++) {
  for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH);x++) {
   s32 v=M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x];
   if(v<0 || v==MAP_GRID_TAKEN) continue;
   if(v!=0 && ((u8 *)*gCurrentMap+x)[M2C_FIELD(*gCurrentMap+y*2,u16 *,MAP_ROW_OFFSETS)]!=0) continue;
   left=x-GetUnitAttackRangeMax(arg0)<0?0:x-GetUnitAttackRangeMax(arg0);
   top=y-GetUnitAttackRangeMax(arg0)<0?0:y-GetUnitAttackRangeMax(arg0);
   bounds=(u16 *)(*gCurrentMap+MAP_NAME); range=GetUnitAttackRangeMax(arg0);
  if(x+range>=bounds[0x12]-1) right=M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH)-1; else right=x+GetUnitAttackRangeMax(arg0);
   bounds=(u16 *)(*gCurrentMap+MAP_NAME); range=GetUnitAttackRangeMax(arg0);
  if(y+range>=bounds[0x13]-1) bottom=M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT)-1; else bottom=y+GetUnitAttackRangeMax(arg0);
   for(yy=top;yy<=bottom;yy++) for(xx=left;xx<=right;xx++) {
    d=0;
    if(x-xx>0) d+=x-xx; else d+=xx-x;
    if(y-yy>0) d+=y-yy; else d+=yy-y;
    if(d<gUnitKindStats[((u32)(arg0[MAP_UNIT_KIND]<<26)>>26)*UNIT_KIND_STATS_SIZE+UNIT_KIND_STATS_MIN_RANGE] || d>GetUnitAttackRangeMax(arg0)) continue;
    if(M2C_FIELD(*gCurrentMap+yy*4,s8 **,MAP_GRID)[xx]>=0 && (M2C_FIELD(*gCurrentMap+yy*4,s8 **,MAP_GRID)[xx]&MAP_GRID_TAKEN)) continue;
    M2C_FIELD(*gCurrentMap+yy*4,s8 **,MAP_GRID)[xx]++;
    M2C_FIELD(*gCurrentMap+yy*4,s8 **,MAP_GRID)[xx]|=MAP_GRID_TAKEN;
   }
  }
 }
 for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT);y++) for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH);x++)
 if(!(M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x]&MAP_GRID_TAKEN)) M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x]=-1;
}
#pragma opt_strength_reduction on
void FillMapGridDiamond(s16 x, s16 y, s16 radius, s32 value) {
    extern void **gCurrentMap;
    s16 dy, row, col;
    for (dy = -radius, row = y - radius; row <= y + radius; row++, dy++) {
        if (row >= 0 && row < M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT)) {
            for (col = x - radius + (dy < 0 ? -dy : dy); col <= x + radius - (dy < 0 ? -dy : dy); col++) {
                if (col >= 0 && col < M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH)) {
                    ((s8 **)((u8 *)*gCurrentMap + MAP_GRID))[row][col] = (s8) value;
                }
            }
        }
    }
}

/* Marks the cells a unit at (x,y) can attack: fill its maximum attack range in
 * the map grid with the taken bit, then clear everything closer than its minimum
 * range so only the ring between the two ranges stays marked. */
void MarkUnitAttackRing(s32 x, s32 y, u8 *unit) {
    void FillMapGridDiamond(s16, s16, s16, s32);
    s32 GetUnitAttackRangeMax(u8 *);
    extern u8 gUnitMinAttackRange;
    FillMapGridDiamond((s16)x, (s16)y, (s16)GetUnitAttackRangeMax(unit), MAP_GRID_TAKEN);
    if (GetUnitAttackRangeMax(unit) == 1) return;
    FillMapGridDiamond((s16)x, (s16)y, (s16)(*(&gUnitMinAttackRange + (((u32)(unit[MAP_UNIT_KIND] << 26) >> 26) * UNIT_KIND_STATS_SIZE)) - 1), -1);
}

/* Build the move range of `player`'s units: point the map's active player at it,
 * run FloodFillUnitRange with the unit's position, kind, range and mode, then
 * restore the active player to the one the map view belongs to. */
void FloodFillUnitRangeForPlayer(s16 player, M2C_UNK x, M2C_UNK y, M2C_UNK kind, s32 value, s32 moveRange) {
    M2C_UNK FloodFillUnitRange(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    extern void **gCurrentMap;
    void *map;

    M2C_FIELD(*gCurrentMap, s16 *, MAP_ACTIVE_PLAYER) = player;
    FloodFillUnitRange(x, y, kind, value, moveRange);
    map = *gCurrentMap;
    M2C_FIELD(map, u16 *, MAP_ACTIVE_PLAYER) = (u16) M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
}

/* Build the move range of `unit` into the currently selected map layer: flood
 * fill from the unit's tile with its remaining movement, with every unit in a
 * cell stopping the search. */
void BuildUnitMoveRangeBlockingUnits(void *unit) {
    s32 GetUnitRemainingMoveRange(void);
    M2C_UNK FloodFillUnitRange(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    s16 range;

    range = GetUnitRemainingMoveRange();
    FloodFillUnitRange(M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y),
                       (u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26,
                       range, MOVE_SEARCH_BLOCK_ALL_UNITS);
}

/* Build the move range of `unit`: flood-fill from its tile with its kind, its
 * remaining movement and the flags of a normal move check (other players' units
 * and hidden units do not block the fill). */
void BuildUnitMoveRange(BattleMapUnit *unit) {
    s32 GetUnitRemainingMoveRange(void);
    M2C_UNK FloodFillUnitRange(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    s16 moveRange = GetUnitRemainingMoveRange();

    FloodFillUnitRange(unit->x, unit->y, ((BattleMapUnitKindRank *) unit)->kind, moveRange,
                       MOVE_SEARCH_FLAG_ANY_OWNER | MOVE_SEARCH_FLAG_ANY_VISIBILITY);
}

/* Marks the cells the unit at (x, y) can attack in the map grid: fills its whole
   maximum-range diamond with 0, then sets the cells inside its minimum range
   back to -1 so only the ring between the two ranges stays marked. */
void MarkUnitAttackRingCells(s32 x, s32 y, u8 *unit) {
    void FillMapGridDiamondByRows(u16, u16, u16, s32);
    s32 GetUnitAttackRangeMax(u8 *);
    extern u8 gUnitMinAttackRange;
    FillMapGridDiamondByRows((u16)x, (u16)y, (u16)GetUnitAttackRangeMax(unit), 0);
    FillMapGridDiamondByRows((u16)x, (u16)y, (u16)(*(&gUnitMinAttackRange + (((u32)(unit[MAP_UNIT_KIND] << 26) >> 26) * UNIT_KIND_STATS_SIZE)) - 1), -1);
}

/* Clears the movement-direction marker of each of the four tiles beside (x, y)
 * in the map's per-row direction grid, skipping the ones that fall off the map. */
void ClearAdjacentMoveDirs(s32 x, s32 y) {
    extern void **gCurrentMap;
    if (x > 0) M2C_FIELD(*gCurrentMap + y * 4, u8 **, MAP_GRID)[x - 1] = 0;
    if (x < M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH) - 1) M2C_FIELD(*gCurrentMap + y * 4, u8 **, MAP_GRID)[x + 1] = 0;
    if (y > 0) M2C_FIELD(*gCurrentMap + (y - 1) * 4, u8 **, MAP_GRID)[x] = 0;
    if (y < M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT) - 1) M2C_FIELD(*gCurrentMap + (y + 1) * 4, u8 **, MAP_GRID)[x] = 0;
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Trace a path of movement directions from tile (x,y). At each step it reads the
 * direction stored in the map's per-row direction grids (MAP_GRID for the current
 * row, MAP_GRID_ROW_PREV/NEXT for the row above/below, plus the neighbour cells
 * for left/right), picks the direction with the lowest cost and breaks ties with a
 * random pick, records it in dirPath, and advances. Stops when the current cell's
 * direction is 0; then reverses the recorded turn list and caps it with 4
 * (ReverseMovePath). The starting cell's direction is also copied to MAP_CURSOR_DIR. */
void BuildMovePathForTile(s32 x, s32 y, s8 *dirPath) {
    void ReverseMovePath(s8 *, s8 *);
    extern void **gCurrentMap;
    s32 NextRandomValue(void);
    s8 *start;
    s16 dirs[4];
    s16 costs[4];
    s32 i;
    s32 min;
    s32 dir;
    s16 count;
    s32 map;
    s8 *row;
    start = dirPath;
    M2C_FIELD(*gCurrentMap, s8 *, MAP_CURSOR_DIR) = M2C_FIELD(*gCurrentMap + y * 4, s8 **, MAP_GRID)[x];
    dir = 0;
    map = (s32)*gCurrentMap;
    row = M2C_FIELD(map + (y << 2), s8 **, MAP_GRID) + x;
    while (*row != 0) {
        if (x + 1 == M2C_FIELD(map, u16 *, MAP_WIDTH)) costs[0] = 255;
        else costs[0] = (u8)row[1];
        if (x == 0) costs[1] = 255;
        else costs[1] = (u8)row[-1];
        if (y + 1 == M2C_FIELD(map, u16 *, MAP_HEIGHT)) costs[3] = 255;
        else costs[3] = M2C_FIELD(map + y * 4, u8 **, MAP_GRID_ROW_NEXT)[x];
        if (y == 0) costs[2] = 255;
        else costs[2] = M2C_FIELD(map + y * 4, u8 **, MAP_GRID_ROW_PREV)[x];
        count = 0;
        min = 256;
        for (i = 0; i < 4; i++) {
            if (min > costs[i]) min = costs[i];
        }
        for (i = 0; i < 4; i++) {
            if (min == costs[i]) dirs[count++] = i;
        }
        switch (count) {
        case 1: dir = dirs[0]; break;
        case 2: dir = dirs[(NextRandomValue() >> 14) & 1]; break;
        case 3: dir = dirs[NextRandomValue() % 3]; break;
        case 4: dir = dirs[NextRandomValue() % 4]; break;
        }
        *dirPath++ = dir;
        switch (dir) { case 0: x++; break; case 1: x--; break; case 3: y++; break; case 2: y--; break; }
        map = (s32)*gCurrentMap;
        row = M2C_FIELD(map + (y << 2), s8 **, MAP_GRID) + x;
    }
    ReverseMovePath(start, dirPath);
}
/* Reverse the MOVE_DIR_* step list [path, end) in place and terminate it with a
 * MOVE_DIR_STOP (the path tracer builds the list back-to-front). */
void ReverseMovePath(s8 *path, s8 *end) {
 s8 buf[20]; s32 i=0,j; s8 c;
 if(end!=path) {do {buf[i++]=*--end;} while(end!=path);}
 buf[i]=MOVE_DIR_STOP; j=0;
loop:
 c=buf[j++]; *path=c; if(c!=MOVE_DIR_STOP) {path++; goto loop;}
}

