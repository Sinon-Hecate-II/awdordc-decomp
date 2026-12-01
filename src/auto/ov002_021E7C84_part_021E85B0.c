/* Split from ov002_021E7C84.c; original range 0x021E85B0–0x021E8738. */
#include "common.h"
#include "ov002_panel.h"
#include "battle_map.h"
typedef struct { u8 kind:6; u8 side:2; u8 x,y,pad[3]; u16 health:7; u16 flags:9; u8 tail[6]; } Unit80;
#pragma opt_common_subs off
static inline s32 UnitIndex80(void *unit) { extern void **gCurrentMap; if(unit) return (s32)((u8 *)unit-((u8 *)*gCurrentMap+0x59a4))/14; return 0; }
static inline s32 UnitOwner80(void *unit) { if(unit) return (UnitIndex80(unit)>>6)+1; return 0; }
#pragma opt_common_subs reset
typedef struct { s32 pad[2]; s32 slots[5]; } ObjectSlots;

/* Defaults for the two combatants of the automatic demo battle.  Each side is a
 * 0x18-byte record (side 0 at +0x00, side 1 at +0x18) holding the unit kind
 * (+0x0C), health (+0x0D), remaining value (+0x0E), team (+0x0F), terrain
 * (+0x10), two stats (+0x11/+0x12), selected and active flags (+0x13/+0x14),
 * owner (+0x15), display state (+0x16) and damage preview (+0x17).  The panel
 * header holds the two active-side flags (+0x00/+0x01) and the battle setting
 * (+0x03).  The records are the ones at gPlayerSettings; the caller passes that
 * same buffer, and the original writes some bytes through the argument and some
 * through the global. */
void SetDemoBattleDefaults(u8 *panel);

#pragma push
#pragma opt_common_subs off
/* Prepares side `side` of the battle panel `obj`: derives the animation action from
 * the two combatants' kinds and the battle setting, stores it, then picks the next
 * animation state (with random variants for some settings) into the entry. */
void SetBattleUnitAnimation(void *arg0, s32 side, u32 selfKind, u32 otherKind, u8 hasFlag);
#pragma pop
/* Whether the battle-panel side record's unit kind is one of the two special
 * campaign kinds (0x25/0x26), which get an alternate battle palette. */
s32 IsSpecialBattleUnitKind(s32 settings, s32 side);

/* Whether the unit-set definition chosen for side `side` of the battle settings
 * has kind 2 (the kind the game's second unit-set group uses). */
u8 IsSideUnitSetType2(s32 settings, s32 side);

/* Whether the unit-set definition chosen for side `side` of the battle settings is
 * type 3 (the alternate type the CO selects). */
u8 IsSideUnitSetKind3(s32 settings, s32 side);

/* Whether the unit-set definition chosen for side `side` of the battle settings is
 * type 1. */
u8 IsUnitSetDefinitionType1(s32 settings, s32 side);

/* Whether side `side` of the battle `settings` uses a unit-set definition of
 * variant 2 (UNIT_SET_VARIANT: 1, 2 or 3, which picks the battle palette). */
u8 IsUnitSetDefinitionType2(s32 settings, s32 side);

/* Whether side `side` (0 or 1) of the versus `settings` has a type-3 unit-set
 * definition (its byte at +0x21), which picks the third alternate unit set. */
u8 IsUnitSetDefinitionType3(s32 settings, s32 side);

#pragma opt_strength_reduction off
void func_ov002_021e80c8(void *arg0, s32 idx, void *arg2, s32 arg3);
#pragma opt_strength_reduction reset
void func_ov002_021e8470(u8 *p,u8 *a,u8 *b,s32 c,s32 d);

/* Set up the battle animation of a previewed fight: the attacking and defending
 * map units become the attacker and defender sides, each with its battle-side
 * record, in the two-side battle view buffer at gPlayerSettings. */
void SetupBattleAnimation(BattleMapUnit *attacker, BattleMapUnit *defender, BattleUnit *attackerSide, BattleUnit *defenderSide) {
    void func_ov002_021e8470(u8 *, u8 *, u8 *, s32, s32);
    extern M2C_UNK gPlayerSettings;
    func_ov002_021e8470(&gPlayerSettings, (u8 *)attacker, (u8 *)defender, (s32)attackerSide, (s32)defenderSide);
}

/* Initialise one side's battle unit view `view`: derive the side from whether it
   is player 1's view, clear the five unit-model slots, take the side's CO-effect
   mode and effect frame, reset its scale, offsets, screenshake and frame counter,
   and record whether the side's CO effect is displayed. */
void InitBattleUnitView(void *view) {
    M2C_UNK InitUnitViewGauge(void *, u8);
    extern M2C_UNK gUnitViews;
    extern u8 data_ov002_021f2fa9[], data_ov002_021f30fd[];
    extern u8 *gEffectTable[];
    s32 i;
    if (view == &gUnitViews) M2C_FIELD(view, u8 *, UNIT_VIEW_SIDE) = 0;
    else M2C_FIELD(view, u8 *, UNIT_VIEW_SIDE) = 1;
    for (i = 0; i < 5; i++) ((ObjectSlots *)view)->slots[i] = 0;
    M2C_FIELD(view, u8 *, UNIT_VIEW_CO_EFFECT) = data_ov002_021f2fa9[M2C_FIELD(view, u8 *, UNIT_VIEW_SIDE) * 104];
    M2C_FIELD(view, u8 *, UNIT_VIEW_EFFECT_FRAME) = (((data_ov002_021f30fd[M2C_FIELD(view, u8 *, UNIT_VIEW_SIDE) * VERSUS_DATA_STRIDE] + 9) / 10 + 1) & ~1U) >> 1;
    if (M2C_FIELD(view, u8 *, UNIT_VIEW_CO_EFFECT) && M2C_FIELD(view, u8 *, UNIT_VIEW_EFFECT_FRAME)) M2C_FIELD(view, u8 *, UNIT_VIEW_EFFECT_FRAME) = 1;
    M2C_FIELD(view, u16 *, UNIT_VIEW_SCALE) = 256;
    M2C_FIELD(view, u16 *, UNIT_VIEW_X) = 0; M2C_FIELD(view, u16 *, UNIT_VIEW_SPRITE_X) = 0; M2C_FIELD(view, u16 *, UNIT_VIEW_SHAKE_X) = 0; M2C_FIELD(view, u16 *, UNIT_VIEW_SHAKE_Y) = 0;
    M2C_FIELD(view, s8 *, UNIT_VIEW_SHAKE_INDEX) = -1;
    if (M2C_FIELD(*(u8 **)((u8 *)gEffectTable + M2C_FIELD(view, u8 *, UNIT_VIEW_SIDE) * 24), u8 *, 0x3D) != 2)
    M2C_FIELD(view, u8 *, UNIT_VIEW_EFFECT_ON) = 0; else M2C_FIELD(view, u8 *, UNIT_VIEW_EFFECT_ON) = 1; /* 0x3D = EffectSet.phase */
    M2C_FIELD(view, u8 *, UNIT_VIEW_FRAME) = 0;
    InitUnitViewGauge(view, M2C_FIELD(view, u8 *, UNIT_VIEW_SIDE));
}

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
/* The z a unit model is drawn at: the base layer plus one step for every other
 * model whose placement is drawn in front of this one. */
s32 GetUnitPlacementZOffset(s32 placements, s32 index) {
    s32 z = UNIT_PLACEMENT_Z_BASE;
    s32 i = 0;
    do {
        if (i != index) {
            if ((u32)M2C_FIELD(placements + i * UNIT_PLACEMENT_STRIDE, u16 *, UNIT_PLACEMENT_ORDER) >
                (u32)M2C_FIELD(placements + index * UNIT_PLACEMENT_STRIDE, u16 *, UNIT_PLACEMENT_ORDER))
                z += UNIT_PLACEMENT_Z_STEP;
        }
        i++;
    } while (i < UNIT_VIEW_MODEL_COUNT);
    return z;
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
void func_ov002_021e8738(void *view);

/* Set the x of a battle unit view's gauge/effect sprite. */
void SetUnitViewX(void *view, s16 x);

/* Begin the unit view's screenshake sequence from its first offset pair. */
void StartUnitViewShake(void *view);

/* Advances a unit view's screenshake by one pair of offsets: writes the pair
 * selected by the shake index from gUnitViewShakeOffsets into the view's x and y
 * offsets, then moves to the next pair, or stops (index -1) on the table's
 * terminating zero pair. */
void StepUnitViewShake(void *view);

/* Step one side's battle unit view for a frame: count the frames once the
 * scene's intro is over, advance each of the five unit models it draws, walk
 * its screenshake back, tick the pose offset down while its effect is on and
 * step the HP-gauge animation. */
void StepUnitView(u8 *view);

