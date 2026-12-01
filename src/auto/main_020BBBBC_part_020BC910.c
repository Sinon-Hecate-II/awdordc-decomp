/* Split from main_020BBBBC.c; original range 0x020BC910–0x020BCA68. */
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

void func_020bc0e0(void);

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
s32 func_020bc910(void) {
    void OpenMapView(void *);
    void OpenBattleMenu(void);
    void CreateMapMenu(void);
    void HandleUiCancel(void);
    void *func_020d2e3c(u16);
    void PlaySoundEffect(void *);
    s32 StepMapViewToTile(u8, u8);
    s32 ConfirmCursorTile(s16, s16, s32, s32, u8);
    void SelectCursorTarget(s32, s32);

    extern s32 *gCurrentMap;
    extern void *gKeyState;

    s32 *map = *gCurrentMap;
    void *entry;
    s32 y, x;
    u16 flags = M2C_FIELD(gKeyState, u16 *, 0);

    x = M2C_FIELD(map, s16 *, 0x52C2);
    y = M2C_FIELD(map, s16 *, 0x52C4);

    if (flags & 0x8) {
        OpenMapView((char *)map + 0x5200);
        return 1;
    }
    if (flags & 0x4) {
        OpenBattleMenu();
        return 1;
    }
    if (flags & 0x100) {
        CreateMapMenu();
        return 1;
    }
    if (flags & 0x400) {
        HandleUiCancel();
        return 0;
    }
    if (flags & 0x200) {
        u16 w = M2C_FIELD(map, u16 *, 0x52A4);
        entry = func_020d2e3c(w);
        if (entry != 0) {
            PlaySoundEffect((void *)0x1001A);
            return StepMapViewToTile(*(u8 *)((char *)entry + 1), *(u8 *)((char *)entry + 2));
        }
    }

    {
        u16 infoFlags = M2C_FIELD(gKeyState, u16 *, 0);
        if (infoFlags & 0x1) {
            s32 res = ConfirmCursorTile((s16)x, (s16)y, 1, 1, 0);
            if (res != 0) {
                return 1;
            }
        }
        if (!(M2C_FIELD(gKeyState, u16 *, 0) & 0x2)) {
            return 0;
        }
    }
    {
        s32 *map2 = *gCurrentMap;
        s16 xx = M2C_FIELD(map2, s16 *, 0x52C2);
        s16 yy = M2C_FIELD(map2, s16 *, 0x52C4);
        SelectCursorTarget(xx, yy);
    }
    return 1;
}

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

