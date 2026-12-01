/* Split from main_020A86F8.c; original range 0x020A86F8–0x020A8CF0. */
#include "common.h"
#include "battle_map.h"
#include "map_selection.h"

/* Six encoded localized text ids, one per army state; see sArmyStateMessageIds. */
typedef struct { s32 values[6]; } Table020a8b3c;
typedef struct { u32 value:8; u32 rest:24; } Bits020a8c10;
extern const Table020a8b3c sArmyStateMessageIds;

/* Damage `unit` deals against a target of `targetKind` with weapon `weaponIndex`
   (0 primary, 1 secondary), given the target's `targetFlags`: the unit's attack
   power (100 + its damage bonus) times the weapon's damage percent, over 100,
   never below 1.  Returns 0 when that weapon's damage percent is 0. */
s32 CalculateUnitDamage(u8 *unit, s32 targetKind, s32 weaponIndex, s32 targetFlags) {
 s32 GetUnitDamageBonus(void *, u8, u8);
 s32 GetWeaponDamagePercent(u32, s32, s32, s32);
 s32 Divide();
 s32 percent;
 u32 attackerKind;
 s32 damage;
 s32 attackPower;
 attackerKind = (u32)(unit[0] << 26) >> 26;
 attackPower = GetUnitDamageBonus(unit, unit[1], unit[2]) + 100;
 percent = GetWeaponDamagePercent(attackerKind, targetKind, weaponIndex, targetFlags);
 if (percent == 0) return 0;
 damage = Divide(attackPower * percent, 100);
 if (damage <= 1) damage = 1;
 return damage;
}

/* Attack power of `unit` in percent: the 100 base plus the unit's attack-power
 * bonus, which depends on its owner, stat block and the terrain at its tile. */
s32 GetUnitAttackPower(void *unit) {
    s32 GetUnitAttackPowerBonus(void *, u8, u8);
    return GetUnitAttackPowerBonus(unit, M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y)) + 100;
}

/* Attack bonus, in damage percent, that a unit gets from its campaign owner
 * group: groups 1, 2 and 3 are progressively stronger armies (+5, +10, +20),
 * every other group gets none. */
s32 GetOwnerGroupAttackBonus(u32 ownerGroup) {
 switch(ownerGroup) { case 1: return 5; case 2: return 10; case 3: return 20; default: return 0; }
}

/* Defense bonus, in damage percent, that a unit gets from its campaign owner
 * group: only the strongest army, group 3, defends better (+20); every other
 * group gets none. */
s32 GetOwnerGroupDefenseBonus(u32 ownerGroup) {
 switch(ownerGroup) { case 1: return 0; case 2: return 0; case 3: return 20; default: return 0; }
}

/* Attack bonus, in damage percent, that a unit gets from its owner group (the top
 * two bits of its kind byte, MAP_UNIT_OWNER_MASK). */
s32 GetUnitOwnerGroupAttackBonus(u8 *unit) {
    s32 GetOwnerGroupAttackBonus(u32);
    return GetOwnerGroupAttackBonus((u32) (*unit << 0x18) >> 0x1E);
}

/* Defense bonus the unit's campaign owner group grants: take the owner group from
 * the top two bits of the unit's kind byte (MAP_UNIT_KIND) and look up its bonus
 * (only the strongest army, group 3, defends better). */
void GetUnitOwnerGroupDefenseBonus(u8 *unit) {
    M2C_UNK GetOwnerGroupDefenseBonus(u32);
    GetOwnerGroupDefenseBonus((u32) (*unit << 0x18) >> 0x1E);
}

/* Attack bonus, in damage percent, that player `player` gets from the
 * attack-boosting properties it owns (5 percent each). */
s32 GetPlayerAttackPropertyBonus(s32 player) {
    extern s32 *gCurrentMap;
    return M2C_FIELD((player * MAP_PLAYER_STRIDE) + *gCurrentMap, u8 *, PLAYER_ATTACK_PROPERTIES_OFF) * 5;
}

/* Attack-property bonus, in damage percent, that player `player` gets from the
 * attack-boosting properties it owns (5 percent each).  A byte-identical copy of
 * GetPlayerAttackPropertyBonus, used by GetUnitAttackPowerBonus. */
s32 GetPlayerAttackPropertyBonusAlt(s32 player) {
    extern s32 *gCurrentMap;
    return M2C_FIELD((player * MAP_PLAYER_STRIDE) + *gCurrentMap, u8 *, PLAYER_ATTACK_PROPERTIES_OFF) * 5;
}

/* Per-player unit cost rate, in percent, added to the 100% base when the AI
 * values a unit.  Stubbed to 0 in this build. */
s32 GetPlayerCostRate(s32 player, s32 unused) {
    return 0;
}

/* The per-map data record (MAP_DATA_* fields) of map `mapId`; old-style
 * declaration so the callers that pass no argument keep the register they set. */
s32 *MapData_GetRecord(mapId) s32 mapId; {extern u8 gMapDataRecords[];return (s32 *)(MAP_DATA_RECORD_SIZE * mapId + (s32)gMapDataRecords);}

/* Text id naming the current map, the first field of its per-map data record. */
s32 MapData_GetNameTextId(void) {
    s32 *MapData_GetRecord();
    return M2C_FIELD(MapData_GetRecord(), s32 *, MAP_DATA_NAME_TEXT_ID);
}

/* The tileset index of map `mapId`: campaign maps have no entry in the per-map
 * data table and use tileset 0. */
u8 MapData_GetTileset(s32 mapId) {
    if ((mapId >= MAP_ID_CAMPAIGN_FIRST) && (mapId < MAP_ID_CAMPAIGN_END)) {
        return 0U;
    }
    return M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_TILESET);
}

/* The starting weather of the current map's data record, applied by
 * SetMapWeather when the battle starts. */
u8 MapData_GetStartWeather(void) {
    return M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_WEATHER);
}

/* Whether the current map forces fog of war on (MAP_DATA_RULE_FOG);
 * InitBattleMapConfig turns MAP_FOG on when it is set. */
s32 MapData_IsFogOfWar(void) {
    return M2C_FIELD(MapData_GetRecord(), u16 *, MAP_DATA_RULE_FLAGS) & MAP_DATA_RULE_FOG;
}

/* Whether the current map's rules turn COs off (MAP_DATA_RULE_NO_CO): the battle
 * then assigns no army to its players and blocks unit selection. */
s32 MapData_HasNoCoRule(void) {
    return M2C_FIELD(MapData_GetRecord(), u16 *, MAP_DATA_RULE_FLAGS) & MAP_DATA_RULE_NO_CO;
}

/* Whether the current map's rule disables its production sites
 * (MAP_DATA_RULE_NO_PRODUCTION); IsOwnedProductionSite then finds no usable
 * property to build from. */
s32 MapData_IsProductionDisabled(void) {
    return M2C_FIELD(MapData_GetRecord(), u16 *, MAP_DATA_RULE_FLAGS) & MAP_DATA_RULE_NO_PRODUCTION;
}

/* Whether the current map's rules turn off defeat by rout
 * (MAP_DATA_RULE_NO_ROUT): IsCurrentPlayerOutOfUnits then refuses to report the
 * player as out of units. */
s32 MapData_HasNoRoutRule(void) {
    return M2C_FIELD(MapData_GetRecord(), u16 *, MAP_DATA_RULE_FLAGS) & MAP_DATA_RULE_NO_ROUT;
}

/* Whether the current map may be picked by the random map selection: rule bit 4
 * marks the maps RandomSelectableMapId draws from. */
s32 MapData_IsRandomSelectable(void) {
    return M2C_FIELD(MapData_GetRecord(), u16 *, MAP_DATA_RULE_FLAGS) & MAP_DATA_RULE_RANDOM_PICK;
}

/* The current map's AI category (MAP_DATA_AI_CATEGORY): SetupAiUnitParameters
 * uses it, with the player's army, to pick the AI's unit-set template. */
u8 GetMapAiCategory(void) {
    return M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_AI_CATEGORY);
}

/* Number of armies the current map is set up for (MAP_DATA_PLAYER_COUNT). */
u8 MapData_GetPlayerCount(void) {
    return M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_PLAYER_COUNT);
}

/* The map-data category of map `mapId`: every custom map id belongs to the
 * custom category; otherwise the map record's own category byte is used. */
u8 MapData_GetCategory(s32 mapId) {
    if ((mapId >= MAP_CUSTOM_FIRST) && (mapId < MAP_CUSTOM_LINK_END)) {
        return MAP_DATA_CATEGORY_CUSTOM;
    }
    return M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_CATEGORY);
}

/* Turn limit of map `mapId`, 0 when the map has none (MAP_DATA_TURN_LIMIT). */
u8 MapData_GetTurnLimit(u16 mapId) {
    return M2C_FIELD(MapData_GetRecord(mapId), u8 *, MAP_DATA_TURN_LIMIT);
}

/* Return the battle setting stored in the current map's data record. */
u8 MapData_GetBattleSetting(void) {
    return M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_BATTLE_SETTING);
}

/* The map-specific value of the current map (MAPCONFIG_VALUE): the map data
 * record's value byte in its 0xE10-unit scale, truncated to the 16-bit field. */
u16 MapData_GetMapValue(void) {
    return (u16) (M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_MAP_VALUE) * MAP_DATA_MAP_VALUE_UNIT);
}

/* The map's low value bound, in MAP_DATA_VALUE_LIMIT_UNITs. */
u16 MapData_GetValueLimitLow(void) {
    return (u16) (M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_VALUE_LIMIT_LOW) * MAP_DATA_VALUE_LIMIT_UNIT);
}

/* The highest value the current map's value may reach (MAPCONFIG_VALUE): the
 * map data record's high-bound byte in its 100-unit scale, truncated to 16 bits. */
u16 MapData_GetValueLimitHigh(void) {
    return (u16) (M2C_FIELD(MapData_GetRecord(), u8 *, MAP_DATA_VALUE_LIMIT_HIGH) * MAP_DATA_VALUE_LIMIT_UNIT);
}

/* The property limit of map `mapId` (MAP_DATA_PROPERTY_LIMIT): how many properties
 * a player must own to win, 0 when the rule is off.  InitBattleMapConfig copies it
 * into gMapConfig's MAPCONFIG_PROPERTY_LIMIT. */
u8 MapData_GetPropertyLimit(s32 mapId) {
    return M2C_FIELD(MapData_GetRecord(mapId), u8 *, MAP_DATA_PROPERTY_LIMIT);
}

/* The per-player flags byte of the map data record of `mapId` for player slot
 * `player` (1-based). */
u8 GetMapPlayerFlags(s32 mapId, s32 player) {
    u8 *record = (u8 *) MapData_GetRecord(mapId);
    return M2C_FIELD(record + (player - 1), u8 *, MAP_DATA_PLAYER_FLAGS);
}

/* The CO id the map data record of `mapId` assigns to player slot `player`
 * (1-based): 0 means a random CO, 15 leaves the map's default in place. */
u8 GetMapPlayerCoId(s32 mapId, s32 player) {
    u8 *record = (u8 *) MapData_GetRecord(mapId);
    return M2C_FIELD(record + (player - 1), u8 *, MAP_DATA_PLAYER_CO_ID);
}

/* The player id the map data record of `mapId` assigns to player slot `player`
 * (1-based), used to set each slot's player in the battle. */
u8 GetMapPlayerId(s32 mapId, s32 player) {
    u8 *record = (u8 *) MapData_GetRecord(mapId);
    return M2C_FIELD(record + (player - 1), u8 *, MAP_DATA_PLAYER_ID);
}

/* The army (nation) id the map data record of `mapId` assigns to player slot `player`
 * (1-based); ARM_* ids. */
u8 GetMapPlayerArmyId(s32 mapId, s32 player) {
    u8 *record = (u8 *) MapData_GetRecord(mapId);
    return M2C_FIELD(record + (player - 1), u8 *, MAP_DATA_PLAYER_ARMY);
}

/* Display number of map `mapId`, printed before the map's name in menus
 * (MAP_DATA_MAP_NUMBER). */
u8 MapData_GetDisplayNumber(u16 mapId) {
    return M2C_FIELD(MapData_GetRecord(mapId), u8 *, MAP_DATA_MAP_NUMBER);
}

/* The map-selection grid position of the map `mapId`: its row in the high byte
 * and its column in the low byte. */
s32 MapData_GetGridPosition(s32 mapId){u8 *p=(u8*)MapData_GetRecord(mapId);return (p[MAP_DATA_GRID_Y]<<8)|p[MAP_DATA_GRID_X];}

/* The id of the map that clearing `mapId` unlocks for follow-up slot `index`
 * (0..3); 0 when that slot has no follow-up map. */
u16 GetMapFollowupMapId(s32 mapId,s32 index){u16 *p=(u16*)MapData_GetRecord(mapId);return M2C_FIELD(p+index,u16 *,MAP_DATA_FOLLOWUP_MAPS);}

/* Music track that the map data of `mapId` assigns to player slot `player`
 * (1-based), 0 when the map leaves the army's track in place. */
s32 MapData_GetPlayerTrack(s32 mapId, s32 player) {
    s32 *record = MapData_GetRecord(mapId);

    return M2C_FIELD(record + (player - 1), s32 *, MAP_DATA_PLAYER_MUSIC);
}

/* The per-player state byte of the map data record of `mapId` for player slot
 * `player` (1-based), used to set up the campaign unit icons. */
u8 GetMapPlayerState(s32 mapId, s32 player) {
    u8 *record = (u8 *) MapData_GetRecord(mapId);
    return M2C_FIELD(record + (player - 1), u8 *, MAP_DATA_PLAYER_STATE);
}

/* Return the text id for the win rule configured in the current map's data record. */
s32 MapData_GetWinRuleTextId(void) {
    return M2C_FIELD(MapData_GetRecord(), s32 *, MAP_DATA_WIN_RULE_TEXT_ID);
}

/* The event-script block of the current map's data record (MAP_DATA_EVENT_SCRIPT);
 * GetMapEventScript falls back to this for maps with an event script. */
s32 MapData_GetEventScript(void) {
    return M2C_FIELD(MapData_GetRecord(), s32 *, MAP_DATA_EVENT_SCRIPT);
}

/* Return the filename of the map's .map data file. */
s32 MapData_GetFilename(void) {
    return M2C_FIELD(MapData_GetRecord(), s32 *, MAP_DATA_MAP_FILENAME);
}

/* Returns the filename of the current map's unit-disposition data. */
s32 MapData_GetDispositionFile(void) {
    return M2C_FIELD(MapData_GetRecord(), s32 *, MAP_DATA_DISPOSITION_FILE);
}

/* Return the localized label of army state `armyState` (an index into the six
 * army-state message ids). */
s32 GetArmyStateLabel(s32 armyState) {
    s32 GetLocalizedText(s32);
    Table020a8b3c t = sArmyStateMessageIds;
    return GetLocalizedText(t.values[armyState]);
}

/* The encoded "/" glyph drawn between the two numbers of a stat pair (the
 * current/max fuel and ammo in list rows). */
M2C_UNK *GetValueSeparatorText(void) {
    extern M2C_UNK gValueSeparatorText;
    return &gValueSeparatorText;
}

/* Text glyphs drawn on the unit panel in place of an ammo count for units with
 * infinite ammo. */
M2C_UNK *GetInfiniteAmmoText(void) {
    extern M2C_UNK gInfiniteAmmoText;
    return &gInfiniteAmmoText;
}

/* Two-glyph marker drawn beside a unit in the status list when the relation
 * scan (func_ov000_0216f1b4) sorts it into kind 2 or 6. */
M2C_UNK *GetUnitRelationMarkers2(void) {
    extern M2C_UNK gUnitRelationMarkers2;
    return &gUnitRelationMarkers2;
}

/* Base address of a two-glyph status marker drawn on a unit-list row just
 * before the unit-kind tile (picked alongside its siblings by
 * func_ov000_0216f1b4). */
M2C_UNK *GetUnitListStatusGlyph(void) {
    extern M2C_UNK gUnitListStatusGlyph;
    return &gUnitListStatusGlyph;
}

/* Four-glyph marker drawn beside a unit in the status list when the relation
 * scan (func_ov000_0216f1b4) sorts it into kind 4. */
M2C_UNK *GetUnitRelationMarkers4(void) {
    extern M2C_UNK gUnitRelationMarkers4;
    return &gUnitRelationMarkers4;
}

/* Four-glyph marker drawn beside a unit in the status list when the relation
 * scan (func_ov000_0216f1b4) sorts it into kind 3. */
M2C_UNK *GetUnitRelationMarkers3(void) {
    extern M2C_UNK gUnitRelationMarkers3;
    return &gUnitRelationMarkers3;
}

/* The encoded placeholder drawn in the situation screen's stat columns in place
 * of a defeated player's numbers. */
M2C_UNK *GetDefeatedStatText(void) {
    extern M2C_UNK gDefeatedStatText;
    return &gDefeatedStatText;
}

/* The encoded placeholder drawn in the situation screen's stat columns in place
 * of a value concealed from the local player (enemy, under fog). */
M2C_UNK *GetHiddenStatText(void) {
    extern M2C_UNK gHiddenStatText;
    return &gHiddenStatText;
}

/* Give player `player` the army (CO) id `armyId` in the live map record: write
 * the low byte of its PLAYER_REC_SPRITE word, keeping the rest of the word (the
 * sprite table selectors and the CO power meter). */
void SetPlayerRecordArmyId(s32 player, s32 armyId) {
    extern s32 *gCurrentMap;
    u8 *record = (u8 *)(*gCurrentMap + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE);

    M2C_FIELD(record, u32 *, PLAYER_REC_SPRITE) =
        (M2C_FIELD(record, u32 *, PLAYER_REC_SPRITE) & ~0xFF) | (armyId & 0xFF);
}

/* Army (CO) id of player `player` in the live map: the low byte of its player
 * record's PLAYER_REC_SPRITE word. */
u32 GetPlayerRecordArmyId(s32 player) {
    extern s32 *gCurrentMap;

    return M2C_FIELD(*gCurrentMap + player * MAP_PLAYER_STRIDE,
                     Bits020a8c10 *, MAP_PLAYER_STATES + PLAYER_REC_SPRITE).value;
}

/* Whether `value` lies within the inclusive range `min`..`max`. */
u8 IsIndexInRange(s32 value, s32 min, s32 max) {
    s32 result;

    if ((min <= value) && (value <= max)) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Whether a box at (x, y) of size width x height overlaps the 256x192 screen,
 * so a text glyph that hangs off an edge is still drawn. */
s32 IsBoxOnScreen(s32 x, s32 y, s32 width, s32 height) {
    if (((s32) (x + width) < 0) || (x > SCREEN_WIDTH)) {
        return 0;
    }
    if (((s32) (y + height) < 0) || (y > SCREEN_HEIGHT)) {
        return 0;
    }
    return 1;
}

/* Whether the point (x, y) lies inside the rectangle at (left, top) with the
 * given width and height, its right and bottom edges included. */
s32 IsPointInRect(s32 x, s32 y, s32 left, s32 top, s16 width, s16 height) {
    if (x < left || left + width < x) return 0;
    if (y < top || top + height < y) return 0;
    return 1;
}

/* Largest power-of-two texel chunk (8..256) that fits within `extent`: scaled
 * quads are drawn in chunks no larger than 256 texels, halving down to 8; an
 * extent under the minimum chunk size is returned unchanged. */
u32 GetTileChunkSize(u32 extent) {
    u32 chunkSize;

    chunkSize = 0x100;
loop:
    if (extent >= chunkSize) {
        return chunkSize;
    }
    chunkSize = (u32) (chunkSize << 0xF) >> 0x10;
    if (chunkSize < 8U) {
        return extent;
    }
    goto loop;
}

/* Multiply `value` by an 8.8 fixed-point scale (256 = unchanged), truncating
 * the fractional part. */
s32 ScaleFixed8(s32 value, s32 scale) {
    return (s32) (value * scale) >> 8;
}

void func_020a8cf0(s32 arg0,s32 arg1,s32 arg2,s32 arg3,u16 arg4,s32 arg5,u16 arg6,u16 arg7,u16 arg8,volatile u16 arg9);

/* Left margin that centres a copy of a `width`-wide span scaled by `scale`
 * (8.8 fixed point, 256 = unchanged): (width - width*scale/256) / 2. */
s32 GetCenteredMargin(s32 width, s32 scale);

/* Draw a solid-colour quad centred on (centerX, centerY) at depth z: the base
 * width and height are scaled by scaleX and scaleY (8.8 fixed point, 256 =
 * unchanged), then by widthScale and heightScale (256 = unchanged), which grow
 * the quad from its top-left corner. */
void DrawSolidQuadScaled(s32 centerX,s32 centerY,s32 z,s32 width,s32 height,s32 color,s32 scaleX,s32 scaleY,s32 widthScale,s32 heightScale);

/* Whether `mapId` is one of the local player's own campaign maps: campaign map
   ids are split into 50-map blocks by player slot, and this is the block
   belonging to the local player. */
u8 IsCampaignMapForLocalPlayer(s32 mapId);

/* Campaign map ids are split into MAP_ID_CAMPAIGN_PER_PLAYER-map blocks owned by
 * the player slots.  Map `mapId`, when it is one of the local player's own
 * campaign maps, back to its id in the base block; return 0xFFFF otherwise. */
u16 GetCampaignMapBaseId(s32 mapId);

/* Advance a tween's frame counter by its per-update step: the linear and eased
 * curves stop once the counter reaches the duration, the constant curve keeps
 * counting, and a tween marked done is left alone. */
void UpdateSpriteAnimation(void *arg0);

/* Evaluate a sprite tween at its current time: mode selects the curve, base and
 * amplitude shape the value between from and to over duration. */
s16 GetSpriteAnimValue(void *arg0);

/* Starts a tween: sets its per-frame step so it advances 0x10000 over `frames`
 * frames, then moves its current value back to its start value. */
void SpriteTween_Start(void *tween, u16 frames);

/* Advance an animation player by one frame: when the frame counter reaches the
 * current segment's end frame, set up the next segment and move to the following
 * frame-table entry (a -1 mode there marks the table ended); otherwise step the
 * player's tween. */
void StepAnimationFrames(void *arg0);

/* Configures an animation player's tween from the frame entry playing now: copies
 * the entry's mode into the tween, sets the tween's duration and its from/to
 * values, and restarts it (mode 0 derives the per-frame step from the entry's
 * frame count, mode 2 forces a zero-length segment). */
void SpriteAnim_SetupFrame(void *anim);

/* Writes a number into a text sprite as decimal digit glyphs: clamps it to
 * +/-999999, stores the clamped value, works out how many digits it needs, then
 * fills TEXT_SPRITE_DIGITS least-significant first and records the count in
 * TEXT_SPRITE_COUNT.  A zero just leaves the digits cleared. */
void SetTextSpriteValue(void *sprite,s32 number);

/* X screen coordinate of glyph `index` of a text sprite; glyph 0 is the
 * rightmost one (the digits are stored least significant first).  The top three
 * bits of the sprite's +0x20 flags byte pick the layout: 0 = left aligned at
 * TEXT_SPRITE_ANCHOR_X, 1 = centred on it, 2 = right aligned; each glyph advances
 * +0x17 pixels and the run's width is at +0x14. */
s16 GetTextSpriteGlyphX(void *sprite, s32 index);

/* Set a number sprite's glyph metrics for a font size: sizes 0..2 use 8x8
 * glyphs, sizes 3..5 16x16 glyphs; other sizes leave the sprite unchanged. */
void SetTextSpriteFont(void *sprite,u32 font);

