/* Split from main_0209ACC4.c; original range 0x0209B3E8–0x0209B9A8. */
#include "common.h"
#include "ds3dsprite.h"
#pragma opt_propagation off
static inline void EmitSprite(u16 x, s32 yArg, u32 tile, u16 *desc) {
    void DS3D_AddSpriteQuad(u16, u16, u32, u16 *);
    s32 y = (u16)yArg;
    DS3D_AddSpriteQuad(x,(u16)y,tile,desc);
}
static inline void DrawSpritePair(s32 xArg, s32 y, s32 tile, u16 *desc) {
    s32 x = (u16)xArg;
    void DS3D_AddSpriteQuad(u16, u16, u32, u16 *);
    extern s32 gCur3DSpriteEngine;
    DS3D_AddSpriteQuad(x,(u16)y,(u16)tile,desc);
    DS3D_AddSpriteQuad(x,(u16)((y & 0xff00)|((y+8)&255)),(u16)(tile+(0x3ff & (4 >> (((u32)**(u16 **)gCur3DSpriteEngine <<17)>>30)))),desc);
}
#pragma opt_propagation reset

#pragma push
#pragma opt_propagation off
static inline void EmitSpritePriority(u16 x,s32 yArg,u32 tile,void *desc,s32 priority) {
void AddSprite(s32,s32,s32,void *,s32);
s32 y=(u16)yArg;
((void (*)(u16,u16,u32,void *,s32))AddSprite)(x,(u16)y,tile,desc,priority);
}
static inline void DrawSpritePairPriority(s32 xArg,s32 y,s32 tile,void *desc,s32 priority) {
s32 x=(u16)xArg;
void AddSprite(s32,s32,s32,void *,s32);
extern s32 gCur3DSpriteEngine;
((void (*)(u16,u16,u16,void *,s32))AddSprite)(x,(u16)y,(u16)tile,desc,priority);
((void (*)(u16,u16,u16,void *,s32))AddSprite)(x,(u16)((y&0xff00)|((y+8)&255)),(u16)(tile+(0x3ff&(4>>(s32)(((u32)**(u16 **)gCur3DSpriteEngine<<17)>>30)))),desc,priority);
}
#pragma pop
typedef struct { s32 digits[10]; } DigitTable;
extern const DigitTable gDigitStrings;

/* State of a text object: a cursor into a byte-code text script and the glyph
 * cell buffer of the current line that the script is drawn into. */
typedef struct TextState {
    u8  filler_00[0x34];
    u8 *cursor;        /* +0x34 current byte of the text script */
    u8 *next;          /* +0x38 saved script pointer (used by the 0 command) */
    s32 pixelX;        /* +0x3C x position in pixels */
    u16 *cells;        /* +0x40 glyph cell buffer base */
    u16 baseAttr;      /* +0x44 attribute OR-ed into every cell */
    u16 attr16;        /* +0x46 attribute handed to the glyph draw call */
    u8  lineX;         /* +0x48 first cell x of the line */
    u8  lineY;         /* +0x49 first cell y of the line */
    u8  cellX;         /* +0x4A current cell x offset in the line */
    u8  cellY;         /* +0x4B current cell y offset in the line */
    u16 linePixel;     /* +0x4C pixel offset of the current line */
    u16 lineStart;     /* +0x4E pixel offset the line starts at */
    void (*callback)(void); /* +0x50 redraw callback */
    s8  delay;         /* +0x54 frames left before the next step */
    s8  speed;         /* +0x55 frames per step; nonzero also enables the tick sound */
    u8  column;        /* +0x56 pixel offset inside the current cell (0..7) */
    s8  palette;       /* +0x57 glyph palette */
    u8  unk58;         /* +0x58 */
    u8  unk59;         /* +0x59 */
    u8  screenMode;    /* +0x5A which sprite engine to draw on */
    u8  unk5B;         /* +0x5B */
    u8  flags;         /* +0x5C bit0 = waiting for the active message box (IsTextWaitingForMessageBox),
                        * bit1 = pending redraw, bit3 = text stored */
    u8  filler_5D[3];
    void *sound;       /* +0x60 sound effect played on each glyph */
} TextState;

/* Advance a text object by one script step: interpret the next byte-code
 * command, lay out and draw its glyph into the current line's cell buffer, and
 * return 0 once the script is exhausted (1 means keep going). */
s32 DrawTextStep(void *arg0);

/* Per-frame update of a text object: handles action input, ticks the step delay,
 * runs the redraw callback and advances the text script on the mapped screen. */
void UpdateTextObject(TextState *st);

#pragma optimization_level 3
void func_0209b084(void *entity);
#pragma optimization_level reset
/* Resume the animation of a sprite, but hold it while any scene panel is still
 * animating (the panels take priority over the sprite's motion). */
void Sprite_ResumeAnimationUnlessScenePanelsAnimating(M2C_UNK sprite);

/* Initialise a new text object from the current screen engine's shared default
 * text object (its script pointer, layout, glyph attributes, timing and flags). */
void InitTextState(TextState *st);

/* Resolve a localized text id and draw the line at (x, y) with the given layer
 * palette and glyph attributes. */
void DrawLocalizedText(s32 x, s32 y, s32 palette, s32 textId, u16 attr, u16 attr16);

/* Draw one line of the glyph text `text` at (x, y) on the current engine layer
 * `palette`, with base cell attribute `attr` and the line's pixel offset
 * `lineOffset`; the per-glyph draw attribute is left 0. */
void DrawTextLine(M2C_UNK x, M2C_UNK y, M2C_UNK palette, M2C_UNK text, u16 attr, u16 lineOffset);

/* Draw a line of localized text: resolve the text id for the current locale and
 * hand the line's position, palette, glyph attributes and line offset to the
 * shared text-line renderer. */
void DrawLocalizedTextLine(s32 x, s32 y, s32 palette, s32 textId, u16 attr, u16 attr16, u16 lineOffset);

/* Draw one line of glyph text at (x, y) in the current screen engine's layer
 * `palette`: take that layer's VRAM destination and tile buffer and hand the line
 * position, text, glyph attributes and line offset to func_0209b370. */
void DrawTextLineCore(M2C_UNK x, M2C_UNK y, M2C_UNK palette, M2C_UNK text, u16 attr, u16 attr16, u16 lineOffset);

#pragma opt_propagation on
M2C_UNK func_0209b370(M2C_UNK a,M2C_UNK b,M2C_UNK c,s32 d,s32 e,s32 f,u16 g,u16 h,u16 i);
#pragma opt_propagation reset
/* Draws a decimal number into text-line cells: one digit per column, starting
 * at column/row and moving one column left per digit, each digit written two
 * tiles on from the last. */
void DrawNumber(s16 column, s32 row, s32 layer, s32 number, u16 attr, u16 tile) {
 s32 Divide(s32,s32);
 DigitTable table=gDigitStrings;
 do {DrawTextLine(column,row,layer,table.digits[number%10],attr,tile);
 number=Divide(number,10); if(!number) return;
 tile+=2; column--;
 } while(1);
}

/* Copies a text bitmap into the label tile buffer block by block, taking the
 * even pixel rows of each eight-row block first and the odd rows after them. */
void SplitTextBitmapHalves(M2C_UNK source,M2C_UNK destination,u16 width){
s32 HeapAllocBlock(); M2C_UNK HeapFreeBlock(s32);void MI_CpuCopy32(M2C_UNK,M2C_UNK,u32);
s32 block,blockCount; M2C_UNK temp;u8 *src,*dst;
src=(u8 *)source;dst=(u8 *)destination;
temp=HeapAllocBlock(TEXT_BITMAP_BLOCK_BYTES);
blockCount=(((s32)width+7)>>3)+3;blockCount>>=2;
block=0;if(blockCount>0)do{
MI_CpuCopy32(src,temp,TEXT_BITMAP_BLOCK_BYTES);
MI_CpuCopy32(temp,dst,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+64,dst+32,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+128,dst+64,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+192,dst+96,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+32,dst+128,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+96,dst+160,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+160,dst+192,TEXT_BITMAP_ROW_BYTES);
MI_CpuCopy32((u8 *)temp+224,dst+224,TEXT_BITMAP_ROW_BYTES);
src+=TEXT_BITMAP_BLOCK_BYTES;dst+=TEXT_BITMAP_BLOCK_BYTES;
block++;}while(block<blockCount);
HeapFreeBlock((s32)temp);
}

/* Zero the text bitmap `bitmap`: enough TEXT_BITMAP_BLOCK_BYTES-byte blocks for a
 * text line `width` pixels wide. */
void ClearTextBitmap(s32 bitmap, s32 width) {
    M2C_UNK MI_CpuFill32(M2C_UNK, M2C_UNK, s32);
    MI_CpuFill32(0, bitmap, (s32) TEXT_BITMAP_BLOCKS(width) << 8);
}

/* Render the localized text `textId` into the label tile layout at `destination`. */
void RenderLocalizedTextToTiles(s32 destination, s32 textId) {
    s32 GetLocalizedText(s32);
    s32 RenderTextToTiles(s32, s32);

    RenderTextToTiles(destination, GetLocalizedText(textId));
}

/* Renders a text string into a temporary bitmap and splits it into the label
 * tile layout at the destination; returns the text's width in pixels. */
s32 RenderTextToTiles(s32 destination, s32 text) {
    s32 MeasureMessageLinesWidth(s32, M2C_UNK);
    s32 HeapAllocBlock(s32);
    void SplitTextBitmapHalves(s32, s32, u16);
    M2C_UNK HeapFreeBlock(s32);
    s32 width, bitmap;

    width = MeasureMessageLinesWidth(text, 0);
    if ((((((width + 7) >> 3) + 3) >> 2) << 8) > 0) {
        bitmap = HeapAllocBlock(((((width + 7) >> 3) + 3) >> 2) << 8);
        ClearTextBitmap(bitmap, width);
        func_0209b370(0, 0, 4, bitmap, 0, text, 0, 0, 0);
        SplitTextBitmapHalves(bitmap, destination, (u16)width);
        HeapFreeBlock(bitmap);
    }
    return width;
}

#pragma push
#pragma scheduling off
/* Draw a 16-pixel-tall run of map tiles, width pixels wide starting at tile baseTile, at (x, y)
 * as priority-ordered 3D sprites; 4-cell pieces use the 32x16 descriptor, then 2-cell and 1-cell
 * pieces use the 16x8 and 8x8 ones stacked in pairs, advancing across the tile grid and wrapping
 * the screen x coordinate at 512. */
void DrawTileRow(s32 x,s32 y,s32 width,u16 baseTile,s32 priority) {
extern u8 gSpriteDesc32x16[],gSpriteDesc16x8[],gSpriteDesc8x8[];
extern s32 gCur3DSpriteEngine;
s32 cells=(width+7)>>3;u32 curX=x,curY=y;u16 tile=baseTile;
if(cells>=4)do {
u32 mode,nextTile,nextX;
EmitSpritePriority((u16)curX,curY,tile,gSpriteDesc32x16,priority);
mode=((u32)**(u16 **)gCur3DSpriteEngine<<17)>>30;
nextTile=tile+(0x3ff&(8>>(s32)mode));
nextX=(((curX&0x1ff)+32)&0x1ff)|(curX&0xfe00);
tile=(u16)nextTile;curX=(u16)nextX;cells-=4;
}while(cells>=4);
if(cells>=2){
u32 mode;
DrawSpritePairPriority(curX,curY,tile,gSpriteDesc16x8,priority);
mode=((u32)**(u16 **)gCur3DSpriteEngine<<17)>>30;
tile=(u16)(tile+(0x3ff&(2>>(s32)mode)));
curX=(u16)((((curX&0x1ff)+16)&0x1ff)|(curX&0xfe00));
cells-=2;
}
if(cells>=1)DrawSpritePairPriority(curX,curY,tile,gSpriteDesc8x8,priority);
}
#pragma pop
/* Text bitmap splitter sprite update: copy the source bitmap into the
 * destination in split eight-row blocks, then free the source bitmap. */
void UpdateTextBitmapSplitter(void *sprite) {
    void SplitTextBitmapHalves(s32, s32, u16);
    M2C_UNK HeapFreeBlock(s32);
    SplitTextBitmapHalves(M2C_FIELD(sprite, s32 *, TEXT_SPLIT_SOURCE), M2C_FIELD(sprite, s32 *, TEXT_SPLIT_DESTINATION), (u16) M2C_FIELD(sprite, s32 *, TEXT_SPLIT_WIDTH));
    HeapFreeBlock(M2C_FIELD(sprite, s32 *, TEXT_SPLIT_SOURCE));
}

/* Spawn a text bitmap splitter sprite that copies `bitmap` (of `width` pixels)
 * into `destination`, one 8-row block at a time, and then frees the bitmap. */
void CreateTextBitmapSplitter(s32 bitmap, s32 destination, s32 width) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gTextBitmapSplitterClass;
    void *sprite;

    sprite = CreateSpriteFromClass(&gTextBitmapSplitterClass, 1);
    M2C_FIELD(sprite, s32 *, TEXT_SPLIT_SOURCE) = bitmap;
    M2C_FIELD(sprite, s32 *, TEXT_SPLIT_DESTINATION) = destination;
    M2C_FIELD(sprite, s32 *, TEXT_SPLIT_WIDTH) = width;
}

/* Renders a text id into a temporary bitmap and hands it to a new splitter
 * sprite that will copy it into `destination`; returns the text width in pixels. */
s32 RenderTextToBitmap(s32 destination, s32 text) {
    M2C_UNK func_0209b370(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32, u16, u16, u16);
    s32 MeasureMessageLinesWidth(s32, M2C_UNK);
    s32 HeapAllocBlock();
    s32 width;
    s32 bitmap;

    width = MeasureMessageLinesWidth(text, 0);
    if ((s32) (((s32) (((s32) (width + 7) >> 3) + 3) >> 2) << 8) > 0) {
        bitmap = HeapAllocBlock();
        ClearTextBitmap(bitmap, width);
        func_0209b370(0, 0, 4, bitmap, 0, text, 0, 0, 0);
        CreateTextBitmapSplitter(bitmap, destination, width);
    }
    return width;
}

#pragma scheduling off
void func_0209b9a8(s32 a0, s32 a1, s32 a2, u16 a3);
#pragma scheduling reset
/* Resolve the localized text id and draw one line of it on the current screen
 * engine's layer at (x, y) with glyph palette `palette`. */
void DrawLocalizedScreenTextLine(M2C_UNK x, M2C_UNK y, M2C_UNK palette, M2C_UNK textId, u16 attr, u16 tile);

/* Draw one line of the text script `text` at cell (x, y) on the current screen
 * engine's layer `palette`: take that layer's VRAM destination and tile buffer
 * and hand the line position, text and glyph attributes to the screen text-line
 * renderer. */
void DrawScreenText(M2C_UNK x, M2C_UNK y, M2C_UNK palette, M2C_UNK text, u16 attr, u16 tile);

