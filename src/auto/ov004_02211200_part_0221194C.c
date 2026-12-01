/* Split from ov004_02211200.c; original range 0x0221194C–0x02211EE8. */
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

void LoadUraEffectAssets(M2C_UNK arg0, M2C_UNK *arg1) {
    M2C_UNK OffsetTileIndices(s32, u16, M2C_UNK);
    u32 Get3DSpriteLayerSize(u8, M2C_UNK);
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK StringFormat(void *, void *, void *);
    M2C_UNK OpenNarcArchive(M2C_UNK *);
    M2C_UNK CloseNarcArchive();
    M2C_UNK LoadNarcFileDecompressed(M2C_UNK *, s32);
    M2C_UNK LoadNarcFileToSpriteBuffer(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK LoadNarcFileToBGExtPltt(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Apply3DSpriteLayout(u16 *);
    s32 Get3DSpriteTargetMode();
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    extern M2C_UNK data_ov004_02218bac;
    extern M2C_UNK data_ov004_02218cf8;
    extern M2C_UNK data_ov004_02218d00;
    extern M2C_UNK data_ov004_02218d10;
    extern M2C_UNK data_ov004_02218d1c;
    extern M2C_UNK data_ov004_02218d28;
    extern M2C_UNK data_ov004_02218d34;
    extern M2C_UNK data_ov004_02218d40;
    extern M2C_UNK data_ov004_02218d48;
    extern M2C_UNK data_ov004_02218d50;
    extern M2C_UNK data_ov004_02218d58;
    extern M2C_UNK data_ov004_02218d60;
    extern M2C_UNK data_ov004_02218d6c;
    extern M2C_UNK data_ov004_02218d78;
    extern M2C_UNK data_ov004_02218d84;
    u8 buffer[32];
    u16 config[6];u16 b,a,d,c,e,f;
    u16 *volatile sp3C;
    u16 *volatile sp38;
    u16 *volatile sp34;
    u16 *volatile sp30;
    u16 *volatile sp2C;
    u16 *volatile sp28;
    u16 *volatile sp24;
    u16 *volatile sp20;
    u16 *volatile sp1C;
    u16 *volatile sp18;
    u16 *volatile sp14;
    u16 *volatile sp10;
    u16 *volatile spC;
    u16 *volatile sp8;
    u16 *volatile sp4;
    u16 *volatile sp0;
    u16 *temp_r0;
    u16 *temp_r0_10;
    u16 *temp_r0_11;
    u16 *temp_r0_12;
    u16 *temp_r0_13;
    u16 *temp_r0_14;
    u16 *temp_r0_15;
    u16 *temp_r0_16;
    u16 *temp_r0_2;
    u16 *temp_r0_3;
    u16 *temp_r0_4;
    u16 *temp_r0_5;
    u16 *temp_r0_6;
    u16 *temp_r0_7;
    u16 *temp_r0_8;
    u16 *temp_r0_9;
    s32 temp_r8;
    s32 var_r9;
    s32 var_r0;

    var_r9 = 0;
a=M2C_FIELD(&data_ov004_02218bac,u16 *,0);b=M2C_FIELD(&data_ov004_02218bac,u16 *,2);
config[0]=a;config[1]=b;
d=M2C_FIELD(&data_ov004_02218bac,u16 *,6);c=M2C_FIELD(&data_ov004_02218bac,u16 *,4);
config[3]=d;config[2]=c;
e=M2C_FIELD(&data_ov004_02218bac,u16 *,8);f=M2C_FIELD(&data_ov004_02218bac,u16 *,10);
config[4]=e;config[5]=f;
    temp_r8=gCur3DSpriteEngine;
    do {
        if (var_r9 == 0) {
            var_r0 = g3DSpriteEngineMain;
        } else {
            var_r0 = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = var_r0;
        if (((Get3DSpriteTargetMode() != 0) || (gCur3DSpriteEngine == g3DSpriteEngineMain)) && ((Get3DSpriteTargetMode() != 1) || (gCur3DSpriteEngine == g3DSpriteEngineSub)) && ((Get3DSpriteTargetMode() != 3) || (gCur3DSpriteEngine == temp_r8))) {
            Apply3DSpriteLayout(config);
            SetFileDirectory(&data_ov004_02218cf8);
            OpenNarcArchive(&data_ov004_02218d00);
            LoadNarcFileDecompressed(&data_ov004_02218d10, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xC));
            LoadNarcFileToSpriteBuffer(&data_ov004_02218d1c, 0, 0x20);
            LoadNarcFileDecompressed(&data_ov004_02218d28, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20));
            LoadNarcFileDecompressed(&data_ov004_02218d34, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24));
            CloseNarcArchive();
            StringFormat(buffer, &data_ov004_02218d40, arg1);
            OpenNarcArchive(buffer);
            StringFormat(buffer, &data_ov004_02218d48, arg1);
            LoadNarcFileDecompressed(buffer, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x14));
            StringFormat(buffer, &data_ov004_02218d50, arg1);
            LoadNarcFileDecompressed(buffer, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28));
            StringFormat(buffer, &data_ov004_02218d58, arg1);
            LoadNarcFileToBGExtPltt(buffer, 2, 0, 0x200);
            OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28), (u16)Get3DSpriteLayerSize((u8) ((u32) (*M2C_FIELD(gCur3DSpriteEngine, u16 **, 0) << 0x1D) >> 0x1D), 2), 0);
            CloseNarcArchive();
            OpenNarcArchive(&data_ov004_02218d60);
            LoadNarcFileDecompressed(&data_ov004_02218d6c, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x18));
            LoadNarcFileDecompressed(&data_ov004_02218d78, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C));
            LoadNarcFileToBGExtPltt(&data_ov004_02218d84, 3, 0x200, 0x200);
            OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C), (u16)Get3DSpriteLayerSize((u8) ((u32) (*M2C_FIELD(gCur3DSpriteEngine, u16 **, 0) << 0x1D) >> 0x1D), 3), 0x1000);
            CloseNarcArchive();
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x38) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x40) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3A) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x42) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3C) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x44) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3E) = 0;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x46) = 0;
            temp_r0 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp3C = (u16*)((u8*)temp_r0+0x12);
            *sp3C = (s16) ((*sp3C & ~0xC0) | 0x40);
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x51) = 4;
            M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x52) = 0xC;
            temp_r0_2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp38 = (u16*)((u8*)temp_r0_2+0x12);
            *sp38 = (s16) (*sp38 & ~1);
            temp_r0_3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp34 = (u16*)((u8*)temp_r0_3+0x12);
            *sp34 = (s16) (*sp34 | 2);
            temp_r0_4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp30 = (u16*)((u8*)temp_r0_4+0x12);
            *sp30 = (s16) (*sp30 & ~4);
            temp_r0_5 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp2C = (u16*)((u8*)temp_r0_5+0x12);
            *sp2C = (s16) (*sp2C & ~8);
            temp_r0_6 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp28 = (u16*)((u8*)temp_r0_6+0x12);
            *sp28 = (s16) (*sp28 & ~0x10);
            temp_r0_7 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp24 = (u16*)((u8*)temp_r0_7+0x12);
            *sp24 = (s16) (*sp24 & ~0x100);
            temp_r0_8 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp20 = (u16*)((u8*)temp_r0_8+0x12);
            *sp20 = (s16) (*sp20 & ~0x200);
            temp_r0_9 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp1C = (u16*)((u8*)temp_r0_9+0x12);
            *sp1C = (s16) (*sp1C & ~0x400);
            temp_r0_10 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp18 = (u16*)((u8*)temp_r0_10+0x12);
            *sp18 = (s16) (*sp18 | 0x800);
            temp_r0_11 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp14 = (u16*)((u8*)temp_r0_11+0x12);
            *sp14 = (s16) (*sp14 & ~0x1000);
            M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 1);
            M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
            M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 4);
            M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 8);
            temp_r0_12 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp10 = temp_r0_12;
            *sp10 = *sp10 & ~0x10;
            temp_r0_13 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            spC = temp_r0_13;
            *spC = *spC | 0x20;
            temp_r0_14 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp8 = temp_r0_14;
            *sp8 = *sp8 | 0x40;
            temp_r0_15 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp4 = temp_r0_15;
            *sp4 = *sp4 | 0x80;
            temp_r0_16 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp0 = temp_r0_16;
            *sp0 = *sp0 | 0x100;
        }
        var_r9 += 1;
    } while (var_r9 < 2);
    gCur3DSpriteEngine = temp_r8;
}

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

