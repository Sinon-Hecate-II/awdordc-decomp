/* Split from ov002_021E997C.c; original range 0x021EA4BC–0x021EA5B8. */
#include "common.h"
#include "ov002_effects.h"
static inline void *init_021ea71c(void *p) {
extern u8 data_ov002_021ea704[],data_ov002_021ea71c[];
M2C_FIELD(p,void **,0)=data_ov002_021ea704;
M2C_FIELD(p,s32 *,8)=0;M2C_FIELD(p,s32 *,12)=0;
M2C_FIELD(p,void **,0)=data_ov002_021ea71c;
return p;
}
static inline void *init_021ea37c(void *p) {
extern u8 data_ov002_021ea704[];
M2C_FIELD(p,void **,0)=data_ov002_021ea704;
M2C_FIELD(p,s32 *,8)=0;M2C_FIELD(p,s32 *,12)=0;return p;
}

/* Assigns a freshly created unit-effect object's own node the resource for its
 * effect (node+0x8C) and slot (node+0x8D): the effect record's first resource,
 * its u16 sub-id, the slot's byte id and the effect's default variant byte.  An
 * effect whose first resource is 0 leaves the node untouched. */
void InitUnitEffectNode(void *node);

void SetupUnitPoseNode(void *arg0, s32 arg1);

#pragma opt_common_subs off
void SetupUnitEffectNode(void *arg0,s32 arg1);
#pragma opt_common_subs reset
/* Rebuilds the unit's move-pose sprite node: moves the old node onto a free
   list, allocates a fresh 0x54-byte node, then configures its translation,
   scale and resource from the current effect's pose and 100-byte record. */
void SetupUnitMoveNode(void *unit,s32 variant);

#pragma opt_propagation off
#pragma opt_common_subs off
/* Replaces an object's effect node (if any) with a fresh one built from the
 * effect table: position, optional variant offset, scale, transform, screen
 * position and resource.  The "alt" indices are !index, the table's other
 * entry. */
void SpawnEffectNode(void *obj, s32 frames, s32 variant);
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Sets up the unit's action (attack) effect node from the effect's second
 * position set, shifting it by the chosen variant's x/y offset, and links the
 * new node in front of the one it replaces. */
void SetupUnitActionNode(void *unit,s32 variant);

/* Builds a unit's action-animation node for effects carrying the extended
   resource set: places it at the effect's second position set (no variant
   offset) and assigns this node's own resource tables. */
void SetupUnitActionNodeEx(void *unit);

void func_ov002_021ea4bc(void *arg0, s32 arg1, s32 arg2) {
    void *MemAlloc(s32);
    void InitEffectDisc(void *, s16, s16, s16, u16, u16, u16, u16, u8, u8, u8, u8);
    extern u8 gEffectTable[];
    extern u8 data_ov002_021f306e[];
    void *tmp, *p, *base2;
    s32 idx, idx2;u8 e;
    u16 a, b, c, d;
    s16 x, y, z;

    if (M2C_FIELD(arg0, void **, 0x64) != 0) {
        tmp = MemAlloc(8);
        if (tmp != 0) {
            M2C_FIELD(tmp, s32 *, 0) = 0;
            M2C_FIELD(tmp, s32 *, 4) = 0;
        }
        M2C_FIELD(tmp, void **, 0) = M2C_FIELD(arg0, void **, 0x64);
        M2C_FIELD(tmp, void **, 4) = M2C_FIELD(arg0, void **, 0x68);
        M2C_FIELD(arg0, void **, 0x68) = tmp;
        M2C_FIELD(arg0, void **, 0x64) = MemAlloc(0x14);
    }

    idx = M2C_FIELD(arg0, u8 *, 0x8c);
    p = M2C_FIELD(gEffectTable, void **, idx * 0x18);
    idx2 = M2C_FIELD(arg0, u8 *, 0x8d);
    p = M2C_FIELD(p, void **, 0x28);
    a = M2C_FIELD(p, u16 *, 0xaa);
    b = M2C_FIELD(p, u16 *, 0xac);
    base2 = data_ov002_021f306e;
    base2=(u8 *)base2+idx*0x64;
    c=M2C_FIELD(base2,u16 *,idx2*2);
    d = M2C_FIELD(p, u16 *, 0xae);
    e = (u8)((s32)idx2 + 1);
    x = (s16)(arg1 + M2C_FIELD(p, s16 *, 0xa4));
    y = (s16)(arg2 + M2C_FIELD(p, s16 *, 0xa6));
    z = M2C_FIELD(p, s16 *, 0xa8);
    InitEffectDisc(M2C_FIELD(arg0, void **, 0x64), x, y, z, a, b, c, d, e, 0x1f, idx, idx2);
}

// Tail-call thunk: release a model node and its child tree.
void FreeModelNodeEntry(void);

/* ov002 unit model: rebuild the model's pose and effect nodes for the effect
 * variant it is on, then step to the next variant; an effect with no timed
 * variants keeps the default variant. */
void AdvanceUnitEffectVariant(void *model);

/* True when the model's effect has timed variants and its current effect-variant
 * index has reached the variant limit stored for its country's effect set. */
s32 UnitEffectVariantAtLimit(void *model);

