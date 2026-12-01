/* Split from ov001_02169E3C.c; original range 0x02169E3C–0x0216A030. */
#include "common.h"
typedef struct { s32 x,y; } TextSize;
typedef struct { s8 x, y; } TextDirection;
typedef struct { u32 a:8; u32 b:8; u32 c:16; } TileOrigin;

#pragma scheduling off
void func_ov001_02169e3c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 func_ov001_0216939c(s32, s32, s32, s32, s32, s32);
    void func_ov001_021694b0(s32, s32, s32, s32, s32, s32, s32);
    TileOrigin value;
    s32 y0,x1,y1,ye,f0,bx,x0,sy,sx,f8,f4,stride,bpp;
    s32 x,sh,col,xe,by,off,xo,wd,t; u32 color,c;

    bpp = M2C_FIELD(arg0, u8 *, 0xc);
    x1 = arg2 + arg4;
    y1 = arg3 + arg5;
    x0 = arg2 & ~7;
    y0 = arg3 & ~7;
    c = arg1;
    if (bpp == 4) c |= c << 4;
    c |= c << 8;
    arg1 = c | (c << 16);
    ye = (y1 + 7) & ~7;
    stride = (bpp << 6) / 8;
    bx = x0 / 8;
    by = y0 / 8;
    value = M2C_FIELD(arg0, TileOrigin *, 0x10);
    xe = (x1 + 7) & ~7;
    f4 = M2C_FIELD(arg0, s32 *, 4);
    f8 = M2C_FIELD(arg0, s32 *, 8);
    f0 = M2C_FIELD(arg0, s32 *, 0);
    sx = value.a;
    sy = value.b;
    if (y0 >= ye) return;
    do {
        off = y0 < arg3 ? arg3 - y0 : 0;
        t = y1 - y0;
        if (t > 8) t = 8;
        sh = t - off;
        col = bx;
        for (x = x0; x < xe; x += 8) {
            t = func_ov001_0216939c(col, by, f4, f8, sx, sy);
            xo = x < arg2 ? arg2 - x : 0;
            wd = x1 - x;
            if (wd > 8) wd = 8;
            func_ov001_021694b0(stride * t + f0, xo, off, wd - xo, sh, arg1, bpp);
            col++;
        }
        by++;
        y0 += 8;
    } while (y0 < ye);
}
#pragma scheduling reset
/* Initialise a text panel's surface: point it at its tile buffer with the given
 * size in tiles, pixel depth, tile map and drawing-ops table. */
void InitTextPanel(void *panel, void *tileBase, s32 width, s32 height, s32 depth, Ov001TextOps *ops, s32 tileMap);

/* Draw one glyph of `font` at (x, y) in `color` on the panel and return the
 * pixels the pen advances. Looks the character's glyph index up in the font's
 * character map (falling back to the font's default glyph), takes its width
 * record and its bitmap, shifts the origin for the glyph's rotation mode and
 * hands the pair to the panel's glyph operation. */
s32 DrawTextGlyph(Ov001TextPanel *panel,Ov001Font *font,s32 x,s32 y,s32 color,s32 ch);

/* Bind a text panel to the bitmap surface it draws text into with the linear
 * operations: the surface's tile buffer, its size in tiles, 4 bits per pixel,
 * the linear ops table and the surface's tile row stride as its tile map. */
void SetTextPanelSurface(void *panel, void *surface, s32 width, s32 height, s32 bpp);

void func_ov001_0216a1a8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_ov001_0216a230(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4,s32 arg5,s32 arg6,u32 arg7);

#pragma scheduling off
s32 func_ov001_0216a2e0(s32 base,s32 w,s32 h,s32 stride,s32 tile,s32 pal);
#pragma scheduling reset
s32 func_ov001_0216a33c(u32 a,u32 b);
#pragma intrinsic on
s32 Ov001_FillTileRect(void *dst,s32 w,s32 h,s32 x,s32 y,s32 mode,s32 tile,s32 shift);
/* Draw one line of a bitmap font's text: decode characters from the text cursor
 * and draw each glyph at (x, y) in colour, advancing the pen along dir, until the
 * text ends or a newline (10) is reached. When `rest` is given it receives the
 * cursor just past the newline, or 0 when the text ended. */
void DrawFontTextLine(Ov001TextState *state, s32 startX, s32 startY, s32 color, s32 text, s32 *rest, TextDirection dir);

/* Draws a multi-line string: each line is optionally centred or right-aligned
   within blockWidth, and successive lines advance perpendicular to dir by the
   font line height plus the state's line spacing. */
void DrawTextMultiline(Ov001TextState *state, s32 x, s32 y, s32 blockWidth, s32 color, s32 flags, s32 text, TextDirection dir);

#pragma opt_propagation off
/* Draw a text block whose anchor is (x, y): measure the block, shift the anchor
 * along the text direction for the horizontal anchor flags and across it for the
 * vertical ones, then draw the lines with DrawTextMultiline. */
void DrawAnchoredText(Ov001TextState *state, s32 x, s32 y, s32 color, s32 flags, s32 text, TextDirection dir);
#pragma opt_propagation reset
/* Draw a multi-line text block anchored along the text direction instead of
 * across it: with 0x100 the block ends at `anchor` and with 0x80 it is centred
 * on it (both measured in block height along dir), then DrawTextMultiline
 * renders it at the shifted origin. */
void DrawVerticallyAnchoredText(void *state, s32 x, s32 y, s32 blockWidth, s32 anchor, s32 color, s32 flags, s32 text, TextDirection dir);

/* Validates a font resource (magic 'NFTR'-ish, version >= 1.00) and relocates its
   internal pointers; on success returns 1 and writes a pointer to its FINF section into *outFinf. */
s32 Ov001_InitFontResource(void *font, void **outFinf);

/* Relocates a NitroSDK NFTR font's internal pointers: adds the resource base
 * address to the section-relative offsets held by the FINF, CWDH and CMAP
 * blocks, walking the blocks through the header's block table. */
s32 RelocateFontPointers(void *font);

#pragma optimize_for_size on
s32 func_ov001_0216ace0(void *arg0,s32 arg1);
/* Read the next 16-bit character code of a font text stream and advance the
 * caller's cursor past it; the default Ov001Font.decodeChar decoder. */
u16 Ov001_DecodeFontChar(u16 **cursor);

#pragma thumb on
/* Call the room protocol's installed allocator hook (the alloc entry of the
 * host hook table gRoomHooks) on `size` bytes. */
void Ov001_AllocHook(s32 size);

/* Room protocol free hook: hand `buffer` back to the host-installed freer (the
 * word after the allocator/callback hook table, see ov001_room.h). */
void Ov001_FreeHook(s32 buffer);

