/* Split from main_020C9B9C.c; original range 0x020C9E14–0x020CA1EC. */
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
void RemoveDefeatedPlayerUnits(PlayerDefeatSprite *sprite) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK CreateUnitRemovalEffect(void *, void *);
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s16 slot;

    if (sprite->reason & (PLAYER_DEFEAT_NO_UNITS | PLAYER_DEFEAT_HUMAN)) {
        Sprite_ResumeAnimation(sprite);
        return;
    }
    while ((slot = sprite->unitSlot) < MAP_UNIT_GROUP_SCAN) {
        CreateUnitRemovalEffect((u8 *)*gCurrentMap + MAP_UNIT_RECORDS +
                                (slot + gPlayerUnitIdBase[sprite->player]) * MAP_UNIT_STRIDE, sprite);
        sprite->unitSlot += 1;
        return;
    }
    Sprite_ResumeAnimation(sprite);
}

/* Creates the player-defeat presentation sprite and stores on it the player
   being defeated and the victory-rule flag that removed them. */
void CreatePlayerDefeatSprite(u16 player, u16 reason) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gPlayerDefeatClass;
    PlayerDefeatSprite *sprite;

    sprite = CreateSpriteFromClass(&gPlayerDefeatClass, 7);
    sprite->player = player;
    sprite->reason = reason;
}

/* Mark `player` as defeated from the current turn by `reason` (the victory-rule
 * flag that removed them): the player record gets the turn and the reason, so
 * IsPlayerActive reports them out, and the battle-record counters are updated
 * for the human players involved. */
void MarkPlayerDefeated(s32 player, s32 reason) {
    M2C_UNK AddRecordValue(s32, s32);
    s32 IsPlayerHuman(s32);
    extern void **gCurrentMap;
    void *map;
    s32 recordOffset;
    s32 currentPlayer;

    map = *gCurrentMap;
    recordOffset = player * MAP_PLAYER_STRIDE;
    M2C_FIELD((u8 *)map + recordOffset, u16 *, MAP_PLAYER_STATES + PLAYER_REC_DEFEAT_TURN) = M2C_FIELD(map, u16 *, MAP_TURN);
    M2C_FIELD((u8 *)*gCurrentMap + recordOffset, s8 *, MAP_PLAYER_STATES + PLAYER_REC_DEFEAT_REASON) = reason;
    if (IsPlayerHuman(player) != 0) AddRecordValue(0x18, 1);
    currentPlayer = M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER);
    if (currentPlayer == player) return;
    if (IsPlayerHuman(currentPlayer) == 0) return;
    if (reason & 0x11) AddRecordValue(0x17, 1);
    if (!(reason & 2)) return;
    AddRecordValue(0x16, 1);
}

/* Shows the defeat message of `player`'s army: the player record's 1-based army
 * index selects one of the four per-army message ids. */
void ShowArmyDefeatMessage(s32 player) {
    typedef struct { s32 entries[4]; } Table;
    M2C_UNK ShowUiMessage(s32);
    extern void **gCurrentMap;
    extern Table gArmyDefeatMessageIds;
    Table ids;
    ids = gArmyDefeatMessageIds;
    ShowUiMessage(ids.entries[M2C_FIELD((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_ARMY_INDEX) - 1]);
}

/* Starts the defeat presentation of `player`, who was removed for `reason` (a
 * PLAYER_DEFEAT_* victory-rule flag): shows the army's defeat message, creates
 * the presentation sprite and records the defeat, ends the turn when the
 * defeated player was the current one, and on a lost HQ schedules the battle-end
 * check. */
void StartPlayerDefeat(s32 player, s32 reason) {
    void ScheduleBattleEndCheck(void);
    void SetPlayerCoAnimationToIdle(void);
    void EndPlayerTurn(void);
    extern void **gCurrentMap;
    ShowArmyDefeatMessage(player);
    CreatePlayerDefeatSprite((u16)player, (u16)reason);
    MarkPlayerDefeated(player, reason);
    if (M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER) == player) {
        SetPlayerCoAnimationToIdle();
        EndPlayerTurn();
    }
    if (reason != PLAYER_DEFEAT_LOST) return;
    ScheduleBattleEndCheck();
}

/* Starts the defeat sequence for every active player a victory rule has removed:
   by giving up (or a team-mate being defeated first), by being a human player
   left without units and properties, by being left without units and properties,
   or by having the lost flag set. */
void StartPlayerDefeatSequences(void) {
    void StartPlayerDefeat(s32, s32);
    s32 IsPlayerActive(s16);
    s32 HasActivePlayerGivenUp(s16);
    s32 IsHumanPlayerStillFighting(s16);
    s32 IsPlayerStillFighting(s16);
    s32 IsPlayerHqIntact(s16);
    s16 player;
    player = 1;
    do {
        if (IsPlayerActive(player) != 0) {
            if (HasActivePlayerGivenUp(player) != 0) StartPlayerDefeat(player, PLAYER_DEFEAT_GAVE_UP);
            else if (IsHumanPlayerStillFighting(player) == 0) StartPlayerDefeat(player, PLAYER_DEFEAT_HUMAN);
            else if (IsPlayerStillFighting(player) == 0) StartPlayerDefeat(player, PLAYER_DEFEAT_NO_UNITS);
            else if (IsPlayerHqIntact(player) == 0) StartPlayerDefeat(player, PLAYER_DEFEAT_LOST);
        }
        player += 1;
    } while (player < 5);
}

/* Records the defeat of every active player a victory rule has removed: by
   giving up (or a team-mate being defeated first), by being a human player left
   without units and properties, by being left without units and properties, or
   by having the lost flag set.  Unlike StartPlayerDefeatSequences this records
   the defeat without starting the defeat presentation. */
void RecordDefeatedPlayers(void) {
    void MarkPlayerDefeated(s32, s32);
    s32 IsPlayerActive(s16);
    s32 HasActivePlayerGivenUp(s16);
    s32 IsHumanPlayerStillFighting(s16);
    s32 IsPlayerStillFighting(s16);
    s32 IsPlayerHqIntact(s16);
    s16 player;
    player = 1;
    do {
        if (IsPlayerActive(player) != 0) {
            if (HasActivePlayerGivenUp(player) != 0) MarkPlayerDefeated(player, PLAYER_DEFEAT_GAVE_UP);
            else if (IsHumanPlayerStillFighting(player) == 0) MarkPlayerDefeated(player, PLAYER_DEFEAT_HUMAN);
            else if (IsPlayerStillFighting(player) == 0) MarkPlayerDefeated(player, PLAYER_DEFEAT_NO_UNITS);
            else if (IsPlayerHqIntact(player) == 0) MarkPlayerDefeated(player, PLAYER_DEFEAT_LOST);
        }
        player += 1;
    } while (player < 5);
}

/* Returns the first player (1..4) whose property count has reached the map's
   property-count victory limit, or 0 when there is no limit or nobody has. */
s32 FindPlayerReachedPropertyLimit(void) {
    extern u8 gMapConfig[];
    extern void **gCurrentMap;
    u8 player;
    if (gMapConfig[MAPCONFIG_PROPERTY_LIMIT] == 0) return 0;
    player = 1;
    do {
        if ((u32)M2C_FIELD((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE, u8 *, MAP_PLAYER_STATES + PLAYER_REC_PROPERTIES) >= (u32)gMapConfig[MAPCONFIG_PROPERTY_LIMIT]) return player;
        player += 1;
    } while (player < 5U);
    return 0;
}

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
void func_020caa34(void *dialog);

