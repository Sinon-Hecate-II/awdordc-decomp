/* Split from main_020BBBBC.c; original range 0x020BC0E0–0x020BC454. */
#include "common.h"
#include "battle_map.h"
static inline s16 BC454Direction(s16 *p,s32 dir) { return p[dir*2]; }

void CreateAttackTargetEffect(s16 targetX, s16 targetY, s32 sourceX, s32 sourceY, s32 owner);

/* Create the player unit view portrait for `player` and refresh the map view;
 * a human current player also counts one toward record 6. */
void ShowPlayerUnitView(M2C_UNK player);

/* Unit-move task start: build the straight path from the task's unit to the
 * task's target tile, begin its move sprite, then move the unit record along the
 * path and mark the move-range tiles the path crosses. */
void StartUnitMoveToTile(void *task);

/* Create the marker sprite for the adjacent unit the map-cursor option in
 * direction `dir` points at: place it at the cursor cell offset by that direction
 * and attach the unit standing on the target cell. */
void CreateAdjacentAllyMarker(s32 dir);

/* Thunk: spawn the map cursor's option (context-menu) sprite by creating it
 * from its sprite class. */
void SpawnMapCursorOptionSprite(void);

/* AI ammo action: create the action's effect sprite (CreateFlareShotSprite takes the
 * caller's target x/y from its registers), then spend one point of the cursor
 * unit's ammo, counting a record entry when a human player is acting. */
void AiDecrementUnitAmmo(void);

/* Begin acting with the cursor unit: show its tile's action effect, make it the
 * current player's selected unit, pay the unit's action cost, and count one
 * record entry when a human player is acting. */
void BeginUnitAction(void);

/* AI command 22: produce a kind-17 unit on the cursor unit's tile, chain it as
   that unit's cargo, spend one ammo and update the cursor style for the army of
   the unit's owner. */
void AiProduceCargoUnit(void);

void func_020bc0e0(void) {
    extern s32 *gCurrentMap;
    s32 GetUnitCaptureRate(void *, s32, s32);
    void ClearCursorUnitCapture(void);
    void SyncCursorOldPosition(void);
    s32 IsPlayerHuman();
    s32 AddRecordValue(s32, s32);
    s32 func_020cd5d8(void);
    void CreateBattleEffect(s32, s32, s32, s32, u8, u8);
    void PlayCaptureSoundForPlayerThunk(s32, s32);
    void RebuildMapPropertyCells(void);
    void CompletePropertyCapture(s32, s32);
#define CURSOR_UNIT(map) M2C_FIELD((map), u8 **, MAP_CURSOR_UNIT)
#define CURSOR_X(map) M2C_FIELD((map), s16 *, MAP_CURSOR_X)
#define CURSOR_Y(map) M2C_FIELD((map), s16 *, MAP_CURSOR_Y)
#define CURSOR_INDEX(map) (CURSOR_X(map) + M2C_FIELD((map) + CURSOR_Y(map)*2, u16 *, MAP_ROW_OFFSETS))
#define CAPTURE(word) (((u32)(word) << 16) >> 27)
    u8 *map, *unit, *terrains;
    s32 points, unitId, cell, visible, replacement;
    u16 captureAmmo;
    u8 terrain;

    map = (u8 *)*gCurrentMap;
    points = GetUnitCaptureRate(CURSOR_UNIT(map), CURSOR_X(map), CURSOR_Y(map));
    map = (u8 *)*gCurrentMap;
    terrain = M2C_FIELD(map + CURSOR_INDEX(map), u8 *, MAP_CELL_TERRAIN);
    unit = CURSOR_UNIT(map);
    unitId = unit ? (s32)(unit - (map + MAP_UNIT_RECORDS)) / MAP_UNIT_STRIDE : 0;
    ClearCursorUnitCapture();
    SyncCursorOldPosition();
    map = (u8 *)*gCurrentMap;
    points += CAPTURE(M2C_FIELD(CURSOR_UNIT(map), u16 *, MAP_UNIT_CAPTURE));
    if (points >= MAP_UNIT_CAPTURE_COMPLETE)
        points = MAP_UNIT_CAPTURE_COMPLETE;
    if (points == MAP_UNIT_CAPTURE_COMPLETE && IsPlayerHuman(M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)))
        AddRecordValue(0x23, 1);

    map = (u8 *)*gCurrentMap;
    if (map[MAP_FOG] || map[MAP_WEATHER] == 2) {
        u16 player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
        s16 y = CURSOR_Y(map);
        u8 side = M2C_FIELD(map + player*MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_SIDE);
        s16 x = CURSOR_X(map);
        visible = 1;
        if (!(side & 2)) {
            cell = x + M2C_FIELD(map + y*2, u16 *, MAP_ROW_OFFSETS);
            if (!(u8)(M2C_FIELD(map + ((u32)cell >> 3), u8 *, MAP_CELL_BITMAP) & (visible << (cell & 7))))
                visible = 0;
        }
        if (!visible)
            goto updateCapture;
    }
    if (func_020cd5d8()) {
        replacement = (terrain & MAP_TERRAIN_KIND_MASK) == 9 ? 21 : 20;
        map = (u8 *)*gCurrentMap;
        CreateBattleEffect((u8)M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER), replacement & MAP_TERRAIN_KIND_MASK, 0,
            M2C_FIELD(map + (((unitId & 0xc0) >> 6) + 1)*MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_PROPERTY_ARMY),
            (u8)CAPTURE(M2C_FIELD(CURSOR_UNIT(map), u16 *, MAP_UNIT_CAPTURE)), (u8)points);
    } else if (points >= MAP_UNIT_CAPTURE_COMPLETE) {
        PlayCaptureSoundForPlayerThunk(((unitId & 0xc0) >> 6) + 1, terrain & MAP_TERRAIN_KIND_MASK);
    }

updateCapture:
    unit = CURSOR_UNIT((u8 *)*gCurrentMap);
    M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) = (M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) & ~0xf800)
        | (((u32)(u16)points << 27) >> 16);
    unit = CURSOR_UNIT((u8 *)*gCurrentMap);
    captureAmmo = M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE);
    if (CAPTURE(captureAmmo) < MAP_UNIT_CAPTURE_COMPLETE)
        return;
    M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) = captureAmmo & ~0xf800;
    unit = CURSOR_UNIT((u8 *)*gCurrentMap);
    captureAmmo = M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO);
    M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO) = (captureAmmo & ~0x780)
        | (((u32)(u16)((((u32)captureAmmo << 21) >> 28) + 0xffff) << 28) >> 21);

    map = (u8 *)*gCurrentMap;
    cell = CURSOR_INDEX(map);
    terrains = map + MAP_CELL_TERRAIN;
    if ((terrains[cell] & MAP_TERRAIN_KIND_MASK) == 9) {
        terrains[cell] = 21;
        map = (u8 *)*gCurrentMap;
        M2C_FIELD(map + CURSOR_INDEX(map)*2, u16 *, MAP_CELL_TILE_ID) = 0x199;
    } else {
        terrains[cell] = 20;
        map = (u8 *)*gCurrentMap;
        M2C_FIELD(map + CURSOR_INDEX(map)*2, u16 *, MAP_CELL_TILE_ID) = 0x179;
    }
    RebuildMapPropertyCells();
    map = (u8 *)*gCurrentMap;
    CompletePropertyCapture(CURSOR_X(map), CURSOR_Y(map));
#undef CAPTURE
#undef CURSOR_INDEX
#undef CURSOR_Y
#undef CURSOR_X
#undef CURSOR_UNIT
}

#pragma push
#pragma opt_strength_reduction off
/* Auto-repeat handler for the map cursor: takes the held D-pad direction, pins
 * the cursor target cell to the matching edge of the visible window, clamps it
 * to the map and then steps it one cell along the direction. */
void MoveMapCursorWithKeys(void);
#pragma pop
void MoveMapCursorWithSound(void *arg0);

/* Whether map cell (x, y) can be entered: its order layer (MAP_CELL_ORDER) is
 * 0..MAP_GRID_NO_UNIT_MAX, i.e. neither impassable (negative) nor holding a
 * unit (above MAP_GRID_NO_UNIT_MAX). */
s32 IsCellEnterable(s32 x,s32 y);

/* Whether the map cell at (x, y) is blocked: its working-order/overlay value
 * (MAP_CELL_ORDER) is above MAP_GRID_NO_UNIT_MAX, so the cell holds a unit or an
 * impassable overlay.  The complement of IsCellEnterable for non-negative
 * values. */
u8 IsCellOccupied(s32 x, s32 y);

#pragma opt_strength_reduction off
/* Auto-repeat cursor move: step the aimed tile one cell along the held D-pad
 * direction and play the move sound. On a frame without a fresh key press the
 * step is refused when it would leave enterable terrain for blocked terrain, or
 * leave a unit for a cell that holds none. */
void MoveMapCursorByDirection(void *arg0);
#pragma opt_strength_reduction reset
s32 func_020bc910(void);

/* Button input for the battle-map aiming cursor: A confirms, B cancels, R opens
 * the map menu and X closes the cursor; an A press also clears the pending
 * touch-confirm flag, as the button overrides a stylus confirm. */
s32 GetAimCursorKeyAction(void);

/* Selection-settle key check, the key counterpart of GetMapSelectionTouchAction:
 * MAP_ACTION_CANCEL (nonzero) once the B key that picked the tile is released,
 * 0 while it is still held down from a previous frame. */
s32 GetMapSelectionKeyAction(void);

/* The unit-select cursor's action for the key pressed this frame: A confirms,
 * B cancels, R opens the map menu and X closes the cursor - the same mapping as
 * GetAimCursorKeyAction, but without clearing the pending touch confirm. */
s32 GetUnitSelectKeyAction(void);

/* Step a menu's selection index with the D-pad's auto-repeat: right/down picks
 * the next entry, left/up the previous, wrapping around the `count` entries. */
void MoveSelectionWithKeys(s32 *selection, s32 count);

