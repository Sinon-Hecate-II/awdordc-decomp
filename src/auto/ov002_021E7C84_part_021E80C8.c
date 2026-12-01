/* Split from ov002_021E7C84.c; original range 0x021E80C8–0x021E85B0. */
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
void func_ov002_021e80c8(void *arg0, s32 idx, void *arg2, s32 arg3) {
    extern void **gCurrentMap;
    s32 GetCellTerrainId(u8, u8);
    s32 IsUnitSelected(void *);
    void IsCellInPlayerMoveRange(s32, u8, u8);
    s32 IsUnitKindInCoZone(s32, s32);
    u8 *a;
    u8 *r7;
    void *r6;
    void *base;
    s32 r5;
    u8 low6;
    s32 t6;
    u16 w;
    s16 r2v;
    s32 r1s;
    s32 high;
    s32 r4v;
    void *map;
    u8 u1;
    u8 u2;
    u16 tbl;
    s32 diff;
    s64 prod;
    s32 high2;
    s32 tmp;
    s32 sign;
    s32 q;
    s32 idx2;
    void *mapb;
    u32 vv;
    s32 r0;
    u8 *ptr;
    s32 diff3;
    s64 prod3;
    s32 high3;
    s32 tmp3;
    s32 sign3;
    s32 q3;
    s32 idx3;
    s32 idx4;
    s32 diff4;
    s64 prod4;
    s32 high4;
    s32 tmp4;
    s32 sign4;
    s32 q4;
    u8 low;
    u8 res;
    s32 idx5;
    s32 diff5;
    s64 prod5;
    s32 high5;
    s32 tmp5;
    s32 sign5;
    s32 q5;
    u8 v2;
    s32 idx6;
    s32 diff6;
    s64 prod6;
    s32 high6;
    s32 tmp6;
    s32 sign6;
    s32 q6;
    u8 *dest;
    u8 v3;

    a = (u8 *)arg0;
    r7 = (u8 *)arg2;
    r6 = (void *)arg3;
    r5 = idx * 0x18;
    low6 = ((Unit80 *)r7)->kind;
    M2C_FIELD(a+r5,u8 *,0xc) = low6;
    t6 = *(s16 *)((u8 *)r6 + 0x1e);
    M2C_FIELD(a+r5,u8 *,0x14) = (u8)(t6 != 0);
    t6 = *(s16 *)((u8 *)r6 + 0x1e);
    M2C_FIELD(a+r5,u8 *,0x13) = (u8)(t6 == 2);
    w = ((Unit80 *)r7)->health;
    M2C_FIELD(a+r5,u8 *,0xd) = w;
    M2C_FIELD(a+r5,u8 *,0xe) = (u8)*(s16 *)((u8 *)r6 + 0xe);
    M2C_FIELD(a+r5,u8 *,0xf) = (u8)(((unsigned)r7[0] << 24) >> 30);
    (a+0x10)[r5] = (u8)*(s16 *)((u8 *)r6 + 0x4);
    r0 = GetCellTerrainId(r7[1], r7[2]);
    if (r0 == 0x28) (a+0x10)[r5] = 0x1b;
    r0 = GetCellTerrainId(r7[1], r7[2]);
    if (r0 == 0x29) (a+0x10)[r5] = 0x1c;
    r2v = *(s16 *)((u8 *)r6 + 0x6);
    r4v = r2v / 10;
    M2C_FIELD(a+r5,u8 *,0x11) = (u8)r4v;
    map = *gCurrentMap;
    u1 = r7[2];
    u2 = r7[1];
    tbl = *(u16 *)((u8 *)map + 0x3758 + u1 * 2);
    M2C_FIELD(a+r5,u8 *,0x12) = (u8)(((((*(u8 *)((u8 *)map + 0x1420 + u2 + tbl)) & 0xE0)) >> 5));
    idx2=UnitOwner80(r7);
    mapb = *gCurrentMap;
    vv = *(u32 *)((u8 *)mapb + idx2 * 0x8c + 0x6810);
    M2C_FIELD(a+r5,u8 *,0x15) = (u8)((vv << 24) >> 24);
    r0 = IsUnitSelected(r7);
    if (r0 != 0) {
        M2C_FIELD(a+r5,u8 *,0x16) = 2;
        ptr = a + r5 + 0x16;
    } else {
        idx3=UnitOwner80(r7);
        IsCellInPlayerMoveRange(idx3, r7[1], r7[2]);
        M2C_FIELD(a+r5,u8 *,0x16) = 1;
        ptr = a + r5 + 0x16;
    }
    if (ptr[0] != 0) {
        idx4=UnitOwner80(r7);
        low = ((Unit80 *)r7)->kind;
        res = (u8)IsUnitKindInCoZone(idx4, (s32)low);
        M2C_FIELD(a+r5,u8 *,0x17) = res;
    } else {
        M2C_FIELD(a+r5,u8 *,0x17) = 0;
    }
    idx5=UnitOwner80(r7);
    v2 = *(u8 *)((u8 *)*gCurrentMap + idx5 * 0x8c + 0x67cd);
    M2C_FIELD(a+r5,u8 *,0x18) = v2;
    idx6=UnitOwner80(r7);
    dest = a + 0x19;
    v3 = *(u8 *)((u8 *)*gCurrentMap + idx6 * 0x8c + 0x67c1);
    dest[r5] = v3;
    if (v3 == 3) {
        dest[r5] = 4;
        return;
    }
    if (v3 == 4) {
        dest[r5] = 3;
    }
}
#pragma opt_strength_reduction reset
void func_ov002_021e8470(u8 *p,u8 *a,u8 *b,s32 c,s32 d){
extern void **gCurrentMap;
void func_ov002_021e80c8(void*,s32,void*,s32);
s32 IsUnitSubmerged(void*);
void SetBattleUnitAnimation(void*,s32,u32,u32,u8);
p[1]=(a==M2C_FIELD(*gCurrentMap,u8**,0x52d0));
p[0]=!p[1];
switch(M2C_FIELD(*gCurrentMap,u8*,0x5157)){
case 3: case 4: case 6:p[3]=1;break;
case 1:p[3]=2;break;
case 2:p[3]=3;break;
default:p[3]=0;break;
}
func_ov002_021e80c8(p,0,a,c);
func_ov002_021e80c8(p,1,b,d);
SetBattleUnitAnimation(p,0,(u32)(a[0]<<26)>>26,(u32)(b[0]<<26)>>26,IsUnitSubmerged(a));
SetBattleUnitAnimation(p,1,(u32)(b[0]<<26)>>26,(u32)(a[0]<<26)>>26,IsUnitSubmerged(b));
}

/* Set up the battle animation of a previewed fight: the attacking and defending
 * map units become the attacker and defender sides, each with its battle-side
 * record, in the two-side battle view buffer at gPlayerSettings. */
void SetupBattleAnimation(BattleMapUnit *attacker, BattleMapUnit *defender, BattleUnit *attackerSide, BattleUnit *defenderSide);

/* Initialise one side's battle unit view `view`: derive the side from whether it
   is player 1's view, clear the five unit-model slots, take the side's CO-effect
   mode and effect frame, reset its scale, offsets, screenshake and frame counter,
   and record whether the side's CO effect is displayed. */
void InitBattleUnitView(void *view);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
/* The z a unit model is drawn at: the base layer plus one step for every other
 * model whose placement is drawn in front of this one. */
s32 GetUnitPlacementZOffset(s32 placements, s32 index);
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

