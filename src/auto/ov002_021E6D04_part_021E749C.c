/* Split from ov002_021E6D04.c; original range 0x021E749C–0x021E77DC. */
#include "common.h"
#include "ov002_panel.h"
typedef struct { u16 b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,b6:1,b7:1,b8:1,b9:1,b10:1,b11:1,b12:1,b13:1,b14:1,b15:1; } SetupFlags;
typedef struct { u8 low:4; u8 high:4; } NibbleFlags;

typedef struct BattleEffectEvent {
    s16 frame;
    u8 unit : 3;
    u8 effect : 3;
    u8 flag : 1;
    u8 skip : 1;
    u8 padding;
} BattleEffectEvent;

typedef struct BattleEffectUnitView {
    u8 pad0[8];
    void *units[8];
    u8 pad28[3];
    u8 remaining;
} BattleEffectUnitView;

typedef struct BattleEffectArmy {
    u8 pad0[0x1c];
    void *variants[1];
} BattleEffectArmy;

typedef struct BattleEffectSettings {
    u8 pad0[4];
    BattleEffectArmy *army;
    u8 pad8[0xb];
    u8 variant;
    u8 pad14[4];
} BattleEffectSettings;
/* One side of the ov002 battle scene's loaded resources: six file handles.  The
 * two sides are 0x64-byte entries of the scene's resource table. */
typedef struct BattleSideResources {
    void *handle[6]; /* +0x00 handles, allocated by the scene's resource setup */
    u8 pad18[0x4c];
} BattleSideResources;
static inline u8 IsEntryReady(void *p) {
s32 ready=1;
if(M2C_FIELD(p,u8 *,1)!=0) {
if(((NibbleFlags *)(p+3))->high!=0) {
if(M2C_FIELD(p,u8 *,0)==M2C_FIELD(p,u8 *,1)) goto done;
}
ready=0;
}
done:
return ready ? 1 : 0;
}

/* Free both sides' battle-scene resource handles and clear them. */
void ReleaseBattleSceneResources(void *arg0);

#pragma opt_common_subs off
/* Sets up the ov002 battle scene: loads both players' settings and status
 * panels, initialises each side's battle unit view and its character effects,
 * then configures the background/3D-sprite control registers. */
void InitBattleScene(void *state);
#pragma opt_common_subs reset
void EndBattleScene(void *);
void StepBattleSceneSetup(void *);
void StepBattleSceneHoldPhase(void *);
/* Per-frame update of the battle scene: steps the scene animation once (twice
   while R is held, every other frame while L is held) and, once the scene is
   ready, ends it on A/B/START or a touch. */
void UpdateBattleScene(void *state);

/* One frame of the battle scene's animation: run the current phase (setup,
 * slide-in, hold or effects), step both players' unit views, then end the scene
 * after its delay unless the scene is a demo. */
void StepBattleScene(void *state);

/* Battle-scene setup phase: leave setup and begin the panels' slide-in. */
void StepBattleSceneSetup(void *state);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_ov002_021e712c(void *arg0);
/* Battle-scene hold phase: count off the 32 frames the posed scene is held, then
 * move on to the effect-script phase. */
void StepBattleSceneHoldPhase(void *state);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void func_ov002_021e749c(void *arg0) {
    extern u8 gEffectVariants[];
    extern M2C_UNK gUnitViews, gPlayerSettings, gOv002EffectResources;
    void SpawnEffectNodeForEvent(void *, s32, s32, s32, s32);
    void func_ov002_021e97d8(void *, s32, s32, s32);
    void Ov002_StartUnitViewGauge(void *);
    void PlayOtherSlotStartSound(s32);
    void UpdateSlotEffectSound(s32, s32);
    BattleEffectEvent *event;
    s32 side, i;
    u8 *variants;
    BattleEffectUnitView *view;

    if (M2C_FIELD(arg0, u32 *, 0) == 1) {
        variants = gEffectVariants;
        view = (BattleEffectUnitView *)&gUnitViews;
        side = 0;
        do {
            i = 0;
            event = (BattleEffectEvent *)(variants + 0x36);
            do {
                s32 frame = event->frame;
                if (frame == -1) break;
                if (!event->skip) {
                    SpawnEffectNodeForEvent(view->units[event->unit],
                                       frame - 1, 1, (s8)event->effect, (s8)event->flag);
                }
                i++;
                event++;
            } while (i < 5);
            side++;
            variants += 0x68;
            view++;
        } while (side < 2);
    }

    if (M2C_FIELD(arg0, u32 *, 0) < (u32)-1) {
        M2C_FIELD(arg0, u32 *, 0)++;
    }
    variants = gEffectVariants;
    view = (BattleEffectUnitView *)&gUnitViews;
    side = 0;
    do {
        i = 0;
        event = (BattleEffectEvent *)(variants + 0x22);
        do {
            if (event->frame == -1) break;
            if (event->frame == M2C_FIELD(arg0, u32 *, 0)) {
                func_ov002_021e97d8(view->units[event->unit], 0, 0, 0);
            }
            i++;
            event++;
        } while (i < 5);

        event = (BattleEffectEvent *)(variants + 0x36);
        i = 0;
        do {
            if (event->frame == -1) break;
            if (event->frame == M2C_FIELD(arg0, u32 *, 0)) {
                BattleEffectSettings *settings = (BattleEffectSettings *)&gPlayerSettings;
                s32 variantSide = side == 0;
                s32 armySide = side == 0;
                if (!settings[armySide].army->variants[(u32)settings[variantSide].variant]) {
                    Ov002_StartUnitViewGauge(view);
                }
                if (!event->skip) {
                    func_ov002_021e97d8(view->units[event->unit], 1,
                                       (s8)event->effect, (s8)event->flag);
                    if (((BattleSideResources *)&gOv002EffectResources)[side == 0].handle[2]) {
                        PlayOtherSlotStartSound(side);
                    }
                }
            }
            i++;
            event++;
        } while (i < 5);

        event = (BattleEffectEvent *)(variants + 0x4a);
        i = 0;
        do {
            if (event->frame == -1) break;
            if (event->frame == M2C_FIELD(arg0, u32 *, 0)) {
                BattleEffectSettings *settings = (BattleEffectSettings *)&gPlayerSettings;
                s32 variantSide = side == 0;
                s32 armySide = side == 0;
                if (settings[armySide].army->variants[(u32)settings[variantSide].variant]) {
                    Ov002_StartUnitViewGauge(view);
                }
                func_ov002_021e97d8(view->units[event->unit], 2,
                                   (s8)event->effect, (s8)event->flag);
                if (event->flag) {
                    UpdateSlotEffectSound(side, --view->remaining);
                }
            }
            i++;
            event++;
        } while (i < 5);
        side++;
        variants += 0x68;
        view++;
    } while (side < 2);
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* AreUnitViewsReady: 1 once the battle scene's unit views have finished loading —
   when gPlayerSettings+0x2C is set, unit view 0 must be ready, and when
   gPlayerSettings+0x14 is set, unit view 1 must be ready.  The caller waits on
   this before it finishes the scene transition. */
s32 AreUnitViewsReady(void *state);

/* Once the battle scene may be ended and its unit views have settled, count the
 * frames it has been endable for and end it after the last one. */
void StepBattleSceneEndDelay(void *state);

/* Draw one frame of the battle scene on the main screen: pick the screen's
 * unit view (the one of the country on that screen, which the screen swap
 * decides) and draw its unit models. */
void DrawBattleSceneUnitView(void);

/* End the battle scene: clear its ready flag and resume the battle screen's animation. */
void EndBattleScene(void *state);

/* Tears the ov002 battle scene down: destroys both sides' battle unit views,
 * frees the scene's effect-resource table and stops the sound player. */
void TeardownBattleScene(void);

/* True while the battle scene is still in its intro, i.e. while it is being set
 * up or sliding in, before the posed scene is held and its effects played. */
u8 IsBattleSceneIntro(void *state);

/* Pick the unit-set variant index for one side (0 or 1) of the battle `settings`:
 * the side's unit-set definition selects it (type 1 -> 0x1F, type 2 -> 0x3C,
 * type 3 -> 0x59), with 2 as the default. */
s32 Ov002_SelectUnitSetVariant(M2C_UNK settings, M2C_UNK side);

/* Pick the alternative unit-set variant index for one side (0 or 1) of the battle
 * `settings`: its unit-set definition type selects the variant (1 -> 0x21,
 * 2 -> 0x3E, 3 -> 0x5B), with 4 as the default. */
s32 Ov002_SelectUnitSetVariantAlt(M2C_UNK settings, M2C_UNK side);

#pragma scheduling off
#pragma scheduling reset
/* Set up both players' battle settings for the scene: point each side at its
 * army and unit-set definitions, choose the animation variant for certain CO
 * types, then fix up the active player, stat pairs and cursor slots. */
void SetupPlayerSettings(void *settings);
