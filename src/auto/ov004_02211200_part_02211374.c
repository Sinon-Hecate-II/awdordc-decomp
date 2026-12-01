/* Split from ov004_02211200.c; original range 0x02211374–0x02211740. */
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

M2C_UNK Ov004_UpdateUraPlaneEffect(void *arg0) {
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 data_ov004_02218cb0;
    unsigned long long _s32_div_f(s32, s32);
    s32 Get3DSpriteTargetMode(void);
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    void *Build3DSpriteTransform(void *, void *);
    void CreateTimedSprite(s32, void *);
    void *Create3DSprite(void);
    M2C_UNK Slide3DSpriteOut(void *, s32, s32, s32, s32, s32);
    void SpawnSoundEffectFullVolume(s32, s32);
    s32 NextRandomValue(void);
    void *CreateAnimatedSpriteObject(void *);
    void LoadCompressedSpriteAssetsFromNarc(void *, void *, s32, s32, s32);
    M2C_UNK PlaySoundEffect(s32);

    u16 max;
    u16 half;
    s32 spC;
    s16 r11;
    s32 result2;
    s32 savedEngine;
    s32 loop;
    void *spr;
    struct {
        s32 f0;
        s32 f1;
        s16 a;
        s16 b;
        s16 c;
        s16 d;
        s16 e;
    } spblk;

    if (M2C_FIELD(arg0, u16 *, 0x38) < M2C_FIELD(arg0, u16 *, 0x3A)) {
        M2C_FIELD(arg0, u16 *, 0x38) = M2C_FIELD(arg0, u16 *, 0x38) + 1;
    }
    M2C_FIELD(arg0, u16 *, 0x3E) = (u16)(_s32_div_f(M2C_FIELD(arg0, u16 *, 0x3E) + 1, M2C_FIELD(arg0, u16 *, 0x40)) >> 32);
    max = M2C_FIELD(arg0, u16 *, 0x3A);
    spC = EaseInterpolate(4, M2C_FIELD(arg0, u16 *, 0x34), M2C_FIELD(arg0, u16 *, 0x36), M2C_FIELD(arg0, u16 *, 0x38), max);
    spC = spC & 0xFFFF;
    r11 = (s16)spC;
    half = (u16)(M2C_FIELD(arg0, u16 *, 0x40) >> 1);
    if (M2C_FIELD(arg0, u16 *, 0x3E) < half) {
        result2 = EaseInterpolate(4, -(s16)M2C_FIELD(arg0, s16 *, 0x3C), (s16)M2C_FIELD(arg0, s16 *, 0x3C), M2C_FIELD(arg0, s16 *, 0x38), half);
    } else {
        result2 = EaseInterpolate(1, (s16)M2C_FIELD(arg0, s16 *, 0x3C), -(s16)M2C_FIELD(arg0, s16 *, 0x3C), M2C_FIELD(arg0, u16 *, 0x3E) - half, half);
    }
    spC = result2 << 16;
    savedEngine = gCur3DSpriteEngine;
    loop = 0;
    while (loop < 2) {
        if (loop == 0) gCur3DSpriteEngine = g3DSpriteEngineMain; else gCur3DSpriteEngine = g3DSpriteEngineSub;
        if (Get3DSpriteTargetMode() == 0 && gCur3DSpriteEngine != g3DSpriteEngineMain) goto skip_update;
        if (Get3DSpriteTargetMode() == 1 && gCur3DSpriteEngine != g3DSpriteEngineSub) goto skip_update;
        if (Get3DSpriteTargetMode() == 3 && gCur3DSpriteEngine != savedEngine) goto skip_update;

        M2C_FIELD(arg0, s16 *, 0x20) = 0;
        spblk.c = r11;
        spblk.d = r11;
        spblk.e = 0;
        spblk.a = M2C_FIELD(arg0, s16 *, 0x4A);
        spblk.b = M2C_FIELD(arg0, s16 *, 0x4C);
        spblk.f0 = M2C_FIELD(arg0, s16 *, 0x4A) + M2C_FIELD(arg0, s16 *, 0x4E) + M2C_FIELD((void *)gCur3DSpriteEngine, s16 *, 0x3C);
        spblk.f1 = M2C_FIELD(arg0, s16 *, 0x4C) + M2C_FIELD(arg0, s16 *, 0x50) + M2C_FIELD((void *)gCur3DSpriteEngine, s16 *, 0x3E) + (spC >> 16);

        Build3DSpriteTransform(&spblk, (void *)M2C_FIELD((void *)gCur3DSpriteEngine, void **, 0) + 0x14);

        spblk.f0 = M2C_FIELD(arg0, s16 *, 0x4A);
        spblk.f1 = M2C_FIELD(arg0, s16 *, 0x4C);
        Build3DSpriteTransform(&spblk, (void *)M2C_FIELD((void *)gCur3DSpriteEngine, void **, 0) + 0x24);

        if (M2C_FIELD(arg0, u16 *, 0x44) > M2C_FIELD(arg0, u16 *, 0x42)) {
            M2C_FIELD(arg0, u16 *, 0x42) = M2C_FIELD(arg0, u16 *, 0x42) + 1;
            if (M2C_FIELD(arg0, u16 *, 0x42) == M2C_FIELD(arg0, u16 *, 0x44)) {
                CreateTimedSprite(0x1E, arg0);
                spr = Create3DSprite();
                M2C_FIELD(spr, u16 *, 0x3E) = 0x35C;
                {
                    s32 uu = M2C_FIELD(spr, u32 *, 0x40);
                    uu = (uu & ~0x3FC0000) | 0x2C0000;
                    M2C_FIELD(spr, u32 *, 0x40) = uu;
                }
                M2C_FIELD(spr, u8 **, 0x44) = (u8 *)data_ov004_02218cb0;
                M2C_FIELD(spr, u16 *, 0x3C) = 0x800;
                Slide3DSpriteOut(spr, 0x78, 0x60, 0x78, 0xC0, 0x1E);
                SpawnSoundEffectFullVolume(0xF8, 0x14);
            }
        }

        if (M2C_FIELD(arg0, u16 *, 0x48) > M2C_FIELD(arg0, u16 *, 0x46)) {
            M2C_FIELD(arg0, u16 *, 0x46) = M2C_FIELD(arg0, u16 *, 0x46) + 1;
            if ((M2C_FIELD(arg0, u16 *, 0x46) & 0x1F) == 1) {
                s32 t1 = NextRandomValue();
                s32 r8 = (t1 % 0xC0) + 0x20 - M2C_FIELD(arg0, s16 *, 0x4E);
                s32 t2 = NextRandomValue();
                s32 r9 = (t2 % 0x40) + 0x20 - M2C_FIELD(arg0, s16 *, 0x50);
                spr = CreateAnimatedSpriteObject(arg0);
                LoadCompressedSpriteAssetsFromNarc(spr, (void *)data_ov004_02218cb0, 0, 0, 0);
                M2C_FIELD(spr, s32 *, 0x34) = r8;
                M2C_FIELD(spr, s32 *, 0x38) = r9;
                M2C_FIELD(spr, s32 *, 0x3C) = 0;
                PlaySoundEffect(0xFA);
            }
            M2C_FIELD(arg0, u16 *, 0x4E) = (u16)EaseInterpolate(0, 0, 0x20, M2C_FIELD(arg0, u16 *, 0x46), M2C_FIELD(arg0, u16 *, 0x48));
            M2C_FIELD(arg0, u16 *, 0x50) = (u16)EaseInterpolate(0, 0, -96, M2C_FIELD(arg0, u16 *, 0x46), M2C_FIELD(arg0, u16 *, 0x48));
        }

        M2C_FIELD(arg0, u16 *, 0x52) = M2C_FIELD(arg0, u16 *, 0x52) + 1;
        {
            u16 c = M2C_FIELD(arg0, u16 *, 0x52);
            void *eng = (void *)gCur3DSpriteEngine;
            u16 h;
            h = c >> 1;
            h = 0 - h;
            M2C_FIELD(eng, u16 *, 0x38) = h;
            h = c >> 2;
            M2C_FIELD(eng, u16 *, 0x40) = h;
            h = c >> 2;
            h = 0 - h;
            M2C_FIELD(eng, u16 *, 0x3A) = h;
            h = c >> 1;
            M2C_FIELD(eng, u16 *, 0x42) = h;
        }
        loop++;

skip_update:
        ;
    }
    gCur3DSpriteEngine = savedEngine;
    return 0;
}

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

