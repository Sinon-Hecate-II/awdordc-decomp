/* Split from ov000_0217F754.c; original range 0x02180410–0x02180738. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
static inline s32 SearchStart(s32 value) { return value; }
static inline void *SearchMapDimensions(void *map) { return (u8*)map+0x5120; }
static inline u16 SearchMapWidth(void *map) { return M2C_FIELD(map,u16*,0x5144); }
static inline u16 SearchMapHeight(void *map) { return M2C_FIELD(map,u16*,0x5146); }
static inline u16 SearchMapDimension(void *dims,s32 axis) { return M2C_FIELD(dims,u16*,0x24+axis*2); }
static inline s32 UnitSearchDistance(u8 *unit,s32 x,s32 y) { s32 d=0;if(unit[1]-x>0)d+=unit[1]-x;else d+=x-unit[1];if(unit[2]-y>0)d+=unit[2]-y;else d+=y-unit[2];return d; }
static inline s32 MapSearchDistance(s32 x0, s32 y0, s32 x1, s32 y1) {
 s32 distance=0;
 if(x0-x1>0)distance+=x0-x1;else distance+=x1-x0;
 if(y0-y1>0)distance+=y0-y1;else distance+=y1-y0;
 return distance;
}

void func_ov000_0217f754(s32 x, s32 y, u8 *out, u8 *value);

/* Point the AI at the unit with id `unitId`: put `fromUnitId` back on its cell in
   the map's occupancy table, take the new unit off its cell, move the path start
   and the old cursor position to its tile, and pick the action's random tie-break
   and its movement range. */
void SetAiActingUnit(s32 fromUnitId, s32 unitId);

#pragma opt_strength_reduction off
void func_ov000_0217f96c(void *arg0);
#pragma opt_strength_reduction off
void func_ov000_0217fe68(void *arg0);
#pragma opt_strength_reduction reset
void func_ov000_02180268(s32 x,s32 y);

/* True when the battle runs in the default config mode (the low five bits of
 * gMapConfig are zero) and map 0xAF's view belongs to player 2: the AI's special
 * map-175 override. */
s32 IsAiMap175Player2Override(void) {
 extern u16 gMapConfig;
 extern void **gCurrentMap;
 void *map;
 if (((u32)(gMapConfig<<29)>>29)&0xFF) return 0;
 map=*gCurrentMap;
 switch(M2C_FIELD(map,u16 *,MAP_ID)) { case 0xAF: if(M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)==2)return 1; break; }
 return 0;
}

/* AI override for map 0xAF (175): on that map only, clear the influence maps
 * and plan the AI unit's move. */
void RunAiMap175MoveOverride(void) {
    M2C_UNK PlanAiUnitMove();
    extern void **gCurrentMap;
    if (M2C_FIELD(*gCurrentMap, u16 *, MAP_ID) != 0xAF) {
        return;
    }
    ClearAiInfluenceMaps();
    PlanAiUnitMove();
}

/* AI step shared by role-4/6 states 0, 2-5, 7 and 8: rebuild the influence maps,
 * pick the acting unit's target and carry out the attack. */
void RunAiRole4Or6AttackStep(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK RunAiAttackAction();
    M2C_UNK SelectAiActionTarget();
    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
}

/* Role-4/6 action for a unit in AI step 1 or 9 (cases 1 and 9 of the
 * RunAiRole4Or6Action dispatcher, src/auto/ov000_02180738.c): rebuild the
 * influence maps, pick the acting unit's target and carry out its attack. */
void RunAiRole4Or6Step1Or9Action(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK SelectAiActionTarget();
    M2C_UNK RunAiAttackAction();
    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
}

/* Role-4/6 AI step-6 handler (case 6 of the RunAiRole4Or6Action callback): clear
 * the influence maps and pick the acting unit's attack target. */
void RunAiRole4Or6Step6TargetAction(void) {
    M2C_UNK SelectUnitAttackTarget();
    M2C_UNK ClearAiInfluenceMaps();
    ClearAiInfluenceMaps();
    SelectUnitAttackTarget();
}

/* One step of an AI unit's action: build the influence maps, pick and run an
 * attack, find a move target, and - when the current player's AI mode is on -
 * pick an enemy attack destination; then plan every destination kind and finish
 * the unit's action. */
void RunAiAttackAndPlanStep(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK SelectAiActionTarget();
    M2C_UNK RunAiAttackAction();
    M2C_UNK FindBestMoveTarget();
    M2C_UNK PlanEnemyUnitAttackDestination();
    M2C_UNK PlanProductionSiteDestination();
    M2C_UNK SelectAttackMoveDestination();
    M2C_UNK SelectPropertyAttackDestination();
    M2C_UNK PlanEnemyHqAttackDestinationAlt();
    M2C_UNK SelectPortDestination();
    M2C_UNK FinishAiUnitAction();
    M2C_UNK func_ov000_02186a18();
    extern void **gCurrentMap;
    void *map;

    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
    FindBestMoveTarget();
    map = *gCurrentMap;
    if (M2C_FIELD((s8 *)map + M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_AI_MODE) != 0) {
        func_ov000_02186a18();
    }
    PlanEnemyUnitAttackDestination();
    PlanProductionSiteDestination();
    SelectAttackMoveDestination();
    SelectPropertyAttackDestination();
    PlanEnemyHqAttackDestinationAlt();
    SelectPortDestination();
    FinishAiUnitAction();
}

/* AI unit action step 1: clear and rebuild the influence maps, pick the acting
 * unit's move action and run its attack, let an AI-controlled player refine it,
 * then plan every destination kind and finish the unit's action. */
void RunAiUnitActionStep1(void) {
    M2C_UNK ClearAiInfluenceMaps();
    M2C_UNK SelectAiMoveActionTarget();
    M2C_UNK RunAiAttackAction();
    M2C_UNK PlanEnemyUnitAttackDestination();
    M2C_UNK PlanProductionSiteDestination();
    M2C_UNK SelectAttackMoveDestination();
    M2C_UNK SelectPropertyAttackDestination();
    M2C_UNK PlanEnemyHqAttackDestinationAlt();
    M2C_UNK SelectPortDestination();
    M2C_UNK FinishAiUnitAction();
    M2C_UNK func_ov000_02186a18();
    extern void **gCurrentMap;
    void *map;

    ClearAiInfluenceMaps();
    SelectAiMoveActionTarget();
    RunAiAttackAction();
    map = *gCurrentMap;
    if (M2C_FIELD((s8 *)map + M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_AI_MODE) != 0) {
        func_ov000_02186a18();
    }
    PlanEnemyUnitAttackDestination();
    PlanProductionSiteDestination();
    SelectAttackMoveDestination();
    SelectPropertyAttackDestination();
    PlanEnemyHqAttackDestinationAlt();
    SelectPortDestination();
    FinishAiUnitAction();
}

/* Role-4/6 AI unit at step 2: rebuild the influence maps and pick the acting
 * unit's action, then run this step's destination planners.  When the current
 * player is AI-controlled, pick an attack position first. */
void RunAiRole4Or6Step2Action(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK SelectAiActionTarget();
    M2C_UNK RunAiAttackAction();
    M2C_UNK FindBestMoveTarget();
    M2C_UNK PlanEnemyHqAttackDestinationAlt();
    M2C_UNK PlanProductionSiteDestination();
    M2C_UNK SelectAttackMoveDestination();
    M2C_UNK SelectPropertyAttackDestination();
    M2C_UNK PlanEnemyUnitAttackDestination();
    M2C_UNK SelectPortDestination();
    M2C_UNK FinishAiUnitAction();
    M2C_UNK func_ov000_02186a18();
    extern void **gCurrentMap;
    void *map;
    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
    FindBestMoveTarget();
    map = *gCurrentMap;
    if (M2C_FIELD((s8 *)map + M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_AI_MODE) != 0) {
        func_ov000_02186a18();
    }
    PlanEnemyHqAttackDestinationAlt();
    PlanProductionSiteDestination();
    SelectAttackMoveDestination();
    SelectPropertyAttackDestination();
    PlanEnemyUnitAttackDestination();
    SelectPortDestination();
    FinishAiUnitAction();
}

/* AI unit action pipeline for AI step 3: rebuild the influence maps and the
   action target, run the attack it chose, find a move target, let players with
   an AI behaviour mode refine it, then plan the production-site, attack,
   property, enemy-unit and port destinations and finish the action. */
void RunAiUnitActionStep3(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK SelectAiActionTarget();
    M2C_UNK RunAiAttackAction();
    M2C_UNK FindBestMoveTarget();
    M2C_UNK PlanCapturablePropertyDestination();
    M2C_UNK PlanProductionSiteDestination();
    M2C_UNK SelectAttackMoveDestination();
    M2C_UNK SelectPropertyAttackDestination();
    M2C_UNK PlanEnemyUnitAttackDestination();
    M2C_UNK SelectPortDestination();
    M2C_UNK FinishAiUnitAction();
    M2C_UNK func_ov000_02186a18();
    extern void **gCurrentMap;
    void *map;

    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
    FindBestMoveTarget();
    map = *gCurrentMap;
    if (M2C_FIELD((u8 *)map + M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_AI_MODE) != 0) {
        func_ov000_02186a18();
    }
    PlanCapturablePropertyDestination();
    PlanProductionSiteDestination();
    SelectAttackMoveDestination();
    SelectPropertyAttackDestination();
    PlanEnemyUnitAttackDestination();
    SelectPortDestination();
    FinishAiUnitAction();
}

/* Role-4/6 AI step-4 action: build the influence maps, pick the unit's attack
 * target and run its attack, find the best move target, look for an indirect
 * attack tile when the current player is in an aggressive AI mode, then plan the
 * step-4 move and the unit's attack/property/port destinations and finish. */
void RunAiRole4Or6Step4Action(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK SelectAiActionTarget();
    M2C_UNK RunAiAttackAction();
    M2C_UNK FindBestMoveTarget();
    M2C_UNK PlanAiStep4Destination();
    M2C_UNK SelectAttackMoveDestination();
    M2C_UNK PlanEnemyUnitAttackDestination();
    M2C_UNK PlanProductionSiteDestination();
    M2C_UNK SelectPropertyAttackDestination();
    M2C_UNK SelectPortDestination();
    M2C_UNK FinishAiUnitAction();
    M2C_UNK func_ov000_02186a18();
    extern void **gCurrentMap;
    void *map;

    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
    FindBestMoveTarget();
    map = *gCurrentMap;
    if (M2C_FIELD((s8 *)map + M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_AI_MODE) != 0) {
        func_ov000_02186a18();
    }
    PlanAiStep4Destination();
    SelectAttackMoveDestination();
    PlanEnemyUnitAttackDestination();
    PlanProductionSiteDestination();
    SelectPropertyAttackDestination();
    SelectPortDestination();
    FinishAiUnitAction();
}

/* Role-4/6 AI step-5 action: build the influence maps and pick the acting unit's
 * attack target, run the in-place attack when the owning player's AI mode calls
 * for it, then plan the HQ, production-site and attack/port destinations and
 * finish the unit's action. */
void RunAiRole4Or6Step5Action(void) {
    M2C_UNK BuildAiInfluenceMaps();
    M2C_UNK SelectAiActionTarget();
    M2C_UNK RunAiAttackAction();
    M2C_UNK FindBestMoveTarget();
    M2C_UNK PlanHqDestination();
    M2C_UNK PlanProductionSiteDestination();
    M2C_UNK SelectAttackMoveDestination();
    M2C_UNK SelectPortDestination();
    M2C_UNK FinishAiUnitAction();
    M2C_UNK func_ov000_02186a18();
    extern void **gCurrentMap;
    void *map;

    BuildAiInfluenceMaps();
    SelectAiActionTarget();
    RunAiAttackAction();
    FindBestMoveTarget();
    map = *gCurrentMap;
    if (M2C_FIELD((s8 *)map + M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_AI_MODE) != 0) {
        func_ov000_02186a18();
    }
    PlanHqDestination();
    PlanProductionSiteDestination();
    SelectAttackMoveDestination();
    SelectPortDestination();
    FinishAiUnitAction();
}

