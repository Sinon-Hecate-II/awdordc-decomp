/* Split from main_020A28F4.c; original range 0x020A34F4–0x020A38F4. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "sound.h"


/* PLAYER_REC_SPRITE of a player record: the army id byte, then two small
 * bitfields that pick the army's sprite tables; bits 10-11 are the army variant. */
typedef struct { u32 armyId:8; u32 reserved:2; u32 armyVariant:2; } PlayerSpriteWord;

/* Defense bonus the CO zone of `commander` gives unit kind `kind`: only kinds
 * the commander's zone covers receive it. */
s32 GetCoZoneDefenseBonus(s32 kind, s32 commander, s32 powerActive);

/* Bonus the CO zone of `commander` gives unit kind `kind`'s movement: only kinds
 * the commander's zone covers receive it. */
s32 GetCoZoneMoveBonus(s32 kind, s32 commander, s32 powerActive);

/* Bonus the CO zone of `commander` gives unit kind `kind`'s maximum attack
 * range: only kinds the commander's zone covers and kinds that already attack
 * at range 2 or more receive it. */
s32 GetCoZoneRangeBonus(s32 kind, s32 commander, s32 powerActive);

/* Music track that replaces the map theme while the player's CO power is
 * active: armies 1..7 use the first CO-power theme, every other army the
 * second. */
s32 GetCoPowerMusicTrack(s32 player);

/* Battle music track for `player`: the CO-power theme while the player's army
 * variant is set, otherwise the track the map's player record overrides, otherwise
 * the army's default track. */
s32 GetPlayerMusicTrack(u8 player);

/* Start the battle music of `player`'s army: its track is looked up and, left in
 * r0, handed straight to ChangeMusicTrackWithFade (declared unprototyped, as the
 * original's call does). */
void PlayPlayerMusic(s32 player);

/* Add `points` to `player`'s CO power meter when the map enables CO powers and
 * the player is not using a fixed army variant. */
void AddCoPowerMeterPointsIfEnabled(s32 player, s32 points);

/* Meter points one star of a player's CO power meter is worth. */
s32 GetCoPowerMeterPointsPerStar(void);

/* Whether a player's CO power is charged: CO powers must be enabled for the map,
 * the player must not be using a set army variant, and the player's CO power
 * meter must have reached the CO power's star cost. */
u8 IsPlayerCoPowerReady(s32 player);

/* Sprite handler that refreshes the army display of the player recorded in this
 * view (PLAYER_UNIT_VIEW_PLAYER); duplicate of UpdatePlayerArmyDisplay. */
void UpdatePlayerArmyDisplay2(void *view);

/* Start a player's on-map unit view at its first unit: when the player's army
 * and sprite variant have a handler in the sprite-set table, reset the view's
 * slot and frame counters; otherwise the view has nothing to draw and its
 * sprite object is removed. */
void StartPlayerUnitView(void *view);

/* Advances a player's on-map unit display by one unit: walks that player's unit
 * slots, checks whether the unit may be shown for this army, positions and
 * animates the sprite (drawing it only when its cell is in the visible-cell
 * bitmap), then moves the view's slot and frame counters on. */
void UpdatePlayerUnitView(void *view);

/* Player-unit-view handler: refresh the on-map army display of the player the
 * view shows (PLAYER_UNIT_VIEW_PLAYER). */
void UpdatePlayerArmyDisplay(void *view);

/* Create the on-map army display panel of player `player` and record the player in
 * it so its step callback can refresh the display. */
void CreatePlayerArmyDisplay(s32 player);

/* Choose a different adverse weather, start its transition, and refresh the player's army. */
void ChangeToRandomAdverseWeather(s32 player);

/* Whether the unit record `unit` is of a kind other than unit-kind class 6.
 * The kind is the low six bits of the record's first byte; class 6 kinds are
 * exempt from the attack/damage bonuses and from scripted damage. */
u8 IsUnitKindNotClass6(u8 *unit);

/* Scripted action for a unit: grant it three experience levels at no cost (the
 * LevelUpUnit charge flag is 0, so no funds are deducted). */
void LevelUpUnitByThree(M2C_UNK unit);

/* Refill a unit's ammo and fuel up to their maxima at no cost (a scripted action
 * such as a supply drop or repair). */
void RestockUnit(s32 unit);

/* Intentionally empty scripted-action stub; nothing in this build calls it. */
void UnitScriptNoOp(void);

/* One of the CO's quote lines picked at random: army `armyId`'s entry of
 * ARMY_DATA_QUOTE_COUNT text ids at armydata+ARMY_DATA_QUOTE_TEXT_IDS. */
s32 GetRandomCoQuoteTextId(s32 armyId);

/* Let `player` pick a unit again: set its selection-enabled flag. */
void EnablePlayerSelection(s32 player);

/* Stop `player` from picking a unit: clear its selection-enabled flag. */
void DisablePlayerSelection(s32 player);

/* Whether player `player` may still pick a unit: the start of its turn enables
 * the flag while nothing is selected, and clearing its selection state disables it. */
u8 IsPlayerSelectionEnabled(s32 player);

/* Set the player's selected unit (0 clears it): drop the selection marker from the
 * player's previous unit and set it on `unit`, and store the unit's record id in
 * the player record. */
void SetPlayerSelectedUnit(s32 player, u8 *unit);

/* Update the owner's selected-unit ID when the selected unit is merged into another unit or cleared. */
void ReplacePlayerSelectedUnit(BattleMapUnitHead *selected, BattleMapUnitHead *replacement);

/* Whether player `player` has a selected unit: the player must have an army
 * (the sprite word's low byte is nonzero) and a selected-unit id. */
u8 HasPlayerSelectedUnit(s32 player);

/* Pointer to player `player`'s selected unit record, or NULL when the player has
 * no army yet (its sprite word is 0) or has nothing selected. */
u8 *GetPlayerSelectedUnit(s32 player);

/* Player `player`'s army variant (bits 10-11 of its sprite state), or 0 when the
 * player has no army at all: the sprite state's army-id byte is 0. */
s32 GetPlayerArmyVariantIfSet(s32 player);

/* Store player `player`'s army variant (bits 10..11 of its sprite state); the
 * variant doubles as the level of CO power the player's army is showing. */
void SetPlayerArmyVariant(s32 player,s32 variant);

/* Player `player`'s army variant: bits 10..11 of its sprite state, which double
 * as the level of the army's CO power being shown. */
s32 GetPlayerArmyVariant(s32 player);

/* Write the two auxiliary bits (8..9) of player `player`'s PLAYER_REC_SPRITE
 * word, keeping the army id, the army variant, the sprite set and the CO power
 * meter around them.  No reader names these bits; every caller clears them. */
void SetPlayerSpriteAuxBits(s32 player, u32 bits);

/* Store player `player`'s sprite set/variant (bits 12..13 of its sprite state),
 * which picks the variant its on-map unit views draw. */
void SetPlayerSpriteSet(s32 player, u32 spriteSet);

/* Player `player`'s sprite set (bits 12..13 of its PLAYER_REC_SPRITE word): which
 * variant its on-map unit views draw, as SetPlayerSpriteSet stores it. */
s32 GetPlayerSpriteSet(s32 player);

/* Wrapper used by ShowPlayerUnitView: create the on-map unit view for `player`,
 * forwarding it to CreatePlayerUnitView.  Its value passes straight through. */
void CreatePlayerUnitViewThunk(s32 player);

/* Put `player`'s CO animation back to idle by clearing its army variant (bits
 * 10-11 of the player's sprite state). */
void SetPlayerCoAnimationToIdle(s32 player);

#pragma opt_common_subs off
void AdvancePlayerSpriteState(s32 a);
#pragma opt_common_subs reset
/* Consume the player's dual CO power: take its dual-power meter cost back off
 * the player's CO power meter. */
void ConsumeDualCoPowerCost(s32 player) {
    s32 GetCoPowerMeterCost(s32, s32);
    s32 AddCoPowerMeterPoints(s32, s32);
    AddCoPowerMeterPoints(player, 0 - GetCoPowerMeterCost(player, CO_POWER_LEVEL_DUAL));
}

#pragma opt_common_subs off
/* A player's CO power meter points (bits 21..31 of PLAYER_REC_SPRITE), or 0 when
 * the player has no army: its army id, the sprite word's low byte, is 0. */
s32 GetCoPowerMeterPoints(s32 player) {
    extern s32 *gCurrentMap;
    s32 record = *gCurrentMap + MAP_PLAYER_STATES + MAP_PLAYER_STRIDE * player;
    s32 *spriteWord = (s32 *)(record + PLAYER_REC_SPRITE);
    if (((u32)(*spriteWord << 24) >> 24) == 0) return 0;
    return (u32)*spriteWord >> PLAYER_CO_METER_SHIFT;
}
#pragma opt_common_subs reset
/* Store a player's CO power meter points (bits 21..31 of its sprite state), clamped at zero. */
void SetCoPowerMeterPoints(s32 player,s32 points){
 extern s32 *gCurrentMap;
 s32 *record;
 if(points<0)points=0;
 record=(s32 *)(*gCurrentMap+MAP_PLAYER_STATES+MAP_PLAYER_STRIDE*player);
 M2C_FIELD(record,u32 *,PLAYER_REC_SPRITE)=(M2C_FIELD(record,u32 *,PLAYER_REC_SPRITE)&PLAYER_CO_METER_MASK)|((u32)points<<PLAYER_CO_METER_SHIFT);
}

/* Meter points needed for a player's CO power level: nothing at level 0,
 * otherwise the commander's star cost of that power from the per-commander CO
 * table (gArmyCoPowerCost is its +0x18 field, gArmyDualPowerCost the +0x1c
 * one), at ten meter points per star. */
s32 GetCoPowerMeterCost(s32 player, s32 level) {
    extern s32 *gCurrentMap;
    extern u8 gArmyCoPowerCost[], gArmyDualPowerCost[];
    s32 GetCoPowerMeterPointsPerStar(void);
    s32 cost;
    u32 commander;

    switch (level) {
    default:
    case 0:
        cost = 0;
        break;
    case 1:
        commander = (u32)(M2C_FIELD(*gCurrentMap + player * 0x8c, s32 *, MAP_PLAYER_STATES + PLAYER_REC_SPRITE) << 24) >> 24;
        cost = *(s32 *)(gArmyCoPowerCost + commander * ARMY_DATA_SIZE);
        break;
    case 2:
        commander = (u32)(M2C_FIELD((u8 *)*gCurrentMap + player * 0x8c, s32 *, MAP_PLAYER_STATES + PLAYER_REC_SPRITE) << 24) >> 24;
        cost = *(s32 *)(gArmyDualPowerCost + commander * ARMY_DATA_SIZE);
        break;
    }
    return cost * ((s32 (*)(s32))GetCoPowerMeterPointsPerStar)(player);
}

/* Reset the on-map army display of player `player`: zero layer 0's quad offsets
 * on the current sprite bank, copy the player's sprite set into the display's
 * variant, clear the per-turn bonuses of the active players and redraw the map
 * view. */
s32 RefreshPlayerArmyDisplay(s32 player) {
    extern s32 *gCur3DSpriteEngine;
    s32 GetPlayerSpriteSet(s32);
    void SetPlayerArmyVariant(s32, s32);
    void ResetPlayerTurnBonuses(void);
    void RefreshMapView(void);
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_QUAD_X) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_QUAD_Y) = 0;
    SetPlayerArmyVariant(player, GetPlayerSpriteSet(player));
    ResetPlayerTurnBonuses();
    RefreshMapView();
}

/* Add `points` to a player's CO power meter, clamped between zero and the
 * player's dual-power meter cost; a player with no commander (army id 0) has no
 * meter to charge and is returned unchanged. */
s32 AddCoPowerMeterPoints(s32 player, s32 points) {
  extern s32 *gCurrentMap;
  s32 GetCoPowerMeterPoints(s32);
  s32 GetCoPowerMeterCost(s32, s32);
  void SetCoPowerMeterPoints(s32, s32);
  s32 armyId = (s32)((u32)(M2C_FIELD(*gCurrentMap + player * MAP_PLAYER_STRIDE, s32 *, MAP_PLAYER_STATES + PLAYER_REC_SPRITE) << 24) >> 24);
  if (armyId == 0) {
    return player;
  }
  {
    s32 current = GetCoPowerMeterPoints(player);
    s32 max = GetCoPowerMeterCost(player, CO_POWER_LEVEL_DUAL);
    s32 meter = current + points;
    if (meter < 0) meter = 0;
    if (meter > max) meter = max;
    SetCoPowerMeterPoints(player, meter);
  }
}

/* Start handler of the player's army display panel sprite: look up the panel's
 * screen position for the player id at +0x6C and store it at +0x34/+0x38; hide
 * the sprite when the player has no panel to show. */
void StartPlayerArmyDisplay(void *panel) {
    s16 pos[2];
    s32 SelectAreaEffectTargetForMode(s16 *, s32, s32, s32);
    if (!SelectAreaEffectTargetForMode(pos, M2C_FIELD(panel, s16 *, 0x6C), 0, 1)) {
        GotoSpriteAnimationLabel(panel, 0);
        return;
    }
    M2C_FIELD(panel, s32 *, 0x34) = pos[0];
    M2C_FIELD(panel, s32 *, 0x38) = pos[1];
}

/* Draw handler of the player's army display panel: add its child tile marker at
 * the panel position saved at +0x34/+0x38, showing image tile 0x50. */
void CreateArmyPanelMarkerSprite(void *panel) {
    M2C_UNK CreateTileMarkerSprite(s32, s32, M2C_UNK, M2C_UNK, void *);
    CreateTileMarkerSprite(M2C_FIELD(panel, s32 *, 0x34), M2C_FIELD(panel, s32 *, 0x38), 2, 0x50, panel);
}

/* Update handler of the player's army display panel: refresh the army display for
 * the player id stored at +0x6C. */
void UpdatePlayerArmyDisplayPanel(void *panel) {
    RefreshPlayerArmyDisplay(M2C_FIELD(panel, s16 *, 0x6C));
}

/* Create the army display panel sprite of player `player` and record the player id
 * at +0x6C, where its start, draw and step handlers read it. */
void CreatePlayerArmyDisplayPanel(s16 player) {
    void *CreateSpriteObject(M2C_UNK *);
    extern M2C_UNK gPlayerArmyDisplayPanelClass;
    M2C_FIELD(CreateSpriteObject(&gPlayerArmyDisplayPanelClass), s16 *, 0x6C) = player;
}

/* Normalize a weather value for the weather transition sprite: the map-data
   marker MAP_WEATHER_UNSET is shown as rain, any other value passes through. */
s32 NormalizeWeather(s32 weather) {
    s32 normalized = weather;
    if (normalized == MAP_WEATHER_UNSET) {
        normalized = WEATHER_RAIN;
    }
    return normalized;
}

/* Apply a weather change to the map: store the change sprite's weather id in the
 * map, refresh team A's sight bitmap when the sprite asks for it, then let the
 * map-view controller re-apply the terrain for the new weather and tileset. */
void ApplyWeatherChange(void *sprite){
extern s32 *gCurrentMap;void (*cb)(u8,u8);
M2C_FIELD(*gCurrentMap,u8 *,MAP_WEATHER)=M2C_FIELD(sprite,s16 *,0x36);
if(M2C_FIELD(sprite,s16 *,0x38))FillTeamSightBitmap((u8)M2C_FIELD(*gCurrentMap,u16 *,MAP_TEAM_A_PLAYER));
cb=M2C_FIELD(gCurrentMap[1],void (**)(u8,u8),MAPVIEW_SET_TERRAIN);
if(!cb)return;
cb(M2C_FIELD(*gCurrentMap,u8 *,MAP_WEATHER),M2C_FIELD(*gCurrentMap,u8 *,MAP_TILESET));
}

/* Sprite handler of the weather transition sprite: plays the sound of the new
 * weather the sprite is switching the map to (its weather id at +0x36). */
void PlayWeatherChangeSound(void *sprite) {
    switch ((u32)M2C_FIELD(sprite, s16 *, 0x36)) {
    case WEATHER_CLEAR:     PlaySoundEffect(SOUND_WEATHER_CLEAR);     return;
    case WEATHER_RAIN:      PlaySoundEffect(SOUND_WEATHER_RAIN);      return;
    case WEATHER_SNOW:      PlaySoundEffect(SOUND_WEATHER_SNOW);      return;
    case WEATHER_SANDSTORM: PlaySoundEffect(SOUND_WEATHER_SANDSTORM); return;
    default: return;
    }
}

#pragma opt_instruction_scheduling off
/* Ticks down the current player's weather-change delay and reports whether the
 * weather may change now: the delay reached zero and no active player still has a
 * reset weather pending. */
s32 IsWeatherChangeDue(void) {
extern s32 *gCurrentMap; s32 IsPlayerActive(s32);
u8 *delay; s32 player,turnsLeft,i;
delay=(u8*)(*gCurrentMap+MAP_WEATHER_DELAY);
player=M2C_FIELD(*gCurrentMap,u16*,MAP_CURRENT_PLAYER)-1;
turnsLeft=delay[player];
if(turnsLeft>0){turnsLeft--;delay[player]=turnsLeft;}
if(turnsLeft>0)return 0;
for(i=1;i<MAX_PLAYERS;i++){if(IsPlayerActive(i)!=0){if(M2C_FIELD(*gCurrentMap+i,u8*,MAP_WEATHER_RESET)!=0)return 0;}}
return 1;
}
#pragma opt_instruction_scheduling reset
