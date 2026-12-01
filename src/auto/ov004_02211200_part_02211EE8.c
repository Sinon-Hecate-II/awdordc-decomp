/* Split from ov004_02211200.c; original range 0x02211EE8–0x022120C0. */
#include "common.h"
#include "ov004_effect.h"
struct ScreenConfig1194 { u16 value[6]; };
struct ScreenConfigFields1194 { u16 a,b,c,d,e,f; };

/* The four stage battle themes, in campaign order: the map's stage number picks
 * one (played when the battle scene starts). */
#define MUSIC_STAGE_BATTLE_1 0x10013
#define MUSIC_STAGE_BATTLE_2 0x10014
#define MUSIC_STAGE_BATTLE_3 0x10015
#define MUSIC_STAGE_BATTLE_4 0x10016

/* High event-flag index that records the ov004 ending already ran: the first
 * entry claims it, later entries see it set. */
#define OV004_ENDING_SEEN_FLAG 0x60

/* Tail-call thunk: run the map's first event-script list (script slot +0x00). */
void Ov004_RunMapEventScriptSlot0(void);

/* ov004 map-event sprite handler: wait while a dialog is open, then resume the
 * sprite's animation so the event script continues. */
void Ov004_ResumeEventAfterDialog(void *sprite);

/* Create the ov004 map-event sprite under `owner`: it only exists in a team
 * (story) battle, so a map whose battle mode (the low three bits of
 * gMapConfig) is not team gets no event sprite. */
void CreateMapEventSprite(M2C_UNK owner);

/* Tail-call thunk: run the final map's ending event (script slot MAP_EVENT_ENDING). */
void Ov004_RunEndingEvent(void);

/* Battle-end step on the final campaign map: with no dialog open and the player
 * having won, load the ending resource, create the ending overlay object and
 * reset the text state, then resume the event sprite's animation. */
void Ov004_StartFinalMapEnding(M2C_UNK eventSprite);

/* Create the battle-end ending sprite for `owner`, but only in the team game
 * mode (map mode 0): the other map modes have no ending to show. */
void Ov004_CreateEndingSprite(M2C_UNK owner);

/* Resets the aircraft effect's scale, bob and event timers, then starts its sound. */
void Ov004_InitUraPlaneEffect(void *sprite);

/* Tear down the ura_plane/ura_side aircraft effect: delete all sprite
 * wrappers and the 3D-sprite offset tracks, then fade out the effect's
 * sound (slot 0) over 30 frames. */
void Ov004_DestroyUraPlaneEffect(void);

M2C_UNK Ov004_UpdateUraPlaneEffect(void *arg0);

/* The ura-plane effect's empty default action (class-script slot 0x06): this
 * build intentionally does nothing, but callers still run through it per step. */
void Ov004_UraPlaneEffectNoOpHandler(void);

/* Load the ura-plane bomb ("ura_bomb") graphics into both screen contexts when the
 * current mode permits. */
void Ov004_LoadUraBombGraphics(void *ctx);

/* Load a graphics resource set into both screen contexts when the current mode permits. */
void Ov004_LoadUraBurstGraphics(void *ctx);

/* Aim the ura-plane effect's zoom at (`centerX`, `centerY`) and restart it:
 * scale from `startScale` to `endScale` over `frames` frames. */
void Ov004_SetUraPlaneZoom(Ov004UraPlaneEffect *effect, s16 centerX, s16 centerY, s16 startScale, s32 endScale, s32 frames);

void LoadUraEffectAssets(M2C_UNK arg0, M2C_UNK *arg1);

/* Entry thunk: reset the ura-plane effect on the carried effect object (tail-call thunk). */
void Ov004_InitUraPlaneEffectEntry(void *effect) {
    void Ov004_InitUraPlaneEffect(void *);
    Ov004_InitUraPlaneEffect(effect);
}

/* Entry thunk: tear down the ura_plane aircraft effect. */
void Ov004_DestroyUraPlaneEffectEntry(void) {
    Ov004_DestroyUraPlaneEffect();
}

/* Entry thunk: run the ura_plane effect's per-frame update on `effect`. */
void Ov004_UpdateUraPlaneEffectEntry(void *effect) {
    Ov004_UpdateUraPlaneEffect(effect);
}

/* Class-script no-op action of the ura-plane effect (slot 0x06): the effect has
 * nothing to do, so the entry forwards to the empty default handler. */
void Ov004_UraPlaneEffectNoOpEntry(void) {
    Ov004_UraPlaneEffectNoOpHandler();
}

/* Create the ura_plane effect sprite in layer 7 and load the "ura_plane" asset set
 * into the sprite layers of both engines. */
void Ov004_CreateUraPlaneEffect(void) {
    s32 CreateSpriteFromClass(M2C_UNK *, s32);
    void LoadUraEffectAssets(s32, M2C_UNK *);
    extern M2C_UNK gUraPlaneEffectClass;
    extern M2C_UNK sUraPlaneAssetName;

    LoadUraEffectAssets(CreateSpriteFromClass(&gUraPlaneEffectClass, 7), &sUraPlaneAssetName);
}

/* Create the ura_side effect sprite in layer 7 and load the "ura_side" asset set
 * into the sprite layers of both engines. */
void Ov004_CreateUraSideEffect(void) {
    s32 CreateSpriteFromClass(M2C_UNK *, s32);
    void LoadUraEffectAssets(s32, M2C_UNK *);
    extern M2C_UNK gUraPlaneEffectClass;
    extern M2C_UNK sUraSideAssetName;

    LoadUraEffectAssets(CreateSpriteFromClass(&gUraPlaneEffectClass, 7), &sUraSideAssetName);
}

/* Reload the ura-plane bomb ("ura_bomb") graphics into both screen contexts,
 * but only while the ura-plane effect object exists. */
void Ov004_ReloadUraBombGraphics(void) {
    void Ov004_LoadUraBombGraphics(void *effect);
    s32 FindObjectByClass(M2C_UNK *spriteClass);
    extern M2C_UNK gUraPlaneEffectClass;
    M2C_UNK effect = FindObjectByClass(&gUraPlaneEffectClass);
    if (effect == 0) {
        return;
    }
    Ov004_LoadUraBombGraphics((void *)effect);
}

/* Reload the ura-plane burst ("ura_bomb") graphics for the effect, but only
 * while its effect sprite still exists; the reload reuses the sprite as its
 * context. */
void Ov004_ReloadUraBurstGraphics(void) {
    void Ov004_LoadUraBurstGraphics(void *effect);
    s32 FindObjectByClass(M2C_UNK *spriteClass);
    extern M2C_UNK gUraPlaneEffectClass;
    M2C_UNK effect = FindObjectByClass(&gUraPlaneEffectClass);
    if (effect == 0) {
        return;
    }
    Ov004_LoadUraBurstGraphics((void *)effect);
}

/* Zoom the ura-plane effect in from 1x to 8x over 60 frames, centred at
 * (160, 128), and play its zoom sound. */
void Ov004_ZoomInUraPlane(void) {
    s32 FindObjectByClass(M2C_UNK *);
    M2C_UNK PlaySoundEffect(s32);
    extern M2C_UNK gUraPlaneEffectClass;
    s32 effect;
    effect = FindObjectByClass(&gUraPlaneEffectClass);
    if (effect == 0) return;
    Ov004_SetUraPlaneZoom((void *)effect, 0xA0, 0x80, OV004_URA_PLANE_SCALE_ONE, OV004_URA_PLANE_ZOOM_IN_SCALE, OV004_URA_PLANE_ZOOM_IN_FRAMES);
    PlaySoundEffect(0x113);
}

/* Start the ura-plane effect shrinking back from 4x to its normal scale over 30
 * frames, centred on the upper screen, and play its sound.  Nothing to do when
 * the effect object is not present. */
void Ov004_ZoomOutUraPlane(void) {
    s32 FindObjectByClass(M2C_UNK *);
    M2C_UNK PlaySoundEffect(s32);
    extern M2C_UNK gUraPlaneEffectClass;
    s32 effect;

    effect = FindObjectByClass(&gUraPlaneEffectClass);
    if (effect == 0) return;
    Ov004_SetUraPlaneZoom((void *)effect, 0x80, 0x60, 0x400, OV004_URA_PLANE_SCALE_ONE, 0x1E);
    PlaySoundEffect(0x112);
}

/* Delete every sprite object of the ura-plane effect class, removing the
 * effect from both screen engines. */
void Ov004_DeleteUraPlaneEffectSprites(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gUraPlaneEffectClass;
    DeleteSpriteObjectsOfClass(&gUraPlaneEffectClass);
}

/* Claim the ov004 ending for its first run: returns 1 and marks the ending-seen
 * high event flag the first time, then returns 0 since it is already marked. */
s32 Ov004_ClaimEndingOnce(void) {
    M2C_UNK SetEventFlagHigh(M2C_UNK, M2C_UNK);
    s32 IsEventFlagHighSet(M2C_UNK);
    if (IsEventFlagHighSet(OV004_ENDING_SEEN_FLAG) != 0) {
        return 0;
    }
    SetEventFlagHigh(OV004_ENDING_SEEN_FLAG, 1);
    return 1;
}

/* Play the battle theme of the map's stage: the battle record's stage number
 * (+0x3A) picks one of the four stage battle themes, later stages getting a
 * later theme. */
void Ov004_PlayStageBattleMusic(void *battle) {
    M2C_UNK PlayMusicTrack(s32);
    s32 track;
    u8 stage;

    stage = M2C_FIELD(battle, u8 *, 0x3A);
    track = MUSIC_STAGE_BATTLE_1;
    if ((u32) stage >= 0xBU) {
        track = MUSIC_STAGE_BATTLE_2;
    }
    if ((u32) stage >= 0x11U) {
        track = MUSIC_STAGE_BATTLE_3;
    }
    if ((u32) stage >= 0x16U) {
        track = MUSIC_STAGE_BATTLE_4;
    }
    PlayMusicTrack(track);
}

