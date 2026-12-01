/* Split from main_020C1230.c; original range 0x020C15EC–0x020C183C. */
#include "common.h"
#include "battle_map.h"
extern s32 gOccupationBackgroundNames[];

/* Draw the current map into a map-preview layer: create the layer's preview
 * sprite at its VRAM once (later calls leave it alone), start the per-frame
 * cursor colour animation, then draw the map into tile `tile` with OBJ palette
 * `palette`. */
void DrawMapPreview(s32 layerVram, M2C_UNK layerTiles, s32 tile, M2C_UNK palette);

/* Take the map view's sprites down: stop the cursor colour animation, then
 * delete the preview layer and the frame-rectangle sprites. */
void RemoveMapViewSprites(void);

/* Draw the current map into one VRAM layer of the map preview: refresh the player
 * colour indices, load the preview palette into OBJ palette slot `palette`, copy
 * the layer's tile graphics, then fill its tilemap with those tiles in that
 * palette. */
M2C_UNK DrawMapPreviewLayerCore(s32 layerVram, M2C_UNK layerTilemap, s32 tile, s32 palette);

/* Draw the current map into one layer of a 3D sprite map preview: refresh the
 * player colour indices, load the preview palette into OBJ palette slot
 * `palette`, copy the map's tile graphics into the layer's VRAM starting at
 * tile `tile`, and fill the layer's tilemap with those tiles in that palette. */
void DrawMapPreviewLayer(s32 layerVram, M2C_UNK layerTilemap, s32 tile, s32 palette);

/* Per-frame map-preview cursor animation: copy the cursor colour the frame counter
 * selects out of the colour ramp over colour 14 of the OBJ palette slot the preview
 * was drawn with, which marks that engine's palette dirty. */
void AnimateMapPreviewCursorColor(void);

/* Copy a map preview's tile graphics into `dst`: the top half of the rows, then
 * the bottom half. */
void CopyMapPreviewTiles(M2C_UNK dst);

/* Fills a map-preview tilemap with consecutive tile ids starting at firstTile:
 * the preview is 32 entries per row, using (map width + 1) / 2 entries for each
 * of the (map height + 1) / 2 rows that make up the preview. */
M2C_UNK FillMapPreviewTilemap(M2C_UNK tilemap,s32 firstTile);

/* Stamp a colour marker for every visible unit onto the map-preview tile buffer. */
void DrawMapUnitMarkers(u16 *dst);

#pragma opt_global_reg off
M2C_UNK CopyMapPreviewTopHalf(s32 arg){
u32 IsBattleEndSpritePresent(void);u16 *func_020c10a4(s32,s32,s32);
extern void **gCurrentMap;extern u16 gPreviewColumnOffset[],gPreviewRowOffset[];
s32 a[2],b[2],half,w,h,mode,x,y,sum; u8 *map; s32 width,height;u16 *src,*out; s32 index;u16 *dst=(u16 *)arg;
mode=IsBattleEndSpritePresent();
map=*gCurrentMap;
width=M2C_FIELD(map,u16 *,0x5144);
height=M2C_FIELD(map,u16 *,0x5146);
w=(width+1)&~1;
h=(height+1)&~1;
half=h>>1;
a[0]=1;a[1]=15;b[0]=8;b[1]=w*8-8;
{s32 i=0,s=0;for(;i<w;i++){gPreviewColumnOffset[i]=s;s+=a[i&1];}}
{s32 s=0,j=0;for(;j<h;j++){gPreviewRowOffset[j]=s;s+=b[j&1];}}
for(y=0;y<half;y++)for(x=0;x<w;x++){
src=func_020c10a4(x,y,mode);
index=gPreviewRowOffset[y];
out=dst+gPreviewColumnOffset[x]+index;
out[0]=src[0];out[2]=src[2];out[4]=src[4];out[6]=src[6];
}
}
#pragma opt_global_reg reset
M2C_UNK CopyMapPreviewBottomHalf(M2C_UNK p){
u32 IsBattleEndSpritePresent(void);u16 *func_020c10a4(s32,s32,s32);
extern void **gCurrentMap;extern u16 gPreviewColumnOffset[],gPreviewRowOffset[];
s32 x,y,w,z,h;u16 *src,*dst;void *base;z=IsBattleEndSpritePresent();base=*gCurrentMap;
h=M2C_FIELD(base,volatile u16 *,0x5146+0);w=M2C_FIELD(base,volatile u16 *,0x5144+0);
w=(w+1)&~1;h=(h+1)&~1;
for(y=h>>1;y<h;y++){for(x=0;x<w;x++){src=func_020c10a4(x,y,z);dst=(u16*)p+gPreviewColumnOffset[x]+gPreviewRowOffset[y];dst[0]=src[0];dst[2]=src[2];dst[4]=src[4];dst[6]=src[6];}}
}

/* Update the cursor color for a map-preview layer from the animated palette ramp. */
void AnimateMapPreviewLayerCursorColor(void *arg0);

#pragma opt_strength_reduction off
/* Tally the map's properties: clear the per-owner count grid (MAP_PROPERTY_GRID_BANDS
 * bands of MAP_PROPERTY_GRID_COLUMNS columns, one column per property kind), then
 * walk every cell and bump, for its owner band, the count of the cell's terrain
 * kind.  Returns how many properties were counted. */
s32 CountMapProperties(u8 *dst);
#pragma opt_strength_reduction reset
/* Return a map unit-category count for one player band, or sum that category across all five bands when playerBand is negative. */
s32 GetUnitCategoryCount(s32 categoryOffset, u8 *countGrid, s32 playerBand);
#pragma opt_strength_reduction reset
/* Map a cell's terrain kind (the low five bits of its terrain byte) to the slot
 * it occupies in the per-player 12-entry terrain tally, or -1 when the kind is
 * not tallied. */
s32 GetPropertyCountColumn(s32 terrain);

/* TRUE when `terrain` has one of the tallied property/feature terrain kinds, i.e.
 * one that GetPropertyCountColumn gives a slot in the property tally. */
u8 IsPropertyTerrainKind(s32 terrain);

/* Give a frame-rectangle sprite its border pattern: load the frame pattern (block
 * 1) into the current 3D sprite engine at tile `tile`, tinted with the frame-rect
 * UI colour, in OBJ palette slot `palette`. */
void SetFrameRectPattern(s32 tile, s32 palette);

/* Draw the border of the frame rectangle whose top-left corner is (x, y): the
 * screen corners (0,0) and (256,192) are mapped to frame-tile coordinates, and
 * DrawFrameBorder stamps the rectangle they span in palette `pal` with tile id
 * `tile`, its tile id packed with the palette and the engine's display mode. */
void DrawFrameRectBorder(s32 x, s32 y, s32 tile, s32 pal);

/* Per-frame draw callback of a frame-rectangle sprite: on each engine the
 * sprite's screen mode allows, loads the rectangle's frame tile pattern with
 * its palette, then restores the engine that was current before. */
void DrawFrameRectPattern(void *rect);

/* Draws the border of one frame-rectangle sprite: the border is stamped once for
 * each screen, but only on the screens the sprite's mode allows (main only, sub
 * only, or the engine that is active when the sprite is drawn). */
void DrawFrameRectSprite(void *rect);

/* Create a frame-rectangle sprite at (left, top) showing frame tile `tile` in
 * OBJ palette `palette`, drawn on the sprite engine that is current now. */
void SetFrameRect(s32 left, s32 top, s32 tile, s32 palette);

/* Delete every sprite object of the frame-rectangle class (the border sprites
 * that SetFrameRect creates and DrawFrameRectSprite draws around a map frame). */
void RemoveFrameRectSprites(void);

/* Return 1 when value lies within the inclusive range min..max, else 0.  The
 * occupation screen calls it (discarding the result) to note that a terrain
 * kind's background index names one of the backgrounds. */
u8 Main_IsValueInRange(s32 value, s32 min, s32 max);

/* Map property terrain to the occupation screen's background index, using the airport art as the fallback. */
s32 GetOccupationBackgroundIndex(s32 terrainKind);

/* OBJ tile offset of the occupation screen's background graphic for property
 * terrain kind `terrainKind`: the background index times the per-background tile
 * stride, based at OCCUPATION_BACKGROUND_TILE_BASE. */
u16 GetOccupationBackgroundTileOffset(s32 terrainKind);

/* Name of the occupation screen's background graphic for property terrain
 * `terrainKind`: look its background index up and return that background's name. */
s32 GetOccupationBackgroundName(s32 terrainKind);

/* First sprite tile of CO `coId`'s portrait strip, or CO_PORTRAIT_TILE_NONE when
 * the CO has no portrait; the slot order is the sheet's, where ids 3 and 4 are
 * swapped. */
u16 GetCOPortraitOffset(u32 coId);

/* UI tint colour an army's occupation cut-in panel blends toward: army 1 is red,
 * 2 blue and 3 cyan; army 4 and every other id are untinted. */
s32 GetArmyColor(u32 armyId);

