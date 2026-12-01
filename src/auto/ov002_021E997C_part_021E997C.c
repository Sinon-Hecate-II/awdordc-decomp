/* Split from ov002_021E997C.c; original range 0x021E997C–0x021E99F0. */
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
void InitUnitEffectNode(void *node) {
void SetEffectNodeResourceCore(void *,s32,u16,u8,s32);
extern u8 gOv002EffectResources[];
extern u8 data_ov002_021f3030[];
extern u8 data_ov002_021f3045[];
extern u8 gEffectTable[];
u8 effectId = M2C_FIELD(node,u8 *,0x8C);
s32 recordOfs = effectId*0x64;
s32 resource = M2C_FIELD(gOv002EffectResources,s32 *,recordOfs);
if (!resource) return;
SetEffectNodeResourceCore(node,resource,M2C_FIELD(data_ov002_021f3030,u16 *,recordOfs),M2C_FIELD(data_ov002_021f3045+recordOfs,u8 *,M2C_FIELD(node,u8 *,0x8D)*8),M2C_FIELD(M2C_FIELD(gEffectTable,void **,effectId*0x18),u8 *,0x38));
}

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
void FreeModelNodeEntry(void);

/* ov002 unit model: rebuild the model's pose and effect nodes for the effect
 * variant it is on, then step to the next variant; an effect with no timed
 * variants keeps the default variant. */
void AdvanceUnitEffectVariant(void *model);

/* True when the model's effect has timed variants and its current effect-variant
 * index has reached the variant limit stored for its country's effect set. */
s32 UnitEffectVariantAtLimit(void *model);

