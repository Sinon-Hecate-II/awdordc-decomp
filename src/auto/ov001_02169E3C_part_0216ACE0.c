/* Split from ov001_02169E3C.c; original range 0x0216ACE0–0x0216AD40. */
#include "common.h"
typedef struct { s32 x,y; } TextSize;
typedef struct { s8 x, y; } TextDirection;
typedef struct { u32 a:8; u32 b:8; u32 c:16; } TileOrigin;

#pragma scheduling off
void func_ov001_02169e3c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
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
s32 func_ov001_0216ace0(void *arg0,s32 arg1) {
 s32 n=M2C_FIELD(arg0,s8 *,4); u32 byte=M2C_FIELD(arg0,u8 *,5); s32 shift; u32 value; u8 *p;
 if(n>=arg1) {shift=n-arg1; value=byte>>shift; M2C_FIELD(arg0,s8 *,4)=shift; } else {
 p=M2C_FIELD(arg0,u8 **,0);shift=arg1-n;M2C_FIELD(arg0,u8 **,0)=p+1;M2C_FIELD(arg0,u8 *,5)=*p;M2C_FIELD(arg0,s8 *,4)=8;value=func_ov001_0216ace0(arg0,shift)|(byte<<shift);
 } return value & (0xff>>(8-arg1));
}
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

