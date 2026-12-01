/* Split from main_020CAB8C.c; original range 0x020CB8CC–0x020CBACC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
/* A map unit record. tail[4] and tail[5] (offsets 12,13) hold the indices of
 * the units a transport is carrying; the number of slots is the unit kind's
 * cargo count (gUnitKindCargoCount[kind]). */
typedef struct UnitCB9 { u8 kind:6; u8 owner:2; u8 x,y,pad; u16 flags; u16 hp; u8 tail[6]; } UnitCB9;
typedef struct UnitHealthCB { u8 pad[6]; u16 health:7; u16 flags:9; } UnitHealthCB;
extern u8 gMapCursorDirs[][4];

/* Spawn the map cursor-option sprite on the default layer; its script handles directional selection and map-view holds. */
void CreateMapCursorOptionSprite(void);

#pragma optimization_level 4
/* Find the enabled cursor direction that points to the given tile. */
s32 FindMapCursorOptionAt(s32 tileX, s32 tileY, s32 optionMask);
/* Return the cursor option after `option` (wrapping through the four
 * MAP_CURSOR_OPTION_* slots) whose MAP_DIR_* bit is set in `optionMask`. */
s32 NextMapCursorOption(s32 option, s32 optionMask);

/* Step the map cursor's selected option one direction back (wrapping around the
 * four directions) to the previous one the option mask allows. */
s32 PrevMapCursorOption(s32 selected, s32 optionMask);

/* Starts choosing the direction to drop one of the transport's carried units:
 * computes the directions the carried unit could be dropped into from the
 * cursor tile, selects the cursor layer, clears the old option cells and hides
 * the unit cursor, then arms the direction mask and steps the chosen option to
 * the first available direction.  MAP_OPTION_CARGO_SLOT picks which carried
 * unit the drop acts on. */
void BeginCargoDrop(void *option);

/* Play the unloading sound of a dropped unit, but only for the foot units
 * (infantry and mech); other unit kinds drop silently. */
void PlayUnitDropSound(s32 unitKind, s32 tileX, s32 tileY);

/* One frame of the map's directional cursor: cycle the selected option among
 * the available ones (right/down steps forward, left/up back), move the target
 * cursor onto that option's neighbour tile, and return the confirm (0x10) or
 * cancel (0x20) key action. */
s32 UpdateMapCursorOption(s32 *option, s32 optionMask);

void func_020cae2c(void *p);

/* Confirms the cursor's attack option: when neither attack target is available it
 * snaps the target cursor back onto the cursor tile and re-arms the option; otherwise
 * it issues battle command 8 (attack) with the direction chosen for each target. */
void ConfirmAttackCommand(void *option);

/* Map-cursor dispatch thunk: tear down the map cursor's sprites, forwarded to
 * DeleteMapCursorSprites. */
void DeleteMapCursorSpritesThunk(void);

/* Spawn the map's directional option cursor on the default layer and record which
 * carried-unit slot its confirm acts on. */
void CreateMapCursorOption(s16 cargoSlot);

/* Refills a unit's ammo one point at a time up to its kind's maximum, accumulating
   the cost of each point and returning the total.  When pay is set each point is
   paid for out of the current player's funds (stopping when they run short); when it
   is clear the per-point value is just the unit's health bracket. */
s32 RefillUnitAmmo(void *unit,s32 pay);

/* Refill a unit's fuel one point at a time until it reaches its kind's
   maximum, returning the fuel added.  Each point costs the owning player an
   amount that grows with the unit's health (one per ten HP); when pay is set
   the refill stops as soon as the player cannot afford the next unit of fuel. */
s32 RefillUnitFuel(void *unit, s32 pay);

#pragma opt_common_subs on
/* Add up to `levels` veteran levels to a unit, each worth 10 points of health
 * and capped at level 10 (100 points). When charge is set each level costs the
 * owning player the unit kind's cost; the total charged is returned. */
s32 LevelUpUnit(void *unit,s32 levels,s32 charge);
/* Returns true when the cell (x, y) has a visible unit id belonging to the
 * current player's unit group and that unit is a supply unit (rig or carrier).
 * The id read at the cell indexes MAP_UNIT_RECORDS. */
s32 IsAllySupplyUnitAtCell(s32 x,s32 y);

/* Whether unit `unit` can be supplied where it stands: its kind must be
 * supplyable and one of its four orthogonal neighbours inside the map must hold
 * a friendly supply unit. */
s32 CanBeSupplied(u8 *unit);

#pragma opt_propagation off
/* Mark a transport unit's cargo on the map: for every carried unit (its index
 * kept in the record's last two bytes) add the cargo's cost and health value to
 * the running totals, and for a kind-21 transport also total the funds of
 * levelling that cargo up. Highlight the tile with mode 1 when the cargo has
 * value, mode 2 when it only has cost, and nothing when it is empty. */
s32 MarkTransportCargo(u8 *unit);
#pragma opt_propagation reset
/* Refills a supplied unit: tops up its ammo (unless its kind can supply itself)
 * and its fuel, then marks its tile with the refill marker when anything was
 * added.  Returns whether anything was refilled. */
u8 RefillSuppliedUnit(void *unit);

#pragma opt_instruction_scheduling off
/* Scans the four tiles around the map cursor and builds the MAP_DIR_* mask of
 * the directions that hold a unit this one can supply, then restarts the
 * option's direction scan. */
void FindSupplyTargetDirections(void *option);
#pragma opt_instruction_scheduling reset
void func_020cb78c(void *arg0);

/* Open the supply overlay: create its animated sprite from the overlay script
 * (which takes the map-view hold, scans the tiles around the cursor for units
 * that can be resupplied, refills them, then releases the hold).  `complete`
 * says whether finishing the overlay also completes the supply action. */
void CreateSupplyOverlay(s32 complete) {
    extern M2C_UNK gSupplyOverlayScript;
    void *overlay = CreateSpriteFromClass(&gSupplyOverlayScript, 7);

    if (complete) {
        M2C_FIELD(overlay, s16 *, SUPPLY_OVERLAY_COMPLETE) = 0;
    } else {
        M2C_FIELD(overlay, s16 *, SUPPLY_OVERLAY_COMPLETE) = 1;
    }
}

/* Start a unit-marking overlay task's scan: set its unit-scan cursor (+0x50,
 * the first unit it processes) to 1. */
void SetUnitMarkScanIndex(void *task) {
    M2C_FIELD(task, s16 *, 0x50) = 1;
}

/* Stepping overlay task: from the saved cursor it scans the current player's units
 * and finds the next one worth marking - a unit whose terrain allows its kind and
 * whose cargo has a cost or a value. It highlights that unit's tile (mode 1 when the
 * cargo has value, 2 when only cost) and saves the next cursor; at the end of the
 * unit list the task retires itself. */
u8 func_020c98d8(u8, u8, s32);
void Sprite_ResumeAnimation(void *);
void MarkUnitCargoTiles(void *state){
extern void **gCurrentMap;extern M2C_UNK gUnitKindStats;
u16 i; s32 a,b; UnitCB9 *unit; s32 n;u8 *map;
if(IsMapActionEffectActive(state))return;
for(i=M2C_FIELD(state,u16 *,0x50);i<51;i++){
map=*gCurrentMap;
unit=(UnitCB9 *)(map+MAP_UNIT_RECORDS+(M2C_FIELD(map,u16 *,0x52a8)+i)*MAP_UNIT_STRIDE);
if(!unit->kind || (unit->flags&8))continue;
a=0;b=0;
if(IsPropertyOwnedByTeam(M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER),unit->x,unit->y)){
s32 kind=unit->kind; s32 x; s32 y; s32 terrain; s8 *table;
map=*gCurrentMap; x=unit->x;y=unit->y;
terrain=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS),u8 *,MAP_CELL_TERRAIN)&31;
table=M2C_FIELD((u8 *)&gUnitKindStats+kind*112,s8 **,0x58);
if(table[terrain]){
if(!UnitKindCanSupply(kind)){
a+=RefillUnitAmmo(unit,0);
}
a+=RefillUnitFuel(unit,0);
b+=LevelUpUnit(unit,GetUnitRank(unit),1);
}
}
n=GetUnitVeteranLevelBonus(unit,unit->x,unit->y);
if(n)b+=LevelUpUnit(unit,n,1);
if(a||b){
if(b)func_020c98d8(unit->x,unit->y,1);
else func_020c98d8(unit->x,unit->y,2);
M2C_FIELD(state,u16 *,0x50)=i+1;
break;
}
}
if(i==51)Sprite_ResumeAnimation(state);
}

