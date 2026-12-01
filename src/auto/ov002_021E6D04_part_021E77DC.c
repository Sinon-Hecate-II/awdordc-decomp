/* Split from ov002_021E6D04.c; original range 0x021E77DC–0x021E7C84. */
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
void func_ov002_021e749c(void *arg0);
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
