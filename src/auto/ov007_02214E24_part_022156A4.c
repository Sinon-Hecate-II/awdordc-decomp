/* Split from ov007_02214E24.c; original range 0x022156A4–0x02215DD8. */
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

s32 Map_ScoreNeighborPattern(s32 x,s32 y);

/* Whether every cell of the 3x3 block centred on (x,y) is a wasteland tile. */
s32 Map_IsWastelandArea(s32 x, s32 y) {
    s32 Map_IsWastelandTile(s32, s32);
    s32 i, j;
    for (j = y - 1; j <= y + 1; j++)
        for (i = x - 1; i <= x + 1; i++)
            if (!Map_IsWastelandTile(i, j))
                return 0;
    return 1;
}

/* Places value 36 at (x,y) if it sits in an open straight corridor
   (left+right or up+down tiles passable with no unit in between). */
s32 Map_PlaceStraightCorridor(s32 x, s32 y) {
    s32 Map_IsWastelandTile(s32, s32);
    if (Map_IsWastelandTile(x - 1, y) == 1 && ((s8 *)gMapMarkerGrid + y * 30)[x - 1] != 2 &&
        Map_IsWastelandTile(x + 1, y) == 1 && ((s8 *)gMapMarkerGrid + y * 30)[x + 1] != 2) {
        Map_SetCellTile(x, y, 36);
        return 1;
    }
    if (Map_IsWastelandTile(x, y - 1) == 1 && ((s8 *)gMapMarkerGrid + (y - 1) * 30)[x] != 2 &&
        Map_IsWastelandTile(x, y + 1) == 1 && ((s8 *)gMapMarkerGrid + (y + 1) * 30)[x] != 2) {
        Map_SetCellTile(x, y, 36);
        return 1;
    }
    return 0;
}

#pragma push
#pragma opt_common_subs on
/* Marks (x,y) with the base tile of a side and scatters its radius and distance
 * decoration tiles on random plain tiles within two cells of it. */
Point15A0C Map_PlaceSideBase(s32 x, s32 y, s32 side, s32 radius, s32 distance) {
    s32 RandomIntRange(s32, s32);
    register s32 rx, baseTile, placed, tries;
    s32 ry, scale;
    Map14E24 *map;
    u16 tile;

    scale = side * 5;

    Map_SetCellTile(x, y, scale + 0x1c0);

    tries = 0;
    placed = tries;
    if (placed < radius) {
        baseTile = scale;
        do {
        rx = RandomIntRange(x - 2, x + 2);
        ry = RandomIntRange(y - 2, y + 2);
        if (rx < 0 || (map = (Map14E24 *)*gCurrentMap, rx >= map->width) || ry < 0 || ry >= map->height) { placed--; goto first_next; }
        tile = map->cells[rx + map->rows[ry]];
        if (tile == 1 && ry >= 0 && ry < map->height && rx >= 0 && rx < map->width) {
            Map_SetCellTile(rx, ry, baseTile + 0x1c1);
        } else {
            tries++;
            placed--;
            if (tries > 100) break;
        }
first_next:
        placed++;
        } while (placed < radius);
    }

    tries = 0;
    placed = tries;
    if (placed < distance) {
        baseTile = scale + 0x1c3;
        do {
            rx = RandomIntRange(x - 2, x + 2);
            ry = RandomIntRange(y - 2, y + 2);
            map = (Map14E24 *)*gCurrentMap;
            tile = map->cells[rx + map->rows[ry]];
            if (tile == 1 && ry >= 0 && ry < map->height && rx >= 0 && rx < map->width) {
                Map_SetCellTile(rx, ry, baseTile);
            } else {
                tries++;
                placed--;
                if (tries > 100) break;
            }
            placed++;
        } while (placed < distance);
    }

    {
        Point15A0C result;
        result.x = (u16)x;
        result.y = (u16)y;
        return result;
    }
}
#pragma pop
/* Place a side base (headquarters + its radius/distance decoration tiles) at a
   random map location: picks a random tile and retries until its 3x3
   neighbourhood is fully in bounds and contains no owned/variant terrain (the
   0xe0 bits of the packed terrain value), clears that neighbourhood to plain
   tile 1, then places the base there. Returns (0,0) after 100 failed tries. */
Point15A0C func_ov007_02215a0c(s32 side,s32 radius,s32 distance) {
s32 RandomIntRange(s32,s32);Point15A0C Map_PlaceSideBase(s32,s32,s32,s32,s32);
s32 tries=0,checkX,checkY;s32 *map;s32 x,y,clearY,clearX;Point15A0C result;
retry:
if(++tries>100){volatile Point15A0C empty;volatile u16 *p=(volatile u16 *)&empty;*p++=0;*p=0;return empty;}
x=RandomIntRange(0,M2C_FIELD(*gCurrentMap,u16 *,0x5144)-1);
y=RandomIntRange(0,M2C_FIELD(*gCurrentMap,u16 *,0x5146)-1);
for(checkY=y-1;checkY<=y+1;checkY++){
if(checkY<0)goto retry;map=gCurrentMap;if(checkY>=((Map14E24 *)*map)->height)goto retry;
for(checkX=x-1;checkX<=x+1;checkX++){
if(checkX<0||checkX>=((Map14E24 *)*map)->width)goto retry;
if(M2C_FIELD((u8 *)*map+((Map14E24 *)*map)->rows[checkY]+checkX,u8 *,0x1420)&0xe0)goto retry;
}}
for(clearY=y-1;clearY<=y+1;clearY++)for(clearX=x-1;clearX<=x+1;clearX++)Map_SetCellTile(clearX,clearY,1);
return Map_PlaceSideBase(x,y,side,radius,distance);
}
#pragma opt_common_subs reset
/* Pick a random map cell whose terrain tile id equals tileId: roll a random x
   and y (up to 100 tries) until the cell under them has that tile id. Returns 1
   when a cell was found, 0 when the rolls ran out. */
s32 Map_PickRandomTileOfValue(s32 *x, s32 *y, s32 tileId) {
    s32 RandomIntRange(s32, s32);
    s32 attempts = 0;
    s32 minX = 0, minY = 0;
    do {
        if (++attempts > 100) return 0;
        *x = RandomIntRange(minX, M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH) - 1);
        *y = RandomIntRange(minY, M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT) - 1);
    } while (tileId != M2C_FIELD((*gCurrentMap + ((*x + M2C_FIELD((*gCurrentMap + (*y * 2)), u16 *, MAP_ROW_OFFSETS)) * 2)), u16 *, MAP_CELL_TILE_ID));
    return 1;
}

/* Pick a random non-border tile whose 3x3 neighbourhood all equals tileValue, at least Map_MinDistanceThreshold(50) Manhattan distance from avoidPoint when given; retry up to 100 times. Returns 1 on success, 0 otherwise. */
s32 Map_PickRandomInteriorTile(s32 *outX, s32 *outY, s32 tileValue, s16 *avoidPoint) {
    s32 RandomIntRange(s32, s32);
    s32 ManhattanDistance(s16, s16, s16, s16);
    s32 Map_MinDistanceThreshold(s32);
    s32 tries = 0, x, y, dist;
retry:
    if (++tries > 100) return 0;
    *outX = RandomIntRange(0, M2C_FIELD(*gCurrentMap, u16 *, 0x5144) - 1);
    *outY = RandomIntRange(0, M2C_FIELD(*gCurrentMap, u16 *, 0x5146) - 1);
    if (*outX == 0 || *outX == M2C_FIELD(*gCurrentMap, u16 *, 0x5144) - 1 ||
        *outY == 0 || *outY == M2C_FIELD(*gCurrentMap, u16 *, 0x5146) - 1) goto retry;
    if (avoidPoint) {
        dist = ManhattanDistance(avoidPoint[0], avoidPoint[1], (s16)*outX, (s16)*outY);
        if (dist < Map_MinDistanceThreshold(50)) goto retry;
    }
    for (y = *outY - 1; y <= *outY + 1; y++)
        for (x = *outX - 1; x <= *outX + 1; x++)
            if (tileValue != ((Map14E24 *)*gCurrentMap)->cells[x + ((Map14E24 *)*gCurrentMap)->rows[y]]) goto retry;
    return 1;
}

