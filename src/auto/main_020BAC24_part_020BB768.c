/* Split from main_020BAC24.c; original range 0x020BB768–0x020BBAC8. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct UnitBac24 { u8 kind,x,y,unk3; u16 flags; u16 health:7;u16 rest:9;u8 unk8[4];u8 cargo1,cargo2; } UnitBac24;

/* Per-frame update of the battle cursor and of the unit under it: the unit and the units it
   carries follow the cursor, a carried unit the cursor is on is unloaded, the movement path
   is refreshed and a unit that died is taken off the map. */
void BattleUpdateUnitCursor(void);

/* Drop every unit's move-range/path sprite and redraw the map view. */
void ClearUnitMoveObjectsAndRefreshMap(void);

/* Place the unit under the cursor on the cursor's tile and refresh the map's
 * path preview: clear its capture points when the cursor moved, reveal the units
 * around the cursor, mark the path's threat range and redraw the view. */
void MoveUnitToCursor(void);

/* Move the cursor's unit onto the cursor tile, then show the battle preview of
 * its attack on the unit at map unit index `targetUnit`. */
void StartBattlePreviewOnTargetUnit(s32 targetUnit);

/* Move the cursor's unit to the cursor tile, then show the battle preview of
 * its attack on the target tile (x, y). */
void StartBattlePreviewOnTile(s32 x, s32 y);

void func_020bb110(void);

/* Load the cursor's unit into the transport visible on the cursor's tile: record
 * the human action, append the unit to the transport's carry chain, mark the
 * transport as carrying and the unit as loaded, refresh the movement-path
 * preview, and play the load sound when the unit is infantry or a mech. */
void LoadUnitIntoTransport(void);

/* Marker action for the unit it points at: refill the unit's ammo and fuel for
 * free, repair one level (ten health points) at the owning player's expense, then
 * show the refill effect popup on the marker's tile. */
void ResupplyMarkedUnit(void *marker);

/* Drop the unit carried in `cargoSlot` (0 = first carried unit, 1 = second) from
 * the transport under the cursor: mark it unloaded and stand it on the neighbour
 * tile the cursor points at, unlink it from the transport's carry chain (promoting
 * the second carried unit when the first was dropped) and clear the transport's
 * carrying flag once no cargo is left. */
void DropCarriedUnit(s32 cargoSlot);

extern u8 gUnitKindMaxAmmo[], gUnitKindMaxFuel[];
M2C_UNK AddRecordValue(s32, s32);
s32 GetUnitBuildCost(s32, s32);
void AddPlayerFunds(s32, s32);
s32 IsPlayerLocallyControlled(s32);
void ChargeUnitMoveFuel(void *, s32);
s32 IsUnitSelected(BattleMapUnitHead *);
void ReplacePlayerSelectedUnit(BattleMapUnitHead *, BattleMapUnitHead *);
void DecrementPlayerUnitCountThunk(s32, s32);
s32 Divide(s32, s32);
void func_020bb768(void) {
    M2C_UNK IsPlayerHuman(u16);
    extern void **gCurrentMap;
    BattleMapUnitHead *unit;
    BattleMapUnitHead *other;
    u8 *map;
    s16 x, y;
    u16 row;
    register s32 hp;
    s32 otherHp;
    u8 amount, limit;
    register u8 total;
    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
        AddRecordValue(18, 1);
    }
    map = *gCurrentMap;
    y = M2C_FIELD(map, s16 *, MAP_CURSOR_Y);
    unit = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    x = M2C_FIELD(map, s16 *, MAP_CURSOR_X);
    row = M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
    other = (BattleMapUnitHead *)(map + MAP_UNIT_RECORDS) + M2C_FIELD(map + (x + row), u8 *, MAP_CELL_UNIT_ID);
    hp = unit->health;
    hp = hp ? Divide(hp - 1, 10) + 1 : 0;
    otherHp = other->health;
    otherHp = otherHp ? Divide(otherHp - 1, 10) + 1 : 0;
    total = otherHp + hp;
    if (total > 10) {
        s32 cost = GetUnitBuildCost(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER),
            M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->kind);
        AddPlayerFunds(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), (total - 10) * cost);
        total = 10;
    }
    M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->health = (u16)(total * 10);
    unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    unit->owner = unit->owner > other->owner ? unit->owner : other->owner;
    M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->facing = other->facing;
    unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    amount = unit->ammo + other->ammo;
    limit = gUnitKindMaxAmmo[unit->kind * 0x70];
    if (amount > limit) unit->ammo = limit;
    else unit->ammo = amount;
    if (IsPlayerLocallyControlled(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
        ChargeUnitMoveFuel(M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT), M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_DIR));
        M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_DIR) = 0;
    }
    unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    amount = unit->fuel + other->fuel;
    limit = gUnitKindMaxFuel[unit->kind * 0x70];
    if (amount > limit) unit->fuel = limit;
    else unit->fuel = amount;
    if (IsUnitSelected(other)) {
        ReplacePlayerSelectedUnit(other, M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT));
    }
    other->kind = 0;
    SyncCursorOldPosition();
    DecrementPlayerUnitCountThunk(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER),
        M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->kind);
}

/* Supply order (battle command 13): record the human player's supply action, then
 * open the supply overlay that marks and refills the adjacent friendly units the
 * supply unit can top up. */
void SupplyCommand(void);

/* End the current player's turn: pick and store the weather the next turn
 * starts with, capture a fresh battle-command seed, remember where the player
 * left the cursor, and move the map state machine to its end-of-turn step. */
void EndPlayerTurn(void);

/* Hand the map back to its cursor and re-open the cursor's action menu: spawn
 * the gMapCursorMenuClass screen on the default sprite layer. Its script drops the
 * map-view hold, runs a frame of cursor input, waits for the view to settle, aims
 * the cursor target at the cursor's tile and opens the map action menu. */
void OpenMapCursorMenu(void);

