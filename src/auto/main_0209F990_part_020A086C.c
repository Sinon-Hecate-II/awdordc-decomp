/* Split from main_0209F990.c; original range 0x020A086C–0x020A0964. */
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

s32 func_020a086c(s16 *arg0, s16 *arg1) {
    s32 ScoreMoveCell(s32, s32);
    s32 NextRandomValue(void);
    unsigned long long _s32_div_f(s32, s32);
    extern s8 data_0211fbbc[];
    s32 xv = *arg0;
    s32 yv = *arg1;
    s32 best = 0;
    s32 tiecount = 0;
    s32 i;
    s32 off = 0;
    s32 scores[4];
    for (i = 0; i < 4; i++) {
        s32 sc = ScoreMoveCell(xv + (s32)data_0211fbbc[off], yv + (s32)data_0211fbbc[off + 1]);
        scores[i] = sc;
        if (sc > best) { best = sc; tiecount = 0; }
        else if (sc == best) { tiecount++; }
        off += 2;
    }
    if (best == 0) return 0;
    {
        unsigned long long q = _s32_div_f(NextRandomValue(), tiecount + 1);
        s32 ticket = (s32)(q >> 32);
        s32 idx = 0;
        for (idx = 0; idx < 4; idx++) {
            if (scores[idx] == best) {
                if (ticket == 0) break;
                ticket--;
            }
        }
        *arg0 = (s16)(xv + (s32)data_0211fbbc[idx * 2]);
        *arg1 = (s16)(yv + (s32)data_0211fbbc[idx * 2 + 1]);
    }
    return 1;
}

