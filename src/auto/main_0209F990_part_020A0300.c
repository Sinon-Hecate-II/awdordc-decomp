/* Split from main_0209F990.c; original range 0x020A0300–0x020A086C. */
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
void func_020a0068(s32 arg0);
#pragma optimization_level reset
void AppendMovePathStep(s32 x,s32 y);
#pragma optimization_level reset
/* Return the index of the pending move-path step that stands on tile (x, y),
 * or -1 when no step of the path is there. */
s32 FindMovePathStep(s32 x, s32 y) {
    extern void *gUnitMovePath;
    s8 index;
    void *path = gUnitMovePath;
    char *step;
    index = 0;
    if (index <= M2C_FIELD(path, volatile s8 *, UNIT_PATH_LENGTH)) {
        step = path;
        do {
            if (x == M2C_FIELD(step, s8 *, UNIT_PATH_X) && y == M2C_FIELD(step, s8 *, UNIT_PATH_Y)) return index;
            step++;
            index++;
        } while (index <= M2C_FIELD(path, volatile s8 *, UNIT_PATH_LENGTH));
    }
    return -1;
}

/* Replays the map's cursor path arrows into the pending unit move path: each
 * arrow appends the tile one step in that direction to gUnitMovePath, until a
 * stop or empty marker ends the path. */
void ReplayCursorPathSteps(void) {
    void AppendMovePathStep(s32, s32);
    extern s32 *gCurrentMap;
    extern void *gUnitMovePath;
    s8 *cursor = (s8 *)*gCurrentMap + MAP_CURSOR_PATH;
    s8 *movePath;
    s8 *lastStep;
    for (;;) {
        switch (*cursor++ + 1) {
        case MOVE_DIR_NONE + 1:
        case MOVE_DIR_STOP + 1:
            return;
        case MOVE_DIR_LEFT + 1:
            movePath = gUnitMovePath;
            lastStep = movePath + movePath[UNIT_PATH_LENGTH];
            AppendMovePathStep((s8)(lastStep[UNIT_PATH_X] - 1), lastStep[UNIT_PATH_Y]);
            break;
        case MOVE_DIR_RIGHT + 1:
            movePath = gUnitMovePath;
            lastStep = movePath + movePath[UNIT_PATH_LENGTH];
            AppendMovePathStep((s8)(lastStep[UNIT_PATH_X] + 1), lastStep[UNIT_PATH_Y]);
            break;
        case MOVE_DIR_UP + 1:
            movePath = gUnitMovePath;
            lastStep = movePath + movePath[UNIT_PATH_LENGTH];
            AppendMovePathStep(lastStep[UNIT_PATH_X], (s8)(lastStep[UNIT_PATH_Y] - 1));
            break;
        case MOVE_DIR_DOWN + 1:
            movePath = gUnitMovePath;
            lastStep = movePath + movePath[UNIT_PATH_LENGTH];
            AppendMovePathStep(lastStep[UNIT_PATH_X], (s8)(lastStep[UNIT_PATH_Y] + 1));
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        default:
            break;
        }
    }
}

/* Turns the pending move path (gUnitMovePath) into the map's cursor path arrows:
 * each step gets the direction it takes from the step before, and the last arrow
 * is the stop marker. */
void BuildMovePathDirections(void) {
    extern void *gUnitMovePath;
    extern s32 *gCurrentMap;

    s8 i;
    u8 *step;

    i = 1;
    if (((s8 *)gUnitMovePath)[0x5b] >= 1) {
    do {
        step = (u8 *)gUnitMovePath + i;
        if ((s8)step[0x36] < (s8)step[0x35]) {
            *((u8 *)((u8 *)*gCurrentMap + i + 0x5387)) = MOVE_DIR_LEFT;
        } else if ((s8)step[0x36] > (s8)step[0x35]) {
            *((u8 *)((u8 *)*gCurrentMap + i + 0x5387)) = MOVE_DIR_RIGHT;
        } else {
            if ((s8)step[0x42] < (s8)step[0x41]) {
                *((u8 *)((u8 *)*gCurrentMap + i + 0x5387)) = MOVE_DIR_UP;
            } else {
                *((u8 *)((u8 *)*gCurrentMap + i + 0x5387)) = MOVE_DIR_DOWN;
            }
        }
        i++;
    } while (i <= (s8)((u8 *)gUnitMovePath)[0x5b]);

    }
    *((u8 *)((u8 *)*gCurrentMap + (i - 1) + 0x5388)) = MOVE_DIR_STOP;
    return;
}

/* Rebuild the cursor unit's move range from the last step of its pending move
 * path: flood the unit kind's movement range from that step's cell for the unit's
 * player, using the movement cost the unit has left there. */
M2C_UNK BuildMoveRangeFromPathEnd(void) {
    extern void *gUnitMovePath; extern s32 *gCurrentMap;
    void FloodFillUnitRangeForPlayer(u16, s32, s32, u32, s32, s32);
    s8 *path;
    s8 *lastStep;
    u8 *map;

    path = gUnitMovePath;
    lastStep = path + path[UNIT_PATH_LENGTH];
    map = (u8 *)*gCurrentMap;
    FloodFillUnitRangeForPlayer((u16)((map[MAP_CURSOR_UNIT_ID] >> 6) + 1), lastStep[UNIT_PATH_X], lastStep[UNIT_PATH_Y], (u32)(M2C_FIELD(M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT), u8 *, 0) << 26) >> 26, lastStep[UNIT_PATH_STEP_COST], 1);
}

/* Rebuild the unit's pending move path so it ends at tile (x, y): trim the path to
 * its first step, rebuild the movement range from there, retrace the cursor path
 * to the tile and replay it into the path. */
void RebuildMovePathToTile(s32 x, s32 y) {
    M2C_UNK BuildMovePathForTile(M2C_UNK, M2C_UNK, s32);
    M2C_UNK BuildMoveRangeFromPathEnd();
    extern s32 *gCurrentMap;
    func_020a0068(1);
    BuildMoveRangeFromPathEnd();
    BuildMovePathForTile(x, y, *gCurrentMap + MAP_CURSOR_PATH);
    ReplayCursorPathSteps();
}

/* Checks the pending move path for a repeated cell: returns 0 if any two steps
 * land on the same tile, 1 when every step is on a different tile. */
s32 IsMovePathCellUnique(void) {
    extern void *gUnitMovePath;
    void *path = gUnitMovePath;
    s8 i, j;
    s8 *step, *other;
    s32 x;

    i = M2C_FIELD(path, s8 *, UNIT_PATH_LENGTH);
    if (i > 0) {
        step = path + i;
        do {
            j = i - 1;
            if (j >= 0) do {
                x = step[UNIT_PATH_X];
                other = path + j;
                if (x == other[UNIT_PATH_X] && step[UNIT_PATH_Y] == other[UNIT_PATH_Y]) return 0;
                j--;
            } while (j >= 0);
            i--;
            step--;
        } while (i > 0);
    }
    return 1;
}

/* Starts a fresh move path for the unit under the cursor: resets the path to the
   unit's remaining movement, makes the unit's own tile step 0, optionally adds
   the step the movement input has already queued, clears the drawn cursor path
   and updates the path to the cursor. */
void StartUnitMovePath(s32 followInput) {
    extern void *gUnitMovePath;
    extern s32 *gCurrentMap;
    s32 GetUnitRemainingMoveRange(s32);
    void AppendMovePathStep(s32, s32);
    M2C_UNK UpdateUnitMovePathForCursor();
    void SetUnitPathCursor(u16, u16);
    void *unit;
    M2C_FIELD(gUnitMovePath, s8 *, UNIT_PATH_START_COST) = GetUnitRemainingMoveRange(M2C_FIELD((void *)*gCurrentMap, s32 *, MAP_CURSOR_UNIT));
    M2C_FIELD(gUnitMovePath, s8 *, UNIT_PATH_LENGTH) = 0;
    func_020a0068(0);
    unit = M2C_FIELD((void *)*gCurrentMap, void **, MAP_CURSOR_UNIT);
    AppendMovePathStep(M2C_FIELD(unit, s8 *, MAP_UNIT_X), M2C_FIELD(unit, s8 *, MAP_UNIT_Y));
    M2C_FIELD(gUnitMovePath, s8 *, UNIT_PATH_STEP_COST) = M2C_FIELD(gUnitMovePath, s8 *, UNIT_PATH_START_COST);
    if (followInput != 0) ReplayCursorPathSteps();
    M2C_FIELD((void *)*gCurrentMap, u8 *, MAP_CURSOR_PATH) = MOVE_DIR_STOP;
    SetUnitPathCursor(0xffff, 0xffff); UpdateUnitMovePathForCursor();
}

/* Score a cell as an AI move destination: 0 when the cell is invalid or has a unit,
 * otherwise more for cells reached with less movement (and inside the player's move
 * range), plus the terrain's defense score for the cursor unit. */
s32 ScoreMoveCell(s32 x,s32 y){
extern s32 *gCurrentMap;
void *map; s32 moveCost; u8 *cursorUnit; s32 cellOffset; s32 player; s32 kind; s32 terrain; s32 score=0;
if(x<0||y<0||x>=M2C_FIELD((void *)*gCurrentMap,u16 *,MAP_WIDTH)||y>=M2C_FIELD((void *)*gCurrentMap,u16 *,MAP_HEIGHT))return 0;
map=(void *)*gCurrentMap;
moveCost=M2C_FIELD(M2C_FIELD(map+y*4,s8 **,MAP_GRID),s8 *,x);
if(moveCost<0||moveCost>MAP_GRID_NO_UNIT_MAX)return 0;
if(M2C_FIELD(map,u8 *,x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)))return score;
score+=(MAP_GRID_NO_UNIT_MAX-moveCost)<<8;
score+=IsCellInPlayerMoveRange((M2C_FIELD(map,u8 *,MAP_CURSOR_UNIT_ID)>>6)+1,x,y)?64:0;
map=(void *)*gCurrentMap;
cellOffset=x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS);
cursorUnit=M2C_FIELD(map,u8 **,MAP_CURSOR_UNIT);
player=(M2C_FIELD(map,u8 *,MAP_CURSOR_UNIT_ID)>>6)+1;
kind=(u32)(cursorUnit[0]<<26)>>26;
terrain=M2C_FIELD(map+cellOffset,u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK;
return score+GetTerrainDefenseScore(player,kind,terrain);
}

s32 func_020a086c(s16 *arg0, s16 *arg1);

