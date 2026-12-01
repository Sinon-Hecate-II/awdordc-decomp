/* Split from main_0209F990.c; original range 0x0209F990–0x0209FD2C. */
#include "common.h"
#include "battle_map.h"
typedef struct PathPlayerId { u32 id:8; u32 rest:24; } PathPlayerId;
typedef struct UnkCellBits { u8 pad[5]; u8 bits:3; u8 rest:5; } UnkCellBits;
extern u16 gMapConfig;
extern u8 data_021261d0[];
extern u8 gMovementTypeTable[];

#pragma opt_strength_reduction off
s32 func_0209f990(void) {
    void ResetTargetList(void);
    void AppendTargetEntry(s32, s32, s32, s32);
    s32 GetTileTargetKind(s32, s32);
    void *FindMapOrderAtTile(s32, s32);
    u8 AreUnitIdsOnSameTeam(s32, s32);
    void RunBattleIfTarget(s32, s32, void *);
    u8 IsSameTeam(s32, s32);
    void func_020d1690(s32, s32, void *);
    extern s32 *gCurrentMap;
    extern void *gTargetList;

    s32 id;
    s32 visible;
    s32 x;
    s32 y;
    u8 *obj;
    void *dim;
    s32 bits;

    ResetTargetList();
    obj = (u8 *)*gCurrentMap;
    y = 0;
    if ((s32)M2C_FIELD(obj, u16 *, 0x5146) > 0) {
        do {
            x = 0;
            if ((s32)M2C_FIELD(obj, u16 *, 0x5144) > 0) {
                do {
                    if (M2C_FIELD(M2C_FIELD(obj + y * 4, s8 **, 0x52E8), s8 *, x) >= 0) {
                        id = M2C_FIELD(obj, u8 *, x + M2C_FIELD(obj + y * 2, u16 *, 0x3758));
                        visible = GetTileTargetKind(x, y);
                        if (id != 0) {
                            if (AreUnitIdsOnSameTeam(M2C_FIELD((u8 *)*gCurrentMap, u8 *, 0x52d4), id) == 0) {
                                RunBattleIfTarget(M2C_FIELD((u8 *)*gCurrentMap, u8 *, 0x52d4), id, (void *)((u8 *)*gCurrentMap + 0x52dc));
                                if (M2C_FIELD((u8 *)*gCurrentMap, s16 *, 0x6ed6) != 0) {
                                    AppendTargetEntry(x, y, id, 0);
                                }
                            }
                        } else {
                            if (visible != 0) {
                                dim = FindMapOrderAtTile(x, y);
                                if (dim != 0) {
                                    bits = (s32)((UnkCellBits *)dim)->bits;
                                    if (bits != 0) {
                                        if (IsSameTeam((M2C_FIELD((u8 *)*gCurrentMap, u8 *, 0x52d4) >> 6) + 1, bits) != 0) {
                                            goto next_cell;
                                        }
                                    }
                                }
                                func_020d1690(M2C_FIELD((u8 *)*gCurrentMap, u8 *, 0x52d4), visible, (void *)((u8 *)*gCurrentMap + 0x52dc));
                                if (M2C_FIELD((u8 *)*gCurrentMap, s16 *, 0x6ed6) != 0) {
                                    AppendTargetEntry(x, y, 0, (s32)(u16)visible);
                                }
                            }
                        }
                    }
next_cell:
                    x++;
                    obj = (u8 *)*gCurrentMap;
                } while (x < (s32)M2C_FIELD(obj, u16 *, 0x5144));
            }
            y++;
        } while (y < (s32)M2C_FIELD(obj, u16 *, 0x5146));
    }
    return M2C_FIELD(&gTargetList, s32 *, 8);
}
#pragma opt_common_subs off
s32 func_0209fb70(void) {
    void ResetTargetList(void);
    void AppendTargetEntry(s32, s32, s32, s32);
    s32 GetTileTargetKind(s32, s32);
    void *FindMapOrderAtTile(s32, s32);
    u8 AreUnitIdsOnSameTeam(s32, s32);
    s32 func_020d0a08(M2C_UNK, void *);
    s32 CanUnitDamageKind(u8 *, M2C_UNK);
    u8 IsSameTeam(s32, s32);
    extern s32 *gCurrentMap;
    extern void *gTargetList;

    s32 id;
    s32 visible;
    s32 x;
    s32 y;
    M2C_UNK *obj;
    void *dim;
    s32 bits;

    ResetTargetList();
    obj = (M2C_UNK *)*gCurrentMap;
    y = 0;
    if ((s32)M2C_FIELD(obj, u16 *, 0x5146) <= 0) goto done;
    do {
        x = 0;
        if ((s32)M2C_FIELD(obj, u16 *, 0x5144) <= 0) goto next_row;
        do {
            if (M2C_FIELD(M2C_FIELD((u8 *)obj + y * 4, s8 **, 0x52E8), s8 *, x) < 0) goto next_cell;
            id = M2C_FIELD(obj, u8 *, x + M2C_FIELD((u8 *)obj + y * 2, u16 *, 0x3758));
            visible = GetTileTargetKind(x, y);
            if (id != 0) {
                if (AreUnitIdsOnSameTeam(M2C_FIELD((M2C_UNK *)*gCurrentMap, u8 *, 0x52d4), id) == 0) {
                    if (func_020d0a08(M2C_FIELD((M2C_UNK *)*gCurrentMap, M2C_UNK *, 0x52d0), (u8 *)(M2C_UNK *)*gCurrentMap + 0x59a4 + id * 14) != 0) {
                        AppendTargetEntry(x, y, id, 0);
                    }
                }
            } else {
                if (visible != 0) {
                    dim = FindMapOrderAtTile(x, y);
                    if (dim != 0) {
                        bits = (s32)((UnkCellBits *)dim)->bits;
                        if (bits != 0) {
                            if (IsSameTeam((M2C_FIELD((M2C_UNK *)*gCurrentMap, u8 *, 0x52d4) >> 6) + 1, bits) != 0) {
                                goto next_cell;
                            }
                        }
                    }
                    if (CanUnitDamageKind((u8 *)M2C_FIELD((M2C_UNK *)*gCurrentMap, M2C_UNK *, 0x52d0), visible) != 0) {
                        AppendTargetEntry(x, y, 0, (s32)(u16)visible);
                    }
                }
            }
next_cell:
            x++;
            obj = (M2C_UNK *)*gCurrentMap;
        } while (x < (s32)M2C_FIELD(obj, u16 *, 0x5144));
next_row:
        y++;
    } while (y < (s32)M2C_FIELD(obj, u16 *, 0x5146));
done:
    return M2C_FIELD(&gTargetList, s32 *, 8);
}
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

