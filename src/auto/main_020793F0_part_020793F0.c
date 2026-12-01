/* Split from main_020793F0.c; original range 0x020793F0–0x020796B0. */
#include "common.h"
#include "battle_map.h"
#include "sprite.h"
typedef struct { u16 mode:3; u16 rest:13; } Mode0207;
typedef struct { u8 kind:6; u8 group:2; u8 pad[10]; u8 variant:4; u8 rest:4; } UnitBits7971c;
typedef struct { s32 values[4]; } DrawLookup793f0;

/* Timed effect sprite: a 3D sprite object the map spawns as a short-lived
 * effect.  Its hold counter (+0x6C) runs up to the hold length (+0x6E) and the
 * sprite's animation is resumed once the hold is over. */
typedef struct {
    u8  pad00[0x6C];
    s16 elapsed; /* +0x6C frames the hold has run */
    s16 hold;    /* +0x6E frames to hold the animation */
} TimedEffectSprite;
extern const DrawLookup793f0 data_020eb1c0;
extern u8 data_020eb7b8[];

typedef struct {
    s32 x, y, z;
} Vec3;

/* Per-unit draw context (same layout as the one in main_020785B0.c). */
typedef struct { Vec3 pos; void *unit; s32 kind,frame,variant,side,hp,flags; u8 color; u8 pad[3]; s32 extra; u8 mode; u8 pad2[3]; } UnitRenderContext;

#pragma opt_propagation off
void func_020793f0(void *arg0) {
extern M2C_UNK gMapHighlightState;
s32 kind=M2C_FIELD(arg0,s32 *,16);
s32 x=M2C_FIELD(arg0,s32 *,0), y=M2C_FIELD(arg0,s32 *,4), z=M2C_FIELD(arg0,s32 *,8);
DrawLookup793f0 lookup=data_020eb1c0;
s32 frame=lookup.values[M2C_FIELD(&gMapHighlightState,u8 *,2)];
s32 c0=0x7fff,c1=c0,c2=c0,c3=c0,mode;

s32 vx,vy,ex;
s32 *base=(s32 *)(data_020eb7b8+kind*48), *size;
s32 tx,ty,rx,by;u32 alpha;
frame*=104;
if(!M2C_FIELD(arg0,s32 *,44)) mode=0; else { c0=M2C_FIELD(&gMapHighlightState,u16 *,16);c1=M2C_FIELD(&gMapHighlightState,u16 *,18);c2=M2C_FIELD(&gMapHighlightState,u16 *,20);c3=M2C_FIELD(&gMapHighlightState,u16 *,22);mode=2;}
vx=x-384;vy=y-768;ex=x+384;
if(M2C_FIELD(arg0,s32 *,20)==16) {size=base+6;if(size[1]==24)vy=y-1152;}else{size=base+9;base+=3;if(size[1]==32)vy=y-1152;}
tx=(base[0]<<12)+2048;rx=((base[0]+size[0])<<12)+2048;
ty=((base[1]+frame)<<12)+2048;by=((base[1]+frame+size[1])<<12)+2048;
if(M2C_FIELD(arg0,u8 *,40)) { s32 tmp=tx;tx=rx-4096;rx=tmp-4096;}
*(volatile u32 *)0x40004a8=0x6f5049a4;
*(volatile u32 *)0x40004ac=((M2C_FIELD(arg0,u32 *,24)<<5)+0x1200)>>4;
alpha=M2C_FIELD(arg0,u8 *,48)?12:31;
tx=(s32)(tx<<8)>>16;ty=(s32)(ty<<8)>>16;rx=(s32)(rx<<8)>>16;by=(s32)(by<<8)>>16;
vx=(s16)vx;vy=(s16)vy;ex=(s16)ex;y=(s16)y;z=(s16)z;
*(volatile u32 *)0x40004a4=M2C_FIELD(&gMapHighlightState,u32 *,8)|(M2C_FIELD(&gMapHighlightState,u32 *,4)|(mode<<4)|128)|0x2000000|(alpha<<16);
*(volatile u32 *)0x4000500=1;
*(volatile u32 *)0x4000488=(u16)tx|((u16)ty<<16);
*(volatile u32 *)0x4000480=c0;
*(volatile u32 *)0x400048c=(u16)vx|((u16)vy<<16);*(volatile u32 *)0x400048c=(u16)z;
*(volatile u32 *)0x4000488=(u16)tx|((u16)by<<16);
*(volatile u32 *)0x4000480=c1;
*(volatile u32 *)0x400048c=(u16)vx|((u16)y<<16);*(volatile u32 *)0x400048c=(u16)z;
*(volatile u32 *)0x4000488=(u16)rx|((u16)by<<16);
*(volatile u32 *)0x4000480=c2;
*(volatile u32 *)0x400048c=(u16)ex|((u16)y<<16);*(volatile u32 *)0x400048c=(u16)z;
*(volatile u32 *)0x4000488=(u16)rx|((u16)ty<<16);
*(volatile u32 *)0x4000480=c3;
*(volatile u32 *)0x400048c=(u16)ex|((u16)vy<<16);*(volatile u32 *)0x400048c=(u16)z;
*(volatile u32 *)0x4000504=0;
}
#pragma opt_propagation reset
/* Draw the hit-point counter icon of the unit whose render context is given: the
 * icon number is the unit's hit points (1..9), moved to the zoomed icon row when
 * the view is zoomed in and mirrored when the sprite faces the other way. */
void DrawUnitHpIcon(Vec3 *pos, UnitRenderContext *ctx);

#pragma opt_propagation off
/* Pick the status icon that belongs to a unit (by side/variant in mode 2, else by
   its status flags, with a pseudo-random pick from the candidates) and draw it as
   a 3D quad at the unit's position. */
void DrawUnitStatusIcon(Vec3 *pos, UnitRenderContext *ctx);
void func_020799dc(void *arg0, void *arg1, void *arg2, u32 arg3);
#pragma scheduling reset
/* Give a timed effect sprite its position (the wrapper's child at 0x80, 0x180 in
 * 1/16-cell units) and start it holding its animation for 16 frames. */
void InitTimedEffectSprite(void *sprite);

/* Per-frame handler of the timed effect sprite class: count the hold frame and
 * resume the sprite's animation once the hold length is reached. */
void UpdateTimedEffectSprite(TimedEffectSprite *sprite);

/* Spawn the timed effect sprite for `owner` with the default 16-frame hold. */
void SpawnTimedEffectSprite(M2C_UNK owner);

/* Spawn a timed effect sprite under `owner`: play the effect sound (0x82), create
 * a child sprite of the effect class at data_02100ab0 and give it a hold length
 * of `holdFrames` (+0x6E, which its update counts at +0x6C before it resumes its
 * animation). */
M2C_UNK CreateTimedEffectSprite(M2C_UNK holdFrames, M2C_UNK owner);

/* Give a mirrored timed effect sprite its position (the wrapper child's x/y,
 * 0x180 and 0x80 in 1/16-cell units) and start it holding its animation for
 * its default 16 frames. */
void InitMirroredTimedEffectSprite(TimedEffectSprite *sprite);

/* Per-frame handler of the mirrored timed effect sprite class: count the hold
 * frame and resume the sprite's animation once the hold length is reached. */
void UpdateMirroredTimedEffectSprite(TimedEffectSprite *sprite);

/* Spawn the mirrored timed effect sprite for `owner` with the default 16-frame
 * hold (the non-mirrored twin is SpawnTimedEffectSprite). */
void SpawnMirroredTimedEffectSprite(M2C_UNK owner);

/* Spawn a mirrored timed effect sprite under `owner` and hold its animation for
 * `holdFrames` frames (the sprite's update counts them at +0x6C, then resumes
 * the animation).  Unlike CreateTimedEffectSprite it plays no sound. */
M2C_UNK CreateMirroredTimedEffectSprite(M2C_UNK holdFrames, M2C_UNK owner);

/* Project the centre of map tile (tileX, tileY) into screen coordinates (`screen`):
 * the tile centre in the map's fixed-point cell units (0x300 per cell, half a cell
 * in) is handed to func_02079c90, which unprojects it through the map view. */
void MapTileToScreen(s32 tileX, s32 tileY, s32 *screen);

#pragma opt_common_subs off
void func_02079c90(s32 arg0,s32 arg1,s32 *arg2);
#pragma opt_common_subs reset
/* Convert a point on the main screen (up to 256x192) to the map's fixed-point
 * position (0x300 units per cell), unprojected through the map view's matrix
 * and offset by the view's world origin. */
void ScreenToMapFixedPoint(s32 screenX, s32 screenY, Vec3 *out);

#pragma opt_propagation off
void Map_SubmitCellQuads(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, signed int a5);
#pragma opt_propagation reset
