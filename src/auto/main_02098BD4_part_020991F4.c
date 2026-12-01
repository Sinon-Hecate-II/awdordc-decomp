/* Split from main_02098BD4.c; original range 0x020991F4–0x0209953C. */
#include "common.h"
#include "ds3dsprite.h"

/* The text-object fields this file touches (TextState in main_0209ACC4.c). */
typedef struct TextStateCells {
    u8 filler_00[0x40];
    u16 *cells;             /* +0x40 glyph cell buffer base */
    u8 filler_44[4];
    u8 lineX;               /* +0x48 first cell x of the text area */
    u8 lineY;               /* +0x49 first cell y of the text area */
    u8 filler_4A[6];
    void (*callback)(void); /* +0x50 redraw callback */
    u8 filler_54[4];
    u8 width;               /* +0x58 widest line, in cells */
    u8 height;              /* +0x59 number of lines */
} TextStateCells;

/* Four glyph pixels expanded to 8 bits each: `word` shifts them by one pixel
 * per 4 bits, `half` is the two tilemap entries one row writes. */
typedef union { u32 word; u16 half[2]; u8 byte[4]; } GlyphPixelWord;

typedef struct { s32 values[12]; } Unk02098BD4Table;
extern Unk02098BD4Table data_020f36bc;

/* The fields of a text object (TextState, main_0209ACC4.c) that RedrawTextObject
 * uses: its glyph cell buffer and the line rectangle it redraws. */
typedef struct TextObjectRect {
    u8  filler_00[0x40];
    u16 *cells;           /* +0x40 glyph cell buffer the line is drawn into */
    u8  filler_44[4];
    u8  lineX;            /* +0x48 first cell column of the line */
    u8  lineY;            /* +0x49 first cell row of the line */
    u8  filler_4A[6];
    void (*redraw)(void); /* +0x50 redraw callback */
    u8  filler_54[4];
    u8  width;            /* +0x58 cell columns to clear */
    u8  height;           /* +0x59 cell rows to clear */
} TextObjectRect;

/* The fields of a text object (TextState, main_0209ACC4.c) that this file uses. */
typedef struct TextState0209 {
    u8 filler_00[0x40];
    u16 *cells;             /* +0x40 glyph cell buffer base */
    u16 baseAttr;           /* +0x44 attribute OR-ed into every cell */
    u16 attr16;             /* +0x46 attribute handed to the glyph draw call */
    u8  lineX;              /* +0x48 first cell x of the line */
    u8  lineY;              /* +0x49 first cell y of the line */
    u8  cellX;              /* +0x4A current cell x offset in the line */
    u8  cellY;              /* +0x4B current cell y offset in the line */
    u16 linePixel;          /* +0x4C pixel offset of the current line */
    u16 lineStart;          /* +0x4E pixel offset the line starts at */
    void (*callback)(void); /* +0x50 redraw callback */
    s8  delay;              /* +0x54 frames left before the next step */
    s8  speed;              /* +0x55 frames per step */
    u8  column;             /* +0x56 pixel offset inside the current cell (0..7) */
    s8  palette;            /* +0x57 glyph palette */
    u8  width;              /* +0x58 tile width of the line */
    u8  height;             /* +0x59 tile height of the line */
    u8  filler_5A[2];
    u8  flags;              /* +0x5C TEXT_FLAG_* */
} TextState0209;
/* TextState0209.flags bits. */
#define TEXT_FLAG_PENDING_REDRAW 0x02 /* set: clear and redraw the line on the next step */

/* Indexes the CO face layout table by expression (0..11, in three-step groups)
 * and by the face's variant flag, and returns the face tile record chosen. */
s32 GetFaceTileRecord(M2C_UNK expr, u8 variant);

/* Add one tile of a CO face as a 3D sprite at (x, y): the tile record comes from
 * the face table row chosen by `expr` and `variant`, `tile` is the packed OBJ
 * tile/palette word and `priority` the OBJ priority. */
void AddFaceSpriteTile(s32 expr,s32 x,u32 y,M2C_UNK tile,u8 variant,s32 priority);

/* Load CO face `faceId`'s texture graphics from the face archive into `dest`:
 * skip unknown face ids, then open sFaceNarcName and decompress the localized
 * sFaceTextureName file to the destination. */
M2C_UNK LoadFaceTextureGfx(M2C_UNK faceId, s32 dest);

/* Load CO face `faceId`'s 16-colour palette into the current 3D sprite engine's
 * sprite palette slot `paletteSlot`: skip unknown face ids, then read
 * sFacePaletteName's palette and copy it into the engine's palette buffer. */
M2C_UNK LoadFacePaletteToSpriteBuffer(M2C_UNK faceId, u16 paletteSlot);

/* Load CO face `faceId`'s texture graphics into the current 3D sprite engine's
 * texture area at byte offset `textureOffset`, and its palette into engine OBJ
 * palette slot `paletteSlot`. */
void LoadFaceTextureAndPalette(s32 faceId, s32 textureOffset, s32 paletteSlot);

/* Return the shared two-quad template that CO face sprites are drawn with. */
M2C_UNK *GetFaceSpriteTemplate(void);

/* Add a CO face sprite using the shared face template, with the supplied position, tile, and priority. */
void AddFaceSprite(s32 x, s32 y, M2C_UNK tile, s32 priority);

/* Set a linked face child's texture offset and face palette row: `textureOffset`
 * is a byte offset into the face texture (stored in 32-byte blocks) and `tileRow`
 * picks the row of the face's 16-colour palette; the child is left hidden until
 * the face is drawn again. */
void SetFaceChildTextureRow(void *child, u32 textureOffset, s32 tileRow);

u8 IsFaceSpriteLoaded(void *);
/* Assigns face id `faceId` to a CO face sprite: resets its tile row and quad
 * template and, when a face is loaded, reloads its texture and palette on every
 * display engine it targets. */
void SetFaceSpriteFace(void *face, s32 faceId);

/* Set the expression/pose index of a CO face sprite. */
void SetFaceSpriteExpression(void *face, u8 expression);

/* Reload the palette of the face sprite's texture on every display engine it
 * is drawn on and, when no expression is set, darken its 32 colours by 6 steps. */
void RefreshFaceSpritePalette(void *face);

/* Whether the CO face sprite has a face loaded (FACE_SPRITE_FACE is nonzero). */
u8 IsFaceSpriteLoaded(void *face);

/* Unload the CO face sprite's face (FACE_SPRITE_FACE) and reset its expression
 * to the default pose 1 (FACE_SPRITE_EXPRESSION). */
M2C_UNK ResetFaceSprite(void *face);

/* Per-frame update of a CO face sprite: once a face is loaded, advance its fade
 * and slide animations and draw the actor. */
M2C_UNK UpdateFaceSprite(void *face);

/* Vtable thunk: reset the face sprite, forwarding its implicit `this` (r0) to
 * ResetFaceSprite, which clears the face and restores the default expression. */
void ResetFaceSpriteThunk(void *face);

/* Vtable thunk: per-frame face-sprite update, forwarding its implicit `this`
 * (r0) to UpdateFaceSprite. */
void UpdateFaceSpriteThunk(void *face);

/* Create the linked face-child object (the sprite FACE_SPRITE_CHILD points at,
 * refreshed with its parent face) from gFaceChildSpriteClass, defaulting the layer
 * to 7, and install its vtable.  Returns the new sprite, or NULL. */
void **CreateFaceChildSprite(s32 layer);

/* Delete every live 3D sprite object that is a linked CO face child. */
void DeleteAllFaceChildren(void);

/* Point a CO face sprite at graphics row `textureOffset` (in 32-unit steps) of
 * its texture and at OBJ palette row `paletteRow`, then hide it so the change
 * takes effect on the next draw. */
void SetFaceSpriteTextureRow(void *face, u32 textureOffset, s32 paletteRow);

void SetFaceSpritePose(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Set whether the CO face sprite `face` is the active face (FACE_SPRITE_ACTIVE). */
void SetFaceSpriteActive(void *face, s8 active) {
    M2C_FIELD(face, s8 *, FACE_SPRITE_ACTIVE) = active;
}

/* Set the palette style of a CO face sprite (1 sepia, 2 grayscale,
 * FACE_SPRITE_PALETTE). */
void SetFaceSpritePalette(void *face, s8 paletteStyle) {
    M2C_FIELD(face, s8 *, FACE_SPRITE_PALETTE) = paletteStyle;
}

/* Reloads a CO face sprite's palette on every engine it targets, choosing the
 * palette effects from whether the face is active and its palette style, then
 * refreshes its linked face object. */
void RefreshFaceSprite(void *p) {
u8 FaceSpriteIsLoaded(void *);void LoadFacePaletteAt(s32,s32,u16,u8);void SetFaceSpriteExpression(void *,u8);void RefreshFaceSpritePalette(void *);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub,*g3DSpriteEngineMain;
register void **engine;register u8 effects;register void *old;register s32 i;void *v;u32 mode;
if(FaceSpriteIsLoaded(p)){
engine=&gCur3DSpriteEngine;
effects=0;
if(M2C_FIELD(p,u8 *,FACE_SPRITE_ACTIVE)==0)effects|=FACE_EFFECT_DIM;
old=*engine;
if(M2C_FIELD(p,u8 *,FACE_SPRITE_PALETTE)==1)effects|=FACE_EFFECT_SEPIA;
if(M2C_FIELD(p,u8 *,FACE_SPRITE_PALETTE)==2)effects|=FACE_EFFECT_GRAY;
i=0;do{
if(i==0)v=g3DSpriteEngineMain;else v=g3DSpriteEngineSub;
*engine=v;mode=(u32)(M2C_FIELD(p,u8 *,FACE_SPRITE_SCREEN)<<28)>>29;
if((mode!=0 || v==g3DSpriteEngineMain)&&(mode!=1 || v==g3DSpriteEngineSub)&&(mode!=3 || v==old))
LoadFacePaletteAt(M2C_FIELD(p,u8 *,FACE_SPRITE_FACE),M2C_FIELD(p,u8 *,FACE_SPRITE_EXPRESSION),(u16)((M2C_FIELD(p,u32 *,FACE_SPRITE_TILE)<<6)>>24),effects);
i++;
}while(i<2);
gCur3DSpriteEngine=old;
}
if(M2C_FIELD(p,void **,FACE_SPRITE_CHILD)){SetFaceSpriteExpression(M2C_FIELD(p,void **,FACE_SPRITE_CHILD),M2C_FIELD(p,u8 *,FACE_SPRITE_ACTIVE));RefreshFaceSpritePalette(M2C_FIELD(p,void **,FACE_SPRITE_CHILD));}
}

/* Set the layout of a CO face sprite's linked face group (FACE_SPRITE_LAYOUT). */
void SetFaceSpriteLayout(void *face, s8 layout) {
    M2C_FIELD(face, s8 *, FACE_SPRITE_LAYOUT) = layout;
}

/* Set the variant index of a CO face sprite (FACE_SPRITE_VARIANT). */
void SetFaceSpriteVariant(void *face, s8 variant) {
    M2C_FIELD(face, s8 *, FACE_SPRITE_VARIANT) = variant;
}

/* Whether the CO face sprite has a face loaded (FACE_SPRITE_FACE is nonzero);
 * the copy the face refresh and draw helpers use. */
u8 FaceSpriteIsLoaded(void *face) {
    u8 loaded;

    if (M2C_FIELD(face, u8 *, FACE_SPRITE_FACE) != 0) {
        loaded = 1;
    } else {
        loaded = 0;
    }
    return loaded;
}

/* Reset a CO face sprite to its blank state (no face, expression, layout or
 * variant, default palette style), mark it active and create its linked face
 * child object. */
M2C_UNK InitFaceSprite(void *face) {
    M2C_FIELD(face, s8 *, FACE_SPRITE_FACE) = 0;
    M2C_FIELD(face, s8 *, FACE_SPRITE_EXPRESSION) = 0;
    M2C_FIELD(face, s8 *, FACE_SPRITE_LAYOUT) = 0;
    M2C_FIELD(face, s8 *, FACE_SPRITE_VARIANT) = 0;
    M2C_FIELD(face, s8 *, FACE_SPRITE_ACTIVE) = 1;
    M2C_FIELD(face, s8 *, FACE_SPRITE_PALETTE) = 0;
    M2C_FIELD(face, void **, FACE_SPRITE_CHILD) = CreateFaceChildSprite((s32)face);
}

/* Draw a CO face sprite: pick its face tile row from its expression and variant,
 * advance its fade and slide animations, then draw it at its own position. */
M2C_UNK DrawFaceSprite(void *face){
 void UpdateSpriteFade(void*);void UpdateSpriteSlide(void*);
 s32 GetFaceTileRecord(M2C_UNK,u8);
 void DrawSpriteActorAt(void*,s32,s32,s32,s32);
 s32 record;if(!FaceSpriteIsLoaded(face))return;
 record=GetFaceTileRecord(M2C_FIELD(face,u8*,FACE_SPRITE_EXPRESSION),M2C_FIELD(face,u8*,FACE_SPRITE_VARIANT));
 UpdateSpriteFade(face);UpdateSpriteSlide(face);
 DrawSpriteActorAt(face,M2C_FIELD(face,s16*,0x34),M2C_FIELD(face,s16*,0x36),M2C_FIELD(face,s8*,FACE_SPRITE_TILE_ROW),record);
}

/* Vtable thunk: initialise the face sprite passed as the implicit `this` (r0)
 * by forwarding it to InitFaceSprite. */
void InitFaceSpriteThunk(void *face) {
    M2C_UNK InitFaceSprite(void *);
    InitFaceSprite(face);
}

/* Vtable thunk: draw the face sprite passed as the implicit `this` (r0) by
 * forwarding it to DrawFaceSprite. */
void DrawFaceSpriteThunk(void *face) {
    DrawFaceSprite(face);
}

/* Create a CO face sprite owned by `owner` (a parent sprite or a layer index; 7
 * when none is given): build it from the face sprite class, then initialise its
 * 3D sprite actor and install the face-sprite vtable. */
void **CreateFaceSprite(s32 owner) {
    void **CreateSpriteFromClass(M2C_UNK *, s32);
    M2C_UNK Init3DSpriteActor();
    extern M2C_UNK gFaceSpriteClass, gFaceSpriteVtbl;
    void **result;
    if (owner == 0) owner = 7;
    result = CreateSpriteFromClass(&gFaceSpriteClass, owner);
    if (result != 0) {
        Init3DSpriteActor();
        *result = &gFaceSpriteVtbl;
    }
    return result;
}

/* Delete every live 3D sprite object of the CO face sprite class. */
void DeleteAllFaceSprites(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gFaceSpriteClass;
    DeleteSpriteObjectsOfClass(&gFaceSpriteClass);
}

/* Non-deleting destructor of the linked face-child sprite (gFaceChildSpriteVtbl
 * slot 0): the sprite owns nothing, so it does nothing.  Slot 1 holds the
 * deleting twin, FaceChildSprite_Delete. */
void FaceChildSprite_Destroy(void) {

}

/* Deleting destructor of the linked face-child sprite (gFaceChildSpriteVtbl
 * slot 1): free the object and return it.  The vtable's slot 0 holds the
 * non-deleting twin. */
s32 FaceChildSprite_Delete(s32 child) {
    M2C_UNK MemFree();
    MemFree(child);
    return child;
}

/* Non-deleting destructor of the CO face sprite (gFaceSpriteVtbl slot 0): it
 * owns nothing to release, so it does nothing. Its deleting twin is
 * FaceSprite_Delete (slot 1). */
void FaceSprite_Destroy(void) {
}

/* Deleting destructor of the CO face sprite (gFaceSpriteVtbl slot 1): free the
 * object and return it.  The vtable's slot 0 holds the non-deleting twin. */
s32 FaceSprite_Delete(s32 sprite) {
    M2C_UNK MemFree();
    MemFree(sprite);
    return sprite;
}

/* Set up the current engine's text on `layer`: forget the cached strings, start
 * the next string at tile `baseTile` + TEXT_FIRST_TILE, and copy glyph tile set
 * `tileSet` (TEXT_GLYPH_TILES bytes) into the layer from tile `baseTile` + 16. */
M2C_UNK InitTextTiles(s32 layer, s32 baseTile, s32 tileSet) {
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK gTextGlyphTiles0, gTextGlyphTiles1;
    void MI_CpuCopy32(void *, void *, s32);
    void *text = M2C_FIELD(gCur3DSpriteEngine, void **, DS3D_ENGINE_TEXT_CACHE);
    M2C_FIELD(text, u16 *, TEXT_CACHE_NEXT_TILE) = baseTile + TEXT_FIRST_TILE;
    M2C_FIELD(text, u8 *, TEXT_CACHE_EMPTY) = 1;
    M2C_FIELD(text, u8 *, TEXT_CACHE_LAYER) = layer;
    switch (tileSet) {
    case 0:
        MI_CpuCopy32(&gTextGlyphTiles0, (u8 *)M2C_FIELD((u8 *)gCur3DSpriteEngine + layer * 4, void **, 12) + ((baseTile + TEXT_GLYPH_OFFSET) << 5), TEXT_GLYPH_TILES);
        break;
    case 1:
        MI_CpuCopy32(&gTextGlyphTiles1, (u8 *)M2C_FIELD((u8 *)gCur3DSpriteEngine + layer * 4, void **, 12) + ((baseTile + TEXT_GLYPH_OFFSET) << 5), TEXT_GLYPH_TILES);
        break;
    }
}

/* Reset the text layer of the current 3D sprite engine to the default glyph
 * tile set, starting the next cached string at tile `baseTile` + TEXT_FIRST_TILE. */
void ResetTextTiles(s32 baseTile) {
    M2C_UNK InitTextTiles(s32, s32, s32);
    InitTextTiles(TEXT_GLYPH_LAYER, baseTile, TEXT_GLYPH_SET_DEFAULT);
}

/* Fill two tilemap rows for a cached glyph string, alternating even and odd tile IDs across the rows. */
void WriteCachedGlyphTilemap(u16 *tilemap, s32 firstTile, s32 tileCount) {
    s32 column = 0;
    if (tileCount <= 0) return;
    {
        s32 evenTile = firstTile;
        s32 oddTileOffset = 1;
        do {
            tilemap[column] = (u16)evenTile;
            tilemap[column + 32] = (u16)(firstTile + oddTileOffset);
            column++;
            evenTile += 2;
            oddTileOffset += 2;
        } while (column < tileCount);
    }
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 DrawCachedTextToTilemap(s32 arg0, s32 arg1, s32 arg2, M2C_UNK arg3, s32 arg4, s32 arg5);
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Draw one 16-pixel-tall glyph of `width` 4bpp pixels (two pixels per byte of
 * glyphBitmap) into the 4bpp tilemap `tilemap`, shifted right by `shift` pixels
 * and with `palette` added to every nonzero pixel; a glyph that runs past the
 * eight-pixel cell also writes the neighbouring tile.  Returns the width. */
s32 DrawGlyphTiles(s32 glyphBitmap,u8 width,M2C_UNK tilemap,M2C_UNK shift,s32 palette);
#pragma scheduling on
/* Draw the glyph for byte value `glyph` into the 4bpp tilemap `tilemap`, shifted
 * right by `shift` pixels and using palette number `palette`, and return the
 * glyph's pixel advance.  The bitmap and advance come from the shared glyph
 * tables indexed by the byte value. */
u8 DrawGlyph(s32 glyph, s32 tilemap, s32 shift, s32 palette);

#pragma opt_common_subs off
void func_02099854(void *arg0,s32 arg1,s32 arg2,s32 arg3);
#pragma opt_common_subs reset
/* Nonzero while a message box is active and this text object has been flagged
 * (flags bit 0) as waiting for it, so its text script must not advance. */
u8 IsTextWaitingForMessageBox(void *text);

/* Pointer to the text object's current glyph cell in its line cell buffer (the
 * cursor position); 0 when the object has no cell buffer. */
s32 GetTextCursorCell(TextState0209 *text);

/* Pointer to the first glyph cell of the text object's current line in its line
 * cell buffer; 0 when the object has no cell buffer. */
u16 *GetTextLineStartCell(void *arg0);

/* Erase the text object's drawn cell area in its glyph cell buffer and invoke
 * its redraw callback. */
void RedrawTextObject(TextStateCells *text);

/* Close the text object's current line: record how many cells it spans in the
 * object's width, then move the cursor back to the line's first column. */
M2C_UNK EndTextLine(TextState0209 *text);

/* Close the text object's current line vertically: record how many rows it spans
 * in the object's height, then move the cursor back to the line's first row. */
M2C_UNK EndTextLineRows(TextState0209 *text);

/* Close the text object's current line in both directions (record its width and
 * height, move the cursor back to the line's origin) and flag the line for redraw. */
void EndTextLineAndMarkRedraw(TextState0209 *text);

/* Whether `text` starts with a double-byte character's lead byte: the byte has
 * its high bit set, as the game's Shift-JIS text marks such characters. */
u8 IsLeadByte(u8 *text);

/* Whether `text` starts with the game-text escape (TEXT_ESCAPE_CHAR), whose next
 * byte is a raw glyph code rather than an encoded character. */
u8 IsGlyphEscape(u8 *text);

