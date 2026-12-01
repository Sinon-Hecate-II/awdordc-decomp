/* Split from main_020B6168.c; original range 0x020B65E4–0x020B6814. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
typedef struct { u8 pad[0x48]; u32 distance:10; u32 flags:22; } RangeEffect;

/* Fields of the Aurora order strike's staging object (class gAuroraEffectClass
 * in main_020B6168.c): where the strike lands and which queued target starts it. */
#define AURORA_EFFECT_X            0x38 /* s32: strike cell x, biased by 1 */
#define AURORA_EFFECT_Y            0x3C /* s32: strike cell y, biased by 1 */
#define AURORA_EFFECT_FIRST_TARGET 0x6C /* s16: selection-queue index of the first target */
#define AURORA_EFFECT_STAGE        0x56 /* s16: staged-load step (0..3), see StageAuroraEffect */

/* Fields of the strike sprite StageAuroraEffect builds from the staging object:
 * where the target queue starts and the aim/smoke/damage sheets it loaded. */
#define AURORA_STRIKE_FIRST_TARGET 0x58 /* s32: target-list index of the first target to damage */
#define AURORA_STRIKE_AIM_GRAPHIC 0x5C /* s32: loaded "arura_aim" sheet offset */
#define AURORA_STRIKE_SMOKE_GRAPHIC 0x60 /* s32: loaded smoke sheet offset, used as the smoke frame */
#define AURORA_STRIKE_DAMAGE_GRAPHIC 0x64 /* s32: loaded "damage" sheet offset, 0 while not loaded */

/* The gas order effect task (main_020B7138.c's CreateGasStormEffect): the target
 * cell it gases and the target-list index where the order's targets start. */
#define GAS_EFFECT_TARGET_X     0x3C /* s32: target cell x */
#define GAS_EFFECT_TARGET_Y     0x40 /* s32: target cell y */
#define GAS_EFFECT_FIRST_TARGET 0x44 /* s32: target-list index of the order's first target */

/* Fields of the falling-flare sprite CreateFallingFlareSprite builds: where it is,
 * the y it starts its descent from and the y it lands on. */
#define FALLING_FLARE_Y        0x38 /* s32: current y */
#define FALLING_FLARE_START_Y  0x58 /* s32: y the descent starts from */
#define FALLING_FLARE_TARGET_Y 0x5C /* s32: y the flare lands on */
#define FALLING_FLARE_DESCENT  0x600 /* distance the flare falls */

void func_020b6168(void *arg0);

/* Step the screen-transition down-counter (CloseEffectNarcArchiveThunk -> CloseEffectNarcArchive, which
 * fires CloseNarcArchive once the counter wraps to zero), then finalize the current
 * map view and run its registered callbacks (RefreshMapView -> RefreshMapUnitDisplay +
 * RefreshMapViewRender). */
void func_020b6320(void);

/* Spawn a path-marker task at tile (x, y) with the given range and tile index,
 * copy its label string into the task, then move the view onto the marker. */
void CreateMissileNMarker(s16 x, s16 y, s16 range, s16 tileIdx, s32 parent);

/* Spawn the "missile_b" missile marker task at tile (x, y) with the given range
 * and tile index, copy its label string into the task, then move the view onto
 * the marker. */
void CreateMissileBMarker(s16 x, s16 y, s16 range, s16 tileIdx, s32 parent);

/* Spawn the "missile_e" missile marker task at tile (x, y) with the given range
 * and tile index, copy its label string into the task, then move the view onto
 * the marker. */
void CreateMissileEMarker(s16 x, s16 y, s16 range, s16 tileIdx, s32 parent);

/* Spawn the unit flare effect over the unit the task points at (its +0x5C):
 * take the unit's tile and owner, shift the flare left or right of the tile by
 * the owner's facing byte, then load the flare sheet, place the flare sprite on
 * the tile and play the hit sound there. */
void SpawnUnitFlareEffect(void *task);

/* Spawn the unit-flare effect object that follows `unit`: the object remembers the
 * unit in its +0x5C field (the unit its first update, SpawnUnitFlareEffect, will
 * draw the flare over) and the map view pans onto the unit. */
void CreateUnitFlareSprite(void *unit);

#pragma opt_propagation off
void UpdateSmallFlareSprite(void *arg0);
#pragma opt_propagation reset
/* Initialise a falling flare's descent: it starts FALLING_FLARE_DESCENT above its
 * current y and eases down onto that y (the cell it was spawned over). */
void InitFallingFlarePosition(void *flare) {
    s32 targetY;

    targetY = M2C_FIELD(flare, s32 *, FALLING_FLARE_Y);
    M2C_FIELD(flare, s32 *, FALLING_FLARE_START_Y) = (s32) (targetY - FALLING_FLARE_DESCENT);
    M2C_FIELD(flare, s32 *, FALLING_FLARE_TARGET_Y) = targetY;
}

/* Per-frame update of a falling "flare" sprite: eases its y from the descent start
 * to the target the sprite was given (its +0x58 and +0x5C) over the fade duration in
 * its SpriteTimer, and every 16 elapsed frames drops a copy of the flare sheet at
 * the sprite's current position. */
void UpdateFlareSprite(void *sprite) {
    s32 EaseInterpolate(s32, s32, s32, u16, s32);
    M2C_UNK CreateAnimatedMapSprite(M2C_UNK *, s32, s32, s32, s32, s32, void *);
    M2C_UNK SetAnimatedSpriteFrame(void *, s32);
    extern M2C_UNK gFlareName;
    u16 elapsed;
    u32 bits;
    void *copy;
    bits = M2C_FIELD(sprite, u32 *, 0x48);
    elapsed = (u16)(bits >> 21);
    M2C_FIELD(sprite, s32 *, 0x38) = EaseInterpolate(EASE_LINEAR, M2C_FIELD(sprite, s32 *, 0x58), M2C_FIELD(sprite, s32 *, 0x5C), elapsed, (u16)((bits << 11) >> 21));
    if ((s32)elapsed % 16 != 0) return;
    copy = (void *)CreateAnimatedMapSprite(&gFlareName, 0, 0, 0x10, 0, 0, sprite);
    SetAnimatedSpriteFrame(copy, 2);
    M2C_FIELD(copy, s32 *, 0x34) = M2C_FIELD(sprite, s32 *, 0x34);
    M2C_FIELD(copy, s32 *, 0x38) = M2C_FIELD(sprite, s32 *, 0x38);
}

/* Spawn a falling flare over the task's cell: reset the effect sprite pool, load
 * the flare sheet, place the flare sprite on the task's tile with the descent
 * initialiser as its create callback and the flare update as its per-frame one,
 * then play the flare launch sound there. */
void CreateFallingFlareSprite(void *task) {
    void *CreateEffectMapSprite(M2C_UNK *, s32, s32, s32, s32, s32, void *);
    M2C_UNK SetAnimatedSpriteFrame(void *, s32);
    void InitFallingFlarePosition(void *);
    void UpdateFlareSprite(void *);
    extern M2C_UNK gFallingFlareName, gFallingFlareSprite;
    void *flare;
    ResetEffectSpritePool();
    LoadEffectSpriteSheet(&gFallingFlareName, 0);
    flare = CreateEffectMapSprite(&gFallingFlareSprite, M2C_FIELD(task, s16 *, 0x44), M2C_FIELD(task, s16 *, 0x46), 16, 0, 0, task);
    SetAnimatedSpriteFrame(flare, 1);
    M2C_FIELD(flare, void (**)(void *), 0x68) = InitFallingFlarePosition;
    M2C_FIELD(flare, void (**)(void *), 0x6C) = UpdateFlareSprite;
    PlaySoundAtTile(0x130, M2C_FIELD(task, s16 *, 0x44), M2C_FIELD(task, s16 *, 0x46));
}

/* Spawn the small "flare_s" effect over the task's cell: reset the effect sprite
 * pool, load the flare sheet, place the flare sprite on the task's tile with the
 * small-flare update as its per-frame callback, cancel the cursor animation and
 * play the flare sound there. */
void CreateSmallFlareSprite(void *task) {
    M2C_UNK SetAnimatedSpriteFrame(void *, M2C_UNK);
    void *CreateEffectMapSprite(M2C_UNK *, s32, s32, M2C_UNK, s32, s32, void *);
    M2C_UNK DeleteTargetCursor();
    extern M2C_UNK gSmallFlareName;
    extern M2C_UNK gSmallFlareSprite;
    void UpdateSmallFlareSprite(void *);
    void *flare;

    ResetEffectSpritePool();
    LoadEffectSpriteSheet(&gSmallFlareName, 0);
    flare = CreateEffectMapSprite(&gSmallFlareSprite, M2C_FIELD(task, s16 *, 0x44), M2C_FIELD(task, s16 *, 0x46), 0x10, 0, 0, task);
    SetAnimatedSpriteFrame(flare, 0);
    M2C_FIELD(flare, void (**)(void *), 0x6C) = UpdateSmallFlareSprite;
    DeleteTargetCursor();
    PlaySoundAtTile(0x131, M2C_FIELD(task, s16 *, 0x44), M2C_FIELD(task, s16 *, 0x46));
}

/* Last step of the missile-strike effect script: mark the two-tile blast area
 * around the effect's map tile on team A's threat layer as directly threatened
 * for the current player, then redraw the map view. */
void MarkBlastThreatArea(void *marker) {
    M2C_UNK MarkThreatBitmap(s16, s16, M2C_UNK, M2C_UNK, s32, s32);
    M2C_UNK RefreshMapView(void);
    extern void **gCurrentMap;
    void **mapRef = gCurrentMap;
    void *p = marker;
    u8 player = (u8)M2C_FIELD(*mapRef, u16 *, MAP_CURRENT_PLAYER);
    MarkThreatBitmap(M2C_FIELD(p, s16 *, 0x44), M2C_FIELD(p, s16 *, 0x46), 2, SIDE_TEAM_A, player, 2);
    RefreshMapView();
}

/* Spawn the falling-flare strike effect at tile (x, y) under `parent` and move the
 * map view onto that tile.  The effect's script drops a flare, bursts a small
 * flare and marks the blast threat area. */
void CreateFallingFlareStrike(s16 x, s16 y, M2C_UNK parent) {
    extern M2C_UNK gFallingFlareStrikeClass;
    void *temp_r0;

    void *CreateSpriteObject();
 temp_r0 = CreateSpriteObject(&gFallingFlareStrikeClass, parent);
    M2C_FIELD(temp_r0, s16 *, 0x44) = x;
    M2C_FIELD(temp_r0, s16 *, 0x46) = y;
    PanMapViewToTile(x, y);
}

#pragma opt_propagation off
void func_020b6814(void *p);
#pragma opt_propagation reset
/* Create the battle-preview sprite for the destructible feature `feature` under
 * `parent`: place it at the feature's effect tile and carry the feature's order
 * type as the sprite's mode and the feature's value (its remaining HP) as its
 * value. */
s32 CreateFeaturePreviewSprite(MapOrder *feature,s32 parent);

/* Spawn the tile-preview sprite for map cell (x, y) under `parent`: record the
 * cell, give it sprite mode 1 and its tile index from the cell's terrain-HP byte,
 * and store 0 in its link field. */
s32 CreateTilePreviewSprite(s32 x,s32 y,s32 parent);

/* Applies the pending damage held by the battle map's target list to every
 * target from index `firstTarget` on: damages the unit on each target tile,
 * pops a "damage" sprite over it, marks the tile, then shakes the screen and
 * plays the explosion sound at the average target position. */
s32 ApplyPendingDamageToTargets(s32 firstTarget, s32 graphicOffset, s32 tileIndex);

/* Centres the map view on the average tile of the battle targets from index
 * start on (the list GetTargetCount / GetTargetPosition describe). */
s32 PanMapViewToTargetCenter(s16 start);

/* Play the strike sound under an Aurora aim marker on its first update, once the
 * marker's start delay has run out and its elapsed-frame count is still 0. */
void UpdateAuroraAimMarker(void *marker);

/* Apply the Aurora strike's pending damage (called at the strike's frame 60):
 * damage every battle target from the strike's first target on, then clear the
 * damage sheet offset that marks the damage as applied.  While no damage sheet is
 * loaded it does nothing and returns the first target index. */
s32 ApplyPendingDamage(void *strike);

/* Aim the Aurora strike at the remaining targets: each target's unit cell gets
 * an "arura_aim" marker made with the strike's aim graphic, its start delayed by
 * 8 frames per marker, and UpdateAuroraAimMarker as its update callback. */
void AuroraBombardTargets(void *strike);

#pragma opt_common_subs off
/* Per-frame update of the Aurora effect: plays its sound cues at fixed frames,
 * applies the staged damage at frame 60, shakes the tile randomly between
 * frames 32 and 90 and spawns a smoke puff. */
void UpdateAuroraEffect(void *effect);
#pragma opt_common_subs reset
/* Aurora strike class-slot callback: forwards the carried strike object to
 * ApplyPendingDamage so the strike's staged damage is applied. */
void ApplyAuroraPendingDamage(void *strike);

/* Start handler of the Aurora strike effect task (gAuroraEffectClass +0x2C):
 * clear the effect sprite pool and rewind the strike's staged sequence so
 * StageAuroraEffect starts loading its sheets again. */
void StartAuroraEffect(void *effect);

/* Advance the staged Aurora strike: the first three frames load the aim, smoke and
 * damage sprite handles onto the staging object, then the fourth spawns the strike
 * sprite, copies those handles and the power value onto it, wires up its bombard/
 * update/apply callbacks and deletes the staging object. */
void StageAuroraEffect(void *effect);

/* Spawn the Aurora order's strike effect at the order's cell: record the cell and
 * the first queued target to bombard, then pan the map view onto the targets. */
void CreateAuroraStrikeEffect(s32 x, s32 y, s16 firstTarget, M2C_UNK parent);

/* Start handler of a map-view pan effect task: clear the effect sprite pool,
 * then pan the view onto the tile stored at +0x34/+0x38 of the task. */
void StartMapViewPanEffect(void *task);

/* Spawn the "gas_ball_up" gas effect over the task's tile: load its sprite sheet,
 * place the animated sprite at the task's stored position, and play the effect
 * sound there. */
void CreateGasBallUpSprite(void *task);

/* Spawns the "gas_ball_down" gas effect over the task's tile: places the animated
 * sprite, pans the map view onto the tile and holds the view there until the
 * effect finishes. */
void CreateGasBallDownSprite(void *task);

/* Spawn the "gas_storm" gas effect over the task's tile: load its sprite sheet,
 * place the animated sprite at the task's stored position, and play the effect
 * sound there. */
void CreateGasStormSprite(void *task);

/* Apply the gas storm order's pending damage: load the "damage" effect sheet
 * into palette slot 8 and damage every queued target from the order's first
 * target index on. */
void ApplyGasStormDamage(void *task);

