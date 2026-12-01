/* Split from main_020AF760.c; original range 0x020AF760–0x020AF7AC. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "ov002_effects.h"
#include "sound.h"
typedef struct { s32 x,y,z; } VecAff;
typedef struct { u8 pad[4]; s32 unk4; } Unk020af860_Sub;
typedef struct { u8 pad[0x34]; Unk020af860_Sub *unk34; } Unk020af860_Unit;
typedef struct { Unk020af860_Unit *unk0; u8 pad[0x14]; } Unk020af860_Rec;
extern u8 gMapCellSpriteScriptsLarge[],gMapCellSpriteScriptsSmall[];
extern s32 gFrameCounter;

/* Load the sound group each of the two players' effect sets plays its effects from. */
void LoadEffectSoundGroups(void) {
    M2C_UNK Sound_LoadGroup(s32);
    extern M2C_UNK gPlayerSettings;
    s32 side = 0;
    u8 *settings = (u8 *)&gPlayerSettings;
    do {
        EffectSounds *sounds = M2C_FIELD(M2C_FIELD(settings, EffectSet **, 4), EffectSounds **, 0x34);
        s32 group = sounds->group;
        if (group != 0) {
            Sound_LoadGroup(group);
        }
        side++;
        settings += 0x18;
    } while (side < 2);
}

/* Stop the sound player where it is: rewind the music player's stream to its
 * first frame (used when the battle scene is torn down). */
void StopSoundPlayer(void) {
    void RewindMusicPlayerHeapByFrames(s32);

    RewindMusicPlayerHeapByFrames(0);
}

void ResetSlotSoundDelays(void);
/* Count each effect slot's volume and variant sound hold-off timers down by one
 * frame; a timer stops at zero. */
void TickSlotSoundDelays(void);

/* Plays `soundId` for battle effect `slot`: slot 0's sounds are panned hard left,
 * slot 1's hard right.  Nothing is played when the slot has no sound. */
void PlaySlotSound(s32 slot, s32 soundId);

/* Replaces effect `slot`'s sound with the effect's intensity sound, panned left
 * for the first slot and right for the second, then refreshes the slot's variant
 * sound for the effect's current `frame`. */
void ReplaceSlotSound(s32 slot, s32 frame);

/* Pick the variant of effect `effect` that shows at frame `frame`: set the
 * effect's frame window (ticked through SetSlotSoundPending) and play the sound of
 * the level it falls on. */
void UpdateSlotEffectSound(s32 effect, s32 frame);

/* Stop effect slot `slot`'s sound, fading it out over `fadeFrames` frames.  Unless
 * the stop is forced, the sound is left alone when the slot's effect is in its
 * last phase (3): the effect is already going away and stops its sound itself. */
void StopEffectSlotSound(s32 slot, s32 fadeFrames, s32 force);

/* Plays effect `slot`'s volume sound for the effect's default variant, throttled
 * to at most once every four frames while that variant is showing. */
void PlaySlotVolumeSound(s32 slot);

/* Play effect slot `slot`'s sound with the start sound of the opposite slot's
 * effect set (the sound is panned to `slot`'s side by PlaySlotSound). */
void PlayOtherSlotStartSound(s32 slot);

/* Play effect slot `slot`'s alternate variant sound while the effect in the other
 * slot is showing its variant, at most once every four frames; otherwise play the
 * slot's normal variant sound. */
void PlaySlotVariantSound(s32 slot);

/* Plays the sound for effect slot `slot`'s current phase: phases 2 and 3 each
 * have their own effect sound, every other phase gets the default one. */
void PlaySlotPhaseSound(s32 slot);

/* Play effect slot `slot`'s stop sound (the one the effect plays when it goes
 * away); when its effect set has none, fall back to the slot's phase sound. */
void PlaySlotStopSound(s32 slot);

/* Duplicate of Mark3DSpriteLayer1Dirty (main_02091E04.c): flag layer 1 of the
 * current 3D sprite engine as changed, so the engine rebuilds its tile data
 * before the next draw. */
void Mark3DSpriteLayer1DirtyAlt(void);

/* Duplicate of Mark3DSpriteLayer3Dirty (main_02091E04.c): flag layer 3 of the
 * current 3D sprite engine as changed, so the engine rebuilds its tile data
 * before the next draw. */
void Mark3DSpriteLayer3DirtyAlt(void);

/* Flag layer 2 of the current 3D sprite engine as changed, so the engine
 * rebuilds that layer's tile data before the next draw. */
void Mark3DSpriteLayer2DirtyAlt(void);

/* Flag layer 0 of the current 3D sprite engine as changed, so the engine
 * rebuilds its tile data before the next draw. */
void Mark3DSpriteLayer0DirtyAlt(void);

/* Intentionally empty map-cell-sprite stub; nothing in this build calls it. */
void MapCellSpriteDrawNoOp1(void);

/* Intentionally empty map-cell-sprite stub (the second of a pair, next to
 * MapCellSpriteDrawNoOp1); nothing in this build calls it. */
void MapCellSpriteDrawNoOp2(void);

#pragma opt_common_subs off
/* Draw the ring of parts of a wide map-cell sprite: the four side parts (top,
 * bottom, left, right) at the ring's cardinal points, then the four diagonal
 * runs between them, one part per radius step.  x and y are the cell's
 * 1/16-cell position and radius is in 1/16-cell steps. */
void DrawMapCellSpriteParts(s32 x, s32 y, s32 radius, void *scripts, s32 gfxAddr, s32 tileDataSize, s32 gfxSize);
#pragma opt_common_subs on
/* Draw the 3D sprite of the map cell at the 1/16-cell position (x, y): pick the
   sprite script table and graphics block for the current view zoom, look up the
   cell's sprite id, then draw it either as one sprite or, for a wide sprite id,
   as a ring of parts around the cell. */
void DrawMapCellSprite(s32 x,s32 y);

/* Recompute the current map view's eye position from the map's scroll. */
void RefreshCurrentMapViewEye(void);

/* Intentionally empty map-view-eye stub; nothing in this build calls it. */
void MapViewEyeNoOp1(void);

/* Intentionally empty map-view-eye stub; nothing in this build calls it. */
void MapViewEyeNoOp2(void);

/* Sets the current 3D sprite engine's four layer rotation modes to the alternate
   permutation (display layers 0-3 sample texture layers 3/0/1/2). */
void Set3DSpriteLayerModesAlt(void);

/* Set the 2-bit rotation mode of the current 3D sprite engine's four layers:
 * 1, 0, 2 and 3 for layers 0 to 3, the map-view arrangement. */
void Set3DSpriteLayerModes(void);

/* Configure the current 3D sprite engine for a map view: set the four layer
   modes, pick the bank's split rows from the map's tileset setting, then force
   the OAM attribute bits and restart the engine. */
void Configure3DSpriteMapView(void);

/* Configure the 3D sprite engine for a map view: set the per-layer 2-bit
 * rotation modes (layers 0-3 to 1/0/2/3 via Set3DSpriteLayerModes), pick the two
 * layer-scope bytes by the map's 0x5157 mode flag, then update the engine's
 * flag word at +0x12 (layer 3 enabled, all layer-select/enable bits cleared,
 * the high mode bits 0x400-0x2000 set) before resetting the engine state. */
void func_020b0408(void);

