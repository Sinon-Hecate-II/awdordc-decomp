/* Split from ov001_02169020.c; original range 0x0216939C–0x02169494. */
#include "common.h"
extern u8 data_ov001_0218c9e4[4][4][2];

/* Finds the NFTR font block of the given four-character `kind` in the file's
 * block table: the header gives the table's offset and its entry count, and each
 * entry holds the block's tag and its size, which is also the stride to the next
 * entry.  Returns the block header, or NULL when no block has that tag. */
NftrBlockHeader *FindFontBlock(NftrFileHeader *font, u32 kind);

/* Glyph index of character code `ch` inside one CMAP record of a font resource:
 * the record lists the character range it maps and one of three lookup tables.
 * Mode 0 adds the character's offset to the record's base index, mode 1 indexes a
 * u16 table from the record's first character, and mode 2 binary-searches sorted
 * (code, index) pairs.  Returns 0xffff when the record has no such character. */
s32 GetFontCmapGlyphIndex(void *cmap, u32 ch);

/* Initialise the font `font` from the parsed NFTR `resource`: relocate the
 * resource's pointers, store its FINF block as the font's resource, and install
 * the default wide-character decoder. */
void Ov001_InitFontSet(Ov001Font *font, Ov001FontResource *resource);

/* Glyph index of character code `ch` in the font resource `resourcePtr`: walk the
 * resource's CMAP list in order and let the first record whose character range
 * covers `ch` map it (GetFontCmapGlyphIndex).  Returns OV001_GLYPH_NONE when no
 * record covers `ch`. */
s32 GetFontGlyphIndex(void **resourcePtr,u32 ch);

/* Width record of `glyph` in font resource `resourcePtr`: walk the resource's
 * CWDH range list (a u16 first/last and a next pointer at +4) and return the
 * 3-byte metric entry for the glyph, or the resource's zero metric past its
 * header when no range covers the glyph. */
void *GetFontGlyphMetric(void **resourcePtr, u32 glyph);

/* Width in pixels of one line of text from the font's character stream: add each
 * glyph's advance plus the letter spacing until a newline (10) or the end of the
 * text.  A missing glyph uses the font's default character.  The trailing letter
 * spacing is not counted; when `nextLine` is given it receives the stream position
 * after the newline, or 0 at the end of the text. */
s32 GetTextLineWidth(void *font,s32 letterSpacing,s32 start,s32 *nextLine);

/* Height in pixels of the text block starting at `text`: count its lines (one
 * per newline, 10) and give each the line spacing plus the font's line height. */
s32 GetTextBlockHeight(void *font,s32 lineSpacing,s32 text);

/* Measure a block of text: the widest line becomes the block width, and the
 * block height is the line count times the font's line height plus the extra
 * line spacing, less one line's spacing. Each iteration measures one line and
 * leaves `text` at the start of the next; 0 means the text has ended. */
void GetTextBlockSize(Ov001TextSize *out, Ov001Font *font, s32 letterSpacing, s32 lineSpacing, s32 text);

#pragma intrinsic on
u32 func_ov001_0216939c(u32 x,u32 y,s32 w,s32 h,s32 sx,s32 sy){
u32 n=0,a,b; s32 ix,iy;
for(;;){
a=h&(~0u<<sy);b=w&(~0u<<sx);
if(a<=y){
n+=w*a;
if(b<=x){h-=a;n+=b*h;x-=b;y-=a;w-=b;}
else {w=b;y-=a;h-=a;}
}else {
if(b<=x){n+=b*a;h=a;x-=b;w-=b;}
else {
n+=b*(y&(~0u<<sy));
n+=(x&(~0u<<sx))<<sy;
n+=(y&~(~0u<<sy))<<sx;
return n+(x&~(~0u<<sx));
}
}
ix=w>=8?3:31-__CLZ(w);
iy=h>=8?3:31-__CLZ(h);
sx=data_ov001_0218c9e4[iy][ix][0];sy=data_ov001_0218c9e4[iy][ix][1];
}
}
/* Packed sprite attribute word (shape and size) that covers a block of
 * (1 << shifts[0]) by (1 << shifts[1]) 8-pixel tiles: the table is indexed by
 * the block's vertical shift, then its horizontal shift. */
s32 Ov001_GetTileBlockAttr(u8 *shifts);

void func_ov001_021694b0(u32 *dst, s32 shift, s32 start, s32 w, s32 h, u32 color, s32 bpp);

#pragma push
#pragma opt_instruction_scheduling on
void func_ov001_021695e8(s32 *a0);
#pragma pop
void func_ov001_02169828(void *arg0, void **arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_ov001_021699c0(void *arg0, void **arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
#pragma pop
void func_ov001_02169bd0(void *a,s32 b);
#pragma optimization_level reset
void func_ov001_02169c20(void *arg0,s32 arg1);

void func_ov001_02169ca0(void *surface, u32 color, s32 x, s32 y, s32 width, s32 height);

