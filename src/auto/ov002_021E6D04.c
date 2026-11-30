/* 17 functions from 0x021E6D04 to 0x021E7C84 (ov002), found by ds-decomp. */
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
void ReleaseBattleSceneResources(void *arg0) {
    M2C_UNK HeapFreeBlock();
    s32 side;
    BattleSideResources *resources;

    side = 0;
    resources = arg0;
    do {
        if (resources->handle[0] != 0) {
            HeapFreeBlock(resources->handle[0]);
            resources->handle[0] = 0;
        }
        if (resources->handle[1] != 0) {
            HeapFreeBlock(resources->handle[1]);
            resources->handle[1] = 0;
        }
        if (resources->handle[2] != 0) {
            HeapFreeBlock(resources->handle[2]);
            resources->handle[2] = 0;
        }
        if (resources->handle[3] != 0) {
            HeapFreeBlock(resources->handle[3]);
            resources->handle[3] = 0;
        }
        if (resources->handle[4] != 0) {
            HeapFreeBlock(resources->handle[4]);
            resources->handle[4] = 0;
        }
        if (resources->handle[5] != 0) {
            HeapFreeBlock(resources->handle[5]);
            resources->handle[5] = 0;
        }
        side += 1;
        resources = (BattleSideResources *)((u8 *)resources + 0x64);
    } while (side < 2);
}

#pragma opt_common_subs off
/* Sets up the ov002 battle scene: loads both players' settings and status
 * panels, initialises each side's battle unit view and its character effects,
 * then configures the background/3D-sprite control registers. */
void InitBattleScene(void *state) {
    void SetupPlayerSettings(void *);
    void PlayerPanels_Setup(void *);
    void PlayerPanels_Init(void *);
    void InitBattleUnitView(void *);
    void LoadBattleCountryGraphics(void *);
    void func_020af7ac(void);
    void LoadEffectSoundGroups(void);
    void func_ov002_021e8738(void *);
    void Ov002_SetUnitViewY(void *, s32);
    void SetUnitViewScale(void *, s32);
    void Init3DRendering(void);
    extern M2C_UNK gPlayerSettings;
    extern u8 gEffectVariants[];
    extern M2C_UNK gUnitViews;
    extern M2C_UNK gOv002EffectResources;
    extern void *g3DSpriteBankMain;

    SetupPlayerSettings(&gPlayerSettings);
    PlayerPanels_Setup(gEffectVariants);
    PlayerPanels_Init(gEffectVariants);

    {
        s32 side = 0;
        void *unitView = &gUnitViews;
        do {
            InitBattleUnitView(unitView);
            side++;
            unitView = (u8 *)unitView + 0x2C;
        } while (side < 2);
    }

    LoadBattleCountryGraphics(&gOv002EffectResources);
    func_020af7ac();
    LoadEffectSoundGroups();

    {
        void *unitView = &gUnitViews;
        void *settings = &gPlayerSettings;
        s32 side = 0;
        M2C_FIELD(state, u8 *, 8) = (u8)side;
        M2C_FIELD(state, s32 *, 0) = side;
        M2C_FIELD(state, s32 *, 4) = side;
        M2C_FIELD(state, u8 *, 9) = (u8)side;

        do {
            func_ov002_021e8738(unitView);
            Ov002_SetUnitViewY(unitView, -0x50);
            {
                void *player = M2C_FIELD(settings, void **, 4);
                if (M2C_FIELD(player, u8 *, 0x3D) == 2) {
                    if (M2C_FIELD(unitView, u8 *, 0x2A) != 0) {
                        SetUnitViewScale(unitView, 0x200);
                    }
                }
            }
            side++;
            unitView = (u8 *)unitView + 0x2C;
            settings = (u8 *)settings + 0x18;
        } while (side < 2);
    }


    {
        volatile u16 *ctrlReg;
        M2C_FIELD(g3DSpriteBankMain, u16 *, 0) = (u16)(M2C_FIELD(g3DSpriteBankMain, u16 *, 0) | 0x10);
        M2C_FIELD(g3DSpriteBankMain, u16 *, 0) = (u16)(M2C_FIELD(g3DSpriteBankMain, u16 *, 0) & ~0x20);
        M2C_FIELD(g3DSpriteBankMain, u16 *, 0) = (u16)(M2C_FIELD(g3DSpriteBankMain, u16 *, 0) | 0x40);
        M2C_FIELD(g3DSpriteBankMain, u16 *, 0) = (u16)(M2C_FIELD(g3DSpriteBankMain, u16 *, 0) | 0x80);
        M2C_FIELD(g3DSpriteBankMain, u16 *, 0) = (u16)(M2C_FIELD(g3DSpriteBankMain, u16 *, 0) | 0x100);
        M2C_FIELD(g3DSpriteBankMain, u16 *, 0x12) = (u16)((M2C_FIELD(g3DSpriteBankMain, u16 *, 0x12) & ~0xC0) | 0x40);
        M2C_FIELD(g3DSpriteBankMain, u8 *, 0x51) = 0x10;
        M2C_FIELD(g3DSpriteBankMain, u8 *, 0x52) = 0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b0=1;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b1=0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b2=1;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b3=0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b4=0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b5=0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b8=0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b9=0;
        ctrlReg = (volatile u16 *)0x4000060;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b10=1;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b11=1;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b12=0;
        ((SetupFlags *)((u8 *)g3DSpriteBankMain+0x12))->b13=0;
        ctrlReg[0] = (u16)((ctrlReg[0] & ~0x3000) | 0x8);
    }


    Init3DRendering();
}
#pragma opt_common_subs reset
void EndBattleScene(void *);
void StepBattleSceneSetup(void *);
void StepBattleSceneHoldPhase(void *);
/* Per-frame update of the battle scene: steps the scene animation once (twice
   while R is held, every other frame while L is held) and, once the scene is
   ready, ends it on A/B/START or a touch. */
void UpdateBattleScene(void *state) {
    void StepBattleScene(void *);
    extern u8 gDemoBattle;
    extern KeyState *gKeyState;
    extern u32 gFrameCounter;
    extern void *gTouchState;
    if (gDemoBattle) return;
    if (gKeyState->held & KEY_L) {
        if (gFrameCounter & 1) StepBattleScene(state);
    } else if (gKeyState->held & KEY_R) {
        StepBattleScene(state); StepBattleScene(state);
    } else StepBattleScene(state);
    if (!M2C_FIELD(state, u8 *, 9)) return;
    if ((gKeyState->pressed & (KEY_A | KEY_B | KEY_START)) || M2C_FIELD(gTouchState, u8 *, TOUCH_STARTED)) EndBattleScene(state);
}

/* One frame of the battle scene's animation: run the current phase (setup,
 * slide-in, hold or effects), step both players' unit views, then end the scene
 * after its delay unless the scene is a demo. */
void StepBattleScene(void *state) {
void func_ov002_021e712c(void *);
void func_ov002_021e749c(void *);
void StepUnitView(void *);
void TickSlotSoundDelays(void);
void StepBattleSceneEndDelay(void *);
extern M2C_UNK gUnitViews;
extern M2C_UNK gUnitViewsP2;
extern u8 gDemoBattle;
switch(M2C_FIELD(state,u8 *,BATTLE_SCENE_PHASE)) {
case BATTLE_SCENE_PHASE_SETUP: StepBattleSceneSetup(state); break;
case BATTLE_SCENE_PHASE_SLIDE_IN: func_ov002_021e712c(state); break;
case BATTLE_SCENE_PHASE_HOLD: StepBattleSceneHoldPhase(state); break;
case BATTLE_SCENE_PHASE_EFFECTS: func_ov002_021e749c(state); break;
}
StepUnitView(&gUnitViews);
StepUnitView(&gUnitViewsP2);
TickSlotSoundDelays();
if(gDemoBattle) return;
StepBattleSceneEndDelay(state);
}

/* Battle-scene setup phase: leave setup and begin the panels' slide-in. */
void StepBattleSceneSetup(void *state) {
    M2C_FIELD(state, u8 *, BATTLE_SCENE_PHASE) = BATTLE_SCENE_PHASE_SLIDE_IN;
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_ov002_021e712c(void *arg0) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    void SetUnitViewX(void *, s32);
    void Ov002_SetUnitViewY(void *, s32);
    void SetUnitViewScale(void *, s32);
    extern s32 gUnitViews, gUnitViewsP2, gPlayerSettings;
    extern void *g3DSpriteBankMain, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
    s32 v, i, j;

    // Advance transition timer and interpolate panel/sprite positions and alpha
    M2C_FIELD(arg0, s32 *, 0)++;
    v = EaseInterpolate(4, -256, 0, M2C_FIELD(arg0, s32 *, 0), 32);
    SetUnitViewX(&gUnitViews, v);
    SetUnitViewX(&gUnitViewsP2, v);
    v = EaseInterpolate(0, 16, 0, M2C_FIELD(arg0, s32 *, 0), 32);
    M2C_FIELD(g3DSpriteBankMain, u8 *, 0x51) = v;
    M2C_FIELD(g3DSpriteBankMain, u8 *, 0x52) = 16 - v;
    v = EaseInterpolate(4, -80, 0, M2C_FIELD(arg0, s32 *, 0), 32);
    Ov002_SetUnitViewY(&gUnitViews, v);
    Ov002_SetUnitViewY(&gUnitViewsP2, v);
    v = EaseInterpolate(0, 512, 256, M2C_FIELD(arg0, s32 *, 0), 32);
    if (M2C_FIELD(M2C_FIELD(&gPlayerSettings, void **, 4), u8 *, 0x3D) == 2 && M2C_FIELD(&gUnitViews, u8 *, 0x2A)) {
        SetUnitViewScale(&gUnitViews, (u16)v);
    }
    if (M2C_FIELD(M2C_FIELD(&gPlayerSettings, void **, 28), u8 *, 0x3D) == 2 && M2C_FIELD(&gUnitViews, u8 *, 0x56)) {
        SetUnitViewScale(&gUnitViewsP2, (u16)v);
    }
    if (M2C_FIELD(arg0, s32 *, 0) != 32) {
        return;
    }
    M2C_FIELD(g3DSpriteBankMain, u16 *, 0) |= 16;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 0) &= ~32;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 0) &= ~64;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 0) |= 128;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 0) |= 256;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 0x12) = (M2C_FIELD(g3DSpriteBankMain, u16 *, 0x12) & ~0xC0) | 0x40;
    M2C_FIELD(g3DSpriteBankMain, u8 *, 0x51) = 16;
    M2C_FIELD(g3DSpriteBankMain, u8 *, 0x52) = 16;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b0 = 1;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b1 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b2 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b3 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b4 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b5 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b8 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b9 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b10 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b11 = 1;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b12 = 0;
    ((SetupFlags *)((u8 *)g3DSpriteBankMain + 0x12))->b13 = 0;
    i = 0;
    j = 0;
    do {
        M2C_FIELD((u8 *)0x6007800 + j * 2, u16 *, 0) = M2C_FIELD((u8 *)M2C_FIELD(g3DSpriteEngineMain, void **, 0x2C) + j * 2, u16 *, 0x3E) ^ 0x400;
        M2C_FIELD((u8 *)0x6007800 + j * 2, u16 *, 0x3E) = M2C_FIELD(M2C_FIELD(g3DSpriteEngineMain, void **, 0x2C), u16 *, j * 2) ^ 0x400;
        M2C_FIELD((u8 *)0x600f800 + j * 2, u16 *, 0) = M2C_FIELD((u8 *)M2C_FIELD(g3DSpriteEngineSub, void **, 0x2C) + j * 2, u16 *, 0x3E) ^ 0x400;
        M2C_FIELD((u8 *)0x600f800 + j * 2, u16 *, 0x3E) = M2C_FIELD(M2C_FIELD(g3DSpriteEngineSub, void **, 0x2C), u16 *, j * 2) ^ 0x400;
        i++;
        j += 32;
    } while (i < 32);
    M2C_FIELD(arg0, u8 *, 8) = 2;
    M2C_FIELD(arg0, s32 *, 0) = 0;
}
/* Battle-scene hold phase: count off the 32 frames the posed scene is held, then
 * move on to the effect-script phase. */
void StepBattleSceneHoldPhase(void *state) {
    s32 frame;

    frame = M2C_FIELD(state, s32 *, BATTLE_SCENE_FRAME) + 1;
    M2C_FIELD(state, s32 *, BATTLE_SCENE_FRAME) = frame;
    if (frame != 32) {
        return;
    }
    M2C_FIELD(state, s8 *, BATTLE_SCENE_PHASE) = BATTLE_SCENE_PHASE_EFFECTS;
    M2C_FIELD(state, s32 *, BATTLE_SCENE_FRAME) = 0;
}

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
s32 AreUnitViewsReady(void *state) {
extern M2C_UNK gPlayerSettings,gUnitViews;
if(M2C_FIELD(&gPlayerSettings,u8 *,0x2c)) {
if(!IsEntryReady(&gUnitViews)) return 0;
}
if(M2C_FIELD(&gPlayerSettings,u8 *,0x14)) {
if(!IsEntryReady((void *)&gUnitViews+0x2c)) return 0;
}
return 1;
}

/* Once the battle scene may be ended and its unit views have settled, count the
 * frames it has been endable for and end it after the last one. */
void StepBattleSceneEndDelay(void *state) {
    s32 AreUnitViewsReady(void *);
    s32 frames;

    if (!M2C_FIELD(state, u8 *, BATTLE_SCENE_READY)) return;
    if (!AreUnitViewsReady(state)) return;
    frames = M2C_FIELD(state, s32 *, BATTLE_SCENE_END_DELAY) + 1;
    M2C_FIELD(state, s32 *, BATTLE_SCENE_END_DELAY) = frames;
    if (frames != BATTLE_SCENE_END_FRAMES) return;
    EndBattleScene(state);
}

/* Draw one frame of the battle scene on the main screen: pick the screen's
 * unit view (the one of the country on that screen, which the screen swap
 * decides) and draw its unit models. */
void DrawBattleSceneUnitView(void) {
    M2C_UNK SetupSprite3DScene();
    M2C_UNK GX_PopMatrixAndSwapBuffers();
    M2C_UNK SetGxPolygonAttr(M2C_UNK, M2C_UNK);
    s32 IsBattleScreenSwapped(M2C_UNK *);
    M2C_UNK func_ov002_021e8984(s32);
    extern M2C_UNK gBattleSpriteState;
    extern M2C_UNK gPlayerSettings;
    extern M2C_UNK gUnitViews;
    s32 otherCountry;

    SetupSprite3DScene();
    SetGxPolygonAttr(0, 0x1F);
    if (IsBattleScreenSwapped(&gBattleSpriteState) != 0) {
        func_ov002_021e8984((M2C_FIELD(&gPlayerSettings, u8 *, VERSUS_DATA_COUNTRY) * 0x2C) + (s32) &gUnitViews);
    } else {
        if (M2C_FIELD(&gPlayerSettings, u8 *, VERSUS_DATA_COUNTRY) == 0) {
            otherCountry = 1;
        } else {
            otherCountry = 0;
        }
        func_ov002_021e8984((otherCountry * 0x2C) + (s32) &gUnitViews);
    }
    GX_PopMatrixAndSwapBuffers();
}

/* End the battle scene: clear its ready flag and resume the battle screen's animation. */
void EndBattleScene(void *state) {
    M2C_UNK ResumeBattleScreenAnimation();
    M2C_FIELD(state, u8 *, BATTLE_SCENE_READY) = 0;
    ResumeBattleScreenAnimation();
}

/* Tears the ov002 battle scene down: destroys both sides' battle unit views,
 * frees the scene's effect-resource table and stops the sound player. */
void TeardownBattleScene(void) {
    void DestroyBattleUnitView(void *);
    void StopSoundPlayer(void);
    extern M2C_UNK gUnitViews;
    extern M2C_UNK gOv002EffectResources;
    s32 side;
    void *unitView;

    unitView = &gUnitViews;
    side = 0;
    do {
        DestroyBattleUnitView(unitView);
        side++;
        unitView = (u8 *)unitView + UNIT_VIEW_SIZE;
    } while (side < 2);
    ReleaseBattleSceneResources(&gOv002EffectResources);
    StopSoundPlayer();
}

/* True while the battle scene is still in its intro, i.e. while it is being set
 * up or sliding in, before the posed scene is held and its effects played. */
u8 IsBattleSceneIntro(void *state) {
    u8 intro;

    if ((u32) M2C_FIELD(state, u8 *, BATTLE_SCENE_PHASE) <= BATTLE_SCENE_PHASE_SLIDE_IN) {
        intro = 1;
    } else {
        intro = 0;
    }
    return intro;
}

/* Pick the unit-set variant index for one side (0 or 1) of the battle `settings`:
 * the side's unit-set definition selects it (type 1 -> 0x1F, type 2 -> 0x3C,
 * type 3 -> 0x59), with 2 as the default. */
s32 Ov002_SelectUnitSetVariant(M2C_UNK settings, M2C_UNK side) {
    s32 IsUnitSetDefinitionType1();
    s32 IsUnitSetDefinitionType2(M2C_UNK, M2C_UNK);
    s32 IsUnitSetDefinitionType3(M2C_UNK, M2C_UNK);
    if (IsUnitSetDefinitionType1() != 0) {
        return 0x1F;
    }
    if (IsUnitSetDefinitionType2(settings, side) != 0) {
        return 0x3C;
    }
    if (IsUnitSetDefinitionType3(settings, side) != 0) {
        return 0x59;
    }
    return 2;
}

/* Pick the alternative unit-set variant index for one side (0 or 1) of the battle
 * `settings`: its unit-set definition type selects the variant (1 -> 0x21,
 * 2 -> 0x3E, 3 -> 0x5B), with 4 as the default. */
s32 Ov002_SelectUnitSetVariantAlt(M2C_UNK settings, M2C_UNK side) {
    if (IsUnitSetDefinitionType1() != 0) {
        return 0x21;
    }
    if (IsUnitSetDefinitionType2(settings, side) != 0) {
        return 0x3E;
    }
    if (IsUnitSetDefinitionType3(settings, side) != 0) {
        return 0x5B;
    }
    return 4;
}

#pragma scheduling off
#pragma scheduling reset
/* Set up both players' battle settings for the scene: point each side at its
 * army and unit-set definitions, choose the animation variant for certain CO
 * types, then fix up the active player, stat pairs and cursor slots. */
void SetupPlayerSettings(void *settings) {
    extern M2C_UNK gPlayerSettings;
    extern u8 data_ov002_021f1134[];
extern u8 gDemoBattle;
    extern u8 data_ov002_021f1bf4[];
    u8 IsSideUnitSetType2(s32, s32);
    s32 Ov002_SelectUnitSetVariant(M2C_UNK, M2C_UNK);
    u8 IsSideUnitSetKind3(s32, s32);
    s32 Ov002_SelectUnitSetVariantAlt(M2C_UNK, M2C_UNK);

    M2C_FIELD(settings, void **, 0x4) = (void *)(data_ov002_021f1134 + M2C_FIELD(&gPlayerSettings, u8 *, 0xc) * 64);
    M2C_FIELD(settings, void **, 0x1c) = (void *)(data_ov002_021f1134 + M2C_FIELD(&gPlayerSettings, u8 *, 0x24) * 64);
    M2C_FIELD(settings, void **, 0x8) = (void *)(data_ov002_021f1bf4 + M2C_FIELD(&gPlayerSettings, u8 *, 0x10) * 0x24);
    M2C_FIELD(settings, void **, 0x20) = (void *)(data_ov002_021f1bf4 + M2C_FIELD(&gPlayerSettings, u8 *, 0x28) * 0x24);

    if (M2C_FIELD(M2C_FIELD(settings, void **, 0x4), u8 *, 0x3d) == 2) {
        if (IsSideUnitSetType2((s32)settings, 0) == 0) {
            u8 variant = Ov002_SelectUnitSetVariant((M2C_UNK)settings, 0);
            M2C_FIELD(&gPlayerSettings, u8 *, 0x10) = variant;
        }
    }
    if (M2C_FIELD(M2C_FIELD(settings, void **, 0x1c), u8 *, 0x3d) == 2) {
        if (IsSideUnitSetType2((s32)settings, 1) == 0) {
            u8 variant = Ov002_SelectUnitSetVariant((M2C_UNK)settings, 1);
            M2C_FIELD(&gPlayerSettings, u8 *, 0x28) = variant;
        }
    }
    if (M2C_FIELD(M2C_FIELD(settings, void **, 0x4), u8 *, 0x3d) == 3) {
        if (IsSideUnitSetKind3((s32)settings, 0) == 0) {
            u8 variant = Ov002_SelectUnitSetVariantAlt((M2C_UNK)settings, 0);
            M2C_FIELD(&gPlayerSettings, u8 *, 0x10) = variant;
        }
    }
    if (M2C_FIELD(M2C_FIELD(settings, void **, 0x1c), u8 *, 0x3d) == 3) {
        if (IsSideUnitSetKind3((s32)settings, 1) == 0) {
            u8 variant = Ov002_SelectUnitSetVariantAlt((M2C_UNK)settings, 1);
            M2C_FIELD(&gPlayerSettings, u8 *, 0x28) = variant;
        }
    }

    M2C_FIELD(settings, void **, 0x8) = (void *)(data_ov002_021f1bf4 + M2C_FIELD(&gPlayerSettings, u8 *, 0x10) * 0x24);
    M2C_FIELD(settings, void **, 0x20) = (void *)(data_ov002_021f1bf4 + M2C_FIELD(&gPlayerSettings, u8 *, 0x28) * 0x24);

    if (gDemoBattle == 0) {
        u8 side = M2C_FIELD(settings, u8 *, 0x0);
        s32 otherSide = (side == 0) ? 1 : 0;
        u8 otherType = M2C_FIELD(M2C_FIELD((u8 *)settings + otherSide * 0x18, void **, 0x4), u8 *, 0x3d);
        if (otherType != 2) {
            u8 *sideSettings = (u8 *)settings + side * 0x18;
            if (otherType != 3) {
                u8 ownType = M2C_FIELD(M2C_FIELD(sideSettings, void **, 0x4), volatile u8 *, 0x3d);
                if (ownType == 2) {
                    M2C_FIELD(settings, u8 *, 0x1) = side;
                }
            } else {
                u8 ownType = M2C_FIELD(M2C_FIELD(sideSettings, void **, 0x4), volatile u8 *, 0x3d);
                if (ownType != 3) {
                    M2C_FIELD(settings, u8 *, 0x1) = side;
                }
            }
        }
    }

    {
        u8 statA = M2C_FIELD(settings, u8 *, 0xd);
        u8 statB = M2C_FIELD(settings, u8 *, 0xe);
        if (statA < statB) {
            M2C_FIELD(settings, u8 *, 0xe) = statA;
        }
    }
    {
        u8 statA = M2C_FIELD(settings, u8 *, 0x25);
        u8 statB = M2C_FIELD(settings, u8 *, 0x26);
        if (statA < statB) {
            M2C_FIELD(settings, u8 *, 0x26) = statA;
        }
    }

    {
        u8 slot = M2C_FIELD(settings, u8 *, 0x13);
        void *armyDef = M2C_FIELD(settings, void **, 0x4);
        s32 *slotEntry = (s32 *)((u8 *)armyDef + slot * 4 + 0x2c);
        if (*slotEntry == 0) {
            u8 next = (slot + 1) & 1;
            M2C_FIELD(settings, u8 *, 0x13) = next;
        }
    }
    {
        u8 slot = M2C_FIELD(settings, u8 *, 0x2b);
        void *armyDef = M2C_FIELD(settings, void **, 0x1c);
        s32 *slotEntry = (s32 *)((u8 *)armyDef + slot * 4 + 0x2c);
        if (*slotEntry == 0) {
            u8 next = (slot + 1) & 1;
            M2C_FIELD(settings, u8 *, 0x2b) = next;
        }
    }
}
