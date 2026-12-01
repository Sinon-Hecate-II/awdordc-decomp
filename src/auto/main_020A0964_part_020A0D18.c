/* Split from main_020A0964.c; original range 0x020A0D18–0x020A11FC. */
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
void ChooseAttackPosition(s16 targetX, s16 targetY, s16 *out);

#pragma pop

#pragma push
#pragma opt_common_subs off
void UpdateUnitMovePathForCursor(void) {
    M2C_UNK SetUnitPathCursor(M2C_UNK, M2C_UNK);
    M2C_UNK SelectMapLayer(M2C_UNK);
    M2C_UNK BuildMoveRangeFromPathEnd(void);
    M2C_UNK func_020a086c(M2C_UNK, M2C_UNK);
    M2C_UNK BuildMovePathForTile(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK ReplayCursorPathSteps(void);
    M2C_UNK IsMovePathCellUnique(void);
    M2C_UNK RebuildMovePathToTile(M2C_UNK, M2C_UNK);
    s32 FindMovePathStep(s8, s8);
    void func_020a0068(s8);
    void AppendMovePathStep(s8, s8);
    s32 GetPlayerArmyVariant(s32);
    extern s32 *gCurrentMap;
    extern s32 gUnitMovePath;
    extern u8 gUnitMaxAttackRange[];
    extern u16 gMapConfig[];
    extern u8 data_021261d0[];
    extern u8 gMovementTypeTable[];
    s32 cx, cy, dx, dy;
    s8 *ctx;
    u8 *player;
    s32 y, idx, fuel, x;
    u8 *base;
    u32 mode;
    s32 startX;
    u8 *initialBase;
    u32 kind;
    s32 rowOffset;
    s8 index;
    s32 owner, result;
    s8 *costTable;
    s32 terrain;
    u32 moveType;
    s16 sx, sy;
    initialBase = (u8 *)*gCurrentMap;
    if (*(u16 *)(initialBase + 0x52b4) != 2) return;
    ctx = (s8 *)gUnitMovePath;
    startX = *(s16 *)(initialBase + 0x52c2);
    if (ctx[0x34] == startX && ctx[0x35] == *(s16 *)(initialBase + 0x52c4)) return;
    SetUnitPathCursor((u16)startX, *(u16 *)(initialBase + 0x52c4));
    base = (u8 *)*gCurrentMap;
    y = *(s16 *)(base + 0x52c4);
    x = *(s16 *)(base + 0x52c2);
    if ((*(s8 **)(base + y * 4 + 0x52e8))[x] > 110) {
        kind = (*(MapUnitBits **)(base + 0x52d0))->kind;
        if (gUnitMaxAttackRange[kind * 112] > 1) return;
        ctx = (s8 *)gUnitMovePath;
        index = ctx[0x5b];
        cy = ctx[0x42 + index];
        cx = ctx[0x36 + index];
        dy = cy - y; if (dy < 0) dy = -dy;
        dx = cx - x; if (dx < 0) dx = -dx;
        if (dx + dy == 1 && base[cx + *(u16 *)(base + cy * 2 + 0x3758)] == 0) return;
        SelectMapLayer(base + 0x2338);
        BuildMoveRangeFromPathEnd();
        sx = x; sy = y;
        if (func_020a086c(&sx, &sy)) {
            BuildMovePathForTile(sx, sy, (u8 *)*gCurrentMap + 0x5388);
            ReplayCursorPathSteps();
            if (!IsMovePathCellUnique()) RebuildMovePathToTile(sx, sy);
        } else {
            SelectMapLayer((u8 *)*gCurrentMap + 0x1e30);
            sx = x; sy = y;
            if (func_020a086c(&sx, &sy)) {
                SelectMapLayer((u8 *)*gCurrentMap + 0x2338);
                RebuildMovePathToTile(sx, sy);
            } else {
                SelectMapLayer((u8 *)*gCurrentMap + 0x1e30);
                return;
            }
        }
        SelectMapLayer((u8 *)*gCurrentMap + 0x1e30);
        x = sx; y = sy;
    }
    if ((*(s8 **)((u8 *)*gCurrentMap + y * 4 + 0x52e8))[x] == -1) return;
    result = FindMovePathStep((s8)x, (s8)y);
    if (result != -1) {
        func_020a0068((s8)(result + 1));
        ctx = (s8 *)gUnitMovePath;
        ((u8 *)*gCurrentMap)[0x52d5] = ctx[0x5a] - (ctx + ctx[0x5b])[0x4e];
        return;
    }
    base = (u8 *)*gCurrentMap;
    owner = (base[0x52d4] >> 6) + 1;
    player = base + 0x67a4 + owner * 0x8c;
    if (((MapRuleBits *)gMapConfig)->enabled == 0) mode = 0;
    else mode = ((MapPlayerBits *)(player + 0x6c))->value;
    ctx = (s8 *)gUnitMovePath;
    idx = ctx[0x5b];
    fuel = (ctx + idx)[0x4e];
    result = GetPlayerArmyVariant(owner);
    kind = (*(MapUnitBits **)((u8 *)*gCurrentMap + 0x52d0))->kind;
    rowOffset = *(u16 *)(base + y * 2 + 0x3758);
    terrain = (base + (x + rowOffset))[0x1420];
    moveType = gMovementTypeTable[kind * 112];
    costTable = *(s8 **)(data_021261d0 + mode * 0x9c + result * 0x28 + player[0x25] * 4);
    if (fuel >= (costTable + moveType * 32)[terrain & 31]) {
        ctx = (s8 *)gUnitMovePath;
        dy = (ctx + idx)[0x42] - y; if (dy < 0) dy = -dy;
        dx = (ctx + idx)[0x36] - x; if (dx < 0) dx = -dx;
        if (dx + dy == 1) {
            AppendMovePathStep((s8)x, (s8)y);
            ctx = (s8 *)gUnitMovePath;
            ((u8 *)*gCurrentMap)[0x52d5] = ctx[0x5a] - (ctx + ctx[0x5b])[0x4e];
            return;
        }
    }
    if (fuel == 0) func_020a0068(1);
    SelectMapLayer((u8 *)*gCurrentMap + 0x2338);
    BuildMoveRangeFromPathEnd();
    base = (u8 *)*gCurrentMap;
    if ((*(s8 **)(base + y * 4 + 0x52e8))[x] == -1) {
        RebuildMovePathToTile(x, y);
    } else {
        BuildMovePathForTile(x, y, base + 0x5388);
        ReplayCursorPathSteps();
        if (!IsMovePathCellUnique()) RebuildMovePathToTile(x, y);
    }
    SelectMapLayer((u8 *)*gCurrentMap + 0x1e30);
}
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
