/* Split from ov002_021E997C.c; original range 0x021E99F0–0x021E9E0C. */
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

void SetupUnitPoseNode(void *arg0, s32 arg1) {
    void *MemAlloc(s32);
    void InitEffectNodeAppearance(void *, u8, u8);
    void SetEffectNodeResourceCore(void *, s32, u16, u8, s32);
    void SetEffectNodeTranslation(void *, s16, s16, s16);
    void SetEffectScale(void *, u32);
    extern u8 data_ov002_021ea704[];
    extern u8 data_ov002_021f301c[];
    extern u8 data_ov002_021f3032[];
    extern u8 data_ov002_021f3047[];
    extern u8 gEffectTable[];
    extern u8 gEffectDefaultVariant[];
    extern u8 data_ov002_021f3108[];
    extern u8 gEffectHasVariants[];
    s16 temp_r7;
    s16 var_r5;
    s16 var_r6;
    s32 temp_r2;
    s32 temp_r5;
    u32 temp_r9;
    u8 temp_r1;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r2_2;
    void *var_r0;
    void *var_r3;

    if (M2C_FIELD(data_ov002_021f301c, s32 *, M2C_FIELD(arg0, u8 *, 0x8C) * 0x64) == 0) {
        return;
    }
    if (M2C_FIELD(arg0, void **, 0x54) != NULL) {
        temp_r0 = MemAlloc(8);
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r0, void **, 0) = NULL;
            M2C_FIELD(temp_r0, void **, 4) = NULL;
        }
        M2C_FIELD(temp_r0, void **, 0) = (void *) M2C_FIELD(arg0, void **, 0x54);
        M2C_FIELD(temp_r0, void **, 4) = (void *) M2C_FIELD(arg0, void **, 0x58);
        M2C_FIELD(arg0, void **, 0x58) = temp_r0;
    }
    temp_r0_2 = MemAlloc(0x54);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, void **, 0) = (void *)data_ov002_021ea704;
        M2C_FIELD(temp_r0_2, s32 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s32 *, 0xC) = 0;
    }
    M2C_FIELD(arg0, void **, 0x54) = temp_r0_2;
    temp_r1 = M2C_FIELD(arg0, u8 *, 0x8C);
    temp_r2 = temp_r1 * 0x18;
    if (M2C_FIELD(gEffectHasVariants + (temp_r1 * 0x2C), u8 *, 0) != 0) {
        var_r0 = M2C_FIELD(M2C_FIELD(gEffectTable, void **, temp_r2), void **, 0x28);
        var_r3 = var_r0 + (arg1 * 8);
    } else {
        var_r0 = M2C_FIELD(M2C_FIELD(gEffectTable, void **, temp_r2), void **, 0x28);
        var_r3 = var_r0 + (M2C_FIELD(gEffectDefaultVariant + temp_r2, u8 *, 0) * 8);
    }
    var_r5 = M2C_FIELD(var_r3, s16 *, 0x28);
    var_r6 = M2C_FIELD(var_r3, s16 *, 0x2A);
    temp_r7 = M2C_FIELD(var_r3, s16 *, 0x2C);
    if (M2C_FIELD(data_ov002_021f3108 + temp_r2, u8 *, 0) != 0) {
        temp_r2_2 = (void *)((u8 *)M2C_FIELD(M2C_FIELD(gEffectTable, void **, temp_r2), void **, 0x28) + (M2C_FIELD(gEffectDefaultVariant + temp_r2, u8 *, 0) * 4));
        var_r5 += M2C_FIELD(temp_r2_2, s16 *, 0xC4);
        var_r6 += M2C_FIELD(temp_r2_2, s16 *, 0xC6);
    }
    temp_r9 = (u32) ((M2C_FIELD(var_r3, u16 *, 0x2E) * M2C_FIELD(var_r0, u16 *, 0xCC)) << 8) >> 0x10;
    InitEffectNodeAppearance(temp_r0_2, temp_r1, M2C_FIELD(arg0, u8 *, 0x8D));
    SetEffectNodeTranslation(temp_r0_2, var_r5, var_r6, temp_r7);
    SetEffectScale(temp_r0_2, temp_r9);
    temp_r5 = M2C_FIELD(arg0, u8 *, 0x8C) * 0x64;
    SetEffectNodeResourceCore(temp_r0_2, M2C_FIELD(data_ov002_021f301c, s32 *, temp_r5), M2C_FIELD(data_ov002_021f3032, u16 *, temp_r5), M2C_FIELD(data_ov002_021f3047 + temp_r5, u8 *, M2C_FIELD(arg0, u8 *, 0x8D) * 8), 0);
}

#pragma opt_common_subs off
void SetupUnitEffectNode(void *arg0,s32 arg1) {
void *MemAlloc(s32);
void SetEffectScale(void *,u32);void InitEffectNode(void *,u8,u8);
void SetEffectNodeResource(void *,s32,u16,u8,s32);
void SetEffectNodePosition(void *,s16,s16,s16);
void SetEffectNodeMotion(void *,s16,s16,s16,s32,s32,s32,s32,s32);
void SetEffectNodeScreenPosition(void *,s16,s16,u16);
extern u8 data_ov002_021ea704[],data_ov002_021ea71c[],gEffectNodeResource[],data_ov002_021f3034[],data_ov002_021f3048[],gEffectTable[],gEffectDefaultVariant[],data_ov002_021f3108[],gEffectHasVariants[];
void *settings; s16 x,y,z; void *q; u16 pointScale; s32 offset,finalOff; u32 scale; u8 index;void *p,*extra; u16 *point;
if(M2C_FIELD(gEffectNodeResource,s32 *,M2C_FIELD(arg0,u8 *,0x8C)*100)==0)return;
if(M2C_FIELD(arg0,void **,0x5C)){
p=MemAlloc(8);
if(p){M2C_FIELD(p,void **,0)=0;M2C_FIELD(p,void **,4)=0;}
M2C_FIELD(p,void **,0)=M2C_FIELD(arg0,void **,0x5C);M2C_FIELD(p,void **,4)=M2C_FIELD(arg0,void **,0x60);M2C_FIELD(arg0,void **,0x60)=p;
}
M2C_FIELD(arg0,void **,0x5C)=((p=MemAlloc(0x88)) ? init_021ea71c(p):p);
q=M2C_FIELD(arg0,void **,0x5C);
index=M2C_FIELD(arg0,u8 *,0x8C); offset=(u32)index*24U;
if(gEffectHasVariants[index*44])point=(u16 *)(M2C_FIELD(M2C_FIELD(gEffectTable,void **,offset),void **,40)+arg1*8);
else point=(u16 *)(M2C_FIELD(M2C_FIELD(gEffectTable,void **,offset),void **,40)+gEffectDefaultVariant[offset]*8);
x=M2C_FIELD(point,s16 *,0x50);y=M2C_FIELD(point,s16 *,0x52);z=M2C_FIELD(point,s16 *,0x54);pointScale=M2C_FIELD(point,u16 *,0x56);
if(data_ov002_021f3108[offset]){
extra=M2C_FIELD(M2C_FIELD(gEffectTable,void **,offset),void **,40)+gEffectDefaultVariant[offset]*4;
x+=M2C_FIELD(extra,s16 *,0xC4);y+=M2C_FIELD(extra,s16 *,0xC6);
}
settings=M2C_FIELD(M2C_FIELD(gEffectTable,void **,index*24),void **,40);
scale=(u32)((pointScale*M2C_FIELD(settings,u16 *,0xCC))<<8)>>16;
InitEffectNode(q,index,M2C_FIELD(arg0,u8 *,0x8D));
SetEffectNodePosition(q,x,y,z);
SetEffectScale(q,scale);
SetEffectNodeMotion(q,M2C_FIELD(settings,s16 *,0x88),M2C_FIELD(settings,s16 *,0x8A),M2C_FIELD(settings,s16 *,0x8C),M2C_FIELD(settings,s16 *,0x8E),M2C_FIELD(settings,s16 *,0x90),M2C_FIELD(settings,s16 *,0x92),M2C_FIELD(settings,s16 *,0x94),M2C_FIELD(settings,s16 *,0x96));
SetEffectNodeScreenPosition(q,M2C_FIELD(arg0,s16 *,0x6C),M2C_FIELD(arg0,s16 *,0x6E),M2C_FIELD(arg0,u16 *,0x72));
finalOff=M2C_FIELD(arg0,u8 *,0x8C)*100;
SetEffectNodeResource(q,M2C_FIELD(gEffectNodeResource,s32 *,finalOff),M2C_FIELD(data_ov002_021f3034,u16 *,finalOff),(data_ov002_021f3048+finalOff)[M2C_FIELD(arg0,u8 *,0x8D)*8],0);
}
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

