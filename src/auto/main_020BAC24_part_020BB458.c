/* Split from main_020BAC24.c; original range 0x020BB458–0x020BB768. */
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
void LoadUnitIntoTransport(void) {
    s32 IsPlayerHuman(u16);
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    M2C_UNK ClearCursorUnitCapture(void);
    M2C_UNK RevealUnitsAroundCursor(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK MarkPathThreatRange(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK PlaySoundAtTile(M2C_UNK, M2C_UNK, M2C_UNK);
    extern void **gCurrentMap;

    u8 *transport;

    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) != 0) {
        AddRecordValue(0x13, 1);
    }
    transport = (u8 *)*gCurrentMap + MAP_UNIT_RECORDS +
        ((u8 *)*gCurrentMap)[
            M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X) +
            M2C_FIELD((u16 *)*gCurrentMap + M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y), u16 *, MAP_ROW_OFFSETS)
        ] * MAP_UNIT_STRIDE;
    ClearCursorUnitCapture();
    if (transport[MAP_UNIT_FIRST_CARRIED] != 0) {
        transport[MAP_UNIT_NEXT_CARRIED] = M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_UNIT_ID);
    } else {
        transport[MAP_UNIT_FIRST_CARRIED] = M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_UNIT_ID);
    }
    M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT), u16 *, MAP_UNIT_FLAGS) =
        (u16)(M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT), u16 *, MAP_UNIT_FLAGS) | UNIT_FLAG_LOADED);
    {
        u16 h = * (u16 *)(transport + MAP_UNIT_FLAGS);
        * (u16 *)(transport + MAP_UNIT_FLAGS) = (u16)(h | UNIT_FLAG_CARRYING);
    }
    RevealUnitsAroundCursor(
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_X),
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_Y),
        (M2C_UNK)((u8 *)*gCurrentMap + MAP_CURSOR_PATH));
    MarkPathThreatRange(
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_X),
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_Y),
        (M2C_UNK)((u8 *)*gCurrentMap + MAP_CURSOR_PATH));
    {
        BattleMapUnitHead *selected = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
        u32 k = selected->kind;
        if (k != UNIT_KIND_INFANTRY && k != UNIT_KIND_MECH) return;
    }
    PlaySoundAtTile(
        0x7B,
        M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X),
        M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y));
}

/* Marker action for the unit it points at: refill the unit's ammo and fuel for
 * free, repair one level (ten health points) at the owning player's expense, then
 * show the refill effect popup on the marker's tile. */
void ResupplyMarkedUnit(void *marker) {
    M2C_UNK func_020c98d8(s32, s32, M2C_UNK);
    M2C_UNK RefillUnitAmmo(s32, M2C_UNK);
    M2C_UNK RefillUnitFuel(s32, M2C_UNK);
    M2C_UNK LevelUpUnit(s32, M2C_UNK, M2C_UNK);
    s32 unit;

    unit = M2C_FIELD(marker, s32 *, 0x54);
    RefillUnitAmmo(unit, 0);
    RefillUnitFuel(unit, 0);
    LevelUpUnit(unit, 1, 1);
    func_020c98d8(M2C_FIELD(marker, s32 *, 0x34), M2C_FIELD(marker, s32 *, 0x38), 1);
}

/* Drop the unit carried in `cargoSlot` (0 = first carried unit, 1 = second) from
 * the transport under the cursor: mark it unloaded and stand it on the neighbour
 * tile the cursor points at, unlink it from the transport's carry chain (promoting
 * the second carried unit when the first was dropped) and clear the transport's
 * carrying flag once no cargo is left. */
void DropCarriedUnit(s32 cargoSlot) {
    M2C_UNK IsPlayerHuman(u16);
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    extern void **gCurrentMap;
    extern s32 gMapCursorOptionValue;
    extern s16 gMapCursorOptionStep[];

    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) != 0) {
        AddRecordValue(0x14, 1);
    }
    {
        u8 *transport;
        u8 cargoId;
        u8 *cargo;
        u16 flags;
        u8 nextCargoId;
        transport = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
        cargoId = (transport + cargoSlot)[MAP_UNIT_FIRST_CARRIED];
        cargo = (u8 *)*gCurrentMap + MAP_UNIT_RECORDS + cargoId * MAP_UNIT_STRIDE;
        flags = M2C_FIELD(cargo, u16 *, MAP_UNIT_FLAGS);
        flags = (u16)(flags & ~UNIT_FLAG_LOADED);
        M2C_FIELD(cargo, u16 *, MAP_UNIT_FLAGS) = flags;
        flags = M2C_FIELD(cargo, u16 *, MAP_UNIT_FLAGS);
        flags = (u16)(flags & ~UNIT_FLAG_CARRIED);
        M2C_FIELD(cargo, u16 *, MAP_UNIT_FLAGS) = flags;
        cargo[MAP_UNIT_X] = (s8)(M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X) + gMapCursorOptionStep[gMapCursorOptionValue * MAP_CURSOR_OPTION_STRIDE]);
        cargo[MAP_UNIT_Y] = (s8)(M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y) + gMapCursorOptionStep[gMapCursorOptionValue * MAP_CURSOR_OPTION_STRIDE + 1]);
        transport = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
            (transport + cargoSlot)[MAP_UNIT_FIRST_CARRIED] = 0;
        if (cargoSlot == 0) {
            transport = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
            nextCargoId = transport[MAP_UNIT_NEXT_CARRIED];
            if (nextCargoId != 0) {
                transport[MAP_UNIT_FIRST_CARRIED] = nextCargoId;
                transport = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
                transport[MAP_UNIT_NEXT_CARRIED] = 0;
            }
        }
    }
    {
        u8 *transport = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
        u8 cargoId = transport[MAP_UNIT_FIRST_CARRIED];
        if (cargoId == 0) {
        u16 flags = M2C_FIELD(transport, u16 *, MAP_UNIT_FLAGS);
            flags = (u16)(flags & ~UNIT_FLAG_CARRYING);
        M2C_FIELD(transport, u16 *, MAP_UNIT_FLAGS) = flags;
        }
    }
}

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

