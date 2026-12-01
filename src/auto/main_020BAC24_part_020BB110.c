/* Split from main_020BAC24.c; original range 0x020BB110–0x020BB458. */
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

void func_020bb110(void) {
    extern void **gCurrentMap;
    s32 GetUnitCaptureRate(void *, s16, s16);
    M2C_UNK ClearCursorUnitCapture();
    void SyncCursorOldPosition(void);
    s32 IsPlayerHuman(u16);
    M2C_UNK AddRecordValue(s32, s32);
    s32 func_020cd5d8(void);
    void CreateBattleEffectPending(u8, u8, u8, u8, u8, u8);
    void PlayCaptureSoundForPlayer(s32);
    void CompletePropertyCapture(s16, s16);
    void ScheduleBattleEndCheck(void);
    u8 *map;
    BattleMapUnitHead *unit;
    s32 capture, unitId;
    u32 tile;
    u8 terrain;
    u16 previous;

    capture = GetUnitCaptureRate(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT),
                                 M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X),
                                 M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y));
    map = *gCurrentMap;
    tile = M2C_FIELD(map, s16 *, MAP_CURSOR_X) +
           M2C_FIELD(map + M2C_FIELD(map, s16 *, MAP_CURSOR_Y) * 2, u16 *, MAP_ROW_OFFSETS);
    terrain = M2C_FIELD(map + tile, u8 *, MAP_CELL_TERRAIN);
    unit = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    if (unit)
        unitId = (s32)((u8 *)unit - (map + MAP_UNIT_RECORDS)) / 14;
    else
        unitId = 0;
    ClearCursorUnitCapture();
    SyncCursorOldPosition();

    map = *gCurrentMap;
    previous = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT)->facing;
    capture += previous;
    if (capture >= 20)
        capture = 20;
    if (previous == 0 && IsPlayerHuman(M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)))
        AddRecordValue(9, 1);
    if (capture == 20 && IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)))
        AddRecordValue(10, 1);

    map = *gCurrentMap;
    if (M2C_FIELD(map, u8 *, MAP_FOG) || M2C_FIELD(map, u8 *, MAP_WEATHER) == WEATHER_SNOW) {
        u8 visible;
        u32 index;
        u16 player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
        s32 y = M2C_FIELD(map, s16 *, MAP_CURSOR_Y);
        u8 side = M2C_FIELD(map + player * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_SIDE);
        s32 x = M2C_FIELD(map, s16 *, MAP_CURSOR_X);
        if (!(side & 2)) {
            index = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            visible = 1;
            if (!(u8)(M2C_FIELD(map + (index >> 3), u8 *, MAP_CELL_BITMAP) & (1 << (index & 7))))
                visible = 0;
        } else
            visible = 1;
        if (!visible)
            goto storeCapture;
    }

    if (func_020cd5d8() || (u8)(terrain & MAP_TERRAIN_KIND_MASK) == MAP_TERRAIN_HQ) {
        {
            u8 *players;
            s32 owner, capturingPlayer;
            u8 previousCapture;
            map = *gCurrentMap;
            capturingPlayer = (unitId & 0xc0) >> 6;
            owner = (terrain & MAP_TERRAIN_OWNER_MASK) >> 5;
            unit = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT);
            players = map + 0x67a4;
            previousCapture = unit->facing;
            capturingPlayer++;
            CreateBattleEffectPending(M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER),
                                      terrain & MAP_TERRAIN_KIND_MASK,
                                      M2C_FIELD(players + owner * 0x8c, u8 *, 0x1d),
                                      M2C_FIELD(players + capturingPlayer * 0x8c, u8 *, 0x1d),
                                      previousCapture, capture);
        }
    } else if (capture >= 20) {
        PlayCaptureSoundForPlayer(((unitId & 0xc0) >> 6) + 1);
    }

storeCapture:
    M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->facing = (u16)capture;
    unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
    if (unit->facing >= 20) {
        unit->facing = 0;
        if ((terrain & MAP_TERRAIN_KIND_MASK) == MAP_TERRAIN_HQ) {
            s32 ownerOffset = ((terrain & MAP_TERRAIN_OWNER_MASK) >> 5) * 0x8c;
            M2C_FIELD((u8 *)*gCurrentMap + ownerOffset, u8 *, 0x67d4) = 1;
            map = *gCurrentMap;
            {
                u8 *players = map + 0x67a4;
                u16 player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
                u8 value = M2C_FIELD(players + ownerOffset, u8 *, 0x31);
                M2C_FIELD(players + player * 0x8c, u16 *, 0x22) += value;
            }
        }
        CompletePropertyCapture(M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X),
                      M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y));
    }
    ScheduleBattleEndCheck();
}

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

