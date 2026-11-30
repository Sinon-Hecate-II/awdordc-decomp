/* 16 functions from 0x021E8984 to 0x021E997C (ov002), found by ds-decomp. */
#include "common.h"
#include "ov002_effects.h"
#include "ov002_panel.h"
static inline void Translate021e9014(s32 x,s32 y,s32 z) {
 volatile s32 *p=(volatile s32 *)0x4000444;
 p[11]=x;p[11]=y;p[11]=z;
}
static inline void CopyView021e8984(u16 **engine,s32 destination,s32 source) {
 u16 value=M2C_FIELD(*engine,volatile u16 *,source);
 M2C_FIELD(*engine,volatile u16 *,destination)=value;
}
static inline void *Next021e8e8c(void *head, void *node) {
 if(node==0) { if(M2C_FIELD(head,void **,0)==0)return 0; return head; }
 return M2C_FIELD(node,void **,4);
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma scheduling off
void func_ov002_021e8984(void *arg0){
s32 IsBattleSceneIntro(void *);s32 EaseInterpolate(s32,s32,s32,s32,s32);void SetGxPolygonAttr(s32,s32);void SetGxTextureParams(s32,s32,s32,s32,s32);void DrawTexturedQuadUVFlip(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);void DrawUnitModelTree(void *);void func_ov002_021e4b94(void *);
extern u16 **gCur3DSpriteEngine;extern u8 gScreenCountryAssets[],gBattleSceneState[],data_ov002_021f3043[],data_ov002_021f303c[];
s32 j,x,y,alpha,t,i,depth;u8 used,best;void *p;volatile s32 *matrix=(volatile s32 *)0x4000444;
x=M2C_FIELD(arg0,s16 *,0x1e)+M2C_FIELD(arg0,s16 *,0x22);y=M2C_FIELD(arg0,s16 *,0x24);
if(x||y){matrix[0]=0;if(!M2C_FIELD(arg0,u8 *,0x27)){Translate021e9014(x,y,0);}else{Translate021e9014(-x,y,0);}}
if(!M2C_FIELD(arg0,u8 *,0x27)){
M2C_FIELD(*gCur3DSpriteEngine,volatile s16 *,0x3e)=-(x+M2C_FIELD(arg0,s16 *,0x20));
{void *engine=gCur3DSpriteEngine; u16 value=M2C_FIELD(M2C_FIELD(engine,void **,0),volatile u16 *,0x3e);M2C_FIELD(M2C_FIELD(engine,void **,0),volatile u16 *,0x3c)=value;}
}else{
M2C_FIELD(*gCur3DSpriteEngine,volatile s16 *,0x3e)=x+M2C_FIELD(arg0,s16 *,0x20);
{void *engine=gCur3DSpriteEngine; u16 value=M2C_FIELD(M2C_FIELD(engine,void **,0),volatile u16 *,0x3e);M2C_FIELD(M2C_FIELD(engine,void **,0),volatile u16 *,0x3c)=value;}
}
M2C_FIELD(*gCur3DSpriteEngine,volatile s16 *,0x46)=y;
{void *engine=gCur3DSpriteEngine; u16 value=M2C_FIELD(M2C_FIELD(engine,void **,0),volatile u16 *,0x46);M2C_FIELD(M2C_FIELD(engine,void **,0),volatile u16 *,0x44)=value;}
if(M2C_FIELD(M2C_FIELD(gScreenCountryAssets,void **,(s16)M2C_FIELD(arg0,u8 *,0x27)*24),s32 *,16)!=0&&!IsBattleSceneIntro(gBattleSceneState)){
t=M2C_FIELD(arg0,u8 *,0x29)&127;
if(t<32)alpha=0;else if(t<64)alpha=(s16)EaseInterpolate(0,0,31,t-32,32);else if(t<96)alpha=31;else alpha=(s16)EaseInterpolate(0,31,0,t-96,32);
if(alpha){SetGxPolygonAttr(31,alpha&255);
t=(s16)M2C_FIELD(arg0,u8 *,0x27)*100;
SetGxTextureParams(3,256,128,M2C_FIELD(data_ov002_021f303c,u16 *,t),data_ov002_021f3043[t]);
DrawTexturedQuadUVFlip(0,120,100,256,72,0,0,256,72,M2C_FIELD(arg0,u8 *,0x27)!=0,0);
}
SetGxPolygonAttr(0,31);
}
matrix[0]=0;Translate021e9014(128,0,0);
t=(s32)(M2C_FIELD(arg0,u16 *,0x1c)<<12)>>8;matrix[10]=t;matrix[10]=t;matrix[10]=4096;
used=0;j=0;
do{depth=-32767;best=255;i=0;do{p=M2C_FIELD((u8 *)arg0+i*4,void **,8);if(p&&!(used&(1<<i))){if(depth<=M2C_FIELD(p,s16 *,0x70)){depth=M2C_FIELD(p,s16 *,0x70);best=i;}}i++;}while(i<5);
if(best==255)break;
DrawUnitModelTree(M2C_FIELD((u8 *)arg0+best*4,void **,8));used|=1<<best;j++;
}while(j<5);
*(volatile s32 *)0x4000448=1;if(x||y)*(volatile s32 *)0x4000448=1;
func_ov002_021e4b94(arg0);
}
#pragma scheduling on
/* Free the five unit models a battle unit view holds and stop the sound of the
 * view's effect slot. */
void DestroyBattleUnitView(void *view) {
void HeapFreeBlock(void *);
void DestroyUnitModel(void *);
s32 i=0;
do {
if(M2C_FIELD((u32)view+(i<<2),void **,UNIT_VIEW_SLOTS)!=0) {
DestroyUnitModel(M2C_FIELD((u32)view+(i<<2),void **,UNIT_VIEW_SLOTS));
if(M2C_FIELD((u32)view+(i<<2),void **,UNIT_VIEW_SLOTS)!=0) {
HeapFreeBlock(M2C_FIELD((u32)view+(i<<2),void **,UNIT_VIEW_SLOTS));
M2C_FIELD((u32)view+(i<<2),void **,UNIT_VIEW_SLOTS)=0;
}
}
i++;
}while(i<UNIT_VIEW_MODEL_COUNT);
StopEffectSlotSound(M2C_FIELD(view,u8 *,UNIT_VIEW_SIDE),0,1);
}
#pragma pop
/* Set the 8.8 scale a battle unit view's sprite is drawn at (0x100 = 1.0). */
void SetUnitViewScale(void *view, s16 scale) {
    M2C_FIELD(view, s16 *, UNIT_VIEW_SCALE) = scale;
}

/* Set up a battle-scene unit model: reset its effect script and mark it and its
 * children active, clear the transform and animation state, stagger the animation
 * frame by the slot variant, and record the country and variant it plays. */
void InitUnitModel(void *model, s8 country, s8 variant) {
    M2C_UNK InitEffectNodeAppearance();
    M2C_UNK Ov002_EnableEffectNodes(void *);
    InitEffectNodeAppearance(model, country, variant);
    Ov002_EnableEffectNodes(model);
    M2C_FIELD(model, s16 *, UNIT_MODEL_X) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_Y) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_Z) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_SCALE) = 0x100;
    M2C_FIELD(model, s32 *, UNIT_MODEL_ROT_X) = 0;
    M2C_FIELD(model, s32 *, UNIT_MODEL_ROT_Y) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_STEP_X) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_STEP_Y) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_ROCK_X) = 0;
    M2C_FIELD(model, s16 *, UNIT_MODEL_ROCK_Y) = 0;
    M2C_FIELD(model, s32 *, UNIT_MODEL_FRAME) = (s32)(variant * 0x10);
    M2C_FIELD(model, s32 *, UNIT_MODEL_UNUSED_84) = 0;
    M2C_FIELD(model, s8 *, UNIT_MODEL_COUNTRY) = country;
    M2C_FIELD(model, s8 *, UNIT_MODEL_VARIANT) = variant;
}

/* Per-frame step of a unit model's rocking rotation (+0x7E): a fixed curve
   selected by the animation kind, moving the offset out by one on the first
   half of the animation and back by one on the second half so it returns to
   zero over a loop.  animationKind comes from the caller's per-model table,
   frame is the model's animation frame counter; returns +1, -1 or 0. */
s32 GetUnitRotationDelta(s32 animationKind,s32 frame){
if(animationKind){switch(frame){
case 0x6f:case 0x70:case 0x72:case 0x75:case 0x79:case 0x7f:return 1;
case 0xef:case 0xf0:case 0xf2:case 0xf5:case 0xf9:case 0xff:return -1;
}}
else{switch(frame){case 0x59:case 0x5b:case 0x5f:return 1;case 0xb9:case 0xbb:case 0xbf:return -1;}}
return 0;}

/* Length of an effect model's rocking-rotation loop: 256 frames for an effect
 * that swaps between timed variants, 192 for one that does not. */
s32 GetEffectAnimFrameCount(s32 hasVariants) {
    if (hasVariants != 0) {
        return EFFECT_ANIM_FRAME_COUNT_VARIANTS;
    }
    return EFFECT_ANIM_FRAME_COUNT_PLAIN;
}

/* Advance one unit's animation: tick its child lists, accumulate position deltas, and step its frame. */
void StepUnitModel(void *unit){
void func_ov002_021e1844(void *);void UpdateEffectNode(void *);void AdvanceEffectDisc(void *);
extern u8 gEffectTable[],gEffectHasVariants[];
void *node;
func_ov002_021e1844(unit);
node=0;
while((node=Next021e8e8c(unit+0x54,node))!=0){func_ov002_021e1844(M2C_FIELD(node,void **,0));}
node=0;
while((node=Next021e8e8c(unit+0x5c,node))!=0){UpdateEffectNode(M2C_FIELD(node,void **,0));}
node=0;
while((node=Next021e8e8c(unit+0x64,node))!=0){AdvanceEffectDisc(M2C_FIELD(node,void **,0));}
M2C_FIELD(unit,s32 *,0x74)+=M2C_FIELD(unit,s16 *,0x88);
M2C_FIELD(unit,s32 *,0x78)+=M2C_FIELD(unit,s16 *,0x8a);
if(M2C_FIELD(M2C_FIELD(gEffectTable,void **,M2C_FIELD(unit,u8 *,0x8c)*24),u8 *,0x3d)==2){
M2C_FIELD(unit,s32 *,0x80)++;
M2C_FIELD(unit,s16 *,0x7e)+=GetUnitRotationDelta(gEffectHasVariants[M2C_FIELD(unit,u8 *,0x8c)*44],M2C_FIELD(unit,s32 *,0x80));
if(M2C_FIELD(unit,s32 *,0x80)==GetEffectAnimFrameCount(gEffectHasVariants[M2C_FIELD(unit,u8 *,0x8c)*44]))M2C_FIELD(unit,s32 *,0x80)=0;
}}

/* Place a unit model in the battle scene by setting its X, Y and Z position. */
void SetUnitModelPosition(void *model, s16 x, s16 y, s16 z) {
    M2C_FIELD(model, s16 *, UNIT_MODEL_X) = x;
    M2C_FIELD(model, s16 *, UNIT_MODEL_Y) = y;
    M2C_FIELD(model, s16 *, UNIT_MODEL_Z) = z;
}

/* Set a unit model's scale (8.8 fixed point; 0x100 is 1.0). */
void SetUnitModelScale(void *model, s16 scale) {
    M2C_FIELD(model, s16 *, UNIT_MODEL_SCALE) = scale;
}

/* Set the per-frame X/Y position delta a unit model's animation advances by. */
void SetUnitModelStep(void *model, s16 stepX, s16 stepY) {
    M2C_FIELD(model, s16 *, UNIT_MODEL_STEP_X) = stepX;
    M2C_FIELD(model, s16 *, UNIT_MODEL_STEP_Y) = stepY;
}

/* Draws a unit model: pushes the GX transform, applies its position (mirrored when the
 * flip byte at +0x8C is set), scale and the two optional rotation offsets, then draws
 * the model and its three child lists; pops the transforms at the end. */
void DrawUnitModelTree(void *unit){
void func_ov002_021e1ef8(void *,s32);void Ov002_DrawEffectNode(void *);void DrawModelEffectDisc(void *);
void *node,*child;s32 transX,transZ,transY,modelScale;volatile u32 *matrix=(volatile u32 *)0x4000444;
matrix[0]=0;
if(!M2C_FIELD(unit,u8 *,0x8c)){
Translate021e9014(-M2C_FIELD(unit,s16 *,0x6c),M2C_FIELD(unit,s16 *,0x6e),M2C_FIELD(unit,s16 *,0x70));
}else{Translate021e9014(M2C_FIELD(unit,s16 *,0x6c),M2C_FIELD(unit,s16 *,0x6e),M2C_FIELD(unit,s16 *,0x70));}
modelScale=(s32)(M2C_FIELD(unit,u16 *,0x72)<<12)>>8;
*(volatile s32 *)0x400046c=modelScale;*(volatile s32 *)0x400046c=modelScale;*(volatile s32 *)0x400046c=0x1000;
if(M2C_FIELD(unit,s32 *,0x74)||M2C_FIELD(unit,s32 *,0x78)){
matrix[0]=0;
if(!M2C_FIELD(unit,u8 *,0x8c)){Translate021e9014(-(M2C_FIELD(unit,s32 *,0x74)>>8),M2C_FIELD(unit,s32 *,0x78)>>8,0);}else{Translate021e9014(M2C_FIELD(unit,s32 *,0x74)>>8,M2C_FIELD(unit,s32 *,0x78)>>8,0);}
}
if(M2C_FIELD(unit,s16 *,0x7c)||M2C_FIELD(unit,s16 *,0x7e)){
matrix[0]=0;
if(!M2C_FIELD(unit,u8 *,0x8c)){transX=-M2C_FIELD(unit,s16 *,0x7c);transY=M2C_FIELD(unit,s16 *,0x7e);matrix[11]=transX;matrix[11]=transY;matrix[11]=0;}
else{transX=M2C_FIELD(unit,s16 *,0x7c);transY=M2C_FIELD(unit,s16 *,0x7e);matrix[11]=transX;matrix[11]=transY;matrix[11]=0;}
}
func_ov002_021e1ef8(unit,0);
node=0;while((node=Next021e8e8c(unit+0x54,node))!=0){child=M2C_FIELD(node,void **,0);if(M2C_FIELD(child,u8 *,0x4a))func_ov002_021e1ef8(child,0);}
node=0;while((node=Next021e8e8c(unit+0x5c,node))!=0){child=M2C_FIELD(node,void **,0);if(M2C_FIELD(child,u8 *,0x4a))Ov002_DrawEffectNode(child);}
node=0;while((node=Next021e8e8c(unit+0x64,node))!=0)DrawModelEffectDisc(M2C_FIELD(node,void **,0));
if(M2C_FIELD(unit,s16 *,0x7c)||M2C_FIELD(unit,s16 *,0x7e))*(volatile u32 *)0x4000448=1;
if(M2C_FIELD(unit,s32 *,0x74)||M2C_FIELD(unit,s32 *,0x78))*(volatile u32 *)0x4000448=1;
node=0;while((node=Next021e8e8c(unit+0x54,node))!=0){child=M2C_FIELD(node,void **,0);if(!M2C_FIELD(child,u8 *,0x4a))func_ov002_021e1ef8(child,0);}
node=0;while((node=Next021e8e8c(unit+0x5c,node))!=0){child=M2C_FIELD(node,void **,0);if(!M2C_FIELD(child,u8 *,0x4a))Ov002_DrawEffectNode(child);}
*(volatile u32 *)0x4000448=1;
}

/* Recursively free a unit model object's three child lists and the model node itself. */
void DestroyUnitModel(void *model) {
void FreeModelList1(void *,void *); void FreeModelList2(void *,void *); void FreeModelList3(void *,void *);
void FreeModelNode(void *); void FreeModelNodeNoOp(void *); void HeapFreeBlock(void *);
void *node,*child;
node=M2C_FIELD(model,void **,88);if(node!=0){child=M2C_FIELD(node,void **,4);if(child!=0){if(M2C_FIELD(child,void **,4)!=0)FreeModelList1((u8*)model+84,M2C_FIELD(child,void **,4));
if(M2C_FIELD(child,void **,0)!=0)FreeModelNode(M2C_FIELD(child,void **,0));
if(M2C_FIELD(child,void **,0)!=0){HeapFreeBlock(M2C_FIELD(child,void **,0));M2C_FIELD(child,void **,0)=0;}
if(M2C_FIELD(child,void **,4)!=0){HeapFreeBlock(M2C_FIELD(child,void **,4));M2C_FIELD(child,void **,4)=0;}
}
if(M2C_FIELD(node,void **,0)!=0)FreeModelNode(M2C_FIELD(node,void **,0));
if(M2C_FIELD(node,void **,0)!=0){HeapFreeBlock(M2C_FIELD(node,void **,0));M2C_FIELD(node,void **,0)=0;}
if(M2C_FIELD(node,void **,4)!=0){HeapFreeBlock(M2C_FIELD(node,void **,4));M2C_FIELD(node,void **,4)=0;}
}
if(M2C_FIELD(model,void **,84)!=0)FreeModelNode(M2C_FIELD(model,void **,84));
if(M2C_FIELD(model,void **,84)!=0){HeapFreeBlock(M2C_FIELD(model,void **,84));M2C_FIELD(model,void **,84)=0;}
if(M2C_FIELD(model,void **,88)!=0){HeapFreeBlock(M2C_FIELD(model,void **,88));M2C_FIELD(model,void **,88)=0;}
node=M2C_FIELD(model,void **,96);if(node!=0){child=M2C_FIELD(node,void **,4);if(child!=0){if(M2C_FIELD(child,void **,4)!=0)FreeModelList2((u8*)model+92,M2C_FIELD(child,void **,4));
if(M2C_FIELD(child,void **,0)!=0)FreeModelNode(M2C_FIELD(child,void **,0));
if(M2C_FIELD(child,void **,0)!=0){HeapFreeBlock(M2C_FIELD(child,void **,0));M2C_FIELD(child,void **,0)=0;}
if(M2C_FIELD(child,void **,4)!=0){HeapFreeBlock(M2C_FIELD(child,void **,4));M2C_FIELD(child,void **,4)=0;}
}
if(M2C_FIELD(node,void **,0)!=0)FreeModelNode(M2C_FIELD(node,void **,0));
if(M2C_FIELD(node,void **,0)!=0){HeapFreeBlock(M2C_FIELD(node,void **,0));M2C_FIELD(node,void **,0)=0;}
if(M2C_FIELD(node,void **,4)!=0){HeapFreeBlock(M2C_FIELD(node,void **,4));M2C_FIELD(node,void **,4)=0;}
}
if(M2C_FIELD(model,void **,92)!=0)FreeModelNode(M2C_FIELD(model,void **,92));
if(M2C_FIELD(model,void **,92)!=0){HeapFreeBlock(M2C_FIELD(model,void **,92));M2C_FIELD(model,void **,92)=0;}
if(M2C_FIELD(model,void **,96)!=0){HeapFreeBlock(M2C_FIELD(model,void **,96));M2C_FIELD(model,void **,96)=0;}
node=M2C_FIELD(model,void **,104);if(node!=0){child=M2C_FIELD(node,void **,4);if(child!=0){if(M2C_FIELD(child,void **,4)!=0)FreeModelList3((u8*)model+100,M2C_FIELD(child,void **,4));
if(M2C_FIELD(child,void **,0)!=0)FreeModelNodeNoOp(M2C_FIELD(child,void **,0));
if(M2C_FIELD(child,void **,0)!=0){HeapFreeBlock(M2C_FIELD(child,void **,0));M2C_FIELD(child,void **,0)=0;}
if(M2C_FIELD(child,void **,4)!=0){HeapFreeBlock(M2C_FIELD(child,void **,4));M2C_FIELD(child,void **,4)=0;}
}
if(M2C_FIELD(node,void **,0)!=0)FreeModelNodeNoOp(M2C_FIELD(node,void **,0));
if(M2C_FIELD(node,void **,0)!=0){HeapFreeBlock(M2C_FIELD(node,void **,0));M2C_FIELD(node,void **,0)=0;}
if(M2C_FIELD(node,void **,4)!=0){HeapFreeBlock(M2C_FIELD(node,void **,4));M2C_FIELD(node,void **,4)=0;}
}
if(M2C_FIELD(model,void **,100)!=0)FreeModelNodeNoOp(M2C_FIELD(model,void **,100));
if(M2C_FIELD(model,void **,100)!=0){HeapFreeBlock(M2C_FIELD(model,void **,100));M2C_FIELD(model,void **,100)=0;}
if(M2C_FIELD(model,void **,104)!=0){HeapFreeBlock(M2C_FIELD(model,void **,104));M2C_FIELD(model,void **,104)=0;}
FreeModelNode(model);
}

/* Recursively tear down a node's right chain, cleaning up its left children. */
void FreeModelList2(void *owner, void *node) {
void FreeModelNode(void *);
void HeapFreeBlock(void *);
void *right;
void *rightRight;
right = M2C_FIELD(node, void **, 4);
if (right != NULL) {
rightRight = M2C_FIELD(right, void **, 4);
if (rightRight != NULL) {
if (M2C_FIELD(rightRight, void **, 4) != NULL) FreeModelList2(owner, M2C_FIELD(rightRight, void **, 4));
if (M2C_FIELD(rightRight, void **, 0) != NULL) FreeModelNode(M2C_FIELD(rightRight, void **, 0));
if (M2C_FIELD(rightRight, void **, 0) != NULL) { HeapFreeBlock(M2C_FIELD(rightRight, void **, 0)); M2C_FIELD(rightRight, void **, 0) = NULL; }
if (M2C_FIELD(rightRight, void **, 4) != NULL) { HeapFreeBlock(M2C_FIELD(rightRight, void **, 4)); M2C_FIELD(rightRight, void **, 4) = NULL; }
}
if (M2C_FIELD(right, void **, 0) != NULL) FreeModelNode(M2C_FIELD(right, void **, 0));
if (M2C_FIELD(right, void **, 0) != NULL) { HeapFreeBlock(M2C_FIELD(right, void **, 0)); M2C_FIELD(right, void **, 0) = NULL; }
if (M2C_FIELD(right, void **, 4) != NULL) { HeapFreeBlock(M2C_FIELD(right, void **, 4)); M2C_FIELD(right, void **, 4) = NULL; }
}
if (M2C_FIELD(node, void **, 0) != NULL) FreeModelNode(M2C_FIELD(node, void **, 0));
if (M2C_FIELD(node, void **, 0) != NULL) { HeapFreeBlock(M2C_FIELD(node, void **, 0)); M2C_FIELD(node, void **, 0) = NULL; }
if (M2C_FIELD(node, void **, 4) != NULL) { HeapFreeBlock(M2C_FIELD(node, void **, 4)); M2C_FIELD(node, void **, 4) = NULL; }
}

/* Recursively tear down a node's right chain, cleaning its left children via the no-op sibling handler. */
void FreeModelList3(void *owner, void *node) {
void FreeModelNodeNoOp(void *);
void HeapFreeBlock(void *);
void *right;
void *rightRight;
right = M2C_FIELD(node, void **, 4);
if (right != NULL) {
rightRight = M2C_FIELD(right, void **, 4);
if (rightRight != NULL) {
if (M2C_FIELD(rightRight, void **, 4) != NULL) FreeModelList3(owner, M2C_FIELD(rightRight, void **, 4));
if (M2C_FIELD(rightRight, void **, 0) != NULL) FreeModelNodeNoOp(M2C_FIELD(rightRight, void **, 0));
if (M2C_FIELD(rightRight, void **, 0) != NULL) { HeapFreeBlock(M2C_FIELD(rightRight, void **, 0)); M2C_FIELD(rightRight, void **, 0) = NULL; }
if (M2C_FIELD(rightRight, void **, 4) != NULL) { HeapFreeBlock(M2C_FIELD(rightRight, void **, 4)); M2C_FIELD(rightRight, void **, 4) = NULL; }
}
if (M2C_FIELD(right, void **, 0) != NULL) FreeModelNodeNoOp(M2C_FIELD(right, void **, 0));
if (M2C_FIELD(right, void **, 0) != NULL) { HeapFreeBlock(M2C_FIELD(right, void **, 0)); M2C_FIELD(right, void **, 0) = NULL; }
if (M2C_FIELD(right, void **, 4) != NULL) { HeapFreeBlock(M2C_FIELD(right, void **, 4)); M2C_FIELD(right, void **, 4) = NULL; }
}
if (M2C_FIELD(node, void **, 0) != NULL) FreeModelNodeNoOp(M2C_FIELD(node, void **, 0));
if (M2C_FIELD(node, void **, 0) != NULL) { HeapFreeBlock(M2C_FIELD(node, void **, 0)); M2C_FIELD(node, void **, 0) = NULL; }
if (M2C_FIELD(node, void **, 4) != NULL) { HeapFreeBlock(M2C_FIELD(node, void **, 4)); M2C_FIELD(node, void **, 4) = NULL; }
}

/* Update a unit's animation/movement state. mode 0 picks the idle/frame slot from
   the animation table, mode 1 applies a movement value (or -1), mode 2 starts
   an attack/movement action and updates the unit's travel speed. */
void func_ov002_021e97d8(void *unit, s32 mode, s32 value, s32 flag) {
void SetEffectNodeScript(void *, u8);
void SetupUnitMoveNode(void *, s32);
void SetupUnitActionNode(void *, s32);
void SetupUnitActionNodeEx(void *);
void func_ov002_021ea4bc(void *, s16, s16);
extern u8 gEffectTable[], gEffectDefaultVariant[], gEffectHasVariants[];
s32 off;
switch (mode) {
case 0:
off = M2C_FIELD(unit, u8 *, 0x8c) * 24;
if (gEffectDefaultVariant[off] == 0) { SetEffectNodeScript(unit, M2C_FIELD(M2C_FIELD(gEffectTable, void **, off), u8 *, 0x39)); return; }
SetEffectNodeScript(unit, M2C_FIELD(M2C_FIELD(gEffectTable, void **, off), u8 *, 0x3a)); return;
case 1:
if (flag == 0) { SetupUnitMoveNode(unit, value); return; }
SetupUnitMoveNode(unit, -1); return;
case 2:
if (flag == 0) { SetupUnitActionNode(unit, value); return; }
SetEffectNodeScript(unit, M2C_FIELD(M2C_FIELD(gEffectTable, void **, M2C_FIELD(unit, u8 *, 0x8c) * 24), u8 *, 0x3b));
if (gEffectHasVariants[M2C_FIELD(unit, u8 *, 0x8c) * 44]) SetupUnitActionNodeEx(unit); else SetupUnitActionNode(unit, -1);
if (M2C_FIELD(M2C_FIELD(gEffectTable, void **, M2C_FIELD(unit, u8 *, 0x8c) * 24), u8 *, 0x3d) == 0) SetUnitModelStep(unit, 0x800, -0x800); else func_ov002_021ea4bc(unit, 0, 0);
if (M2C_FIELD(M2C_FIELD(gEffectTable, void **, M2C_FIELD(unit, u8 *, 0x8c) * 24), u8 *, 0x3d) != 2) return;
SetUnitModelStep(unit, 0x200, 0x100); M2C_FIELD(unit, s32 *, 0x80) = -1; return;
}
}

/* Spawn the effect node for a scripted event of a unit model one frame before
 * the event's frame: only the start list (mode 1) spawns a node, at the event's
 * variant position, or at the effect's default position when its flag is set. */
void SpawnEffectNodeForEvent(void *unit, s32 frames, s32 mode, s32 variant, s8 useDefaultVariant) {
    void SpawnEffectNode(void *, s32, s32);
    if (mode != 1) {
        return;
    }
    if (useDefaultVariant == 0) {
        SpawnEffectNode(unit, frames, variant);
        return;
    }
    SpawnEffectNode(unit, frames, -1);
}

