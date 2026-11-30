/* 18 functions from 0x021E7C84 to 0x021E8984 (ov002), found by ds-decomp. */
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
void SetDemoBattleDefaults(u8 *panel) {
    extern s32 gPlayerSettings;

    /* Neither side is the active one; battle setting 0. */
    panel[0] = 0;
    panel[1] = 0;

    /* Unit kinds: side 0 a kind 8, side 1 a kind 12. */
    ((u8 *)&gPlayerSettings)[12] = 8;
    ((u8 *)&gPlayerSettings)[36] = 12;

    /* Terrain the two units stand on. */
    ((u8 *)&gPlayerSettings)[16] = 0;
    ((u8 *)&gPlayerSettings)[40] = 1;

    /* Stat and defense-star values. */
    ((u8 *)&gPlayerSettings)[17] = 3;
    ((u8 *)&gPlayerSettings)[41] = 3;
    ((u8 *)&gPlayerSettings)[18] = 0;
    ((u8 *)&gPlayerSettings)[42] = 0;

    ((u8 *)&gPlayerSettings)[3] = 0;

    /* Both at full health, with their remaining value. */
    panel[13] = 100;
    panel[37] = 100;
    panel[14] = 80;
    panel[38] = 20;

    /* Team byte and the two units' owner values. */
    panel[15] = 3;
    panel[39] = 3;
    panel[21] = 1;
    panel[45] = 2;

    /* Both units selected, with a damage preview. */
    panel[22] = 2;
    panel[46] = 2;
    panel[23] = 1;
    panel[47] = 1;

    /* Selected/active flags cleared, then side 1's own header bytes. */
    ((u8 *)&gPlayerSettings)[20] = 1;
    ((u8 *)&gPlayerSettings)[44] = 1;
    ((u8 *)&gPlayerSettings)[19] = 0;
    ((u8 *)&gPlayerSettings)[43] = 0;
    ((u8 *)&gPlayerSettings)[24] = 0;
    ((u8 *)&gPlayerSettings)[48] = 1;
    ((u8 *)&gPlayerSettings)[25] = 0;
    ((u8 *)&gPlayerSettings)[49] = 1;
}

#pragma push
#pragma opt_common_subs off
/* Prepares side `side` of the battle panel `obj`: derives the animation action from
 * the two combatants' kinds and the battle setting, stores it, then picks the next
 * animation state (with random variants for some settings) into the entry. */
void SetBattleUnitAnimation(void *arg0, s32 side, u32 selfKind, u32 otherKind, u8 hasFlag) {
    extern u8 gUnitActionTable[];
    extern u8 gAnimRandomA[];
    extern u8 gAnimRandomB[];
    extern u8 gActionInfoTable[];
    extern u8 gAnimVariantC[];
    extern u8 gAnimVariantD[];
    extern u8 gAnimStateTable[];
    extern void **gCurrentMap;
    s32 RandomIntRange(s32, s32);
    u8 *p;
    s32 countdown;
    u8 *pCountdown;
    u8 *pState;         /* &obj[side].state (stride 24) */
    unsigned long off;
    u8 action;
    u8 attr18;
    u8 attr13;
    u8 attr14;
    u8 state;
    u8 battleSetting;
    u32 stateMinusOne;
    s32 rand;
    u8 variant;
    p = (u8 *)arg0;
    off = side * 24;
    pCountdown = p + 0x19;
    countdown = pCountdown[off];
    countdown = countdown - 1;
    pCountdown[off] = (u8)countdown;
    action = gUnitActionTable[selfKind];
    attr18 = M2C_FIELD(p+off,u8 *,0x18);
    attr13 = M2C_FIELD(p+off,u8 *,0x13);
    attr14 = M2C_FIELD(p+off,u8 *,0x14);
    pState = p+0x10;
    state = pState[off];
    switch (selfKind) {
        case 1:
            if (state == 0x07) action = 0x01;
            break;
        case 2:
            if (attr13 == 0) {
                if(!attr18) { if(state==7) action=3; else action=2; }
                else { if(state==7)action=5;else action=4; }
            } else { if(state==7)action=1;else action=0; }
            break;
        case 9:
            if (attr13 == 0) {
                if (attr18 == 0) action = 0x09; else action = 0x0A;
            } else {
                action = 0x0B;
            }
            break;
        case 15:
            if (attr14 == 0) action = 0x17;
            break;
        case 17:
            if (attr18 == 0) action = 0x18; else action = 0x19;
            break;
        case 20:
            if (otherKind == 0x16) action = 0x1D;
            break;
        case 21:
            if (attr18 == 0) {
                if (otherKind == 0x16) action = 0x1F; else action = 0x1E;
            } else {
                if (otherKind == 0x16) action = 0x21; else action = 0x20;
            }
            break;
        case 22:
            if ((u8)hasFlag != 0) action = 0x26;
            break;
        case 23:
            if (!attr13) {
                if (otherKind == 0x16) action = 0x23; else action = 0x22;
            } else {
                action = 0x24;
            }
            break;
        case 24:
            if (otherKind == 0x16) action = 0x28;
            break;
        case 25: if(otherKind == 0x16) action=0x2a;break;
        default:
            break;
    }
    M2C_FIELD(p+off,u8 *,0x0c)=action;
    state=pState[off];
    battleSetting = ((u8 *)*gCurrentMap)[0x5157];
    if (battleSetting == 0x04 && state == 0x04) {
        rand = RandomIntRange(0, 2);
        pState[off] = gAnimRandomA[rand];
        return;
    }
    if (battleSetting == 0x08) {
        stateMinusOne = (s32)state - 1;
        if (stateMinusOne <= 1) {
            rand = RandomIntRange(0, 2);
            pState[off] = gAnimRandomB[rand];
            return;
        }
    }
    if (state == 0x13) {
        if (gActionInfoTable[action * 0x40] != 0x03) {
            variant = p[0x03];
            pState[off] = gAnimVariantC[variant];
            return;
        }
    }
    if (state == 0x15) {
        if (gActionInfoTable[action * 0x40] != 0x03) {
            variant = p[0x03];
            pState[off] = gAnimVariantD[variant];
            return;
        }
    }
    variant = p[0x03];
    pState[off] = gAnimStateTable[variant + (u32)state * 4];
}
#pragma pop
/* Whether the battle-panel side record's unit kind is one of the two special
 * campaign kinds (0x25/0x26), which get an alternate battle palette. */
s32 IsSpecialBattleUnitKind(s32 settings, s32 side) {
    switch (M2C_FIELD(settings + side * 24, u8 *, 12)) {
    case 0x25:
    case 0x26:
        return 1;
    default:
        return 0;
    }
}

/* Whether the unit-set definition chosen for side `side` of the battle settings
 * has kind 2 (the kind the game's second unit-set group uses). */
u8 IsSideUnitSetType2(s32 settings, s32 side) {
    u8 isType2;

    if (M2C_FIELD(M2C_FIELD(((side * 0x18) + settings), void **, 8), u8 *, UNIT_SET_KIND) == 2) {
        isType2 = 1;
    } else {
        isType2 = 0;
    }
    return isType2;
}

/* Whether the unit-set definition chosen for side `side` of the battle settings is
 * type 3 (the alternate type the CO selects). */
u8 IsSideUnitSetKind3(s32 settings, s32 side) {
    u8 isType3;

    if (M2C_FIELD(M2C_FIELD(((side * 0x18) + settings), void **, 8), u8 *, 0x22) == 3) {
        isType3 = 1;
    } else {
        isType3 = 0;
    }
    return isType3;
}

/* Whether the unit-set definition chosen for side `side` of the battle settings is
 * type 1. */
u8 IsUnitSetDefinitionType1(s32 settings, s32 side) {
    u8 isType1;

    if (M2C_FIELD(M2C_FIELD(((side * 0x18) + settings), void **, 8), u8 *, 0x21) == 1) {
        isType1 = 1;
    } else {
        isType1 = 0;
    }
    return isType1;
}

/* Whether side `side` of the battle `settings` uses a unit-set definition of
 * variant 2 (UNIT_SET_VARIANT: 1, 2 or 3, which picks the battle palette). */
u8 IsUnitSetDefinitionType2(s32 settings, s32 side) {
    u8 isVariant2;

    if (M2C_FIELD(M2C_FIELD((side * 0x18) + settings, void **, 8), u8 *, UNIT_SET_VARIANT) == 2) {
        isVariant2 = 1;
    } else {
        isVariant2 = 0;
    }
    return isVariant2;
}

/* Whether side `side` (0 or 1) of the versus `settings` has a type-3 unit-set
 * definition (its byte at +0x21), which picks the third alternate unit set. */
u8 IsUnitSetDefinitionType3(s32 settings, s32 side) {
    u8 var_r0;

    if (M2C_FIELD(M2C_FIELD(settings + side * VERSUS_DATA_STRIDE, void **, 8), u8 *, 0x21) == 3) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    return var_r0;
}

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
extern void **data_027e0058;
void func_ov002_021e80c8(void*,s32,void*,s32);
s32 func_020a7d38(void*);
void func_ov002_021e7d34(void*,s32,u32,u32,s32);
p[1]=(a==M2C_FIELD(*data_027e0058,u8**,0x52d0));
p[0]=!p[1];
switch(M2C_FIELD(*data_027e0058,u8*,0x5157)){
case 3: case 4: case 6:p[3]=1;break;
case 1:p[3]=2;break;
case 2:p[3]=3;break;
default:p[3]=0;break;
}
func_ov002_021e80c8(p,0,a,c);
func_ov002_021e80c8(p,1,b,d);
func_ov002_021e7d34(p,0,(u32)(a[0]<<26)>>26,(u32)(b[0]<<26)>>26,func_020a7d38(a));
func_ov002_021e7d34(p,1,(u32)(b[0]<<26)>>26,(u32)(a[0]<<26)>>26,func_020a7d38(b));
}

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
void func_ov002_021e8738(void *view) {
#pragma opt_common_subs off
    M2C_UNK MemAlloc(s32);
    void InitUnitModel(void *, u8, u8);
    void InitUnitEffectNode(void *);
    void SetUnitModelPosition(void *, s32, s32, s32);
    void SetUnitModelScale(void *, u16);
    void ReplaceSlotSound(s32, s32);
    extern u8 gEffectVariants[], data_ov002_021ea704[], data_ov002_021f2f1c[];
    extern M2C_UNK gPlayerSettings;
    u8 *baseClass = data_ov002_021ea704;
    u8 *effects = gEffectVariants;
    void *unit;
    u8 *positions;
    s16 x, y, z;
    u16 order;
    s32 i = 0;

    do {
        if (M2C_FIELD(view, u8 *, 0x2a) || M2C_FIELD(effects + M2C_FIELD(view, u8 *, 0x27) * 0x68 + i * 2, u8 *, 8)) {
            unit = MemAlloc(0x90);
            if (unit != 0) {
                M2C_FIELD(unit, void **, 0) = baseClass;
                M2C_FIELD(unit, s32 *, 8) = 0;
                M2C_FIELD(unit, s32 *, 0xc) = 0;
                M2C_FIELD(unit, void **, 0) = data_ov002_021f2f1c;
                M2C_FIELD(unit, s32 *, 0x54) = 0;
                M2C_FIELD(unit, s32 *, 0x58) = 0;
                M2C_FIELD(unit, s32 *, 0x5c) = 0;
                M2C_FIELD(unit, s32 *, 0x60) = 0;
                M2C_FIELD(unit, s32 *, 0x64) = 0;
                M2C_FIELD(unit, s32 *, 0x68) = 0;
            }
            M2C_FIELD((u8 *)view + i * 4, void **, 8) = unit;
            InitUnitModel(unit, M2C_FIELD(view, u8 *, 0x27), (u8)i);
            InitUnitEffectNode(M2C_FIELD((u8 *)view + i * 4, void **, 8));
            positions = M2C_FIELD(M2C_FIELD((u8 *)&gPlayerSettings + M2C_FIELD(view, u8 *, 0x27) * 0x18, void **, 4), u8 **, 0x28);
            x = M2C_FIELD(positions + i * 8, s16 *, 0) - 128;
            y = M2C_FIELD(positions + i * 8, s16 *, 2);
            z = M2C_FIELD(positions + i * 8, s16 *, 4);
            order = M2C_FIELD(positions + i * 8, u16 *, 6);
            if (M2C_FIELD(view, u8 *, 0x2a)) z += 20;
            else z += GetUnitPlacementZOffset((s32)positions, (u8)i);
            SetUnitModelPosition(M2C_FIELD((u8 *)view + i * 4, void **, 8), x, y, z);
            SetUnitModelScale(M2C_FIELD((u8 *)view + i * 4, void **, 8), order);
            if (M2C_FIELD(view, u8 *, 0x2a)) break;
        }
        i++;
    } while (i < 5);
    ReplaceSlotSound(M2C_FIELD(view, u8 *, 0x27), M2C_FIELD(view, u8 *, 0x2b));
}

/* Set the x of a battle unit view's gauge/effect sprite. */
void SetUnitViewX(void *view, s16 x) {
    M2C_FIELD(view, s16 *, UNIT_VIEW_X) = x;
}

/* Begin the unit view's screenshake sequence from its first offset pair. */
void StartUnitViewShake(void *view) {
    M2C_FIELD(view, s8 *, UNIT_VIEW_SHAKE_INDEX) = 0;
}

/* Advances a unit view's screenshake by one pair of offsets: writes the pair
 * selected by the shake index from gUnitViewShakeOffsets into the view's x and y
 * offsets, then moves to the next pair, or stops (index -1) on the table's
 * terminating zero pair. */
void StepUnitViewShake(void *view) { extern s8 gUnitViewShakeOffsets[]; s32 step; if(M2C_FIELD(view,s8 *,UNIT_VIEW_SHAKE_INDEX)==-1)return;
 M2C_FIELD(view,s16 *,UNIT_VIEW_SHAKE_X)=gUnitViewShakeOffsets[M2C_FIELD(view,s8 *,UNIT_VIEW_SHAKE_INDEX)&~1];
 M2C_FIELD(view,s16 *,UNIT_VIEW_SHAKE_Y)=gUnitViewShakeOffsets[(M2C_FIELD(view,s8 *,UNIT_VIEW_SHAKE_INDEX)&~1)+1];
 step=M2C_FIELD(view,s8 *,UNIT_VIEW_SHAKE_INDEX)&~1;
 if(gUnitViewShakeOffsets[step]==0 && gUnitViewShakeOffsets[step+1]==0) M2C_FIELD(view,s8 *,UNIT_VIEW_SHAKE_INDEX)=-1;
 else M2C_FIELD(view,s8 *,UNIT_VIEW_SHAKE_INDEX)++;
}

/* Step one side's battle unit view for a frame: count the frames once the
 * scene's intro is over, advance each of the five unit models it draws, walk
 * its screenshake back, tick the pose offset down while its effect is on and
 * step the HP-gauge animation. */
void StepUnitView(u8 *view) {
    void StepUnitViewGauge(void *);
    s32 IsBattleSceneIntro(void *);
    void StepUnitModel(void *);
    extern u8 gBattleSceneState[];
    register s32 i;

    if (IsBattleSceneIntro(gBattleSceneState) == 0) M2C_FIELD(view, u8 *, UNIT_VIEW_FRAME)++;
    i = 0;
    do {
        if (((void **)view)[i + 2] != 0) StepUnitModel(((void **)view)[i + 2]);
        i++;
    } while (i < 5);
    StepUnitViewShake(view);
    if (M2C_FIELD(view, u8 *, 0x28) != 0) M2C_FIELD(view, s16 *, 0x20)--;
    StepUnitViewGauge(view);
}

