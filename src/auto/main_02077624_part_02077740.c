/* Split from main_02077624.c; original range 0x02077740–0x02077A30. */
#include "common.h"
#include "battle_map.h"
#include "gx.h"

static inline s32 MapCellIndex(s32 x,s32 y) { extern s32 *gCurrentMap; return x+M2C_FIELD(*gCurrentMap+y*2,u16 *,MAP_ROW_OFFSETS); }
static inline u8 BaseCellCode(s8 elev) { return elev>=0 ? 2:0; }
static inline u8 mapByte020778cc(s32 map,u32 index) { return M2C_FIELD(map+index,u8 *,0x1420); }
static inline u8 mapFog020778cc(u8 *bits,u32 index) { return bits[index>>3] & (1<<(index&7)); }
static inline u8 *mapBits020778cc(u8 *dims) { return dims+0xe1; }
static inline u32 tileFlags020778cc(u16 tile) {
 extern u32 gTerrainClassFlags[][2];
 return gTerrainClassFlags[tile][0] & 0x7fff0000;
}

typedef struct Unk0207Color3 { u32 words[3]; } Unk0207Color3;
extern const Unk0207Color3 data_020eb1b4;
extern const Unk0207Color3 data_020eb1a8;
extern void *gCur3DSpriteEngine;
s16 GetViewZoom(void *);
s32 EaseInterpolate(s32, s32, s32, s32, s32);
void BuildMapViewProjection(s32, void *, void *);

/* Recomputes the GX toon table every frame: each RGB555 entry is interpolated
 * between two reference tables with a 64-frame ping-pong phase taken from
 * gFrameCounter (dim -> bright over the first half, back again over the second),
 * then the table is uploaded. */
void UpdateToonTableBlend(void);

/* Animation step used for a map sprite's control word (+0x40): the base step
 * 0x20000 divided by the map view's current speed factor, the count at
 * gMapHighlightState + 0x18 (0x60000 is three times the base step). */
s32 GetFrameStep(void);

/* Set the battle map's material on the geometry engine: white diffuse (taken
 * from the vertex colour) and ambient, a dim grey specular and white emission. */
void SetMapViewMaterial(void);

#pragma opt_propagation off
#pragma opt_cond_exec off
#pragma opt_common_subs off
void func_02077740(void){
extern s32 *gCurrentMap;
s32 *base;u16 w,h;s32 mode,tx,ty,z=0,x=0,y=0;
u16 a,b,c,d,e;
base=(s32*)*gCurrentMap;h=M2C_FIELD(base,u16*,0x5146);w=M2C_FIELD(base,u16*,0x5144);
ty=h*3;tx=w*3;tx<<=8;ty<<=8;
mode=GetViewZoom((u8*)base+0x6ef8);if(mode<=0)mode=16;else mode=24;
switch(mode){case 16:*(volatile u32*)0x40004a8=0x6c9364a4;x=w<<16;y=h<<16;z=0;break;
case 24:*(volatile u32*)0x40004a8=0x6d2364b4;x=w<<17;y=h<<17;z=0;break;}
a=(u16)(s16)(z>>8);b=(u16)(s16)(y>>8);c=(u16)(s16)ty;d=(u16)(s16)(x>>8);e=(u16)(s16)tx;
*(volatile u32*)0x40004ac=0x152;*(volatile u32*)0x40004a4=0x3080080;*(volatile u32*)0x4000480=0x7fff;*(volatile u32*)0x4000500=1;
*(volatile u32*)0x4000488=a|((u32)a<<16);*(volatile u32*)0x400048c=0;*(volatile u32*)0x400048c=0x420;
*(volatile u32*)0x4000488=a|((u32)b<<16);*(volatile u32*)0x400048c=(u32)c<<16;*(volatile u32*)0x400048c=0x420;
*(volatile u32*)0x4000488=d|((u32)b<<16);*(volatile u32*)0x400048c=e|((u32)c<<16);*(volatile u32*)0x400048c=0x420;
*(volatile u32*)0x4000488=d|((u32)a<<16);*(volatile u32*)0x400048c=e;*(volatile u32*)0x400048c=0x420;
*(volatile u32*)0x4000504=0;
}
#pragma opt_propagation reset
#pragma opt_cond_exec reset
#pragma opt_common_subs reset
#pragma push
void func_020778cc(s32 left,s32 top,s32 right,s32 bottom) {
 void Map_SubmitTerrainQuads(s32,s32,s32,s32,u8,u8,u8,u8);
 extern s32 *gCurrentMap;
 extern u8 gMapCellCodes[];
 extern u8 gMapCellCornerA[3840];
 extern u32 gTerrainClassFlags[][2];
 extern u8 gMapCellShades[];
 s32 x,y;
 u32 flags;
 s32 base;
 s32 index;
 u8 *bits;
 u8 *dims;
 u8 fog; s32 terrain,a,b;
 *(volatile u32 *)0x04000444=0;
 *(volatile u32 *)0x04000470=0;
 *(volatile u32 *)0x04000470=0;
 *(volatile u32 *)0x04000470=-16;
 for(y=top;y<=bottom;y++) {
 for(x=left;x<=right;x++) {
 if(x>=0 && y>=0) {
 base=*gCurrentMap;
 dims=(u8 *)base+0x5120;
 if(x<M2C_FIELD(dims,u16 *,0x24) && y<M2C_FIELD(dims,u16 *,0x26)) {
 flags=tileFlags020778cc(((u16 (*)[40])gMapCellCornerA)[x][y]);
 if(flags&0x20000) {
 bits=mapBits020778cc(dims);
 index=x+M2C_FIELD(base+y*2,u16 *,0x3758);
 fog=mapFog020778cc(bits,index);
 terrain=mapByte020778cc(base,index);
 a=(gMapCellCodes+x*40)[y];
 b=(gMapCellShades+x*40)[y];
 Map_SubmitTerrainQuads(x,y,0xac,0,terrain,fog,a,b);
 }
 }
 }
 }
 }
 *(volatile u32 *)0x04000448=1;
}
#pragma pop
/* Switch the 3D engine's fog off: GX_SetFog clears DISP3DCNT's fog enable,
 * blend and density bits. */
void GX_DisableFog(void);

/* Restore the battle map view's default lighting: no polygon-attribute tint on the
 * map's quads and a white light shining straight along +Z. */
void SetMapViewDefaultLight(void);

/* Bring the battle map's presentation back up: begin the frame, reset the map's
 * default light and the raised-cells timer, load the map's texture and animation
 * data, then reset the view camera (inside the map, at *gCurrentMap +
 * MAP_VIEW_ZOOM) and the standalone default camera. */
void InitBattleMapGraphics(void);

/* Interpolate two constant backdrop colors by blend factor t and store the resulting RGB plus engine viewport dimensions into gMapViewProjection. */
M2C_UNK func_02077ab8(s32 arg0);

/* Multiply the map view's camera matrices into the GX projection stack: select the
 * projection matrix, multiply in the view's projection, then multiply in the 4x4
 * form of the view's affine 3x4 eye matrix at view+0x1C, and finish on the identity. */
void ApplyMapViewProjection(s32 view);

/* Bring up the current map view for the frame: set the backdrop colour, rebuild
 * the view projection for its zoom, update the eye position and the view
 * transform, then load the view's projection onto the GX matrix stack.  The view
 * block sits at *gCurrentMap + MAP_VIEW_ZOOM (0x2F8 + 0x6C00). */
void UpdateMapView(void);

/* Render one frame of the battle map: reset the 3D geometry engine, draw the map
 * and install the map view's material. */
void DrawBattleMapView(void);

/* Cancel the 3D engine's buffer swap for this frame. */
void DisableGxBufferSwap(void);

/* Set up a map frame: configure the 3D sprite bank's layer modes, let the active map view claim
 * its VRAM banks, program the main screen and 3D registers and load the current toon table. */
void Map_BeginFrame(void);

/* Intentional no-op step in InitBattleMapGraphics: the sequence calls it
 * unconditionally, but the release build has nothing to do here. */
void InitBattleMapGraphicsNoOp(void);

/* Loads and prepares the animation/texture data tables used at startup. */
void func_02077ebc(void);

#pragma push
#pragma optimization_level 2
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Rebuild the current player's movement-range overlay: clear the per-cell flags,
 * then mark every cell inside the selected unit's move range.  Leaves the flags
 * cleared when the player has no selected unit, while their CO power is active,
 * or when the unit's own cell is hidden by fog. */
void BuildMoveRangeFlags(void);
#pragma pop

#pragma optimization_level 2
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Fills the per-cell display code buffer gMapCellCodes for the visible viewport,
 * clamped to the map: 2 for land, 3 for high ground (elevation >= 0x40), 1 for a
 * highlighted cell (a bridge/pipe terrain kind or the cursor) and 0 elsewhere. */
void BuildMapCellCodes(s32 x0, s32 y0, s32 x1, s32 y1);
typedef struct MapOverlayPalette {
    u8 shades[32];
} MapOverlayPalette;

#pragma opt_strength_reduction off
/* Fills the per-cell shade map for the visible rectangle, clamped to the map:
 * cells flagged as inside the selected unit's movement range get the current
 * value of the pulsing movement-range shade ramp, the rest shade 0. */
void BuildMapCellShades(s32 x0, s32 y0, s32 x1, s32 y1);
#pragma opt_strength_reduction off
void func_0207843c(s32 x0,s32 y0,s32 x1,s32 y1);
/* Chooses the height the wave-animated map cells are raised by: the frame
 * counter picks a point in a weighted table of heights, and the matching entry
 * of the height-step table is stored in the map view's wave-height field. */
void UpdateMapWaveHeight(void);

