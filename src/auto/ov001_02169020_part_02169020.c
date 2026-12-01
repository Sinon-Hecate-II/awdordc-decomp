/* Split from ov001_02169020.c; original range 0x02169020–0x0216939C. */
#include "common.h"
extern u8 data_ov001_0218c9e4[4][4][2];

/* Finds the NFTR font block of the given four-character `kind` in the file's
 * block table: the header gives the table's offset and its entry count, and each
 * entry holds the block's tag and its size, which is also the stride to the next
 * entry.  Returns the block header, or NULL when no block has that tag. */
NftrBlockHeader *FindFontBlock(NftrFileHeader *font, u32 kind) {
    NftrBlockHeader *block = (NftrBlockHeader *)((u8 *)font + font->headerSize);
    u16 count = font->blockCount;
    u16 i = 0;
    for (; i < count; i++) {
        if (block->kind == kind) return block;
        block = (NftrBlockHeader *)((u8 *)block + block->size);
    }
    return NULL;
}

/* Glyph index of character code `ch` inside one CMAP record of a font resource:
 * the record lists the character range it maps and one of three lookup tables.
 * Mode 0 adds the character's offset to the record's base index, mode 1 indexes a
 * u16 table from the record's first character, and mode 2 binary-searches sorted
 * (code, index) pairs.  Returns 0xffff when the record has no such character. */
s32 GetFontCmapGlyphIndex(void *cmap, u32 ch) {
    u16 glyph = 0xffff;
    switch (M2C_FIELD(cmap, u16 *, 4)) {
    case 0:
        glyph = (u16)(M2C_FIELD(cmap, u16 *, 12) + (ch - M2C_FIELD(cmap, u16 *, 0)));
        break;
    case 1:
        glyph = M2C_FIELD((u8 *)cmap + 12 + (ch - M2C_FIELD(cmap, u16 *, 0)) * 2, u16 *, 0);
        break;
    case 2: {
        u8 *lo = (u8 *)cmap + 14;
        u8 *hi = lo + (M2C_FIELD(cmap, u16 *, 12) - 1) * 4;
        while (lo <= hi) {
            u8 *mid = lo + (hi - lo) / 4 / 2 * 4;
            u16 code = M2C_FIELD(mid, s16 *, 0);
            if (code < ch) {
                lo = mid + 4;
            } else if (ch < code) {
                hi = mid - 4;
            } else {
                glyph = M2C_FIELD(mid, u16 *, 2);
                break;
            }
        }
        break;
    }
    }
    return glyph;
}

/* Initialise the font `font` from the parsed NFTR `resource`: relocate the
 * resource's pointers, store its FINF block as the font's resource, and install
 * the default wide-character decoder. */
void Ov001_InitFontSet(Ov001Font *font, Ov001FontResource *resource) {
    M2C_UNK Ov001_InitFontResource(Ov001FontResource *, Ov001FontResource **);
    u16 Ov001_DecodeFontChar(u16 **);
    Ov001_InitFontResource(resource, &font->resource);
    font->decodeChar = (s32 (*)(s32 *))Ov001_DecodeFontChar;
}

/* Glyph index of character code `ch` in the font resource `resourcePtr`: walk the
 * resource's CMAP list in order and let the first record whose character range
 * covers `ch` map it (GetFontCmapGlyphIndex).  Returns OV001_GLYPH_NONE when no
 * record covers `ch`. */
s32 GetFontGlyphIndex(void **resourcePtr,u32 ch){
 s32 GetFontCmapGlyphIndex(void *,u32);
 Ov001FontResource *resource=*resourcePtr;
 Ov001CmapRecord *record=resource->cmapList;
 while(record){
  if(record->first<=ch && ch<=record->last)return GetFontCmapGlyphIndex(record,ch);
  record=record->next;
 }
 return OV001_GLYPH_NONE;
}

/* Width record of `glyph` in font resource `resourcePtr`: walk the resource's
 * CWDH range list (a u16 first/last and a next pointer at +4) and return the
 * 3-byte metric entry for the glyph, or the resource's zero metric past its
 * header when no range covers the glyph. */
void *GetFontGlyphMetric(void **resourcePtr, u32 glyph) {
    void *p;
    void *base;

    base = *resourcePtr;
    p = M2C_FIELD(base, void **, 0xC);
    while (p) {
        u16 first = M2C_FIELD(p, u16 *, 0);
        if (first <= glyph && glyph <= M2C_FIELD(p, u16 *, 2)) {
            return p + 8 + (glyph - first) * 3;
        }
        p = M2C_FIELD(p, void **, 4);
    }
    return base + 4;
}

/* Width in pixels of one line of text from the font's character stream: add each
 * glyph's advance plus the letter spacing until a newline (10) or the end of the
 * text.  A missing glyph uses the font's default character.  The trailing letter
 * spacing is not counted; when `nextLine` is given it receives the stream position
 * after the newline, or 0 at the end of the text. */
s32 GetTextLineWidth(void *font,s32 letterSpacing,s32 start,s32 *nextLine){s32 pos=start;s32 width,ch,glyph;s32 (*decodeChar)(s32 *);decodeChar=((Ov001Font *)font)->decodeChar;width=0;ch=decodeChar(&pos);if(ch){do{if(ch==10)break;glyph=GetFontGlyphIndex((void **)font,ch);if(glyph==65535)glyph=((Ov001Font *)font)->resource->defaultChar;width+=letterSpacing+((Ov001GlyphMetric *)GetFontGlyphMetric((void **)font,glyph))->advance;ch=decodeChar(&pos);}while(ch);}if(nextLine)*nextLine=ch==10?pos:0;if(width>0)width-=letterSpacing;return width;}

/* Height in pixels of the text block starting at `text`: count its lines (one
 * per newline, 10) and give each the line spacing plus the font's line height. */
s32 GetTextBlockHeight(void *font,s32 lineSpacing,s32 text){
    s32 pos=text;
    s32 z[2]={0,0};
    s32 lines,ch;
    s32 (*decodeChar)(s32 *);
    decodeChar=((Ov001Font *)font)->decodeChar;
    lines=1;
    ch=decodeChar(&pos);
    while(ch){
        if(ch==TEXT_CODE_LINE_END_ALT)lines++;
        ch=decodeChar(&pos);
    }
    return lines*(lineSpacing+((Ov001Font *)font)->resource->lineHeight)-lineSpacing;
}

/* Measure a block of text: the widest line becomes the block width, and the
 * block height is the line count times the font's line height plus the extra
 * line spacing, less one line's spacing. Each iteration measures one line and
 * leaves `text` at the start of the next; 0 means the text has ended. */
void GetTextBlockSize(Ov001TextSize *out, Ov001Font *font, s32 letterSpacing, s32 lineSpacing, s32 text) {
    Ov001TextSize size = {0, 0};
    s32 lines = 1, width;

    while (text) {
        width = GetTextLineWidth(font, letterSpacing, text, &text);
        if (width > size.width) size.width = width;
        lines++;
    }
    size.height = (lines - 1) * (lineSpacing + font->resource->lineHeight) - lineSpacing;
    *out = size;
}

#pragma intrinsic on
u32 func_ov001_0216939c(u32 x,u32 y,s32 w,s32 h,s32 sx,s32 sy);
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

