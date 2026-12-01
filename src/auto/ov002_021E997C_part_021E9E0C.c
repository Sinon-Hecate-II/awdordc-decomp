/* Split from ov002_021E997C.c; original range 0x021E9E0C–0x021EA4BC. */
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
void SetupUnitMoveNode(void *unit,s32 variant) {
void *MemAlloc(s32);void InitEffectNodeAppearance(void *,u8,u8);void SetEffectNodeResourceCore(void *,s32,u16,u8,s32);void SetEffectNodeTranslation(void *,s16,s16,s16);void SetEffectScale(void *,u32);
extern u8 data_ov002_021ea704[],data_ov002_021f3024[],data_ov002_021f3036[],data_ov002_021f3049[],gEffectTable[];
void *p,*q,*cfg,*pose;u32 scale;s32 resOfs;s16 x,y;
if(!M2C_FIELD(data_ov002_021f3024,s32 *,M2C_FIELD(unit,u8 *,140)*100))return;
if(M2C_FIELD(unit,void **,84)){
p=MemAlloc(8);if(p){M2C_FIELD(p,void **,0)=0;M2C_FIELD(p,void **,4)=0;}
M2C_FIELD(p,void **,0)=M2C_FIELD(unit,void **,84);M2C_FIELD(p,void **,4)=M2C_FIELD(unit,void **,88);M2C_FIELD(unit,void **,88)=p;}
M2C_FIELD(unit,void **,84)=((p=MemAlloc(84)) ? init_021ea37c(p):p);
q=M2C_FIELD(unit,void **,84);
InitEffectNodeAppearance(q,M2C_FIELD(unit,u8 *,140),M2C_FIELD(unit,u8 *,141));
cfg=M2C_FIELD(M2C_FIELD(gEffectTable,void **,M2C_FIELD(unit,u8 *,140)*24),void **,40);
x=M2C_FIELD(cfg,s16 *,120);y=M2C_FIELD(cfg,s16 *,122);
if(variant!=-1){pose=cfg+variant*4;x+=M2C_FIELD(pose,s16 *,176);y+=M2C_FIELD(pose,s16 *,178);}
scale=(u32)((M2C_FIELD(cfg,u16 *,126)*M2C_FIELD(cfg,u16 *,204))<<8)>>16;
SetEffectNodeTranslation(q,x,y,M2C_FIELD(cfg,s16 *,124));
SetEffectScale(q,scale);
resOfs=M2C_FIELD(unit,u8 *,140)*100;
SetEffectNodeResourceCore(q,M2C_FIELD(data_ov002_021f3024,s32 *,resOfs),M2C_FIELD(data_ov002_021f3036,u16 *,resOfs),M2C_FIELD(data_ov002_021f3049+resOfs,u8 *,M2C_FIELD(unit,u8 *,141)*8),0);
}

#pragma opt_propagation off
#pragma opt_common_subs off
/* Replaces an object's effect node (if any) with a fresh one built from the
 * effect table: position, optional variant offset, scale, transform, screen
 * position and resource.  The "alt" indices are !index, the table's other
 * entry. */
void SpawnEffectNode(void *obj, s32 frames, s32 variant) {
void *MemAlloc(s32);
void InitEffectNode(void *,u8,u8);
void SetEffectNodePosition(void *,s16,s16,s16);
void SetEffectScale(void *,u32);
void SetEffectNodeTransform(void *,s16,s16,s16,s32,s32,s32,s32);
void SetEffectNodeScreenPosition(void *,s16,s16,u16);
void SetEffectNodeResource(void *,s32,u16,u8,s32);
extern u8 gEffectNodeResource[],gEffectTable[],gEffectDefaultVariant[],data_ov002_021f304a[],data_ov002_021f3034[];
void *p,*settings,*other,*t;
s16 x,y;
u32 scale;
void *node;
u8 index;
s32 altInit,alt1,alt2,alt3,alt4,alt5;
altInit = !M2C_FIELD(obj,u8 *,0x8c);
if(!M2C_FIELD(gEffectNodeResource,s32 *,altInit*100))return;
if(M2C_FIELD(obj,void **,0x5c)){
p=MemAlloc(8);
if(p){M2C_FIELD(p,void **,0)=0;M2C_FIELD(p,void **,4)=0;}
M2C_FIELD(p,void **,0)=M2C_FIELD(obj,void **,0x5c);
M2C_FIELD(p,void **,4)=M2C_FIELD(obj,void **,0x60);
M2C_FIELD(obj,void **,0x60)=p;
}
M2C_FIELD(obj,void **,0x5c)=((p=MemAlloc(0x88)) ? init_021ea71c(p):p);
node=M2C_FIELD(obj,void **,0x5c);
index=M2C_FIELD(obj,u8 *,0x8c);
settings=((EffectSet *)M2C_FIELD(gEffectTable,void **,index*24))->config;
x=((EffectConfig *)settings)->posX;y=((EffectConfig *)settings)->posY;
if(variant!=-1){t=(u8 *)settings+variant*4;x+=M2C_FIELD(t,s16 *,0xb0);y+=M2C_FIELD(t,s16 *,0xb2);}
settings=((EffectSet *)M2C_FIELD(gEffectTable,void **,index*24))->config;
scale=(u32)((((EffectConfig *)settings)->scale*((EffectConfig *)settings)->textureScale)<<8)>>16;
alt1 = !index;
alt2 = !index;
frames+=M2C_FIELD(M2C_FIELD((u8 *)M2C_FIELD(gEffectTable,void **,alt2*24)+gEffectDefaultVariant[alt1*24]*4,void **,0x2c),u8 *,2);
alt3 = !index;
other=((EffectSet *)M2C_FIELD(gEffectTable,void **,alt3*24))->config;
InitEffectNode(node,index,M2C_FIELD(obj,u8 *,0x8d));
SetEffectNodePosition(node,x,y,M2C_FIELD(M2C_FIELD(M2C_FIELD(gEffectTable,void **,M2C_FIELD(obj,u8 *,0x8c)*24),void **,40),s16 *,0x7c));
SetEffectScale(node,scale);
SetEffectNodeTransform(node,((EffectConfig *)other)->transform[0],((EffectConfig *)other)->transform[1],((EffectConfig *)other)->transform[2],((EffectConfig *)other)->transform[3],frames,((EffectConfig *)other)->transform[4],((EffectConfig *)other)->transform[5]);
SetEffectNodeScreenPosition(node,M2C_FIELD(obj,s16 *,0x6c),M2C_FIELD(obj,s16 *,0x6e),M2C_FIELD(obj,u16 *,0x72));
index=M2C_FIELD(obj,u8 *,0x8c);
alt4 = !index;
alt5 = !index;
SetEffectNodeResource(node,M2C_FIELD(gEffectNodeResource,s32 *,alt5*100),M2C_FIELD(data_ov002_021f3034,u16 *,alt4*100),(data_ov002_021f304a+index*100)[M2C_FIELD(obj,u8 *,0x8d)*8],1);
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Sets up the unit's action (attack) effect node from the effect's second
 * position set, shifting it by the chosen variant's x/y offset, and links the
 * new node in front of the one it replaces. */
void SetupUnitActionNode(void *unit,s32 variant) {
void *MemAlloc(s32);void InitEffectNodeAppearance(void *,u8,u8);void SetEffectNodeResourceCore(void *,s32,u16,u8,s32);void SetEffectNodeTranslation(void *,s16,s16,s16);void SetEffectScale(void *,u32);
extern u8 data_ov002_021ea704[],data_ov002_021f3028[],data_ov002_021f3038[],data_ov002_021f304b[],gEffectTable[];
void *p,*q,*pose;EffectConfig *cfg;u32 scale;s32 resOfs;s16 x,y;
if(!M2C_FIELD(data_ov002_021f3028,s32 *,M2C_FIELD(unit,u8 *,140)*100))return;
if(M2C_FIELD(unit,void **,84)){
p=MemAlloc(8);if(p){M2C_FIELD(p,void **,0)=0;M2C_FIELD(p,void **,4)=0;}
M2C_FIELD(p,void **,0)=M2C_FIELD(unit,void **,84);M2C_FIELD(p,void **,4)=M2C_FIELD(unit,void **,88);M2C_FIELD(unit,void **,88)=p;}
M2C_FIELD(unit,void **,84)=((p=MemAlloc(84)) ? init_021ea37c(p):p);
q=M2C_FIELD(unit,void **,84);
InitEffectNodeAppearance(q,M2C_FIELD(unit,u8 *,140),M2C_FIELD(unit,u8 *,141));
cfg=((EffectSet *)M2C_FIELD(gEffectTable,void **,M2C_FIELD(unit,u8 *,140)*24))->config;
x=cfg->pos2X;y=cfg->pos2Y;
if(variant!=-1){pose=(u8 *)cfg+variant*4;x+=M2C_FIELD(pose,s16 *,176);y+=M2C_FIELD(pose,s16 *,178);}
scale=(u32)((cfg->scale2*cfg->textureScale)<<8)>>16;
SetEffectNodeTranslation(q,x,y,cfg->pos2Z);
SetEffectScale(q,scale);
resOfs=M2C_FIELD(unit,u8 *,140)*100;
SetEffectNodeResourceCore(q,M2C_FIELD(data_ov002_021f3028,s32 *,resOfs),M2C_FIELD(data_ov002_021f3038,u16 *,resOfs),M2C_FIELD(data_ov002_021f304b+resOfs,u8 *,M2C_FIELD(unit,u8 *,141)*8),0);
}

/* Builds a unit's action-animation node for effects carrying the extended
   resource set: places it at the effect's second position set (no variant
   offset) and assigns this node's own resource tables. */
void SetupUnitActionNodeEx(void *unit) {
void *MemAlloc(s32);void InitEffectNodeAppearance(void *,u8,u8);void SetEffectNodeResourceCore(void *,s32,u16,u8,s32);void SetEffectNodeTranslation(void *,s16,s16,s16);void SetEffectScale(void *,u32);
extern u8 data_ov002_021ea704[],data_ov002_021f302c[],data_ov002_021f303a[],data_ov002_021f304c[],gEffectTable[];
void *p,*q;EffectConfig *cfg;u32 scale;s32 resOfs;
if(!M2C_FIELD(data_ov002_021f302c,s32 *,M2C_FIELD(unit,u8 *,140)*100))return;
if(M2C_FIELD(unit,void **,84)){
p=MemAlloc(8);if(p){M2C_FIELD(p,void **,0)=0;M2C_FIELD(p,void **,4)=0;}
M2C_FIELD(p,void **,0)=M2C_FIELD(unit,void **,84);M2C_FIELD(p,void **,4)=M2C_FIELD(unit,void **,88);M2C_FIELD(unit,void **,88)=p;}
M2C_FIELD(unit,void **,84)=((p=MemAlloc(84)) ? init_021ea37c(p):p);
q=M2C_FIELD(unit,void **,84);
InitEffectNodeAppearance(q,M2C_FIELD(unit,u8 *,140),M2C_FIELD(unit,u8 *,141));
cfg=((EffectSet *)M2C_FIELD(gEffectTable,void **,M2C_FIELD(unit,u8 *,140)*24))->config;
scale=(u32)((cfg->scale2*cfg->textureScale)<<8)>>16;
SetEffectNodeTranslation(q,cfg->pos2X,cfg->pos2Y,cfg->pos2Z);
SetEffectScale(q,scale);
resOfs=M2C_FIELD(unit,u8 *,140)*100;
SetEffectNodeResourceCore(q,M2C_FIELD(data_ov002_021f302c,s32 *,resOfs),M2C_FIELD(data_ov002_021f303a,u16 *,resOfs),M2C_FIELD(data_ov002_021f304c+resOfs,u8 *,M2C_FIELD(unit,u8 *,141)*8),0);
}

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

