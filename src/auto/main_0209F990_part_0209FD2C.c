/* Split from main_0209F990.c; original range 0x0209FD2C–0x020A0068. */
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
s32 CollectCapturableProperties(void) {
    /* Walk the map grid; for every cell whose stored value is >= 0 and
       whose passability test succeeds, append (x, y, value) to the output
       list. Terminate the list with a -1 sentinel and return the count. */
    s32 GetTerrainPropertyFlagsAt(s32, s32);
    extern void *gTargetList;
    extern s32 *gCurrentMap;
    s32 count;
    u8 *out;
    s32 x;
    s32 y;
    M2C_UNK *obj;
    u32 type;

    out = gTargetList;
    obj = (M2C_UNK *)*gCurrentMap;
    count = 0;
    type = (u32)(M2C_FIELD(M2C_FIELD(obj, u8 **, 0x52D0), u8 *, 0) << 26) >> 26;
    if (type != 1 && type != 2 && type != 3) return 0;
    y = 0;
    if ((s32)M2C_FIELD(obj, u16 *, 0x5146) > 0) {
        do {
            x = 0;
            if ((s32)M2C_FIELD(obj, u16 *, 0x5144) > 0) {
                do {
                    if (M2C_FIELD(M2C_FIELD((u8 *)obj + y * 4, s8 **, 0x52E8), s8 *, x) >= 0 && GetTerrainPropertyFlagsAt(x, y) == 1) {
                        M2C_FIELD(out, u8 *, 0) = (u8)x;
                        M2C_FIELD(out, u8 *, 1) = (u8)y;
                        count++;
                        M2C_FIELD(out, s16 *, 2) = M2C_FIELD(M2C_FIELD((u8 *)(void *)*gCurrentMap + y * 4, s8 **, 0x52E8), s8 *, x);
                        out = (u8 *)out + 4;
                    }
                    x++;
                    obj = (M2C_UNK *)*gCurrentMap;
                } while (x < (s32)M2C_FIELD(obj, u16 *, 0x5144));
            }
            y++;
        } while (y < (s32)M2C_FIELD(obj, u16 *, 0x5146));
    }
    M2C_FIELD(out, s16 *, 2) = -1;
    return count;
}

/* Fills the shared target list (gTargetList) with every supply-target cell the
 * cursor's player can reach: each entry keeps the cell's stored value in its id
 * and the list ends with a 0 id. Returns the number of entries written. */
s32 CollectSupplyTargets(void) {
    s32 IsSupplyTargetAt(s32, s32);
    extern void *gTargetList;
    extern s32 *gCurrentMap;
    u8 *map;
    MapTargetEntry *out;
    s32 x;
    s32 y;

    out = (MapTargetEntry *)M2C_FIELD(&gTargetList, u8 **, 4);
    map = (u8 *)*gCurrentMap;
    y = 0;
    if ((s32)M2C_FIELD(map, u16 *, MAP_HEIGHT) > 0) {
        do {
            x = 0;
            if ((s32)M2C_FIELD(map, u16 *, MAP_WIDTH) > 0) {
                do {
                    if (M2C_FIELD(map + y * 4, s8 **, MAP_GRID)[x] >= 0 && IsSupplyTargetAt(x, y)) {
                        u8 *current = (u8 *)*gCurrentMap;
                        u16 row = M2C_FIELD(current + y * 2, u16 *, MAP_ROW_OFFSETS);
                        out->id = (current + x)[row];
                        out += 1;
                    }
                    x++;
                    map = (u8 *)*gCurrentMap;
                } while (x < (s32)M2C_FIELD(map, u16 *, MAP_WIDTH));
            }
            y++;
        } while (y < (s32)M2C_FIELD(map, u16 *, MAP_HEIGHT));
    }

    out->id = 0;
    return out - (MapTargetEntry *)M2C_FIELD(&gTargetList, u8 **, 4);
}

s32 CollectReachableMissileSilos(void) {
    /* Same as CollectCapturableProperties but using the secondary passability test
       (IsMissileSiloCell). */
    s32 IsMissileSiloCell(s32, s32);
    extern void *gTargetList;
    extern s32 *gCurrentMap;
    s32 count;
    u8 *out;
    s32 x;
    s32 y;
    M2C_UNK *obj;
    u32 type;

    out = gTargetList;
    obj = (M2C_UNK *)*gCurrentMap;
    count = 0;
    type = (u32)(M2C_FIELD(M2C_FIELD(obj, u8 **, 0x52D0), u8 *, 0) << 26) >> 26;
    if (type != 1 && type != 2 && type != 3) return 0;
    y = 0;
    if ((s32)M2C_FIELD(obj, u16 *, 0x5146) > 0) {
        do {
            x = 0;
            if ((s32)M2C_FIELD(obj, u16 *, 0x5144) > 0) {
                do {
                    if (M2C_FIELD(M2C_FIELD((u8 *)obj + y * 4, s8 **, 0x52E8), s8 *, x) >= 0 && IsMissileSiloCell(x, y) == 1) {
                        M2C_FIELD(out, u8 *, 0) = (u8)x;
                        M2C_FIELD(out, u8 *, 1) = (u8)y;
                        count++;
                        M2C_FIELD(out, s16 *, 2) = M2C_FIELD(M2C_FIELD((u8 *)(void *)*gCurrentMap + y * 4, s8 **, 0x52E8), s8 *, x);
                        out = (u8 *)out + 4;
                    }
                    x++;
                    obj = (M2C_UNK *)*gCurrentMap;
                } while (x < (s32)M2C_FIELD(obj, u16 *, 0x5144));
            }
            y++;
        } while (y < (s32)M2C_FIELD(obj, u16 *, 0x5146));
    }
    M2C_FIELD(out, s16 *, 2) = -1;
    return count;
}

/* Set the cell (x, y) the pending unit move path was last drawn from. */
void SetUnitPathCursor(u16 x, u16 y) {
    extern void *gUnitMovePath;
    M2C_FIELD(gUnitMovePath, s8 *, UNIT_PATH_CURSOR_X) = x;
    M2C_FIELD(gUnitMovePath, s8 *, UNIT_PATH_CURSOR_Y) = y;
}

#pragma optimization_level 3
void func_020a0068(s32 arg0);
#pragma optimization_level reset
void AppendMovePathStep(s32 x,s32 y);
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

