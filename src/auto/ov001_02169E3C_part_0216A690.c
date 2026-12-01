/* Split from ov001_02169E3C.c; original range 0x0216A690–0x0216ACE0. */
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
void DrawFontTextLine(Ov001TextState *state, s32 startX, s32 startY, s32 color, s32 text, s32 *rest, TextDirection dir) {

s32 cursor,lineEnd;
s32 step,spacing;Ov001Font *font;s32 (*decode)(s32 *);s32 ch,x,y;
spacing=state->letterSpacing;font=state->font;cursor=text;
decode=font->decodeChar;
x=startX;y=startY;lineEnd=color;
ch=decode(&cursor);
if(ch!=0){loop:
if(ch!=10){step=spacing+DrawTextGlyph(state->panel,font,x,y,lineEnd,ch);x+=step*dir.x;y+=step*dir.y;ch=decode(&cursor);if(ch!=0)goto loop;}}
if(rest==0)return;
*rest=ch==10?cursor:0;
}

/* Draws a multi-line string: each line is optionally centred or right-aligned
   within blockWidth, and successive lines advance perpendicular to dir by the
   font line height plus the state's line spacing. */
void DrawTextMultiline(Ov001TextState *state, s32 x, s32 y, s32 blockWidth, s32 color, s32 flags, s32 text, TextDirection dir){
s32 GetTextLineWidth(s32,s32,s32,s32);
s32 line; s32 stepX,stepY,lineX,lineY,offsetX,offsetY,delta,lineStep; s32 startX,startY,curColor;
lineStep=state->lineSpacing+state->font->resource->lineHeight;
stepX=lineStep*-dir.y;stepY=lineStep*dir.x;startX=x;startY=y;line=text;curColor=color;
if(!text)return;
offsetX=0;offsetY=0;
do{
lineX=startX+offsetX;lineY=startY+offsetY;
if(flags&OV001_TEXT_ALIGN_RIGHT){delta=blockWidth-GetTextLineWidth((s32)state->font,state->letterSpacing,line,0);lineX+=delta*dir.x;lineY+=delta*dir.y;}
else if(flags&OV001_TEXT_ALIGN_CENTER){delta=(blockWidth+1)/2-(GetTextLineWidth((s32)state->font,state->letterSpacing,line,0)+1)/2;lineX+=delta*dir.x;lineY+=delta*dir.y;}
DrawFontTextLine(state,lineX,lineY,curColor,line,&line,dir);
offsetX+=stepX;offsetY+=stepY;
}while(line);
}

#pragma opt_propagation off
/* Draw a text block whose anchor is (x, y): measure the block, shift the anchor
 * along the text direction for the horizontal anchor flags and across it for the
 * vertical ones, then draw the lines with DrawTextMultiline. */
void DrawAnchoredText(Ov001TextState *state, s32 x, s32 y, s32 color, s32 flags, s32 text, TextDirection dir) {
    TextSize GetTextBlockSize(s32, s32, s32, s32);
    TextSize result, tmp, size;
    s32 d;

    tmp = GetTextBlockSize(M2C_FIELD(state, s32 *, 4), M2C_FIELD(state, s32 *, 8), M2C_FIELD(state, s32 *, 12), text);
    size = tmp;
    result = size;
    if (flags & OV001_TEXT_ANCHOR_HCENTER) { d = -(result.x + 1) / 2; x += d * dir.x; y += d * dir.y; }
    else if (flags & OV001_TEXT_ANCHOR_HRIGHT) { d = -result.x; x += d * dir.x; y += d * dir.y; }
    if (flags & OV001_TEXT_ANCHOR_VCENTER) { d = -(result.y + 1) / 2; x += d * -dir.y; y += d * dir.x; }
    else if (flags & OV001_TEXT_ANCHOR_VBOTTOM) { d = -result.y; x += d * -dir.y; y += d * dir.x; }
    DrawTextMultiline(state, x, y, result.x, color, flags, text, dir);
}
#pragma opt_propagation reset
/* Draw a multi-line text block anchored along the text direction instead of
 * across it: with 0x100 the block ends at `anchor` and with 0x80 it is centred
 * on it (both measured in block height along dir), then DrawTextMultiline
 * renders it at the shifted origin. */
void DrawVerticallyAnchoredText(void *state, s32 x, s32 y, s32 blockWidth, s32 anchor, s32 color, s32 flags, s32 text, TextDirection dir) {
    s32 GetTextBlockHeight(s32, s32, s32);
    
    s32 d;

    if (flags & 0x100) {
        d = anchor - GetTextBlockHeight(M2C_FIELD(state, s32 *, 4), M2C_FIELD(state, s32 *, 0xC), text);
        x += d * -dir.y;
        y += d * dir.x;
    } else if (flags & 0x80) {
        d = ((anchor + 1) / 2) - ((GetTextBlockHeight(M2C_FIELD(state, s32 *, 4), M2C_FIELD(state, s32 *, 0xC), text) + 1) / 2);
        x += d * -dir.y;
        y += d * dir.x;
    }
    DrawTextMultiline(state, x, y, blockWidth, color, flags, text, dir);
}

/* Validates a font resource (magic 'NFTR'-ish, version >= 1.00) and relocates its
   internal pointers; on success returns 1 and writes a pointer to its FINF section into *outFinf. */
s32 Ov001_InitFontResource(void *font, void **outFinf) {
    M2C_UNK SystemHalt();
    NftrBlockHeader *FindFontBlock(NftrFileHeader *, u32);
    M2C_UNK RelocateFontPointers(void *);
    s32 temp_r0;
    s32 isNftr;
    s32 validV101;
    s32 validV100;
    s32 validV100b;
    s32 validV100c;
    s32 validV100d;
    s32 backwardCompat;

    backwardCompat = 0;
    if (font != NULL) {
        if ((font != NULL) && (M2C_FIELD(font, s32 *, 0) == 0x4E465452)) {
            isNftr = 1;
        } else {
            isNftr = 0;
        }
        if (isNftr != 0) {
            validV101 = 1;
        } else {
            validV101 = 0;
        }
        if (validV101 != 0) {
            if ((font != NULL) && ((u32) M2C_FIELD(font, u16 *, 6) >= 0x101U)) {
                validV100 = 1;
            } else {
                validV100 = 0;
            }
            if (validV100 != 0) {
                validV101 = 1;
            } else {
                validV101 = 0;
            }
        }
    } else {
        validV101 = 0;
    }
    if (validV101 == 0) {
        if (font != NULL) {
            if ((font != NULL) && (M2C_FIELD(font, s32 *, 0) == 0x4E465452)) {
                validV100b = 1;
            } else {
                validV100b = 0;
            }
            if (validV100b != 0) {
                validV100c = 1;
            } else {
                validV100c = 0;
            }
            if (validV100c != 0) {
                if ((font != NULL) && ((u32) M2C_FIELD(font, u16 *, 6) >= 0x100U)) {
                    validV100d = 1;
                } else {
                    validV100d = 0;
                }
                if (validV100d != 0) {
                    validV100c = 1;
                } else {
                    validV100c = 0;
                }
            }
        } else {
            validV100c = 0;
        }
        if (validV100c == 0) {
            SystemHalt();
        }
        backwardCompat = 1;
    }
    RelocateFontPointers(font);
    temp_r0 = (s32) FindFontBlock(font, 0x46494E46);
    if (temp_r0 == 0) {
        *outFinf = NULL;
        return 0;
    }
    *outFinf = temp_r0 + 8;
    if (backwardCompat != 0) {
        M2C_FIELD(M2C_FIELD(*outFinf, void **, 8), s8 *, 7) = 0;
    }
    return 1;
}

/* Relocates a NitroSDK NFTR font's internal pointers: adds the resource base
 * address to the section-relative offsets held by the FINF, CWDH and CMAP
 * blocks, walking the blocks through the header's block table. */
s32 RelocateFontPointers(void *font) {
    u8 *base = (u8 *) font;
    u8 *block = base + M2C_FIELD(base, u16 *, 0xC);
    s32 count = M2C_FIELD(base, u16 *, 0xE);
    s32 i = 0;

    if (count <= 0) {
        return;
    }
    do {
        switch (M2C_FIELD(block, u32 *, 0)) {
        case 'FINF':
            M2C_FIELD(block, u32 *, 0x10) += (u32) base;
            if (M2C_FIELD(block, u32 *, 0x14) != 0) {
                M2C_FIELD(block, u32 *, 0x14) += (u32) base;
            }
            if (M2C_FIELD(block, u32 *, 0x18) != 0) {
                M2C_FIELD(block, u32 *, 0x18) += (u32) base;
            }
            break;
        case 'CWDH':
            if (M2C_FIELD(block, u32 *, 0xC) != 0) {
                M2C_FIELD(block, u32 *, 0xC) += (u32) base;
            }
            break;
        case 'CMAP':
            if (M2C_FIELD(block, u32 *, 0x10) != 0) {
                M2C_FIELD(block, u32 *, 0x10) += (u32) base;
            }
            break;
        case 'CGLP':
            break;
        }
        block += M2C_FIELD(block, u32 *, 4);
        i++;
    } while (i < M2C_FIELD(base, u16 *, 0xE));
}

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

