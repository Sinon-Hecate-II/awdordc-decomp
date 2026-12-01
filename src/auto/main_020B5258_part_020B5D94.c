/* Split from main_020B5258.c; original range 0x020B5D94–0x020B6168. */
#include "common.h"
#include "map_effect.h"
#include "battle_map.h"
typedef struct { u8 kind:6; u8 rest:2; } UnitKindBits;
extern u8 data_ov000_021b5c0d[];
extern s32 *gCurrentMap;

/* True while the battle effect object or any animated sprite object exists. */
u8 IsBattleEffectActive(void);

/* Name of the sprite resource an explosion effect of the given type plays:
 * normal for types 0..2, air, ship, quick, hit for 6..7, meteor and boss. */
M2C_UNK *GetExplosionSpriteName(u32 effectType);

/* Draws one of several unit/map status overlays at position (x, y) depending on mode. */
void ExplosionEffect_Play(u8 mode, s32 x, s32 y);

/* Trigger handler of a spawned explosion sprite: play the explosion's sound and
 * screen effect on the tile the sprite is on, only the first time it is called. */
void ExplosionSprite_Trigger(void *effect);

/* Per-frame update of an explosion sprite: play the explosion when the sprite has
 * no animation frames yet, and again when its animation reports a script command
 * (the explosion has finished). ExplosionSprite_Trigger runs only once. */
void ExplosionSprite_Update(void *arg0);

/* Start handler of a map effect task: step the map view to the map tile the
 * effect was created on. */
void MapEffect_Start(void *effect);

/* Start handler of the explosion effect: spawn the animated sprite for the
 * effect's type on its tile, then hook up its per-frame update and its trigger. */
void ExplosionEffect_Start(ExplosionEffect *effect);

/* Spawn an explosion effect task of `type` on map tile (tileX, tileY), owned by
 * `owner`; its class start handler then spawns the animated explosion sprite. */
M2C_UNK CreateExplosionEffect(s32 tileX, s32 tileY, s32 type, s32 owner);

/* Finishing step of a unit removal effect: play the explosion on the unit's tile,
 * then destroy the unit (or only remove it), refresh the map, mark the effect done
 * and schedule the battle-end check and the map event. */
void UnitRemoveEffect_Trigger(UnitRemoveEffect *effect);

/* Per-frame update of a unit-removal effect sprite: run its trigger on the first
 * frame (while the sprite control word's high bits are clear), step the sprite's
 * animation, and run the trigger again once that step reports the animation done. */
void UnitRemoveEffect_Update(void *effect);

M2C_UNK UnitRemoveEffect_Create(M2C_UNK a, s32 arg1);

/* Spawn the unit's removal effect with the destroy flag set: the unit explodes
 * and is then destroyed as a real loss, unlike RemoveUnitWithEffect. */
void ExplodeUnit(M2C_UNK unit);

/* Plays the unit's removal effect and then removes it from the map without
 * recording it as destroyed. */
void RemoveUnitWithEffect(M2C_UNK unit);

/* Spawn the boss explosion (type 9) on the effect's own tile, on the default
 * sprite layer (7). */
void BossExplosionEffect_Trigger(void *effect);

#pragma scheduling off
/* Adds the tile-graphic offset 0x60 to the 3x3 block of map cells that ends at the
   effect object's tile (x, y) - columns x-1..x+1, rows y-2..y - then refreshes the map. */
void func_020b57ac(void *obj);
#pragma scheduling reset
/* Spawn the map-order effect sprite for `order` under `parent`, positioned at the
 * order's effect tile (GetMapOrderEffectPosition). */
void CreateMapOrderEffectSprite(MapOrder *order, s32 parent);

/* Trigger of the line-attack highlight effect: spawn the effect's boss explosion
 * (type 9) on the effect's own tile, owned by the default sprite layer (7). */
void LineAttackEffect_Trigger(void *effect);

#pragma scheduling off
void LineAttackEffect_Update(void *arg0);
#pragma scheduling reset
/* Spawn the line-attack highlight effect for `order` under `parent`: an effect
 * sprite on the order's own tile that keeps the order it highlights (its update
 * dims the tiles along the attack line). */
void CreateLineAttackEffectSprite(MapOrder *order, s32 parent) {
    void *CreateSpriteObject(M2C_UNK *, s32);
    extern M2C_UNK gLineAttackEffectClass;
    void *effect = CreateSpriteObject(&gLineAttackEffectClass, parent);
    M2C_FIELD(effect, s32 *, BATTLE_PREVIEW_X) = order->x;
    M2C_FIELD(effect, s32 *, BATTLE_PREVIEW_Y) = order->y;
    M2C_FIELD(effect, void **, BATTLE_PREVIEW_UNIT) = order;
}

/* Trigger of the terrain-blast effect: play the meteor explosion on the effect's
 * map tile, owned by the default sprite layer. */
void TerrainBlastEffect_Explode(void *effect) {
    CreateExplosionEffect(M2C_FIELD(effect, s32 *, BATTLE_PREVIEW_X), M2C_FIELD(effect, s32 *, BATTLE_PREVIEW_Y), EXPLOSION_TYPE_METEOR, 7);
}

/* Trigger of the terrain-blast effect: blast away the terrain on the effect's
 * map tile, then refresh the view and the property cells the terrain owned. */
void TerrainBlastEffect_DestroyTerrain(void *effect) {
    M2C_UNK ApplyTerrainBlast(s32, s32);
    M2C_UNK RebuildMapPropertyCells();
    M2C_UNK RefreshMapView();
    ApplyTerrainBlast(M2C_FIELD(effect, s32 *, BATTLE_PREVIEW_X), M2C_FIELD(effect, s32 *, BATTLE_PREVIEW_Y));
    RefreshMapView();
    RebuildMapPropertyCells();
}

/* Spawns the terrain-blast effect sprite at map tile (tileX, tileY) under
 * `parent`: its script explodes on the tile and blasts the terrain away. */
void CreateTerrainBlastEffect(s32 tileX, s32 tileY, M2C_UNK parent) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gTerrainBlastEffectClass;
    void *effect;

    effect = CreateSpriteObject(&gTerrainBlastEffectClass, parent);
    M2C_FIELD(effect, s32 *, 0x38) = tileX;
    M2C_FIELD(effect, s32 *, 0x3C) = tileY;
}

/* Runs the missile effect's start state: load its sprite sheet, show the launch
   flash, then launch the missile sprite, which climbs 0x1E00 pixels over 0x40
   frames (see the effect's per-frame handler). */
void SpawnMissileEffect(MissileEffect *effect) {
    M2C_UNK SetAnimatedSpriteFrame(void *, M2C_UNK);
    void *CreateAnimatedMapSprite(void *, s16, s16, M2C_UNK, s32, s32, void *);
    M2C_UNK ResetEffectSpritePool();
    M2C_UNK LoadEffectSpriteSheet(s32 name, s32 tileIndex);
    M2C_UNK PlaySoundAtTile(s32, s16, s16);
    MapSprite *missile;

    ResetEffectSpritePool();
    LoadEffectSpriteSheet((s32)effect->name, 0);
    SetAnimatedSpriteFrame(CreateAnimatedMapSprite(effect->name, effect->tileX, effect->tileY, 0x10, 0, 0, effect), 3);
    missile = CreateAnimatedMapSprite(effect->name, effect->tileX, effect->tileY, 0x10, 0, 0, effect);
    effect->missile = missile;
    SetAnimatedSpriteFrame(missile, 4);
    effect->frame = 0;
    effect->duration = 0x40;
    effect->from = effect->missile->y;
    effect->to = effect->missile->y - 0x1E00;
    PlaySoundAtTile(0x94, effect->tileX, effect->tileY);
}

/* Drives the missile effect's launch climb: advance the frame counter and ease
 * the missile sprite from the effect's start height towards its end height, then
 * resume the effect's task once the climb is done. */
void StepMissileLaunch(MissileEffect *effect) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    s32 EaseInterpolate(M2C_UNK, s32, s32, s16, s32);

    effect->frame = (s16) (effect->frame + 1);
    effect->missile->y = EaseInterpolate(0, effect->from, effect->to, effect->frame, (s32) effect->duration);
    if ((s32) effect->frame < (s32) effect->duration) {
        return;
    }
    Sprite_ResumeAnimation(effect);
}

/* Create a missile effect task at tile (x, y) under `parent`, using the
 * "missile_n" sprite sheet. */
void CreateMissileEffect(s16 tileX, s16 tileY, M2C_UNK parent) {
    M2C_UNK StringCopy(void *, M2C_UNK *);
    extern M2C_UNK gMissileEffectClass;
    extern M2C_UNK gMissileSheetName;
    void *effect;

    effect = CreateSpriteObject(&gMissileEffectClass, parent);
    M2C_FIELD(effect, s16 *, 0x44) = tileX;
    M2C_FIELD(effect, s16 *, 0x46) = tileY;
    StringCopy(effect + 0x34, &gMissileSheetName);
}

/* Switch the map cell at (x, y) to its other tile: a cell showing tile 0x180
 * becomes tile 0x1A0 with terrain 0x19, and the map is redrawn either way. */
void SetMissileSiloFired(s32 x, s32 y) {
    extern s32 *gCurrentMap;
    s32 cell;
    s32 map;
    s32 next;

    map = *gCurrentMap;
    cell = x + M2C_FIELD((map + (y * 2)), u16 *, MAP_ROW_OFFSETS);
    if (M2C_FIELD((map + (cell * 2)), u16 *, MAP_CELL_TILE_ID) == 0x180) {
        M2C_FIELD((map + cell), s8 *, MAP_CELL_TERRAIN) = 0x19;
        next = *gCurrentMap;
        M2C_FIELD((next + ((x + M2C_FIELD((next + (y * 2)), u16 *, MAP_ROW_OFFSETS)) * 2)), s16 *, MAP_CELL_TILE_ID) = 0x1A0;
    }
    RefreshMapView();
}

/* Spawns the missile strike effect: opens the effect archive, loads the
 * effect's sprite sheet, creates its missile sprite high above the target tile
 * plus the target cursor, and sets the missile's climb down onto the tile. */
void SpawnMissileStrike(MissileEffect *effect) {
    M2C_UNK SetAnimatedSpriteFrame(void *, M2C_UNK);
    void *CreateAnimatedMapSprite(void *, s16, s16, M2C_UNK, s32, s32, void *);
    M2C_UNK ResetEffectSpritePool();
    M2C_UNK LoadEffectSpriteSheet(s32, M2C_UNK);
    M2C_UNK OpenEffectNarcArchiveThunk(s32);
    M2C_UNK CreateTargetCursor(s16, s16);
    void *missile;

    OpenEffectNarcArchiveThunk((s32)effect->name);
    ResetEffectSpritePool();
    LoadEffectSpriteSheet((s32)effect->name, 0);
    missile = CreateAnimatedMapSprite(effect->name, effect->tileX, effect->tileY, 0x10, 0, 0, effect);
    effect->missile = missile;
    SetAnimatedSpriteFrame(missile, 0);
    effect->frame = 0;
    effect->duration = 0x20;
    effect->from = (s32) (effect->missile->y - 0x1E00);
    effect->to = (s32) effect->missile->y;
    CreateTargetCursor(effect->tileX, effect->tileY);
}

/* Drives the missile strike's descent: the sprite eases from its start height
 * down onto the target tile, and when it gets there it shows the impact frame of
 * the effect's sprite sheet, plays the effect's end sound and resumes its task. */
void StepMissileStrike(MissileEffect *effect) {
    M2C_UNK DeleteSpriteObject(void *);
    M2C_UNK PlaySoundAtTile(s32, s16, s16);
    s32 endSound;

    effect->frame = (s16)(effect->frame + 1);
    effect->missile->y = EaseInterpolate(0, effect->from, effect->to, effect->frame, (s32)effect->duration);
    if ((s32)effect->frame < (s32)effect->duration) {
        return;
    }
    SetAnimatedSpriteFrame(CreateAnimatedMapSprite(effect->name, effect->tileX, effect->tileY, 0x10, 0, 0, effect), 1);
    endSound = effect->endSound;
    if (endSound != 0) {
        PlaySoundAtTile(endSound, effect->tileX, effect->tileY);
    }
    DeleteSpriteObject(effect->missile);
    Sprite_ResumeAnimation(effect);
}

/* Per-frame update of one tile of the range-damage effect: on the tile sprite's
 * first frame, pin the map cell's corners and damage the unit standing on the tile
 * by the amount the effect stored. */
void ApplyAreaDamageTile(void *sprite) {
    M2C_UNK PinMapCellCorners(s32, s32);
    M2C_UNK DamageUnitAtTile(s32, s32, s32);
    s32 tileX;
    s32 tileY;
    s32 amount;

    if ((u16)((u32)M2C_FIELD(sprite, u32 *, RANGE_EFFECT_TIMER) >> 0x15) != 0) {
        return;
    }
    tileY = M2C_FIELD(sprite, s32 *, RANGE_EFFECT_TILE_Y);
    tileX = M2C_FIELD(sprite, s32 *, RANGE_EFFECT_TILE_X);
    amount = M2C_FIELD(sprite, s32 *, RANGE_EFFECT_DAMAGE);
    PinMapCellCorners(tileX, tileY);
    DamageUnitAtTile(tileX, tileY, amount);
}

