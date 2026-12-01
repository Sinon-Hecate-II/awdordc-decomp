/* Split from main_020CBACC.c; original range 0x020CC8D8–0x020CC9C8. */
#include "common.h"
#include "ds3dsprite.h"
#include "battle_map.h"
#include "map_effect.h"
#include "ov000_ai.h"
static inline s32 visibleCB(void *p,s32 x,s32 y) {
u32 n;
if (M2C_FIELD((u8 *)p+M2C_FIELD(p,u16 *,0x52a4)*140,u8 *,0x67c3)&2)return 1;
n=x+M2C_FIELD((u8 *)p+y*2,u16 *,0x3758);
return (u8)(M2C_FIELD((u8 *)p+(n>>3),u8 *,0x5201)&(1<<(n&7)))!=0;
}

typedef struct { u8 kind:6; u8 flags:2; } UnkCBUnit;

typedef struct { u8 unk_0 : 6; u8 unk_6 : 2; } Unk020cbc88;

/* The target-cursor sprite (class gTargetCursorClass): the map tile it was
   opened on, kept so its update can place the map-view cursor there. */
typedef struct TargetCursor {
    u8  pad00[0x38];
    s32 tileX; /* +0x38 target map tile x */
    s32 tileY; /* +0x3C target map tile y */
} TargetCursor;

/* Stepping overlay task, the supply-marking variant: scan the current player's units
   from the saved index and find the first one worth marking - a transport (kind 21/23)
   whose cargo has a cost or a value, or a unit a friendly supply unit can refill -
   highlight its tile and save the next index; at the end of the list retire the task. */
void MarkSupplyUnitTiles(void *state);

/* Return the map view to the tile the current player left its cursor on, but only
 * when that player's cursor belongs to the local human team. */
void StepMapViewToCurrentPlayerCursor(void);

/* Start the turn intro's upkeep sprite on layer 7: its script holds the map view,
 * marks the units that a supply unit refuels or upgrades, pans the view to the
 * current player's cursor and refreshes the map. */
void CreateTurnIntroUpkeepSprite(void);

#pragma opt_common_subs off
/* Unit-removal effect: play a type-5 explosion on the unit's tile, then destroy
 * the unit and refresh the map. */
void UnitRemovalEffect_Start(void *effect);
#pragma opt_common_subs reset
/* Play a unit's removal explosion: skip empty unit slots (kind 0) and units
 * loaded in a transport, otherwise create the unit-removal sprite object and
 * attach the unit to it. */
void CreateUnitRemovalEffect(void *unit);

/* Step the map view toward the unit stored in the fuel-crash effect. */
void FuelCrashEffect_StepMapViewToStarvingUnit(void *effect);

/* Explode the unit stored in the fuel-crash effect after the map-view pan. */
void FuelCrashEffect_ExplodeStarvingUnit(void *effect);

/* Create the fuel-crash effect for `unit`: its sprite pans the map view to the
 * unit's tile and then explodes it.  `task` is the map-action task that spotted
 * the crash. */
void CreateFuelCrashEffect(void *unit, void *task);

/* Reset the fuel-crash task's unit scan index, so the next CrashFuelStarvedUnits
 * pass starts again from the first unit of the current player. */
void InitFuelCrashUnitScan(void *task);

/* Start-of-turn fuel pass, one unit per frame: charge the turn fuel of each
 * unit of the current player from the saved slot; the first air or sea unit
 * left without fuel pans the view to it and starts its crash (the unit is
 * destroyed when that animation ends). Once every slot has been visited the
 * task finishes. */
void CrashFuelStarvedUnits(void *task);

/* Spawn the scripted sprite that runs the turn-intro upkeep and battle-end checks. */
void CreateTurnIntroSprite(void);

/* Pack the target cursor tile into the cached cell coordinates, reset display flags, and refresh display mode. */
void RefreshMapCursorCellCache(void);

/* Spawn the ripple effect on the tile under the map cursor when that tile is
 * visible and on screen: mode 0 uses the "ripple_in" sprite, mode 1 the
 * "ripple_out" sprite, each with its own placement sound. */
void SpawnRippleEffect(M2C_UNK unused, M2C_UNK mode);

/* Play the "ripple in" effect (mode 0) when a unit submerges; the unit id is
 * passed on although the effect places itself on the cursor tile. */
void SpawnRippleIn(M2C_UNK unitId);

/* Play the "ripple out" effect on the current map cursor's unit. */
void SpawnRippleOut(M2C_UNK unitId);

/* Set the rules message the battle map screen shows: campaign battles show
 * their own message, every other battle the standard one. */
void SetBattleRulesMessage(void);

/* Create the battle-end sprite (class gBattleEndSpriteClass) in layer 7: it
 * takes a hold on the map view and runs the battle-end flow. */
void CreateBattleEndSprite(void);

/* Mark the battle's current player as having given up, then schedule the check
 * that ends the battle once only one player is left (AI command 18's handler). */
void GiveUpCurrentPlayerAndScheduleBattleEnd(void);

/* AI command 19's handler: award the battle to the current player because the
 * opponent gave up. */
void AwardVictoryToCurrentPlayerForGiveUp(void);

/* Mark the current player as having given up, then queue battle command 17,
 * which destroys the unit under the map cursor. */
void GiveUpCurrentPlayerAndDestroyUnit(void);

/* Spawn the give-up script in layer 7: it takes a hold on the map view, waits
 * for the player to confirm, then makes the current player give up, destroys
 * the unit under the cursor and schedules the battle-end check. */
void CreateGiveUpScript(void);

/* Sets up the map-view screen: resets the map view, saves the scroll position on
 * the task and starts its fade, draws the map preview and its name, centres the
 * sprite quad and enters map-view mode. */
void InitMapView(MapViewTask *p);

/* Advance the map fade-in one frame: bump the fade timer at +0x34, copy half
 * its value into the 3D sprite bank's blend byte, clear every layer bit and set
 * the map view's, then finish the task once the timer reaches 12. */
void MapFadeInStep(u8 *fade);

/* The map view's interactive step: keep the cursor driven by input and the map
 * view scrolling at speed 8; once the cursor settles, a confirm or cancel key
 * plays the close sound and finishes the task, otherwise note that the view must
 * recentre the cursor when it closes. */
void MapViewCursorStep(MapViewTask *task);

/* First step of hiding the map view: redraw the battle map, blank the map-view
 * sprite layers (marking each dirty so the engine uploads it empty), delete the
 * map view's preview panel sprites, then fade out over six frames. */
void BeginMapViewClose(MapViewTask *task);

/* One frame of the battle map fade-out: count the fade timer down, set the 3D
 * sprite bank to top priority with no split rows and the remaining count as its
 * blend level, then resume the task's animation when the timer runs out. */
void MapFadeOutStep(MapViewTask *task);

/* Closing step of the battle map-view task: when the view is being closed,
 * recentre the battle cursor's target on the middle of the shown map view, then
 * reset the 3D sprite bank and map layer state and return the map to mode 0. */
void CloseMapViewStep(void *a);

/* Spawn the scripted sprite that opens and controls the map-view screen. */
void CreateMapViewSprite(void);

/* Target-cursor update: place the map-view cursor on the tile the target cursor
   sprite was opened on. */
void TargetCursor_PlaceCursor(TargetCursor *cursor);

/* Create the target cursor sprite on the target tile (x, y), unless one is
 * already on screen; the sprite keeps the tile it was opened on at +0x38/+0x3C. */
void CreateTargetCursor(s32 x, s32 y);

/* Remove the target cursor sprite, if one is on screen (CreateTargetCursor
 * makes it). */
void DeleteTargetCursor(void);

/* Confirms the action on the battle map's current target: an empty cell queues a
 * move command (kind 4) with the unit id, a cell holding a unit queues an attack
 * command (kind 5) with the tile; a human player's cursor distance to the target
 * then records one or two cursor-movement stats. */
void SubmitCursorTarget(void);

/* Spawn the attack-target-selection script in layer 7: it holds the map view,
 * builds the list of targets in range, opens the target-selection menu and
 * submits the chosen target. */
void CreateTargetSelectionSprite(void);

/* Whether a battle preview is on screen: either the full battle animation or
 * the quick map battle has a live sprite object. */
s32 IsBattlePreviewActive(void);

/* Map-cursor dispatch thunk: tear down the map cursor's sprites, forwarded to
 * DeleteMapCursorSprites. */
void DeleteMapCursorSpritesThunk2(void);

#pragma push
#pragma scheduling off
void func_020cc840(void *a);
#pragma pop
/* One frame of the adjacent-ally selection: step the option within the direction
 * mask the object offers and store it back, then act on the key: confirm marks the
 * chosen neighbour with an ally marker and resumes the object's animation, cancel
 * deletes the object and puts the cursor target back where it was. */
void UpdateAdjacentAllySelection(void *option) {
    M2C_UNK UpdateMapCursorOption(s32 *, M2C_UNK);
    M2C_UNK DeleteSpriteObject(void *);
    void ReleaseMapViewHold(void);
    void OpenMapActionMenu(void);
    M2C_UNK CreateAdjacentAllyMarker(s32);
    M2C_UNK Sprite_ResumeAnimation(void *);
    extern void **gCurrentMap;
    s32 selected;
    s32 action;
    s32 mask;

    mask = M2C_FIELD(option, s16 *, MAP_OPTION_DIR_MASK);
    selected = M2C_FIELD(option, s16 *, MAP_OPTION_SELECTED);
    action = UpdateMapCursorOption(&selected, mask);
    M2C_FIELD(option, s16 *, MAP_OPTION_SELECTED) = (s16)selected;
    if (action & 0x20) {
        DeleteSpriteObject(option);
        ReleaseMapViewHold();
        OpenMapActionMenu();
        M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_X) = M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_X);
        M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_Y) = M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_Y);
        return;
    }
    if (action & 0x10) {
        CreateAdjacentAllyMarker(M2C_FIELD(option, s16 *, MAP_OPTION_SELECTED));
        Sprite_ResumeAnimation(option);
    }
}

/* Return the map to its normal cursor after a map-menu action: mark the command
 * pending, release the map-view hold, reset the input mode to the cursor and
 * refresh the unit under the cursor. */
void ResumeMapCursorAfterCommand(void) {
    void SetMapCommandPending(void);
    void ReleaseMapViewHold(void);
    void BattleUpdateUnitCursor(void);
    extern void **gCurrentMap;

    SetMapCommandPending();
    ReleaseMapViewHold();
    M2C_FIELD(*gCurrentMap, u16 *, MAP_MODE) = MAP_MODE_CURSOR;
    BattleUpdateUnitCursor();
}

/* If the map cursor's scroll is still running, advance it by 4 pixels and return
 * 1; return 0 once the view has settled. */
s32 StepMapViewScrollIfMoving(void) {
    M2C_UNK func_0207a7a4(M2C_UNK, M2C_UNK);
    s32 IsMapCursorIdle();

    if (IsMapCursorIdle() != 0) {
        return 0;
    }
    func_0207a7a4(0, 4);
    return 1;
}

