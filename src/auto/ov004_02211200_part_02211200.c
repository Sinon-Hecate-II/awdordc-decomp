/* Split from ov004_02211200.c; original range 0x02211200–0x02211374. */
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
void Ov004_RunMapEventScriptSlot0(void) {
    s32 RunMapEventScriptSlot0(void);
    RunMapEventScriptSlot0();
}

/* ov004 map-event sprite handler: wait while a dialog is open, then resume the
 * sprite's animation so the event script continues. */
void Ov004_ResumeEventAfterDialog(void *sprite) {
    s32 IsDialogActive();
    void Sprite_ResumeAnimation(void *);
    if (IsDialogActive() != 0) {
        return;
    }
    Sprite_ResumeAnimation(sprite);
}

/* Create the ov004 map-event sprite under `owner`: it only exists in a team
 * (story) battle, so a map whose battle mode (the low three bits of
 * gMapConfig) is not team gets no event sprite. */
void CreateMapEventSprite(M2C_UNK owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern u16 gMapConfig;
    extern M2C_UNK data_ov004_02218c00;
    if ((u8)((u32)(gMapConfig << 29) >> 29)) return;
    CreateSpriteObject(&data_ov004_02218c00, owner);
}

/* Tail-call thunk: run the final map's ending event (script slot MAP_EVENT_ENDING). */
void Ov004_RunEndingEvent(void) {
    s32 RunEndingEvent(void);
    RunEndingEvent();
}

/* Battle-end step on the final campaign map: with no dialog open and the player
 * having won, load the ending resource, create the ending overlay object and
 * reset the text state, then resume the event sprite's animation. */
void Ov004_StartFinalMapEnding(M2C_UNK eventSprite) {
    M2C_UNK ResetTextState();
    M2C_UNK EnsureEndingResourceLoaded();
    s32 DidPlayerWin();
    s32 IsFinalCampaignMap();
    M2C_UNK func_ov004_02227ecc_unk(M2C_UNK);
    if (IsDialogActive() != 0) {
        return;
    }
    if ((DidPlayerWin() != 0) && (IsFinalCampaignMap() != 0)) {
        EnsureEndingResourceLoaded();
        func_ov004_02227ecc_unk(eventSprite);
        ResetTextState();
    }
    Sprite_ResumeAnimation(eventSprite);
}

/* Create the battle-end ending sprite for `owner`, but only in the team game
 * mode (map mode 0): the other map modes have no ending to show. */
void Ov004_CreateEndingSprite(M2C_UNK owner) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern u16 gMapConfig;
    extern M2C_UNK gOv004EndingSpriteClass;
    if ((u8)((u32)(gMapConfig << 29) >> 29)) return;
    CreateSpriteObject(&gOv004EndingSpriteClass, owner);
}

/* Resets the aircraft effect's scale, bob and event timers, then starts its sound. */
void Ov004_InitUraPlaneEffect(void *sprite) {
    s32 PlaySlotPendingSound(s32, s32, s32);
    Ov004UraPlaneEffect *effect = sprite;

    effect->scaleStart = OV004_URA_PLANE_SCALE_ONE;
    effect->scaleEnd = OV004_URA_PLANE_SCALE_ONE;
    effect->scaleFrame = 0;
    effect->scaleFrames = 0;
    effect->bombFrame = 0;
    effect->bombFrames = 0;
    effect->burstFrame = 0;
    effect->burstFrames = 0;
    effect->centerX = 128;
    effect->centerY = 96;
    effect->bobAmplitude = 2;
    effect->bobFrame = 0;
    effect->bobPeriod = 120;
    effect->offsetX = 0;
    effect->offsetY = 0;
    effect->scrollFrame = 0;
    PlaySlotPendingSound(0, -1, OV004_URA_PLANE_START_SOUND);
}

/* Tear down the ura_plane/ura_side aircraft effect: delete all sprite
 * wrappers and the 3D-sprite offset tracks, then fade out the effect's
 * sound (slot 0) over 30 frames. */
void Ov004_DestroyUraPlaneEffect(void) {
    M2C_UNK DeleteAllSpriteWrappers();
    M2C_UNK Delete3DSpriteOffsetTracks();
    M2C_UNK StopSlotSound(s32, s32);
    DeleteAllSpriteWrappers();
    Delete3DSpriteOffsetTracks();
    StopSlotSound(0, 0x1E);
}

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
void Ov004_InitUraPlaneEffectEntry(void *effect);

/* Entry thunk: tear down the ura_plane aircraft effect. */
void Ov004_DestroyUraPlaneEffectEntry(void);

/* Entry thunk: run the ura_plane effect's per-frame update on `effect`. */
void Ov004_UpdateUraPlaneEffectEntry(void *effect);

/* Class-script no-op action of the ura-plane effect (slot 0x06): the effect has
 * nothing to do, so the entry forwards to the empty default handler. */
void Ov004_UraPlaneEffectNoOpEntry(void);

/* Create the ura_plane effect sprite in layer 7 and load the "ura_plane" asset set
 * into the sprite layers of both engines. */
void Ov004_CreateUraPlaneEffect(void);

/* Create the ura_side effect sprite in layer 7 and load the "ura_side" asset set
 * into the sprite layers of both engines. */
void Ov004_CreateUraSideEffect(void);

/* Reload the ura-plane bomb ("ura_bomb") graphics into both screen contexts,
 * but only while the ura-plane effect object exists. */
void Ov004_ReloadUraBombGraphics(void);

/* Reload the ura-plane burst ("ura_bomb") graphics for the effect, but only
 * while its effect sprite still exists; the reload reuses the sprite as its
 * context. */
void Ov004_ReloadUraBurstGraphics(void);

/* Zoom the ura-plane effect in from 1x to 8x over 60 frames, centred at
 * (160, 128), and play its zoom sound. */
void Ov004_ZoomInUraPlane(void);

/* Start the ura-plane effect shrinking back from 4x to its normal scale over 30
 * frames, centred on the upper screen, and play its sound.  Nothing to do when
 * the effect object is not present. */
void Ov004_ZoomOutUraPlane(void);

/* Delete every sprite object of the ura-plane effect class, removing the
 * effect from both screen engines. */
void Ov004_DeleteUraPlaneEffectSprites(void);

/* Claim the ov004 ending for its first run: returns 1 and marks the ending-seen
 * high event flag the first time, then returns 0 since it is already marked. */
s32 Ov004_ClaimEndingOnce(void);

/* Play the battle theme of the map's stage: the battle record's stage number
 * (+0x3A) picks one of the four stage battle themes, later stages getting a
 * later theme. */
void Ov004_PlayStageBattleMusic(void *battle);

