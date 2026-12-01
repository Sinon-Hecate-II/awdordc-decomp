/* Split from main_020A0964.c; original range 0x020A0964–0x020A0D18. */
#include "common.h"
#include "battle_map.h"

typedef struct { u8 kind : 6; u8 owner : 2; } MapUnitBits;
typedef struct { u16 unk0 : 13; u16 enabled : 1; u16 unk14 : 2; } MapRuleBits;
typedef struct { u32 value : 8; u32 rest : 24; } MapPlayerBits;

typedef struct { s8 unk0[0x36]; s8 x[12]; s8 y[12]; s8 fuel[12]; } MapPathCoords;

static inline s32 GetPathX(s8 *ctx, s32 index) { return (ctx + index)[0x36]; }
static inline s32 GetPathY(s8 *ctx, s32 index) { return (ctx + index)[0x42]; }

#pragma push
#pragma opt_strength_reduction off
/* Picks the tile the selected unit attacks from when the cursor is put on the
 * target tile (targetX,targetY): a direct or mobile indirect unit chooses the
 * best reachable tile within its attack range (highest ScoreMoveCell, random
 * tie-break), while a static indirect unit attacks from where it stands. The
 * pending move path's last step is used when it is already in range, otherwise
 * the range is flood-filled from it (or taken from the movement preview layer). */
void ChooseAttackPosition(s16 targetX, s16 targetY, s16 *out)
{
    s32 GetUnitAttackRangeMax(BattleMapUnitHead *);
    s32 IsMobileIndirectUnitKind(s32);
    M2C_UNK SelectMapLayer(M2C_UNK);
    M2C_UNK BuildMoveRangeFromPathEnd(void);
    s32 NextRandomValue(void);
    s32 ScoreMoveCell(s32, s32);
    extern s32 *gCurrentMap;
    extern s32 gUnitMovePath;
    extern u8 gUnitMinAttackRange[];
    BattleMapUnitHead *unit;
    u8 *map;
    s8 *path = (s8 *)gUnitMovePath;
    s32 pathIndex = path[UNIT_PATH_LENGTH];
    s32 bestScore, x, y;
    s32 scanX, scanY;
    s8 endX, endY;
    u8 minRange;
    const u8 *rangeTable;
    s32 rangeOffset;
    u16 maxRange;
    s32 dx, dy, distance;
    s32 negDySecond;
    s32 negDyFirst;

    unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    rangeTable = gUnitMinAttackRange;
    rangeOffset = unit->kind * 112;
    endX = GetPathX(path, pathIndex);
    endY = GetPathY(path, pathIndex);
    minRange = rangeTable[rangeOffset];
    maxRange = GetUnitAttackRangeMax(unit);
    if (maxRange > 1 && !IsMobileIndirectUnitKind(M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->kind)) {
        out[0] = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->x;
        out[1] = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->y;
        return;
    }

    dy = endY - targetY;
    distance = dy < 0 ? -dy : dy;
    dx = endX - targetX;
    dx = dx < 0 ? -dx : dx;
    dx += distance;
    distance = dx;
    if (distance >= minRange && distance <= maxRange) {
        map = (u8 *)*gCurrentMap;
        if (!map[endX + M2C_FIELD(map + endY * 2, u16 *, MAP_ROW_OFFSETS)]) {
            out[0] = endX;
            out[1] = endY;
            return;
        }
    }

    SelectMapLayer((M2C_UNK)((u8 *)*gCurrentMap + MAP_CELL_SCORE));
    BuildMoveRangeFromPathEnd();
    bestScore = 0;
    map = (u8 *)*gCurrentMap;
    for (y = 0; y < M2C_FIELD(map, u16 *, MAP_HEIGHT); y++) {
        x = 0;
        if (x < M2C_FIELD(map, u16 *, MAP_WIDTH)) {
            s32 dy = targetY - y;
            negDyFirst = -dy;
            do {
                s32 dx, distance, score;
                s8 cost = M2C_FIELD(map + y * 4, s8 **, MAP_GRID)[x];
                if (cost < 0)
                    continue;
                distance = dy < 0 ? negDyFirst : dy;
                dx = targetX - x;
                dx = dx < 0 ? -dx : dx;
                dx += distance;
                distance = dx;
                if (distance < minRange || distance > maxRange)
                    continue;
                score = ScoreMoveCell(x, y);
                if (!score)
                    continue;
                if (score > bestScore) {
                    out[0] = x;
                    bestScore = score;
                    out[1] = y;
                } else if (score == bestScore) {
                    if (NextRandomValue() & 1) {
                        out[0] = x;
                        out[1] = y;
                    }
                }
            } while (++x, map = (u8 *)*gCurrentMap, x < M2C_FIELD(map, u16 *, MAP_WIDTH));
        }
    }
    SelectMapLayer((M2C_UNK)(map + MAP_CELL_ORDER));
    if (bestScore)
        return;

    SelectMapLayer((M2C_UNK)((u8 *)*gCurrentMap + MAP_CELL_ORDER));
    bestScore = 0;
    map = (u8 *)*gCurrentMap;
    for (scanY = 0; scanY < M2C_FIELD(map, u16 *, MAP_HEIGHT); scanY++) {
        scanX = 0;
        if (scanX < M2C_FIELD(map, u16 *, MAP_WIDTH)) {
            s32 dy = targetY - scanY;
            negDySecond = -dy;
            do {
                s32 dx, distance, score;
                s8 cost = M2C_FIELD(map + scanY * 4, s8 **, MAP_GRID)[scanX];
                if (cost < 0 || cost > MAP_GRID_NO_UNIT_MAX)
                    continue;
                distance = dy < 0 ? negDySecond : dy;
                dx = targetX - scanX;
                dx = dx < 0 ? -dx : dx;
                dx += distance;
                distance = dx;
                if (distance < minRange || distance > maxRange)
                    continue;
                score = ScoreMoveCell(scanX, scanY);
                if (!score)
                    continue;
                if (score > bestScore) {
                    out[0] = scanX;
                    bestScore = score;
                    out[1] = scanY;
                } else if (score == bestScore) {
                    if (NextRandomValue() & 1) {
                        out[0] = scanX;
                        out[1] = scanY;
                    }
                }
            } while (++scanX, map = (u8 *)*gCurrentMap, scanX < M2C_FIELD(map, u16 *, MAP_WIDTH));
        }
    }
}

#pragma pop

#pragma push
#pragma opt_common_subs off
void UpdateUnitMovePathForCursor(void);
#pragma pop
/* The side the move path enters step `step` through: compare the step's cell to
 * the previous step's and return a PATH_EDGE_* index into gPathArrowTiles, or 0
 * for step 0 or when the two cells do not differ. */
s32 UnitPath_GetIncomingDir(s32 step);

/* The side the move path leaves step `step` through: compare the step's cell to
 * the next step's and return a PATH_EDGE_* index into gPathArrowTiles, or 0 when
 * step is the last one or the two cells do not differ. */
s32 UnitPath_GetOutgoingDir(s32 step);

/* Enter the unit move-path preview: start the map view's cell-raise animation and
 * clear the preview object's frame counter at +0x5C. */
void StartMovePathPreview(void *preview);

/* Per-frame refresh of the selected unit's move-path preview: advance the
 * cell-raise animation, rebuild the path to follow the cursor, then redraw the
 * path arrows. */
void UpdateMovePathPreview(void);

/* Vtable thunk: reset the map view's cell-raise animation timer to its idle
 * state, forwarding to ResetMapViewRaiseTimer. */
void ResetMapViewRaiseTimerThunk(void);

#pragma push
#pragma opt_strength_reduction off
/* Draws the pending move path of the unit under the cursor: for every path
 * step it picks the arrow tile from gPathArrowTiles by the directions of the
 * segments entering and leaving the step and draws it as a 16x16 sprite at
 * the cell's world position. Nothing is drawn for an empty path or when the
 * path belongs to a unit of another player. */
void DrawUnitMovePath(s32 arg0, s32 arg1);
#pragma pop
/* Init callback of the direction-marker sprite (gDirectionMarkerSpriteClass
 * +0x14; its per-frame update is DrawDirectionMarker at +0x1C). The release
 * build has nothing to set up here, so it is empty. */
void InitDirectionMarker(void);

/* Draw callback of a cursor direction marker: draws the arrow tile that shows
 * the marker's direction (0x100 + 2 * direction) at the world position of the
 * tile the marker sits on. */
void DrawDirectionMarker(DirectionMarker *marker);

/* Create the direction marker sprite on map tile (x, y) showing the given
 * `direction`; returns the new marker. */
DirectionMarker *CreateDirectionMarker(s32 x, s32 y, s16 direction);

/* Remove the cursor direction markers: every arrow sprite of
 * gDirectionMarkerSpriteClass that shows a picked attack direction. */
void DeleteDirectionMarkerSprites(void);

#pragma opt_strength_reduction off
/* Battle start: give every impact-feature cell its full destructible-terrain
   HP and clear the HP of every other cell. */
void ResetTerrainHitPoints(void);
#pragma opt_strength_reduction reset
/* Decode the run-length terrain hit points of a saved map record into the map's
 * per-cell table: a byte with MAP_CELL_TERRAIN_HP_PRESENT set is one cell's
 * value, a byte below 0x80 is that many cells with no hit points, and
 * MAP_TERRAIN_HP_RLE_END closes the data. */
void DecodeTerrainHitPoints(u8 *data);

/* Run-length encode the battle map's per-cell terrain-HP grid into dst: a run of
 * zero cells becomes its count byte, a nonzero cell is written as itself (its
 * MAP_CELL_TERRAIN_HP_PRESENT bit keeps it apart from a count) and
 * MAP_TERRAIN_HP_RLE_END closes the data. */
void EncodeTerrainHitPoints(u8 *dst);

#pragma opt_strength_reduction off
/* Applies the terrain change of an impact blast centred on tile (x, y): every
 * cell within the blast's reach becomes plain ground, an owned property caught
 * in it becomes wasteland, and an impact-feature cell becomes a crater.  The
 * reach is the movement range of the impact's pseudo unit kind; a map record
 * that contains an impact tile replays the same blast when the map is loaded. */
void ApplyTerrainBlast(s32 x, s32 y);
#pragma opt_strength_reduction reset
