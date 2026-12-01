/* Split from main_020C9B9C.c; original range 0x020CAA34–0x020CAB8C. */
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
void ScheduleBattleEndCheck(void);

/* Battle-end check: when only one team is left, record every defeat and end the
 * battle; when a player has reached the property-count limit, award them the
 * victory; otherwise start the players' defeat presentations. */
void CheckBattleEnd(void);

/* Opens the target-selection dialog on its first entry: select entry 0 and take
   the number of entries from the battle map's target list, then aim the map
   cursor at the selected target's cell so the packed cursor cell and its HUD
   panel catch up, put the cursor back where the dialog was opened, and play the
   selection sound. */
void InitTargetSelectionMenu(void *dialog);

/* Per-frame update of the target-list selection menu: read the confirm, cancel
   and menu keys plus the touch state, then move the map cursor to the selected
   entry or close the menu. */
void UpdateUnitSelectionMenu(void *dialog);

/* Spawn the target/unit selection menu object as a child sprite of `owner`: its
 * script runs InitTargetSelectionMenu and, per frame, UpdateUnitSelectionMenu. */
void CreateTargetSelectionMenuObject(M2C_UNK owner);

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_020ca794(void *arg0);
#pragma pop
/* Handles a confirmation-style selection menu: moves the cursor, opens detail view on confirm, or signals cancel. */
void func_020caa34(void *dialog) {
    M2C_UNK DrawNextButtonSprite(void);
    s32 IsMapCursorIdle(void);
    s32 GetMapCursorKeyAction(void);
    s32 GetMapCursorTouchAction(void);
    M2C_UNK StepMapViewToTile(s16, s16);
    M2C_UNK Sprite_ResumeAnimation(void *);
    s32 IsTargetCellListed(s16, s16);
    M2C_UNK SetMapCommandPending(void);
    M2C_UNK CreateTargetCursor(s16, s16);
    M2C_UNK SetBattleCommand(s32, u8, u8, u8);
    M2C_UNK DeleteSpriteObject(void *);
    M2C_UNK CreateMapMenu(void);
    M2C_UNK StepMapCursorTargetFromInput(M2C_UNK);
    M2C_UNK func_0207a7a4(s32, s32);
    M2C_UNK StepMapCursorAndNotify(s32, s32);
    extern void **gCurrentMap;
    extern s32 gMapCursorOptionValue;

    s32 flags = 0;

    DrawNextButtonSprite();
    if (IsMapCursorIdle() != 0) {
        flags |= GetMapCursorKeyAction();
        flags |= GetMapCursorTouchAction();
        if (flags & 0x20) {
            M2C_FIELD(*gCurrentMap, s16 *, 0x52C2) = M2C_FIELD(*gCurrentMap, s16 *, 0x52DC);
            M2C_FIELD(*gCurrentMap, s16 *, 0x52C4) = M2C_FIELD(*gCurrentMap, s16 *, 0x52DE);
            gMapCursorOptionValue = -1;
            StepMapViewToTile(M2C_FIELD(*gCurrentMap, s16 *, 0x52C2),
                          M2C_FIELD(*gCurrentMap, s16 *, 0x52C4));
            Sprite_ResumeAnimation(dialog);
            return;
        }
        if (flags & 0x10) {
            if (IsTargetCellListed(M2C_FIELD(*gCurrentMap, s16 *, 0x52C2),
                               M2C_FIELD(*gCurrentMap, s16 *, 0x52C4)) != 0) {
                SetMapCommandPending();
                CreateTargetCursor(M2C_FIELD(*gCurrentMap, s16 *, 0x52C2),
                              M2C_FIELD(*gCurrentMap, s16 *, 0x52C4));
                SetBattleCommand(0x15,
                    M2C_FIELD(*gCurrentMap, u8 *, 0x52D4),
                    (u8)M2C_FIELD(*gCurrentMap, s16 *, 0x52C2),
                    (u8)M2C_FIELD(*gCurrentMap, s16 *, 0x52C4));
                DeleteSpriteObject(dialog);
                return;
            }
        }
        if (flags & 0x100) {
            CreateMapMenu();
            return;
        }
    }
    StepMapCursorTargetFromInput(0x1001a);
    func_0207a7a4(1, 4);
    StepMapCursorAndNotify(2, 10);
}

