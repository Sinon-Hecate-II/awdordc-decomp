/* Split from main_020BAC24.c; original range 0x020BAC24–0x020BB110. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct UnitBac24 { u8 kind,x,y,unk3; u16 flags; u16 health:7;u16 rest:9;u8 unk8[4];u8 cargo1,cargo2; } UnitBac24;

/* Per-frame update of the battle cursor and of the unit under it: the unit and the units it
   carries follow the cursor, a carried unit the cursor is on is unloaded, the movement path
   is refreshed and a unit that died is taken off the map. */
void BattleUpdateUnitCursor(void){
extern void **gCurrentMap;
M2C_UNK ClearCursorUnitCapture();M2C_UNK BattleCursorNoOp();s32 IsPlayerLocallyControlled(s32);void ChargeUnitMoveFuel(void *,s32);M2C_UNK DeleteAllUnitMoveObjects();void UpdateCursorUnitAiKnown(void);M2C_UNK RevealUnitsAroundCursor(M2C_UNK,M2C_UNK,M2C_UNK);M2C_UNK MarkPathThreatRange(M2C_UNK,M2C_UNK,M2C_UNK);void MarkUnitMovePath(void *,void *,void *,void *);void RemoveUnit(s32);M2C_UNK RefreshMapView();s32 MovePathIsAttack(void *);void RunCursorUnitEventWithValue(void *,s32);void RunCursorUnitEvent(void *);void RefreshMapCursorCellCache(void);
BattleMapUnit *unit;u8 *map;s32 carrierId;u32 tileIndex;
ClearCursorUnitCapture();BattleCursorNoOp();
/* the unit under the cursor and the units it carries stand on the cursor's tile */
M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,1)=M2C_FIELD(*gCurrentMap,s16*,MAP_CURSOR_X);
M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,2)=M2C_FIELD(*gCurrentMap,s16*,MAP_CURSOR_Y);
if(M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,12)){
M2C_FIELD((u8*)*gCurrentMap+M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,12)*14,u8*,MAP_UNIT_RECORDS+1)=M2C_FIELD(*gCurrentMap,s16*,MAP_CURSOR_X);
M2C_FIELD((u8*)*gCurrentMap+M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,12)*14,u8*,MAP_UNIT_RECORDS+2)=M2C_FIELD(*gCurrentMap,s16*,MAP_CURSOR_Y);
}
if(M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,13)){
M2C_FIELD((u8*)*gCurrentMap+M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,13)*14,u8*,MAP_UNIT_RECORDS+1)=M2C_FIELD(*gCurrentMap,s16*,MAP_CURSOR_X);
M2C_FIELD((u8*)*gCurrentMap+M2C_FIELD(M2C_FIELD(*gCurrentMap,u8**,MAP_CURSOR_UNIT),u8*,13)*14,u8*,MAP_UNIT_RECORDS+2)=M2C_FIELD(*gCurrentMap,s16*,MAP_CURSOR_Y);
}
/* the cursor keeps its direction only while the player may still choose one */
if(IsPlayerLocallyControlled(M2C_FIELD(*gCurrentMap,u16*,MAP_CURRENT_PLAYER))){ChargeUnitMoveFuel(M2C_FIELD(*gCurrentMap,void**,MAP_CURSOR_UNIT),M2C_FIELD(*gCurrentMap,u8*,MAP_CURSOR_DIR));
M2C_FIELD(*gCurrentMap,u8*,MAP_CURSOR_DIR)=0;}DeleteAllUnitMoveObjects();
unit=M2C_FIELD(*gCurrentMap,BattleMapUnit**,MAP_CURSOR_UNIT);unit->flags|=1;
unit=M2C_FIELD(*gCurrentMap,BattleMapUnit**,MAP_CURSOR_UNIT);if(unit->flags&8)unit->flags|=2;
map=*gCurrentMap;carrierId=M2C_FIELD(map,u8*,MAP_CURSOR_CARRIER);
if(carrierId){
/* the cursor is on the unit the carrier holds: unload it and step the carry chain on */
if(M2C_FIELD(map,u8*,MAP_CURSOR_UNIT_ID)==M2C_FIELD(map+carrierId*14,u8*,MAP_UNIT_RECORDS+12)){unit=(BattleMapUnit*)(map+MAP_UNIT_RECORDS)+carrierId;unit->firstCarried=unit->nextCarried;}
M2C_FIELD((u8*)*gCurrentMap+M2C_FIELD(*gCurrentMap,u8*,MAP_CURSOR_CARRIER)*14,u8*,MAP_UNIT_RECORDS+13)=0;
unit=(BattleMapUnit*)((u8*)*gCurrentMap+MAP_UNIT_RECORDS)+M2C_FIELD(*gCurrentMap,u8*,MAP_CURSOR_CARRIER);if(!unit->firstCarried)unit->flags&=~16;
}else{
unit=M2C_FIELD(map,BattleMapUnit**,MAP_CURSOR_UNIT);
if(unit->health && !(unit->flags&32)){
tileIndex=unit->x+M2C_FIELD(map+unit->y*2,u16*,MAP_ROW_OFFSETS);
if((u8)(M2C_FIELD(map+(tileIndex>>3),u8*,MAP_CELL_BITMAP)&(1<<(tileIndex&7))) && !(M2C_FIELD(map+M2C_FIELD(map,u16*,MAP_CURRENT_PLAYER)*140,u8*,0x67c3)&2))unit->flags|=128;
}}
UpdateCursorUnitAiKnown();
/* highlight the path the unit would walk to the cursor */
RevealUnitsAroundCursor(M2C_FIELD(*gCurrentMap,s16*,MAP_PATH_X),M2C_FIELD(*gCurrentMap,s16*,MAP_PATH_Y),(u8*)*gCurrentMap+MAP_CURSOR_PATH);
MarkPathThreatRange(M2C_FIELD(*gCurrentMap,s16*,MAP_PATH_X),M2C_FIELD(*gCurrentMap,s16*,MAP_PATH_Y),(u8*)*gCurrentMap+MAP_CURSOR_PATH);
MarkUnitMovePath(M2C_FIELD(*gCurrentMap,void**,MAP_CURSOR_UNIT),(u8*)*gCurrentMap+MAP_PATH_X,(u8*)*gCurrentMap+MAP_CURSOR_X,(u8*)*gCurrentMap+MAP_CURSOR_PATH);
unit=M2C_FIELD(*gCurrentMap,BattleMapUnit**,MAP_CURSOR_UNIT);
/* a unit without health is taken off the map */
if(!unit->health){if(unit)carrierId=unit-(BattleMapUnit*)((u8*)*gCurrentMap+MAP_UNIT_RECORDS);else carrierId=0;RemoveUnit(carrierId);}
RefreshMapView();
if(MovePathIsAttack((u8*)*gCurrentMap+MAP_CURSOR_PATH))RunCursorUnitEventWithValue(M2C_FIELD(*gCurrentMap,void**,MAP_CURSOR_UNIT),11);
else RunCursorUnitEvent(M2C_FIELD(*gCurrentMap,void**,MAP_CURSOR_UNIT));
RefreshMapCursorCellCache();
}

/* Drop every unit's move-range/path sprite and redraw the map view. */
void ClearUnitMoveObjectsAndRefreshMap(void) {
    M2C_UNK BattleCursorNoOp();
    M2C_UNK DeleteAllUnitMoveObjects();
    M2C_UNK RefreshMapView();
    BattleCursorNoOp();
    DeleteAllUnitMoveObjects();
    RefreshMapView();
}

/* Place the unit under the cursor on the cursor's tile and refresh the map's
 * path preview: clear its capture points when the cursor moved, reveal the units
 * around the cursor, mark the path's threat range and redraw the view. */
void MoveUnitToCursor(void) {
    M2C_UNK ClearCursorUnitCapture();
    M2C_UNK RevealUnitsAroundCursor(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK MarkPathThreatRange(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK RefreshMapView();
    extern void **gCurrentMap;

    ClearCursorUnitCapture();
    M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_X) =
        (u8)M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_X);
    M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_Y) =
        (u8)M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_Y);
    RevealUnitsAroundCursor(
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_X),
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_Y),
        (M2C_UNK)((u8 *)*gCurrentMap + MAP_CURSOR_PATH));
    MarkPathThreatRange(
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_X),
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_Y),
        (M2C_UNK)((u8 *)*gCurrentMap + MAP_CURSOR_PATH));
    RefreshMapView();
}

/* Move the cursor's unit onto the cursor tile, then show the battle preview of
 * its attack on the unit at map unit index `targetUnit`. */
void StartBattlePreviewOnTargetUnit(s32 targetUnit) {
    M2C_UNK func_0209ecf0(M2C_UNK, M2C_UNK);
    void MoveUnitToCursor(void);
    MoveUnitToCursor();
    func_0209ecf0(targetUnit, 0);
}

/* Move the cursor's unit to the cursor tile, then show the battle preview of
 * its attack on the target tile (x, y). */
void StartBattlePreviewOnTile(s32 x, s32 y) {
    M2C_UNK StartBattlePreviewOnFeature(M2C_UNK, M2C_UNK, M2C_UNK);
    void MoveUnitToCursor(void);

    MoveUnitToCursor();
    StartBattlePreviewOnFeature(x, y, 0);
}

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

