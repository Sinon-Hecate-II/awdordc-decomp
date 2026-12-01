/* Split from main_020C1230.c; original range 0x020C1230–0x020C15EC. */
#include "common.h"
#include "battle_map.h"
extern s32 gOccupationBackgroundNames[];

/* Draw the current map into a map-preview layer: create the layer's preview
 * sprite at its VRAM once (later calls leave it alone), start the per-frame
 * cursor colour animation, then draw the map into tile `tile` with OBJ palette
 * `palette`. */
void DrawMapPreview(s32 layerVram, M2C_UNK layerTiles, s32 tile, M2C_UNK palette) {
    M2C_UNK CreateFrameCallbackTask(M2C_UNK *, M2C_UNK);
    s32 CreateMapPreviewLayerSprite(s32);
    M2C_UNK DrawMapPreviewLayerCore(s32, M2C_UNK, s32, M2C_UNK);
    extern M2C_UNK AnimateMapPreviewCursorColor;
    if (CreateMapPreviewLayerSprite(layerVram + (tile << 5)) == 0) {
        return;
    }
    CreateFrameCallbackTask(&AnimateMapPreviewCursorColor, 1);
    DrawMapPreviewLayerCore(layerVram, layerTiles, tile, palette);
}

/* Take the map view's sprites down: stop the cursor colour animation, then
 * delete the preview layer and the frame-rectangle sprites. */
void RemoveMapViewSprites(void) {
 void DeleteFrameCallbackTask(void (*)(void)); void RemoveMapPreviewLayerSprite(void); void RemoveFrameRectSprites(void); void AnimateMapPreviewCursorColor(void);
 DeleteFrameCallbackTask(AnimateMapPreviewCursorColor); RemoveMapPreviewLayerSprite(); RemoveFrameRectSprites();
}

/* Draw the current map into one VRAM layer of the map preview: refresh the player
 * colour indices, load the preview palette into OBJ palette slot `palette`, copy
 * the layer's tile graphics, then fill its tilemap with those tiles in that
 * palette. */
M2C_UNK DrawMapPreviewLayerCore(s32 layerVram, M2C_UNK layerTilemap, s32 tile, s32 palette) {
    M2C_UNK CopyToObjPaletteShadow(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK RefreshPlayerColorIndices();
    M2C_UNK FillMapPreviewTilemap(M2C_UNK, s32);
    void CopyMapPreviewTiles(M2C_UNK);
    extern M2C_UNK gMapPreviewPalettes;
    extern s32 gMapPreviewPaletteSlot;
    gMapPreviewPaletteSlot = palette;
    RefreshPlayerColorIndices();
    CopyToObjPaletteShadow(&gMapPreviewPalettes, palette << 5, 0x20);
    CopyMapPreviewTiles(layerVram + (tile << 5));
    return FillMapPreviewTilemap(layerTilemap, (tile & 0x3FF) | (u16)(palette << 12));
}

/* Draw the current map into one layer of a 3D sprite map preview: refresh the
 * player colour indices, load the preview palette into OBJ palette slot
 * `palette`, copy the map's tile graphics into the layer's VRAM starting at
 * tile `tile`, and fill the layer's tilemap with those tiles in that palette. */
void DrawMapPreviewLayer(s32 layerVram, M2C_UNK layerTilemap, s32 tile, s32 palette) {
    M2C_UNK CopyToObjPaletteShadow(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK RefreshPlayerColorIndices();
    M2C_UNK FillMapPreviewTilemap(M2C_UNK, s32);
    extern M2C_UNK gMapPreviewPalettes;
    extern s32 gMapPreviewPaletteSlot;
    s32 vramOffset;

    gMapPreviewPaletteSlot = palette;
    RefreshPlayerColorIndices();
    CopyToObjPaletteShadow(&gMapPreviewPalettes, palette << 5, 0x20);
    vramOffset = layerVram + (tile << 5);
    CopyMapPreviewTopHalf(vramOffset);
    CopyMapPreviewBottomHalf(vramOffset);
    FillMapPreviewTilemap(layerTilemap, (tile & 0x3FF) | (u16) (palette << 0xC));
}

/* Per-frame map-preview cursor animation: copy the cursor colour the frame counter
 * selects out of the colour ramp over colour 14 of the OBJ palette slot the preview
 * was drawn with, which marks that engine's palette dirty. */
void AnimateMapPreviewCursorColor(void) {
    M2C_UNK CopyBytesToObjPaletteShadow(void *, s32, M2C_UNK);
    extern s32 gMapPreviewPalettes;
    extern s32 gMapPreviewPaletteSlot;
    extern s32 gFrameCounter;

    CopyBytesToObjPaletteShadow(
        (char *)&gMapPreviewPalettes + MAP_PREVIEW_CURSOR_RAMP + ((u32)(gFrameCounter & 0x3C) >> 1),
        (gMapPreviewPaletteSlot << 5) + MAP_PREVIEW_CURSOR_COLOR * 2,
        2
    );
}

/* Copy a map preview's tile graphics into `dst`: the top half of the rows, then
 * the bottom half. */
void CopyMapPreviewTiles(M2C_UNK dst) {
    M2C_UNK CopyMapPreviewTopHalf();
    M2C_UNK CopyMapPreviewBottomHalf(M2C_UNK);
    CopyMapPreviewTopHalf(dst);
    CopyMapPreviewBottomHalf(dst);
}

/* Fills a map-preview tilemap with consecutive tile ids starting at firstTile:
 * the preview is 32 entries per row, using (map width + 1) / 2 entries for each
 * of the (map height + 1) / 2 rows that make up the preview. */
M2C_UNK FillMapPreviewTilemap(M2C_UNK tilemap,s32 firstTile) {
 extern void **gCurrentMap;
 s32 index=0,y=index,x,row;
 void *base=*gCurrentMap;
 s32 height=M2C_FIELD(base,volatile u16 *,MAP_HEIGHT);
 s32 width=M2C_FIELD(base,volatile u16 *,MAP_WIDTH);
 width++;
 height=(((height+1)&~1)>>1)<<4;
 width&=~1;
 if(height<=0) return;
 row=0;
 width>>=1;
 do {
 for(x=0;x<width;x++) { ((u16 *)tilemap)[row+x]=firstTile+index++; }
 y+=16; row+=32;
 } while(y<height);
}

/* Stamp a colour marker for every visible unit onto the map-preview tile buffer. */
void DrawMapUnitMarkers(u16 *dst) {
    s32 IsUnitVisible(void*);
    extern void **gCurrentMap;
    extern u16 gPreviewTileGfx[],gUnitMarkerMasks[],gPreviewColumnOffset[],gTileGfxRowOffset[],gPreviewRowOffset[];
    extern u8 gPlayerColorIndex[];
    s32 i,owner,x,y;
    u8 *unit;
    u16 *out,*src;
    u32 kind;
    for(i=1;i<256;i++){
        unit=(u8*)*gCurrentMap+MAP_UNIT_RECORDS+i*MAP_UNIT_STRIDE;
        kind=(u32)(unit[0]<<26)>>26;
        if(kind && IsUnitVisible(unit)){
            x=unit[MAP_UNIT_X];y=unit[MAP_UNIT_Y];
            if(unit){if(unit) owner=(s32)(unit-((u8*)*gCurrentMap+MAP_UNIT_RECORDS))/MAP_UNIT_STRIDE;else owner=0;owner=(owner>>6)+1;}else owner=0;
            src=gPreviewTileGfx+gTileGfxRowOffset[MAP_PREVIEW_UNIT_TILE_BASE+gPlayerColorIndex[owner]];
            out=dst+gPreviewColumnOffset[x]+gPreviewRowOffset[y];
            out[0]&=gUnitMarkerMasks[0];out[2]&=gUnitMarkerMasks[1];out[4]&=gUnitMarkerMasks[2];out[6]&=gUnitMarkerMasks[3];
            out[0]|=src[0];out[2]|=src[2];out[4]|=src[4];out[6]|=src[6];
        }
    }
}

#pragma opt_global_reg off
M2C_UNK CopyMapPreviewTopHalf(s32 arg);
#pragma opt_global_reg reset
M2C_UNK CopyMapPreviewBottomHalf(M2C_UNK p);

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

