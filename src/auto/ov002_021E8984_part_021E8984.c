/* Split from ov002_021E8984.c; original range 0x021E8984–0x021E8CA4. */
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
void DestroyBattleUnitView(void *view);
#pragma pop
/* Set the 8.8 scale a battle unit view's sprite is drawn at (0x100 = 1.0). */
void SetUnitViewScale(void *view, s16 scale);

/* Set up a battle-scene unit model: reset its effect script and mark it and its
 * children active, clear the transform and animation state, stagger the animation
 * frame by the slot variant, and record the country and variant it plays. */
void InitUnitModel(void *model, s8 country, s8 variant);

/* Per-frame step of a unit model's rocking rotation (+0x7E): a fixed curve
   selected by the animation kind, moving the offset out by one on the first
   half of the animation and back by one on the second half so it returns to
   zero over a loop.  animationKind comes from the caller's per-model table,
   frame is the model's animation frame counter; returns +1, -1 or 0. */
s32 GetUnitRotationDelta(s32 animationKind,s32 frame);

/* Length of an effect model's rocking-rotation loop: 256 frames for an effect
 * that swaps between timed variants, 192 for one that does not. */
s32 GetEffectAnimFrameCount(s32 hasVariants);

/* Advance one unit's animation: tick its child lists, accumulate position deltas, and step its frame. */
void StepUnitModel(void *unit);

/* Place a unit model in the battle scene by setting its X, Y and Z position. */
void SetUnitModelPosition(void *model, s16 x, s16 y, s16 z);

/* Set a unit model's scale (8.8 fixed point; 0x100 is 1.0). */
void SetUnitModelScale(void *model, s16 scale);

/* Set the per-frame X/Y position delta a unit model's animation advances by. */
void SetUnitModelStep(void *model, s16 stepX, s16 stepY);

/* Draws a unit model: pushes the GX transform, applies its position (mirrored when the
 * flip byte at +0x8C is set), scale and the two optional rotation offsets, then draws
 * the model and its three child lists; pops the transforms at the end. */
void DrawUnitModelTree(void *unit);

/* Recursively free a unit model object's three child lists and the model node itself. */
void DestroyUnitModel(void *model);

/* Recursively tear down a node's right chain, cleaning up its left children. */
void FreeModelList2(void *owner, void *node);

/* Recursively tear down a node's right chain, cleaning its left children via the no-op sibling handler. */
void FreeModelList3(void *owner, void *node);

/* Update a unit's animation/movement state. mode 0 picks the idle/frame slot from
   the animation table, mode 1 applies a movement value (or -1), mode 2 starts
   an attack/movement action and updates the unit's travel speed. */
void func_ov002_021e97d8(void *unit, s32 mode, s32 value, s32 flag);

/* Spawn the effect node for a scripted event of a unit model one frame before
 * the event's frame: only the start list (mode 1) spawns a node, at the event's
 * variant position, or at the effect's default position when its flag is set. */
void SpawnEffectNodeForEvent(void *unit, s32 frames, s32 mode, s32 variant, s8 useDefaultVariant);

