/* Split from ov000_02169F94.c; original range 0x02169F94–0x0216A040. */
#include "common.h"
#include "battle_map.h"
#include "ov000_unit_move.h"
#include "ds3dsprite.h"
typedef struct { s32 values[3]; } FavouriteGroupTextIds; /* the favourite record group's text id per group */

extern const FavouriteGroupTextIds gFavouriteGroupTextIds;
extern u32 gRecordValues[];

#pragma opt_strength_reduction off
void PlayUnitMoveSound(void *p) { s32 GetUnitVariantIndex(u8,u8); void PlayUnitStepSound(void *);void PlaySoundAtTile(s32,s32,s32);extern s32 *gCurrentMap;extern M2C_UNK gUnitMoveSoundSpecials;s32 idx,mode,x,y;idx=GetUnitVariantIndex(M2C_FIELD(p,u8 *,0x42),M2C_FIELD(*gCurrentMap+M2C_FIELD(p,u8 *,0x43)*0x8c,u8 *,0x67cd)); x=M2C_FIELD(p,s16 *,0x4c)+8;y=M2C_FIELD(p,s16 *,0x4e)+8;x=(s32)(x+((u32)(x>>3)>>28))>>4;y=(s32)(y+((u32)(y>>3)>>28))>>4;switch(mode=*(s32 *)((u8 *)&gUnitMoveSoundSpecials+idx*20)){case 0:break;case 0x8000:PlayUnitStepSound(p);break;case 0x4000:StopSlotSound(0);break;default:PlaySoundAtTile(mode,x,y);break;} }
#pragma opt_strength_reduction reset
void UpdateMoveSoundPan(void *);
/* When a unit starts a step, a walker plays the terrain's footstep sound (its
 * variant's move-sound record says so); every other unit instead has a looping
 * move sound, which is re-panned to the tile the unit is entering. */
void StepUnitMoveSound(void *move);

/* Returns the footstep sound id for the terrain at map cell (x, y): most kinds
 * have one sound, plain ground varies with the map tileset, and unknown cells
 * are silent. */
s32 GetTerrainStepSound(s32 unused,s32 x,s32 y);

/* Play one movement step's sound for the moving unit: infantry and mechs use the
 * terrain's footstep sound, a hidden submarine a fixed sound, every other kind
 * its own movement sound; then pan the sound to the unit's tile. */
void PlayUnitStepSound(void *move);

/* Re-pans the moving unit's looping move sound to the tile it currently occupies
 * (the unit position is kept in 1/16-tile units, so it is rounded to a tile). */
void UpdateMoveSoundPan(void *move);

/* Copy one 0x100-byte block of the rank icon tiles from /window/rank.cg into
 * sprite texture memory at destOffset, and the icon palette from
 * /window/rank.cl into sprite palette slot palette. */
void LoadRankIconGraphics(s32 icon, s32 destOffset, s32 palette);

void AddSprite32x16(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3);

/* The records-table entry for index `index` in `group`: gRecordTable is
 * RECORD_GROUP_COUNT groups of RECORD_GROUP_STRIDE bytes, each a run of
 * RECORD_DEFINITION_SIZE-byte RecordDefinition records. */
s32 GetRecordDefinition(s32 group, s32 index);

/* The value the player has accumulated for record (group, index): the record
 * entry's id picks a counter in gRecordValues, offset by the group's block. */
u32 GetRecordValue(s32 group, s32 index);

/* The tier (0..3) a record's accumulated value has reached: 3 at its gold
   threshold, 2 at silver, 1 at bronze, and 0 below bronze. */
u16 GetRecordTier(s32 group,s32 index);

/* Sum the tier every listed record has reached across the three record groups. */
u16 GetEarnedRecordTierTotal(void);

/* Sums the player's record tiers over the three record groups: *earned receives
 * the tiers reached and *possible the three tiers every listed record can reach. */
void GetRecordTierTotals(u16 *earned, u16 *possible);

/* The rank (RECORD_RANK_COUNT possible ranks, 0 the best) reached by a player who
 * has earned `earnedTiers` record tiers: the first rank whose threshold those tiers
 * meet, from the best down; the worst rank when none is met. */
s8 GetRecordRank(u32 earnedTiers);

/* Text id naming record rank `rank` (0 = best), from gRecordRankTable. */
s32 GetRecordRankTextId(s32 rank);

/* Find the player's favourite record of group 1: each record's value times its
 * weight (at +0x18), the highest wins.  With byGroup clear it instead returns
 * the group (record +0x06, 0..2) whose records add up to the highest total.
 * -1 when no record of the group has a value yet. */
s32 GetFavouriteRecord(s32 byGroup);

/* Return the player's favourite record group (-1 when no record has a value,
 * else 0..2): GetFavouriteRecord with byGroup clear. */
s32 GetFavouriteRecordGroup(void);

/* The text id naming the player's favourite record group: -1 (no favourite) has its
 * own string, groups 0..2 the string their slot of the table holds. */
s32 GetFavouriteGroupTextId(s32 group);

/* Return the index of the player's favourite record (-1 when no record has a
 * value): GetFavouriteRecord with byGroup set. */
s32 GetFavouriteRecordIndex(void);

/* The text id naming the player's favourite record: -1 (no favourite) has its
 * own string, otherwise the text id held in the record's definition. */
s32 GetFavouriteRecordTextId(s32 recordIndex);

/* Run the map's first event-script list (script slot +0x00) with no arguments;
 * returns nonzero when a condition of the event matched.  Nothing yet says which
 * map event that slot is. */
s32 RunMapEventScriptSlot0(void);

/* Run the map's second event-script list (script slot +0x04) with no arguments;
 * returns nonzero when a condition of the event matched.  Nothing yet says which
 * map event that slot is. */
s32 func_ov000_0216a834(void);

/* Run the map's turn-start event (script slot MAP_EVENT_TURN_START) when a
 * player's turn begins; returns nonzero when a condition of the event matched. */
s32 RunTurnStartEvent(void);

/* Run the map's turn-intro event (script slot MAP_EVENT_TURN_INTRO, +0x0C) once
 * the player's turn-intro banner has played (TurnIntro3Step, MAP_STATE_TURN_INTRO3);
 * returns nonzero when a condition of the event matched. */
s32 RunTurnIntroEvent(void);

/* Run the map's unit-selected event for the unit a player just picked: its condition
 * list is evaluated with the unit (its action commands run when a condition holds).
 * Units outside the first group of unit records have no event. */
u8 RunUnitSelectedEvent(s32 unit);

/* Run the map's battle-start event (script slot MAP_EVENT_BATTLE) with the
 * previewed battle's attacker and defender; returns nonzero when a condition of
 * the event matched. */
s32 RunBattleEvent(s32 attacker, s32 defender);

/* Run the map's cursor-unit event (script slot 0x18) with the unit under the
 * battle cursor; returns nonzero when a condition of the event matched. */
s32 RunCursorUnitEvent(s32 unit);

/* Run the map's cursor-unit event (script slot MAP_EVENT_CURSOR_UNIT) with the
 * unit and an extra script value; returns nonzero when a condition matched. */
s32 RunCursorUnitEventWithValue(s32 unit, s32 value);

/* Run the map's unit-lifecycle event (script slot MAP_EVENT_UNIT) for a unit: the
 * event code selects the case (unit built, unit destroyed, a carried unit kind)
 * and the unit is the one it applies to. Returns nonzero when a condition matched. */
s32 RunUnitEvent(s32 eventCode, s32 unit);

/* Run the map's battle-end event (script slot MAP_EVENT_BATTLE_END, +0x20) once a
 * battle is over (EnterBattleEnd, main_020C8CBC); returns nonzero when a condition
 * of the event matched. */
s32 RunBattleEndEvent(void);

/* Run the map's ending event (script slot MAP_EVENT_ENDING, +0x24), the one the
 * final campaign map's ending sprite runs while the ending scene plays (state 7,
 * Ov004_RunEndingEvent); returns nonzero when a condition of the event matched. */
s32 RunEndingEvent(void);

/* Run the map's menu event (script slot MAP_EVENT_MAP_MENU, +0x28): the map-menu
 * action RunMapMenuEventCommand runs it after closing the menu, and IsMapEventConditionMet
 * tests the same list to decide whether that action is available; returns nonzero
 * when a condition of the event matched. */
s32 RunMapMenuEvent(void);

/* Run the map's unit-gone event (script slot MAP_EVENT_UNIT_GONE, +0x2C) once a
 * unit has left the map: UnitRemoveEffect_Trigger calls it after the explosion,
 * whether the unit was destroyed or only removed; returns nonzero when a
 * condition of the event matched. */
s32 RunUnitGoneEvent(void);

/* Run the map's cursor-idle event (script slot MAP_EVENT_CURSOR_IDLE) while the
 * battle cursor rests: evaluate the event's condition list, applying its effects
 * when `applyEffects` is set; returns nonzero when a condition matched. */
s32 RunCursorIdleEvent(s32 applyEffects);

