/* Split from main_020BBBBC.c; original range 0x020BBBBC–0x020BC0E0. */
#include "common.h"
#include "battle_map.h"
static inline s16 BC454Direction(s16 *p,s32 dir) { return p[dir*2]; }

void CreateAttackTargetEffect(s16 targetX, s16 targetY, s32 sourceX, s32 sourceY, s32 owner) {
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    void *CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    s32 IsPlayerHuman(u16);
    extern s32 *gCurrentMap;
    extern M2C_UNK data_0212b00c;
    void *effect;

    /* Count human attack actions, then create the target marker and aim its effect at the selected tile. */
    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) != 0) {
        AddRecordValue(0xD, 1);
    }
    effect = CreateSpriteForOwner(&data_0212b00c, owner);
    M2C_FIELD(effect, s16 *, 0x6C) = targetX;
    M2C_FIELD(effect, s16 *, 0x6E) = targetY;
    M2C_FIELD(effect, s32 *, 0x34) = sourceX;
    M2C_FIELD(effect, s32 *, 0x38) = sourceY;
    M2C_FIELD(effect, s16 *, 0x52) = 0x1E;
}

/* Create the player unit view portrait for `player` and refresh the map view;
 * a human current player also counts one toward record 6. */
void ShowPlayerUnitView(M2C_UNK player) {
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    M2C_UNK CreatePlayerUnitViewThunk(M2C_UNK);
    M2C_UNK RefreshMapView();
    s32 IsPlayerHuman(u16);
    extern s32 *gCurrentMap;

    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) != 0) {
        AddRecordValue(6, 1);
    }
    CreatePlayerUnitViewThunk(player);
    RefreshMapView();
}

/* Unit-move task start: build the straight path from the task's unit to the
 * task's target tile, begin its move sprite, then move the unit record along the
 * path and mark the move-range tiles the path crosses. */
void StartUnitMoveToTile(void *task) {
    M2C_UNK BuildMovePath(M2C_UNK *, s32, s32, M2C_UNK *);
    M2C_UNK MarkUnitMovePath(M2C_UNK *, s16 *, s16 *, M2C_UNK *);
    M2C_UNK ApplyMovePath(M2C_UNK *, M2C_UNK *);
    M2C_UNK CreateUnitMoveForUnit(M2C_UNK *);
    M2C_UNK BeginUnitMove(M2C_UNK *);
    s16 from[2];
    s16 to[2];
    M2C_UNK path[5];
    M2C_UNK *unit;

    unit = M2C_FIELD(task, M2C_UNK **, 0x54);
    BuildMovePath(unit, M2C_FIELD(task, s32 *, 0x34), M2C_FIELD(task, s32 *, 0x38), path);
    CreateUnitMoveForUnit(unit);
    BeginUnitMove(path);
    from[0] = M2C_FIELD(unit, u8 *, 1);
    from[1] = M2C_FIELD(unit, u8 *, 2);
    ApplyMovePath(unit, path);
    to[0] = M2C_FIELD(unit, u8 *, 1);
    to[1] = M2C_FIELD(unit, u8 *, 2);
    MarkUnitMovePath(unit, from, to, path);
}

/* Create the marker sprite for the adjacent unit the map-cursor option in
 * direction `dir` points at: place it at the cursor cell offset by that direction
 * and attach the unit standing on the target cell. */
void CreateAdjacentAllyMarker(s32 dir) {
 void *CreateSpriteFromClass(M2C_UNK *,s32);
 extern s32 *gCurrentMap;
 extern s16 gAdjacentCellOffsets[];
 extern M2C_UNK gAdjacentAllyMarkerClass;
 s32 base=*gCurrentMap;
 s32 dx=gAdjacentCellOffsets[dir*2];
 s32 dy=gAdjacentCellOffsets[dir*2+1];
 s32 x=M2C_FIELD(base,s16 *,MAP_CURSOR_X)+dx;
 s32 y=M2C_FIELD(base,s16 *,MAP_CURSOR_Y)+dy;
 s32 row=M2C_FIELD(base+y*2,u16 *,MAP_ROW_OFFSETS);
 u8 id=M2C_FIELD(base+(x+row),u8 *,MAP_CELL_UNIT_ID);
 void *unit=(void *)(base+MAP_UNIT_RECORDS+(s16)id*(s16)MAP_UNIT_STRIDE);
 void *marker;
 if(!unit)return;
 marker=CreateSpriteFromClass(&gAdjacentAllyMarkerClass,7);
 M2C_FIELD(marker,s32 *,0x34)=dx*2;
 M2C_FIELD(marker,s32 *,0x38)=dy*2;
 M2C_FIELD(marker,void **,0x54)=unit;
}

/* Thunk: spawn the map cursor's option (context-menu) sprite by creating it
 * from its sprite class. */
void SpawnMapCursorOptionSprite(void) {
    M2C_UNK CreateMapCursorOptionSprite(void);
    CreateMapCursorOptionSprite();
}

/* AI ammo action: create the action's effect sprite (CreateFlareShotSprite takes the
 * caller's target x/y from its registers), then spend one point of the cursor
 * unit's ammo, counting a record entry when a human player is acting. */
void AiDecrementUnitAmmo(void) {
    extern s32 *gCurrentMap;
    BattleMapUnit *unit;
    u16 ammo,left;
    CreateFlareShotSprite();
    unit=M2C_FIELD(*gCurrentMap,BattleMapUnit **,MAP_CURSOR_UNIT);
    ammo=M2C_FIELD(unit,u16 *,MAP_UNIT_AMMO);
    left=(u16)(((u32)(ammo<<21)>>28)+65535);
    M2C_FIELD(unit,u16 *,MAP_UNIT_AMMO)=(ammo&~MAP_UNIT_AMMO_MASK)|((left&15)<<MAP_UNIT_AMMO_SHIFT);
    if(IsPlayerHuman(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)))AddRecordValue(36,1);
}

/* Begin acting with the cursor unit: show its tile's action effect, make it the
 * current player's selected unit, pay the unit's action cost, and count one
 * record entry when a human player is acting. */
void BeginUnitAction(void) {
    void func_020c98d8(u8, u8, s32);
    void SetPlayerSelectedUnit(u16, void *);
    s32 GetUnitActionCost(u16, u32);
    void PayPlayerFunds(u16, s32);
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    extern s32 *gCurrentMap;
    void *unit;

    unit = M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    func_020c98d8(M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y), 3);
    SetPlayerSelectedUnit(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT));
    PayPlayerFunds(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), GetUnitActionCost(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), (u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_KIND) << 26) >> 26));
    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) AddRecordValue(27, 1);
}

/* AI command 22: produce a kind-17 unit on the cursor unit's tile, chain it as
   that unit's cargo, spend one ammo and update the cursor style for the army of
   the unit's owner. */
void AiProduceCargoUnit(void) {
    void *ProduceUnit(u8,u8,s32);
    void func_020c98d8(u8,u8,s32);
    extern s32 *gCurrentMap;
    BattleMapUnit *produced;
    BattleMapUnit *cursor;
    s32 cargoIndex;
    u16 hpWord;
    u32 ammo;

    cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    produced = (BattleMapUnit *)ProduceUnit(cursor->x, cursor->y, 17);
    produced->flags |= 10;
    cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    if (cursor->firstCarried == 0) {
        cargoIndex = produced ? ((s32)produced - (*gCurrentMap + MAP_UNIT_RECORDS)) / MAP_UNIT_STRIDE : 0;
        cursor->firstCarried = cargoIndex;
    } else {
        cargoIndex = produced ? ((s32)produced - (*gCurrentMap + MAP_UNIT_RECORDS)) / MAP_UNIT_STRIDE : 0;
        cursor->nextCarried = cargoIndex;
    }
    cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    cursor->flags |= 16;
    cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    hpWord = M2C_FIELD(cursor, u16 *, MAP_UNIT_HEALTH);
    ammo = (u32)(hpWord << 21) >> 28;
    if (ammo) {
        ammo = (u16)(ammo + 65535);
        M2C_FIELD(cursor, u16 *, MAP_UNIT_HEALTH) = (hpWord & ~0x780) | ((ammo & 15) << 7);
    }
    cargoIndex = produced ? ((s32)produced - (*gCurrentMap + MAP_UNIT_RECORDS)) / MAP_UNIT_STRIDE : 0;
    switch (M2C_FIELD(*gCurrentMap + ((cargoIndex >> 6) + 1) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_ARMY_INDEX)) {
    case 1:
        cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
        func_020c98d8(cursor->x, cursor->y, 4);
        break;
    case 2:
        cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
        func_020c98d8(cursor->x, cursor->y, 5);
        break;
    case 3:
        cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
        func_020c98d8(cursor->x, cursor->y, 6);
        break;
    case 4:
        cursor = (BattleMapUnit *)M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
        func_020c98d8(cursor->x, cursor->y, 7);
        break;
    }
}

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

