/* Split from main_020C9B9C.c; original range 0x020CA484–0x020CA794. */
#include "common.h"
#include "battle_map.h"
#include "sound.h"

/* A selection menu (sprite object type 7): the highlighted entry and how many
   entries the menu has. */
typedef struct SelectionMenu {
    u8 pad00[0x6C];
    s16 selection;  /* +0x6C: highlighted entry */
    s16 count;      /* +0x6E: number of entries */
    s16 progress;   /* +0x70: animation/step counter */
} SelectionMenu;

/* The player-defeat presentation sprite (class gPlayerDefeatClass): the
   player being defeated, the victory-rule flag that defeated them, and the
   slot of their unit group the presentation has reached. */
typedef struct PlayerDefeatSprite {
    u8 pad00[0x6C];
    s16 player;   /* +0x6C player being defeated */
    s16 reason;   /* +0x6E PLAYER_DEFEAT_* flag that removed them */
    s16 unitSlot; /* +0x70 next slot of the player's unit group to handle */
} PlayerDefeatSprite;
static inline s32 RangeLeft(void) {
extern void **gCurrentMap; s32 GetUnitAttackRangeRadius(void *);
void *p=*gCurrentMap; s32 range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0)); return M2C_FIELD(p,s16 *,0x52dc)-range;
}
static inline s32 RangeTop(void) {
extern void **gCurrentMap; s32 GetUnitAttackRangeRadius(void *);
void *p=*gCurrentMap; s32 range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0)); return M2C_FIELD(p,s16 *,0x52de)-range;
}
static inline s32 RangeRight(void) {
extern void **gCurrentMap; s32 GetUnitAttackRangeRadius(void *);
void *p=*gCurrentMap; s32 range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0)); return M2C_FIELD(p,s16 *,0x52dc)+range;
}
static inline s32 RangeRightLimit(void) {
extern void **gCurrentMap; s32 GetUnitAttackRangeRadius(void *);
void *p=*gCurrentMap; s32 range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0));
s32 sum=M2C_FIELD(p,s16 *,0x52dc)+range;
s32 limit=M2C_FIELD(p,u16 *,0x5144)-1;
if(sum<limit)return RangeRight();
return limit;
}
static inline s32 RangeBottomLimit(void) {
extern void **gCurrentMap; s32 GetUnitAttackRangeRadius(void *);
void *p=*gCurrentMap; s32 range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0));
s32 sum=M2C_FIELD(p,s16 *,0x52de)+range;
s32 limit=M2C_FIELD(p,u16 *,0x5146)-1;
if(sum<limit){
range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0));
return M2C_FIELD(*gCurrentMap,s16 *,0x52de)+range;
}
return limit;
}
static inline s32 RangeBottom(void) {
extern void **gCurrentMap; s32 GetUnitAttackRangeRadius(void *);
void *p=*gCurrentMap; s32 range=GetUnitAttackRangeRadius(M2C_FIELD(p,void **,0x52d0)); return M2C_FIELD(p,s16 *,0x52de)+range;
}

#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
void func_020c9b9c(void *arg0);
#pragma pop
/* Removes the remaining units of a defeated player one per frame: each frame
   spawns a removal effect for the next slot of the player's unit group and
   moves the slot on; a player who was defeated because they had no units left
   is skipped, and once every slot has been visited the presentation resumes. */
void RemoveDefeatedPlayerUnits(PlayerDefeatSprite *sprite);

/* Creates the player-defeat presentation sprite and stores on it the player
   being defeated and the victory-rule flag that removed them. */
void CreatePlayerDefeatSprite(u16 player, u16 reason);

/* Mark `player` as defeated from the current turn by `reason` (the victory-rule
 * flag that removed them): the player record gets the turn and the reason, so
 * IsPlayerActive reports them out, and the battle-record counters are updated
 * for the human players involved. */
void MarkPlayerDefeated(s32 player, s32 reason);

/* Shows the defeat message of `player`'s army: the player record's 1-based army
 * index selects one of the four per-army message ids. */
void ShowArmyDefeatMessage(s32 player);

/* Starts the defeat presentation of `player`, who was removed for `reason` (a
 * PLAYER_DEFEAT_* victory-rule flag): shows the army's defeat message, creates
 * the presentation sprite and records the defeat, ends the turn when the
 * defeated player was the current one, and on a lost HQ schedules the battle-end
 * check. */
void StartPlayerDefeat(s32 player, s32 reason);

/* Starts the defeat sequence for every active player a victory rule has removed:
   by giving up (or a team-mate being defeated first), by being a human player
   left without units and properties, by being left without units and properties,
   or by having the lost flag set. */
void StartPlayerDefeatSequences(void);

/* Records the defeat of every active player a victory rule has removed: by
   giving up (or a team-mate being defeated first), by being a human player left
   without units and properties, by being left without units and properties, or
   by having the lost flag set.  Unlike StartPlayerDefeatSequences this records
   the defeat without starting the defeat presentation. */
void RecordDefeatedPlayers(void);

/* Returns the first player (1..4) whose property count has reached the map's
   property-count victory limit, or 0 when there is no limit or nobody has. */
s32 FindPlayerReachedPropertyLimit(void);

s32 AllRemainingPlayersShareTeam(void);

/* Switch the battle state machine to MAP_STATE_RETURN, remembering the state it
 * interrupted (MAP_RETURN_STATE) so that step can resume it afterwards. */
void ScheduleBattleEndCheck(void) {
    extern void **gCurrentMap;
    u16 state;
    void *map;

    map = *gCurrentMap;
    state = M2C_FIELD(map, u16 *, MAP_STATE);
    if (state == MAP_STATE_RETURN) {
        return;
    }
    M2C_FIELD(map, u16 *, MAP_RETURN_STATE) = state;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_STATE) = MAP_STATE_RETURN;
}

/* Battle-end check: when only one team is left, record every defeat and end the
 * battle; when a player has reached the property-count limit, award them the
 * victory; otherwise start the players' defeat presentations. */
void CheckBattleEnd(void) {
    M2C_UNK AwardVictoryToPlayer(s32, M2C_UNK);
    M2C_UNK EnterBattleEnd();
    void StartPlayerDefeatSequences();
    void RecordDefeatedPlayers();
    s32 FindPlayerReachedPropertyLimit();
    s32 AllRemainingPlayersShareTeam();
    s32 winner;

    if (AllRemainingPlayersShareTeam() != 0) {
        RecordDefeatedPlayers();
        EnterBattleEnd();
        return;
    }
    winner = FindPlayerReachedPropertyLimit();
    if (winner != 0) {
        AwardVictoryToPlayer(winner, PLAYER_DEFEAT_PROPERTIES);
        return;
    }
    StartPlayerDefeatSequences();
}

/* Opens the target-selection dialog on its first entry: select entry 0 and take
   the number of entries from the battle map's target list, then aim the map
   cursor at the selected target's cell so the packed cursor cell and its HUD
   panel catch up, put the cursor back where the dialog was opened, and play the
   selection sound. */
void InitTargetSelectionMenu(void *dialog) {
    void *GetTargetPosition(s16);
    s16 GetTargetCount(void);
    void RefreshMapCursorCellCache(void);
    void PlaySoundEffect(s32);
    extern void **gCurrentMap;
    s16 savedX;
    s16 savedY;
    MapTargetEntry *target;
    void *map;

    ((SelectionMenu *)dialog)->selection = 0;
    ((SelectionMenu *)dialog)->count = GetTargetCount();
    map = *gCurrentMap;
    savedX = M2C_FIELD(map, s16 *, MAP_CURSOR_TARGET_X);
    savedY = M2C_FIELD(map, s16 *, MAP_CURSOR_TARGET_Y);
    target = (MapTargetEntry *)GetTargetPosition(((SelectionMenu *)dialog)->selection);
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_X) = target->x;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_Y) = target->y;
    RefreshMapCursorCellCache();
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_X) = savedX;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_Y) = savedY;
    PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Per-frame update of the target-list selection menu: read the confirm, cancel
   and menu keys plus the touch state, then move the map cursor to the selected
   entry or close the menu. */
void UpdateUnitSelectionMenu(void *dialog) {
    M2C_UNK func_020be010(void);
    s32 IsMapViewScrolling(void);
    s32 IsMapZoomRunning(void);
    s32 GetKeyActionFlags(void);
    s32 GetTouchActionFlags(s16);
    s32 IsMapCommandPending(void);
    M2C_UNK DeleteSpriteObject(void *);
    M2C_UNK StepMapViewToTile(s16, s16);
    void *GetTargetPosition(s16);
    M2C_UNK CreateTargetCursor(s16, s16);
    s32 CreateMapMenu(void);
    void HandleUiCancel(void);
    void MoveSelectionWithKeys(void *, s16);
    void UpdateSelectionFromTouch(void *, s16);
    void PlaySoundEffect(s32);
    void MapCursor_StepTowardTarget(s32);
    void DrawUnitInfoPanel(s32);
    M2C_UNK StepMapCursorTargetFromInput(M2C_UNK);
    M2C_UNK func_0207a7a4(s32, s32);
    M2C_UNK StepMapCursorAndNotify(s32, s32);
    extern void **gCurrentMap;
    extern s32 gMapCursorOptionValue;

    s32 saved = ((SelectionMenu *)dialog)->selection;
    s32 flags = 0;
    s16 count = ((SelectionMenu *)dialog)->count;
    s32 merged;
    s32 oldval;
    void *target;

    if (count > 1) {
        func_020be010();
    }
    if (IsMapViewScrolling() != 0) return;
    if (IsMapZoomRunning() != 0) return;

    flags |= GetKeyActionFlags();
    merged = flags | GetTouchActionFlags(count);

    if (merged & 0x20) {
        if (!IsMapCommandPending()) {
            M2C_FIELD(*gCurrentMap, s16 *, 0x52C2) = M2C_FIELD(*gCurrentMap, s16 *, 0x52DC);
            M2C_FIELD(*gCurrentMap, s16 *, 0x52C4) = M2C_FIELD(*gCurrentMap, s16 *, 0x52DE);
        }
        gMapCursorOptionValue = -1;
        DeleteSpriteObject(dialog);
        StepMapViewToTile(M2C_FIELD(*gCurrentMap, s16 *, 0x52C2),
                      M2C_FIELD(*gCurrentMap, s16 *, 0x52C4));
        return;
    }
    if (merged & 0x10) {
        void *target;
        gMapCursorOptionValue = ((SelectionMenu *)dialog)->selection;
        target = GetTargetPosition(((SelectionMenu *)dialog)->selection);
        CreateTargetCursor(M2C_FIELD(target, s16 *, 0x4), M2C_FIELD(target, s16 *, 0x6));
        DeleteSpriteObject(dialog);
        return;
    }
    if (merged & 0x100) {
        CreateMapMenu();
        return;
    }
    if (merged & 0x40) {
        HandleUiCancel();
    }
    oldval = saved;
    MoveSelectionWithKeys(&saved, count);
    UpdateSelectionFromTouch(&saved, count);
    if (oldval != saved) {
        PlaySoundEffect(0x10019);
    }
    ((SelectionMenu *)dialog)->selection = (s16)saved;
    target = GetTargetPosition(((SelectionMenu *)dialog)->selection);
    M2C_FIELD(*gCurrentMap, s16 *, 0x52C2) = M2C_FIELD(target, s16 *, 0x4);
    M2C_FIELD(*gCurrentMap, s16 *, 0x52C4) = M2C_FIELD(target, s16 *, 0x6);
    StepMapViewToTile(M2C_FIELD(target, s16 *, 0x4), M2C_FIELD(target, s16 *, 0x6));
    if (IsMapViewScrolling() != 0) return;
    MapCursor_StepTowardTarget(2);
    DrawUnitInfoPanel(1);
}

/* Spawn the target/unit selection menu object as a child sprite of `owner`: its
 * script runs InitTargetSelectionMenu and, per frame, UpdateUnitSelectionMenu. */
void CreateTargetSelectionMenuObject(M2C_UNK owner) {
    void CreateSpriteObject(void *, s32);
    extern M2C_UNK gTargetSelectionMenuClass;
    CreateSpriteObject(&gTargetSelectionMenuClass, owner);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_020ca794(void *arg0);
#pragma pop
/* Handles a confirmation-style selection menu: moves the cursor, opens detail view on confirm, or signals cancel. */
void func_020caa34(void *dialog);

