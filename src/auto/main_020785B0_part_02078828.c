/* Split from main_020785B0.c; original range 0x02078828–0x02078D68. */
#include "common.h"
#include "battle_map.h"
#include "gx.h"
#include "ds3dsprite.h"
#include "sound.h"
static inline s32 ClampRenderCoord(s32 v, u16 *dims, s32 axis) {
 s32 max=dims[axis]-1;
 if(v>max)return max;
 if(v<0)v=0;
 return v;
}
typedef struct { u8 x,y; u16 dx:3,dy:3,kind:4,unused:4,angle:2; u8 value; } MapRenderEntry;

typedef struct { s32 x,y,z; } Vec3;
typedef struct { u8 kind:6; u8 side:2; u8 pad[5]; u16 hp:7; u16 rest:9; } RenderUnit;
typedef struct { Vec3 pos; void *unit; s32 kind,frame,variant,side,hp,flags; u8 color; u8 pad[3]; s32 extra; u8 mode; u8 pad2[3]; } UnitRenderContext;
extern u8 gMapCellCodes[1920], gMapCellShades[1920];
extern s16 gSinCosTable[2048];
extern u32 gTerrainClassFlags[][2];

extern u32 gFrameCounter;
extern u8 gMapHighlightState[24];

/* Decides each frame whether property cells are drawn in their owner's palette
 * band: only in the zoomed-in view, and only for the last 80 frames of every
 * 140-frame pulse. */
void Map_UpdateOwnerColorBands(void);

/* Advance the highlighted unit's flash colour index: the unit cycles through its
 * four flash colours (MAP_VIEW_FLASH_COLORS), one step every 12 frames. */
void Map_UpdateUnitFlashFrame(void);

#pragma scheduling on
/* Draw the tileset's four-colour background quad, then restore the map projection. */
void DrawMapBackground(void);

/* Sets one of the map ambience loops (a scripted sound slot) to a volume derived
 * from how many of its cells are on screen: the count is scaled by the view zoom
 * and eased into 0..SOUND_VOLUME_MAX, then the loop is started at that volume.
 * A zero count leaves the slot silent. */
void SetAmbienceSoundVolume(s32 slot, s32 soundId, s32 cellCount);

#pragma push
#pragma opt_strength_reduction off
void DrawMapEffectEntry(void*);
void RenderUnitAt(s32,s32,s32,u8);
void Map_SubmitTerrainQuads(s32,s32,s32,s32,s32,s32,s32,s32);
#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma scheduling off
void DrawMap(void) {
extern s32 *gCurrentMap;
extern u16 gMapCellCornerA[],gMapCellCornerB[];
void ScreenToMapFixedPoint(s32,s32,Vec3*);
s32 Divide(s32,s32);
s32 rawx,rawy,rawx1,rawy1;
s32 i,y,x,x1,mode,x0,y0,y1;
u32 counts[32];
Vec3 pos;
s32 base,tile,visible,v1,v2;
u16 a,b;
u32 index;
mode=M2C_FIELD(*gCurrentMap,u16*,0x52b4)==10?1:0;
UpdateToonTableBlend();SetMapViewDefaultLight();DrawMapBackground();
*(volatile u32*)0x4000444=0;
*(volatile u32*)0x4000440=3;
*(volatile u32*)0x4000454=0;
*(volatile u32*)0x4000440=2;
*(volatile u32*)0x4000454=0;
ScreenToMapFixedPoint(0,0,&pos);
rawx=Divide(pos.x,768); rawy=Divide(pos.y,768);
ScreenToMapFixedPoint(256,192,&pos);
rawx1=Divide(pos.x,768);rawy1=Divide(pos.y,768);
x0=ClampRenderCoord(rawx,(u16*)(*gCurrentMap+0x5120),18);
y0=ClampRenderCoord(rawy,(u16*)(*gCurrentMap+0x5120),19);
x1=ClampRenderCoord(rawx1,(u16*)(*gCurrentMap+0x5120),18);
y1=ClampRenderCoord(rawy1,(u16*)(*gCurrentMap+0x5120),19);
func_0207750c();BuildMapCellCodes(x0,y0,x1,y1);BuildMapCellShades(x0,y0,x1,y1);
UpdateMapWaveHeight();Map_UpdateOwnerColorBands();Map_UpdateUnitFlashFrame();UpdateTerrainAnimOffsets();
for(i=0;i<32;i++)counts[i]=0;
*(volatile u32*)0x40004a8=0x6f600000;
for(y=y0;y<=y1;y++)for(x=x0;x<=x1;x++){
if(x<0 || y<0)continue;
base=*gCurrentMap;
{ u16 *dims=(u16*)(base+0x5120);if(x>=dims[18] || y>=dims[19])continue; }
index=x+M2C_FIELD(base+y*2,u16*,0x3758);
a=((u16*)((u8*)gMapCellCornerA+x*80))[y];b=((u16*)((u8*)gMapCellCornerB+x*80))[y];
tile=M2C_FIELD(base+index,u8*,0x1420);
visible=((u8*)(base+0x5120+0xe1))[index>>3]&(1<<(index&7));
visible=(u8)visible;
if(!tile)continue;
v1=(gMapCellCodes+x*40)[y];v2=(gMapCellShades+x*40)[y];
counts[tile&31]++;
Map_SubmitTerrainQuads(x,y,a,b,tile,visible,v1,v2);
}
func_020778cc(x0,y0,x1,y1);
for(i=0;i<32;i++){
void *p=(void*)(*gCurrentMap+0x58a4+i*8);
if((u32)(M2C_FIELD(p,u16*,2)<<22)>>28)DrawMapEffectEntry(p);
}
if(IsMapGridEnabled())func_02077740();
for(y=y0;y<=y1;y++)for(x=x0;x<=x1;x++){
if(IsUnitVisibleAt(x,y))RenderUnitAt(x,y,gMapCellCodes[x*40+y],mode);
}
*(volatile u32*)0x4000448=1;
SetAmbienceSoundVolume(1,0x108,counts[26]);SetAmbienceSoundVolume(2,0x109,counts[27]);
}
#pragma pop
void func_02078c60(s32 x,s32 y,s32 angle,s32 kind){
void GX_MatrixRotateZ(s32,s32); void Map_SubmitCellQuads(s32,s32,s32,s32,s32,s32);
s32 a,b,c,d,sn,cs; a=(gMapCellCodes+x*40)[y];b=(gMapCellShades+x*40)[y];
*(volatile u32 *)0x4000444=0;
if(angle){d=(y<<4)*48+0x180;c=(x<<4)*48+0x180;
cs=gSinCosTable[(angle>>4)*2+1];sn=gSinCosTable[(angle>>4)*2];
*(volatile u32 *)0x4000470=c;*(volatile u32 *)0x4000470=d;*(volatile u32 *)0x4000470=0;
GX_MatrixRotateZ(sn,cs);
*(volatile u32 *)0x4000470=-c;*(volatile u32 *)0x4000470=-d;*(volatile u32 *)0x4000470=0;}
*(volatile u32 *)0x4000470=0;*(volatile u32 *)0x4000470=0x300;*(volatile u32 *)0x4000470=0;
Map_SubmitCellQuads(x,y,kind,0,a,b);*(volatile u32 *)0x4000448=1;
}

#pragma push
#pragma scheduling on
#pragma opt_common_subs on
/* Draws one map order/effect marker on the 3D layer: kind 3 is a pulsating
   alpha-blended quad, 6/7/8 are sprites (optionally rotated) and 9 calls the
   map's cell callback. */
void DrawMapEffectEntry(void *arg0);
#pragma pop
/* Draws the unit standing on map tile (x,y): finds its record, collects the status
 * bits that select the unit's status icons (fuel/HP warning, cargo, acted,
 * selected, ...), converts the tile to world coordinates and hands it to
 * RenderUnitSprite. */
void RenderUnitAt(s32 x, s32 y, s32 extra, u8 mode);

#pragma scheduling on
/* Draws the 3D unit sprite for `unit` at `origin`: picks the sprite variant from
   the owner's army index plus the acted/selected flags, fills the shared render
   context, draws the body and then the status icons on either side of it. */
void RenderUnitSprite(Vec3 *origin,RenderUnit *unit,s32 player,s32 flags,s32 extra,u8 mode);
/* Submit the terrain quads of one map cell: the terrain class's flags say whether
 * the cell has a visible top (bit 3) and/or a side face (bit 4); a property adds
 * its owner's corner height to the top.  A cell with two facing variants (d)
 * submits both, the first lowered by that height. */
void Map_SubmitTerrainQuads(s32 x,s32 y,s32 terrain,s32 altTerrain,s32 tile,s32 visible,s32 cornerA,s32 cornerB);

