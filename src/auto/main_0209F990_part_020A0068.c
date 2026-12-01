/* Split from main_0209F990.c; original range 0x020A0068–0x020A0300. */
#include "common.h"
#include "battle_map.h"
typedef struct PathPlayerId { u32 id:8; u32 rest:24; } PathPlayerId;
typedef struct UnkCellBits { u8 pad[5]; u8 bits:3; u8 rest:5; } UnkCellBits;
extern u16 gMapConfig;
extern u8 data_021261d0[];
extern u8 gMovementTypeTable[];

#pragma opt_strength_reduction off
s32 func_0209f990(void);
#pragma opt_common_subs off
s32 func_0209fb70(void);
#pragma opt_common_subs reset
s32 CollectCapturableProperties(void);

/* Fills the shared target list (gTargetList) with every supply-target cell the
 * cursor's player can reach: each entry keeps the cell's stored value in its id
 * and the list ends with a 0 id. Returns the number of entries written. */
s32 CollectSupplyTargets(void);

s32 CollectReachableMissileSilos(void);

/* Set the cell (x, y) the pending unit move path was last drawn from. */
void SetUnitPathCursor(u16 x, u16 y);

#pragma optimization_level 3
void func_020a0068(s32 arg0) {
extern void *gUnitMovePath;extern s32 *gCurrentMap;
extern u16 gMapConfig;extern u8 gMovementCostTable[];extern u8 gUnitKindStats[];
void *map,*player,*path; s8 i;u32 id; s32 weather,kind,terrain,owner; s8 *cost;
if(M2C_FIELD(gUnitMovePath,s8 *,0x5b)<arg0)return;
M2C_FIELD(gUnitMovePath,s8 *,0x5b)=arg0-1;
M2C_FIELD(gUnitMovePath+M2C_FIELD(gUnitMovePath,s8 *,0x5b),s8 *,0x4e)=M2C_FIELD(gUnitMovePath,s8 *,0x5a);
for(i=1;i<=M2C_FIELD(gUnitMovePath,s8 *,0x5b);i++){
map=(void *)*gCurrentMap;
owner=(M2C_FIELD(map,u8 *,0x52d4)>>6)+1;
player=map+0x67a4+owner*140;
id=((u32)(gMapConfig<<18)>>31)?(u8)M2C_FIELD(player,u32 *,0x6c):0;
path=gUnitMovePath+i;
weather=GetPlayerArmyVariant(owner);
{
    u8 *costRecord = gMovementCostTable + id * 156 + weather * 40;
    u8 *current = (void *)*gCurrentMap;
    u8 faction = M2C_FIELD(player, u8 *, 0x25);
    u8 *unit;
    s32 previous = M2C_FIELD(path, s8 *, 0x4d);
    s32 x = M2C_FIELD(path, s8 *, 0x36);
    s32 y = M2C_FIELD(path, s8 *, 0x42);
    const u8 *type;
    u16 row;
    costRecord += 4 * faction;
    unit = M2C_FIELD(current, u8 **, 0x52d0);
    kind = (u32)(unit[0] << 26) >> 26;
    type = gUnitKindStats + kind * 0x70;
    {
        u8 movementType = type[0x12];
        row = M2C_FIELD(map + 2 * y, u16 *, 0x3758);
        cost = M2C_FIELD(costRecord, s8 **, 0x64) + movementType * 32;
    }
    terrain = M2C_FIELD(map + x + row, u8 *, 0x1420) & 31;
    M2C_FIELD(path, s8 *, 0x4e) = previous - cost[terrain];
}
}
}
#pragma optimization_level reset
void AppendMovePathStep(s32 x,s32 y){
extern void *gUnitMovePath;extern s32 *gCurrentMap;
void *map; void *player;void *path;s8 i;u32 id;s32 weather;s32 kind;s32 terrain;s8 *cost;u8 *unit;void *table;u16 row;u8 faction;
M2C_FIELD(gUnitMovePath,s8 *,0x5b)++;
M2C_FIELD(gUnitMovePath+M2C_FIELD(gUnitMovePath,s8 *,0x5b),s8 *,0x36)=x;
M2C_FIELD(gUnitMovePath+M2C_FIELD(gUnitMovePath,s8 *,0x5b),s8 *,0x42)=y;
map=(void *)*gCurrentMap;
player=map+0x67a4+((M2C_FIELD(map,u8 *,0x52d4)>>6)+1)*140;
id=((u32)(gMapConfig<<18)>>31)?((PathPlayerId *)(player+0x6c))->id:0;
path=gUnitMovePath;i=M2C_FIELD(path,s8 *,0x5b);
table = data_021261d0 + id * 156;
weather=GetPlayerArmyVariant();
unit = M2C_FIELD((void *)*gCurrentMap,u8 **,0x52d0);
row = M2C_FIELD(map+y*2,u16 *,0x3758);
kind = (u32)(unit[0] << 26) >> 26;
faction = M2C_FIELD(player,u8 *,0x25);
terrain = M2C_FIELD(map+x+row,u8 *,0x1420)&31;
cost = ((s8 **)(table+weather*40))[faction];
M2C_FIELD(path+i,s8 *,0x4e)=M2C_FIELD(path+i-1,s8 *,0x4e)-cost[gMovementTypeTable[kind*112]*32+terrain];
}
#pragma optimization_level reset
/* Return the index of the pending move-path step that stands on tile (x, y),
 * or -1 when no step of the path is there. */
s32 FindMovePathStep(s32 x, s32 y);

/* Replays the map's cursor path arrows into the pending unit move path: each
 * arrow appends the tile one step in that direction to gUnitMovePath, until a
 * stop or empty marker ends the path. */
void ReplayCursorPathSteps(void);

/* Turns the pending move path (gUnitMovePath) into the map's cursor path arrows:
 * each step gets the direction it takes from the step before, and the last arrow
 * is the stop marker. */
void BuildMovePathDirections(void);

/* Rebuild the cursor unit's move range from the last step of its pending move
 * path: flood the unit kind's movement range from that step's cell for the unit's
 * player, using the movement cost the unit has left there. */
M2C_UNK BuildMoveRangeFromPathEnd(void);

/* Rebuild the unit's pending move path so it ends at tile (x, y): trim the path to
 * its first step, rebuild the movement range from there, retrace the cursor path
 * to the tile and replay it into the path. */
void RebuildMovePathToTile(s32 x, s32 y);

/* Checks the pending move path for a repeated cell: returns 0 if any two steps
 * land on the same tile, 1 when every step is on a different tile. */
s32 IsMovePathCellUnique(void);

/* Starts a fresh move path for the unit under the cursor: resets the path to the
   unit's remaining movement, makes the unit's own tile step 0, optionally adds
   the step the movement input has already queued, clears the drawn cursor path
   and updates the path to the cursor. */
void StartUnitMovePath(s32 followInput);

/* Score a cell as an AI move destination: 0 when the cell is invalid or has a unit,
 * otherwise more for cells reached with less movement (and inside the player's move
 * range), plus the terrain's defense score for the cursor unit. */
s32 ScoreMoveCell(s32 x,s32 y);

s32 func_020a086c(s16 *arg0, s16 *arg1);

