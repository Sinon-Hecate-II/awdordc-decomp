/* Split from ov002_021E997C.c; original range 0x021EA5B8–0x021EA674. */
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

void func_ov002_021ea4bc(void *arg0, s32 arg1, s32 arg2);

// Tail-call thunk: release a model node and its child tree.
void FreeModelNodeEntry(void) {
    M2C_UNK FreeModelNode();
    FreeModelNode();
}

/* ov002 unit model: rebuild the model's pose and effect nodes for the effect
 * variant it is on, then step to the next variant; an effect with no timed
 * variants keeps the default variant. */
void AdvanceUnitEffectVariant(void *model) {
    void SetupUnitPoseNode(void *,s32);
    void SetupUnitEffectNode(void *,s32);
    extern u8 gEffectHasVariants[];
    if (gEffectHasVariants[M2C_FIELD(model,u8 *,UNIT_MODEL_COUNTRY)*0x2C]) {
        SetupUnitPoseNode(model,M2C_FIELD(model,s32 *,UNIT_MODEL_EFFECT_VARIANT));
        SetupUnitEffectNode(model,M2C_FIELD(model,s32 *,UNIT_MODEL_EFFECT_VARIANT));
        M2C_FIELD(model,s32 *,UNIT_MODEL_EFFECT_VARIANT)++;
    } else {
        SetupUnitPoseNode(model,-1);
        SetupUnitEffectNode(model,-1);
    }
}

/* True when the model's effect has timed variants and its current effect-variant
 * index has reached the variant limit stored for its country's effect set. */
s32 UnitEffectVariantAtLimit(void *model) {
    extern u8 gEffectHasVariants[];
    extern u8 gEffectVariants[];
    u8 country = M2C_FIELD(model, u8 *, UNIT_MODEL_COUNTRY);
    if (gEffectHasVariants[country * 0x2C] != 0 && M2C_FIELD(gEffectVariants + country * 0x68, u8 *, 0x66) <= M2C_FIELD(model, s32 *, UNIT_MODEL_EFFECT_VARIANT)) return 1;
    return 0;
}

