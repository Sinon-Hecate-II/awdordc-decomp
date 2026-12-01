/* Split from main_020A86F8.c; original range 0x020A8E28–0x020A94FC. */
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
s32 CalculateUnitDamage(u8 *unit, s32 targetKind, s32 weaponIndex, s32 targetFlags);

/* Attack power of `unit` in percent: the 100 base plus the unit's attack-power
 * bonus, which depends on its owner, stat block and the terrain at its tile. */
s32 GetUnitAttackPower(void *unit);

/* Attack bonus, in damage percent, that a unit gets from its campaign owner
 * group: groups 1, 2 and 3 are progressively stronger armies (+5, +10, +20),
 * every other group gets none. */
s32 GetOwnerGroupAttackBonus(u32 ownerGroup);

/* Defense bonus, in damage percent, that a unit gets from its campaign owner
 * group: only the strongest army, group 3, defends better (+20); every other
 * group gets none. */
s32 GetOwnerGroupDefenseBonus(u32 ownerGroup);

/* Attack bonus, in damage percent, that a unit gets from its owner group (the top
 * two bits of its kind byte, MAP_UNIT_OWNER_MASK). */
s32 GetUnitOwnerGroupAttackBonus(u8 *unit);

/* Defense bonus the unit's campaign owner group grants: take the owner group from
 * the top two bits of the unit's kind byte (MAP_UNIT_KIND) and look up its bonus
 * (only the strongest army, group 3, defends better). */
void GetUnitOwnerGroupDefenseBonus(u8 *unit);

/* Attack bonus, in damage percent, that player `player` gets from the
 * attack-boosting properties it owns (5 percent each). */
s32 GetPlayerAttackPropertyBonus(s32 player);

/* Attack-property bonus, in damage percent, that player `player` gets from the
 * attack-boosting properties it owns (5 percent each).  A byte-identical copy of
 * GetPlayerAttackPropertyBonus, used by GetUnitAttackPowerBonus. */
s32 GetPlayerAttackPropertyBonusAlt(s32 player);

/* Per-player unit cost rate, in percent, added to the 100% base when the AI
 * values a unit.  Stubbed to 0 in this build. */
s32 GetPlayerCostRate(s32 player, s32 unused);

/* The per-map data record (MAP_DATA_* fields) of map `mapId`; old-style
 * declaration so the callers that pass no argument keep the register they set. */
s32 *MapData_GetRecord();

/* Text id naming the current map, the first field of its per-map data record. */
s32 MapData_GetNameTextId(void);

/* The tileset index of map `mapId`: campaign maps have no entry in the per-map
 * data table and use tileset 0. */
u8 MapData_GetTileset(s32 mapId);

/* The starting weather of the current map's data record, applied by
 * SetMapWeather when the battle starts. */
u8 MapData_GetStartWeather(void);

/* Whether the current map forces fog of war on (MAP_DATA_RULE_FOG);
 * InitBattleMapConfig turns MAP_FOG on when it is set. */
s32 MapData_IsFogOfWar(void);

/* Whether the current map's rules turn COs off (MAP_DATA_RULE_NO_CO): the battle
 * then assigns no army to its players and blocks unit selection. */
s32 MapData_HasNoCoRule(void);

/* Whether the current map's rule disables its production sites
 * (MAP_DATA_RULE_NO_PRODUCTION); IsOwnedProductionSite then finds no usable
 * property to build from. */
s32 MapData_IsProductionDisabled(void);

/* Whether the current map's rules turn off defeat by rout
 * (MAP_DATA_RULE_NO_ROUT): IsCurrentPlayerOutOfUnits then refuses to report the
 * player as out of units. */
s32 MapData_HasNoRoutRule(void);

/* Whether the current map may be picked by the random map selection: rule bit 4
 * marks the maps RandomSelectableMapId draws from. */
s32 MapData_IsRandomSelectable(void);

/* The current map's AI category (MAP_DATA_AI_CATEGORY): SetupAiUnitParameters
 * uses it, with the player's army, to pick the AI's unit-set template. */
u8 GetMapAiCategory(void);

/* Number of armies the current map is set up for (MAP_DATA_PLAYER_COUNT). */
u8 MapData_GetPlayerCount(void);

/* The map-data category of map `mapId`: every custom map id belongs to the
 * custom category; otherwise the map record's own category byte is used. */
u8 MapData_GetCategory(s32 mapId);

/* Turn limit of map `mapId`, 0 when the map has none (MAP_DATA_TURN_LIMIT). */
u8 MapData_GetTurnLimit(u16 mapId);

/* Return the battle setting stored in the current map's data record. */
u8 MapData_GetBattleSetting(void);

/* The map-specific value of the current map (MAPCONFIG_VALUE): the map data
 * record's value byte in its 0xE10-unit scale, truncated to the 16-bit field. */
u16 MapData_GetMapValue(void);

/* The map's low value bound, in MAP_DATA_VALUE_LIMIT_UNITs. */
u16 MapData_GetValueLimitLow(void);

/* The highest value the current map's value may reach (MAPCONFIG_VALUE): the
 * map data record's high-bound byte in its 100-unit scale, truncated to 16 bits. */
u16 MapData_GetValueLimitHigh(void);

/* The property limit of map `mapId` (MAP_DATA_PROPERTY_LIMIT): how many properties
 * a player must own to win, 0 when the rule is off.  InitBattleMapConfig copies it
 * into gMapConfig's MAPCONFIG_PROPERTY_LIMIT. */
u8 MapData_GetPropertyLimit(s32 mapId);

/* The per-player flags byte of the map data record of `mapId` for player slot
 * `player` (1-based). */
u8 GetMapPlayerFlags(s32 mapId, s32 player);

/* The CO id the map data record of `mapId` assigns to player slot `player`
 * (1-based): 0 means a random CO, 15 leaves the map's default in place. */
u8 GetMapPlayerCoId(s32 mapId, s32 player);

/* The player id the map data record of `mapId` assigns to player slot `player`
 * (1-based), used to set each slot's player in the battle. */
u8 GetMapPlayerId(s32 mapId, s32 player);

/* The army (nation) id the map data record of `mapId` assigns to player slot `player`
 * (1-based); ARM_* ids. */
u8 GetMapPlayerArmyId(s32 mapId, s32 player);

/* Display number of map `mapId`, printed before the map's name in menus
 * (MAP_DATA_MAP_NUMBER). */
u8 MapData_GetDisplayNumber(u16 mapId);

/* The map-selection grid position of the map `mapId`: its row in the high byte
 * and its column in the low byte. */
s32 MapData_GetGridPosition(s32 mapId);

/* The id of the map that clearing `mapId` unlocks for follow-up slot `index`
 * (0..3); 0 when that slot has no follow-up map. */
u16 GetMapFollowupMapId(s32 mapId,s32 index);

/* Music track that the map data of `mapId` assigns to player slot `player`
 * (1-based), 0 when the map leaves the army's track in place. */
s32 MapData_GetPlayerTrack(s32 mapId, s32 player);

/* The per-player state byte of the map data record of `mapId` for player slot
 * `player` (1-based), used to set up the campaign unit icons. */
u8 GetMapPlayerState(s32 mapId, s32 player);

/* Return the text id for the win rule configured in the current map's data record. */
s32 MapData_GetWinRuleTextId(void);

/* The event-script block of the current map's data record (MAP_DATA_EVENT_SCRIPT);
 * GetMapEventScript falls back to this for maps with an event script. */
s32 MapData_GetEventScript(void);

/* Return the filename of the map's .map data file. */
s32 MapData_GetFilename(void);

/* Returns the filename of the current map's unit-disposition data. */
s32 MapData_GetDispositionFile(void);

/* Return the localized label of army state `armyState` (an index into the six
 * army-state message ids). */
s32 GetArmyStateLabel(s32 armyState);

/* The encoded "/" glyph drawn between the two numbers of a stat pair (the
 * current/max fuel and ammo in list rows). */
M2C_UNK *GetValueSeparatorText(void);

/* Text glyphs drawn on the unit panel in place of an ammo count for units with
 * infinite ammo. */
M2C_UNK *GetInfiniteAmmoText(void);

/* Two-glyph marker drawn beside a unit in the status list when the relation
 * scan (func_ov000_0216f1b4) sorts it into kind 2 or 6. */
M2C_UNK *GetUnitRelationMarkers2(void);

/* Base address of a two-glyph status marker drawn on a unit-list row just
 * before the unit-kind tile (picked alongside its siblings by
 * func_ov000_0216f1b4). */
M2C_UNK *GetUnitListStatusGlyph(void);

/* Four-glyph marker drawn beside a unit in the status list when the relation
 * scan (func_ov000_0216f1b4) sorts it into kind 4. */
M2C_UNK *GetUnitRelationMarkers4(void);

/* Four-glyph marker drawn beside a unit in the status list when the relation
 * scan (func_ov000_0216f1b4) sorts it into kind 3. */
M2C_UNK *GetUnitRelationMarkers3(void);

/* The encoded placeholder drawn in the situation screen's stat columns in place
 * of a defeated player's numbers. */
M2C_UNK *GetDefeatedStatText(void);

/* The encoded placeholder drawn in the situation screen's stat columns in place
 * of a value concealed from the local player (enemy, under fog). */
M2C_UNK *GetHiddenStatText(void);

/* Give player `player` the army (CO) id `armyId` in the live map record: write
 * the low byte of its PLAYER_REC_SPRITE word, keeping the rest of the word (the
 * sprite table selectors and the CO power meter). */
void SetPlayerRecordArmyId(s32 player, s32 armyId);

/* Army (CO) id of player `player` in the live map: the low byte of its player
 * record's PLAYER_REC_SPRITE word. */
u32 GetPlayerRecordArmyId(s32 player);

/* Whether `value` lies within the inclusive range `min`..`max`. */
u8 IsIndexInRange(s32 value, s32 min, s32 max);

/* Whether a box at (x, y) of size width x height overlaps the 256x192 screen,
 * so a text glyph that hangs off an edge is still drawn. */
s32 IsBoxOnScreen(s32 x, s32 y, s32 width, s32 height);

/* Whether the point (x, y) lies inside the rectangle at (left, top) with the
 * given width and height, its right and bottom edges included. */
s32 IsPointInRect(s32 x, s32 y, s32 left, s32 top, s16 width, s16 height);

/* Largest power-of-two texel chunk (8..256) that fits within `extent`: scaled
 * quads are drawn in chunks no larger than 256 texels, halving down to 8; an
 * extent under the minimum chunk size is returned unchanged. */
u32 GetTileChunkSize(u32 extent);

/* Multiply `value` by an 8.8 fixed-point scale (256 = unchanged), truncating
 * the fractional part. */
s32 ScaleFixed8(s32 value, s32 scale);

void func_020a8cf0(s32 arg0,s32 arg1,s32 arg2,s32 arg3,u16 arg4,s32 arg5,u16 arg6,u16 arg7,u16 arg8,volatile u16 arg9);

/* Left margin that centres a copy of a `width`-wide span scaled by `scale`
 * (8.8 fixed point, 256 = unchanged): (width - width*scale/256) / 2. */
s32 GetCenteredMargin(s32 width, s32 scale) {
    return (s32) ((width - ((s32) (width * scale) >> 8)) << 0xF) >> 0x10;
}

/* Draw a solid-colour quad centred on (centerX, centerY) at depth z: the base
 * width and height are scaled by scaleX and scaleY (8.8 fixed point, 256 =
 * unchanged), then by widthScale and heightScale (256 = unchanged), which grow
 * the quad from its top-left corner. */
void DrawSolidQuadScaled(s32 centerX,s32 centerY,s32 z,s32 width,s32 height,s32 color,s32 scaleX,s32 scaleY,s32 widthScale,s32 heightScale){
void ResetGxTextureParams();void DrawSolidQuad(s32,s32,s32,s32,s32,u16);s32 px,py,x,y;
px=centerX-(ScaleFixed8(width,scaleX)>>1);py=centerY-(ScaleFixed8(height,scaleY)>>1);x=ScaleFixed8(width,scaleX);y=ScaleFixed8(height,scaleY);
if(widthScale!=256)x=ScaleFixed8(x,widthScale);
if(heightScale!=256)y=ScaleFixed8(y,heightScale);
ResetGxTextureParams();DrawSolidQuad(px,py,z,x,y,(u16)color);}

/* Whether `mapId` is one of the local player's own campaign maps: campaign map
   ids are split into 50-map blocks by player slot, and this is the block
   belonging to the local player. */
u8 IsCampaignMapForLocalPlayer(s32 mapId) {
    s32 GetLocalPlayerIdForOverlay();
    s32 Divide();
    s32 localPlayerId;
    u8 owned;
    if (IsIndexInRange((s16)mapId, MAP_ID_CAMPAIGN_FIRST, MAP_ID_CAMPAIGN_END) == 0) return 0;
    localPlayerId = GetLocalPlayerIdForOverlay();
    if (localPlayerId == (u8)Divide(mapId - MAP_ID_CAMPAIGN_FIRST, MAP_ID_CAMPAIGN_PER_PLAYER)) owned = 1;
    else owned = 0;
    return owned;
}

/* Campaign map ids are split into MAP_ID_CAMPAIGN_PER_PLAYER-map blocks owned by
 * the player slots.  Map `mapId`, when it is one of the local player's own
 * campaign maps, back to its id in the base block; return 0xFFFF otherwise. */
u16 GetCampaignMapBaseId(s32 mapId) {
    M2C_UNK IsLinkSessionActive();
    s32 GetLocalPlayerIdForOverlay();
    u8 IsCampaignMapForLocalPlayer(s32);
    IsLinkSessionActive();
    if (IsCampaignMapForLocalPlayer(mapId) == 0) {
        return 0xFFFFU;
    }
    return (u16) (mapId - (GetLocalPlayerIdForOverlay() * MAP_ID_CAMPAIGN_PER_PLAYER));
}

/* Advance a tween's frame counter by its per-update step: the linear and eased
 * curves stop once the counter reaches the duration, the constant curve keeps
 * counting, and a tween marked done is left alone. */
void UpdateSpriteAnimation(void *arg0) {
    SpriteTween *tween = arg0;
    s16 limit;
    if (tween->done) return;
    switch (tween->mode) {
    case SPRITE_TWEEN_LINEAR:
    case SPRITE_TWEEN_EASE_IN:
    case SPRITE_TWEEN_EASE_OUT:
        tween->current += tween->step;
        limit = tween->duration;
        if (tween->current > limit) tween->current = limit;
        return;
    case SPRITE_TWEEN_SINE:
        tween->current += tween->step;
        return;
    case SPRITE_TWEEN_CONSTANT:
        return;
    }
}

/* Evaluate a sprite tween at its current time: mode selects the curve, base and
 * amplitude shape the value between from and to over duration. */
s16 GetSpriteAnimValue(void *arg0) {
    s32 Divide();
    extern s16 gSinCosTable[];
    s16 duration;
    s16 duration2;
    s16 value;
    s32 remaining;
    u16 current;
    u8 mode;

    mode = ((SpriteTween *)arg0)->mode;
    switch (mode) {
    case SPRITE_TWEEN_LINEAR:
        if (((SpriteTween *)arg0)->duration == 0) {
            value = ((SpriteTween *)arg0)->base + (((SpriteTween *)arg0)->to * ((SpriteTween *)arg0)->amplitude);
        } else {
            value = (((SpriteTween *)arg0)->amplitude * Divide(((SpriteTween *)arg0)->current * (((SpriteTween *)arg0)->to - ((SpriteTween *)arg0)->from), ((SpriteTween *)arg0)->duration)) + (((SpriteTween *)arg0)->base + ((SpriteTween *)arg0)->from);
        }
        return value;
    case SPRITE_TWEEN_EASE_IN:
        duration = ((SpriteTween *)arg0)->duration;
        if (duration == 0) {
            return (s16) (((SpriteTween *)arg0)->base + (((SpriteTween *)arg0)->to * ((SpriteTween *)arg0)->amplitude));
        }
        current = ((SpriteTween *)arg0)->current;
        return (s16) ((((SpriteTween *)arg0)->amplitude * Divide(current * (current * (((SpriteTween *)arg0)->to - ((SpriteTween *)arg0)->from)), duration * duration)) + (((SpriteTween *)arg0)->base + ((SpriteTween *)arg0)->from));
    case SPRITE_TWEEN_EASE_OUT:
        duration2 = ((SpriteTween *)arg0)->duration;
        remaining = duration2 - ((SpriteTween *)arg0)->current;
        return (s16) ((((SpriteTween *)arg0)->base + ((SpriteTween *)arg0)->to) - (((SpriteTween *)arg0)->amplitude * Divide(remaining * (remaining * (((SpriteTween *)arg0)->to - ((SpriteTween *)arg0)->from)), duration2 * duration2)));
    case SPRITE_TWEEN_SINE: {
        u16 u = ((SpriteTween *)arg0)->current;
        s16 a = ((SpriteTween *)arg0)->amplitude;
        s16 base = ((SpriteTween *)arg0)->base;
        s16 val = gSinCosTable[(u >> 4) * 2];
        return (s16)(base + (a * val * 0x10 >> 0x10));
    }
    case SPRITE_TWEEN_CONSTANT:
        return (s16) (((SpriteTween *)arg0)->base + (((SpriteTween *)arg0)->from * ((SpriteTween *)arg0)->amplitude));
    }
    return 0;
}

/* Starts a tween: sets its per-frame step so it advances 0x10000 over `frames`
 * frames, then moves its current value back to its start value. */
void SpriteTween_Start(void *tween, u16 frames) {
    s32 Divide(s32, s32);
    M2C_FIELD(tween, s16 *, 6) = Divide(0x10000, frames);
    M2C_FIELD(tween, u16 *, 2) = (u16) M2C_FIELD(tween, u16 *, 4);
}

/* Advance an animation player by one frame: when the frame counter reaches the
 * current segment's end frame, set up the next segment and move to the following
 * frame-table entry (a -1 mode there marks the table ended); otherwise step the
 * player's tween. */
void StepAnimationFrames(void *arg0) {
    void UpdateSpriteAnimation(void *);
    void SpriteAnim_SetupFrame(void *);
    SpriteAnimPlayer *anim = arg0;
    SpriteAnimFrame *next;

    if (anim->done || anim->ended) return;
    anim->index++;
    if (anim->index >= anim->frame->endFrame) {
        SpriteAnim_SetupFrame(anim);
        next = anim->frame + 1;
        anim->frame = next;
        if (next->mode == -1) anim->ended = 1;
    } else {
        UpdateSpriteAnimation(anim->tween);
    }
}

/* Configures an animation player's tween from the frame entry playing now: copies
 * the entry's mode into the tween, sets the tween's duration and its from/to
 * values, and restarts it (mode 0 derives the per-frame step from the entry's
 * frame count, mode 2 forces a zero-length segment). */
void SpriteAnim_SetupFrame(void *anim) {
void SpriteTween_Start(void *,u16);
SpriteTween *tween;
void *frame=M2C_FIELD(anim,void **,8);
void *next;
s32 length,from,to;
M2C_FIELD(M2C_FIELD(anim,void **,0),u8 *,0)=M2C_FIELD(frame,s32 *,4);
next=M2C_FIELD(anim,void **,8);
switch(M2C_FIELD(next,u32 *,4)){
case 1:case 3:case 4:
length=M2C_FIELD(frame,s16 *,12)-M2C_FIELD(next,s16 *,0);
from=M2C_FIELD(next,s16 *,8);
to=M2C_FIELD(frame,s16 *,20);
tween=M2C_FIELD(anim,SpriteTween **,0);
tween->from=from;
tween->to=to;
tween->duration=length;
tween->current=tween->start;
break;
case 0:
SpriteTween_Start(M2C_FIELD(anim,void **,0),M2C_FIELD(next,u16 *,8));
break;
case 2:
to=M2C_FIELD(frame,s16 *,20);
from=M2C_FIELD(next,s16 *,8);
tween=M2C_FIELD(anim,SpriteTween **,0);
tween->from=from;
tween->to=to;
tween->duration=0;
tween->current=tween->start;
break;
}
}

/* Writes a number into a text sprite as decimal digit glyphs: clamps it to
 * +/-999999, stores the clamped value, works out how many digits it needs, then
 * fills TEXT_SPRITE_DIGITS least-significant first and records the count in
 * TEXT_SPRITE_COUNT.  A zero just leaves the digits cleared. */
void SetTextSpriteValue(void *sprite,s32 number) {
 M2C_UNK MI_CpuFill8(s32,s32,s32);
 s32 Modulo(s32,s32);
 s32 IntPow(s32,s32);
 s32 Divide();
 s32 clamped, count, magnitude, digit; u32 i;
 MI_CpuFill8((s32)sprite+TEXT_SPRITE_DIGITS,0,6);
 clamped=0xf423f;
 if(number<=clamped) {if(number < -clamped)clamped=-clamped;else clamped=number;}
 M2C_FIELD(sprite,s32 *,TEXT_SPRITE_VALUE)=clamped;
 for(count=1;count<=7;count++){
 magnitude=M2C_FIELD(sprite,s32 *,TEXT_SPRITE_VALUE);
 if(magnitude<0)magnitude=-magnitude;
 if(magnitude<IntPow(10,count)){M2C_FIELD(sprite,u8 *,TEXT_SPRITE_COUNT)=count;break;}
 }
 if(!number)return;
 for(i=0;(s32)i<M2C_FIELD(sprite,u8 *,TEXT_SPRITE_COUNT);i++) {
 switch(i){
 case 0:M2C_FIELD(sprite+i,u8 *,TEXT_SPRITE_DIGITS)=Modulo(M2C_FIELD(sprite,s32 *,TEXT_SPRITE_VALUE),10);break;
 case 1:case 2:case 3:case 4:case 5:
 digit=Modulo(M2C_FIELD(sprite,s32 *,TEXT_SPRITE_VALUE),IntPow(10,i+1));
 M2C_FIELD(sprite+i,u8 *,TEXT_SPRITE_DIGITS)=Divide(digit,IntPow(10,i));break;
 }
 }
}

/* X screen coordinate of glyph `index` of a text sprite; glyph 0 is the
 * rightmost one (the digits are stored least significant first).  The top three
 * bits of the sprite's +0x20 flags byte pick the layout: 0 = left aligned at
 * TEXT_SPRITE_ANCHOR_X, 1 = centred on it, 2 = right aligned; each glyph advances
 * +0x17 pixels and the run's width is at +0x14. */
s16 GetTextSpriteGlyphX(void *sprite, s32 index) {
    s32 x = 0;
    s32 count;
    s32 start;
    u8 advance;

    switch ((u32) (M2C_FIELD(sprite, u8 *, 32) << 24) >> 29) {
    case 0:
        x = M2C_FIELD(sprite, u8 *, 23) * (M2C_FIELD(sprite, u8 *, 10) - index - 1) + M2C_FIELD(sprite, s16 *, 6);
        break;
    case 1:
        advance = M2C_FIELD(sprite, u8 *, 23);
        count = M2C_FIELD(sprite, u8 *, 10) - 1;
        start = M2C_FIELD(sprite, s16 *, 6) - ((advance * count + M2C_FIELD(sprite, u8 *, 20)) >> 1);
        x = start + advance * (count - index);
        break;
    case 2:
        start = M2C_FIELD(sprite, u8 *, 23) * -index - M2C_FIELD(sprite, u8 *, 20);
        x = start + M2C_FIELD(sprite, s16 *, 6);
        break;
    }
    return x;
}

/* Set a number sprite's glyph metrics for a font size: sizes 0..2 use 8x8
 * glyphs, sizes 3..5 16x16 glyphs; other sizes leave the sprite unchanged. */
void SetTextSpriteFont(void *sprite,u32 font) {
extern M2C_UNK gSpriteDesc8x8,gSpriteDesc16x16;
switch(font){
case 0:case 1:case 2:
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_W)=8;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_H)=8;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_ADVANCE)=8;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_GLYPH_H)=8;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_TILE_STEP)=1;
M2C_FIELD(sprite,void **,TEXT_SPRITE_DESC)=&gSpriteDesc8x8;
break;
case 3:case 4:case 5:
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_W)=16;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_H)=16;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_ADVANCE)=10;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_GLYPH_H)=16;
M2C_FIELD(sprite,u8 *,TEXT_SPRITE_TILE_STEP)=4;
M2C_FIELD(sprite,void **,TEXT_SPRITE_DESC)=&gSpriteDesc16x16;
break;
}
}

