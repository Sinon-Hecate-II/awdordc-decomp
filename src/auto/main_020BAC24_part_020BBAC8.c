/* Split from main_020BAC24.c; original range 0x020BBAC8–0x020BBBBC. */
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
void func_020bb768(void);

/* Supply order (battle command 13): record the human player's supply action, then
 * open the supply overlay that marks and refills the adjacent friendly units the
 * supply unit can top up. */
void SupplyCommand(void) {
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    M2C_UNK CreateSupplyOverlay(M2C_UNK);
    s32 IsPlayerHuman(u16);
    extern void **gCurrentMap;
    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) != 0) {
        AddRecordValue(0x10, 1);
    }
    CreateSupplyOverlay(0);
}

/* End the current player's turn: pick and store the weather the next turn
 * starts with, capture a fresh battle-command seed, remember where the player
 * left the cursor, and move the map state machine to its end-of-turn step. */
void EndPlayerTurn(void) {
 M2C_UNK RollNextWeather(); M2C_UNK GetRandomSeed(); M2C_UNK SpawnAreaDamageEffect();
 extern void **gCurrentMap; extern u8 gBattleCommand[];
 u8 *p = (u8 *)*gCurrentMap + MAP_NAME;
 p[MAP_WEATHER_START - MAP_NAME] = RollNextWeather();
 *(u32 *)(gBattleCommand + BATTLE_COMMAND_SEED) = GetRandomSeed();
 M2C_FIELD((u8 *)*gCurrentMap + M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)*MAP_PLAYER_STRIDE,u8 *,MAP_PLAYER_STATES+PLAYER_REC_CURSOR_X)=M2C_FIELD(*gCurrentMap,s16 *,MAP_CURSOR_TARGET_X);
 M2C_FIELD((u8 *)*gCurrentMap + M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)*MAP_PLAYER_STRIDE,u8 *,MAP_PLAYER_STATES+PLAYER_REC_CURSOR_Y)=M2C_FIELD(*gCurrentMap,s16 *,MAP_CURSOR_TARGET_Y);
 SpawnAreaDamageEffect(); M2C_FIELD(*gCurrentMap,u16 *,MAP_STATE)=1;
}

/* Hand the map back to its cursor and re-open the cursor's action menu: spawn
 * the gMapCursorMenuClass screen on the default sprite layer. Its script drops the
 * map-view hold, runs a frame of cursor input, waits for the view to settle, aims
 * the cursor target at the cursor's tile and opens the map action menu. */
void OpenMapCursorMenu(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapCursorMenuClass;
    CreateSpriteFromClass(&gMapCursorMenuClass, 7);
}

