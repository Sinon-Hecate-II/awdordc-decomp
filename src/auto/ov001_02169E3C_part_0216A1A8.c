/* Split from ov001_02169E3C.c; original range 0x0216A1A8–0x0216A690. */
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

void func_ov001_0216a1a8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
extern u8 data_ov001_0218c9e4[];
extern s32 gTextOpsPooled;
struct { u32 a:8; u32 b:8; u32 c:16; } value;
s32 x,y; u8 *p;
x=3; if(arg2<8) {x=0; while ((u32)arg2>>(x+1)) ++x;}
y=3; if(arg3<8) {y=0; while ((u32)arg3>>(y+1)) ++y;}
p=data_ov001_0218c9e4+y*8+x*2;
value.a=p[0]; value.b=p[1];
InitTextPanel(arg0,arg1,arg2,arg3,arg4,(s32)&gTextOpsPooled,*(s32*)&value);
}
void func_ov001_0216a230(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4,s32 arg5,s32 arg6,u32 arg7) {
M2C_UNK func_ov001_0216a2e0(s32,s32,s32,s32,s32,s32);
s32 endX,endY,tile,y,row,col,x; u16 *p; u32 palette;
y=arg4;tile=arg6;
if(arg5<=32){func_ov001_0216a2e0(arg0+(arg5*y+arg3)*2,arg1,arg2,arg5,tile,arg7);return;}
endY=y+arg2;endX=arg3+arg1;
palette=arg7<<28;
if(y>=endY)return;
do{
row=y<32?y:y+32;x=arg3;p=(u16 *)(arg0+(row<<6));
if(arg3<endX)do{
col=x<32?x:x+0x3e0;
*(volatile u16 *)&p[col]=tile|(palette>>16);
x++;tile++;
}while(x<endX);
y++;
}while(y<endY);
}

#pragma scheduling off
s32 func_ov001_0216a2e0(s32 base,s32 w,s32 h,s32 stride,s32 tile,s32 pal) {
u16 v;s32 x,y;u16 *p;
pal=(u32)pal<<28;y=0;
if(h<=0)return base;
do{p=(u16 *)base;x=0;if(w>0){do{v=tile|((u32)pal>>16);x++;tile++;*p++=v;}while(x<w);}y++;base+=stride*2;}while(y<h);
return base;
}
#pragma scheduling reset
s32 func_ov001_0216a33c(u32 a,u32 b) {
 u32 x,z,t,s,u,v;
 register u32 y;
 y=b>>3;
 x=a>>3;
 z=0;
 t=((a&2)>>1)+(a&1);
 u=a&4;
 z=x*y+z;
 z=y*(t*2+(u>>2))+z;
 s=((b&2)>>1)+(b&1);
 v=b&4;
 z=x*(s*2+(v>>2))+z;
 return (t+(u>>2))*(s+(v>>2))+z;
}
#pragma intrinsic on
s32 Ov001_FillTileRect(void *dst,s32 w,s32 h,s32 x,s32 y,s32 mode,s32 tile,s32 shift){
extern u8 data_ov001_0218c9e4[];s32 Ov001_GetTileBlockAttr(void *);
s32 sx,sy,wx,hy,n,i,nx,area,rowY;
u32 aw,ah;
s32 count,ny,j,step;
u8 *p;
wx=w<8?31-__CLZ(w):3;hy=h<8?31-__CLZ(h):3;
p=data_ov001_0218c9e4+hy*8+wx*2;sx=p[0];sy=p[1];
aw=w&(-1U<<sx);ah=h&(-1U<<sy);step=mode==0?1:2;count=0;
n=Ov001_GetTileBlockAttr(p);nx=w>>sx;ny=h>>sy;area=(step<<sx)<<sy;
j=0;
goto checkRow;
row:
rowY=(y+(j<<sy)*8)&255;
i=0;
goto checkColumn;
column:
{
u32 colX=(u32)(x+(i<<sx)*8)<<23;
i++;
M2C_FIELD(dst,u32 *,0)=(((M2C_FIELD(dst,u32 *,0)&0xfe00ff00)|rowY|(colX>>7))&0x3fff3fff)| (u32)n;
M2C_FIELD(dst,u16 *,4)=(M2C_FIELD(dst,u16 *,4)&~0x3ff)|tile;
tile+=area>>shift;
M2C_FIELD(dst,u32 *,0)=(M2C_FIELD(dst,u32 *,0)&~0x2000)|(mode<<13);
dst=(u8 *)dst+8;
}
checkColumn:
if(i<nx)goto column;
j++;
checkRow:
if(j<ny)goto row;
count+=nx*ny;
if(aw<(u32)w){s32 rem=w-aw;n=Ov001_FillTileRect(dst,rem,ah,x+aw*8,y,mode,tile,shift);dst=(u8 *)dst+n*8;tile+=((u32)(step*rem*ah))>>shift;count+=n;}
if(ah<(u32)h){s32 rem=h-ah;n=Ov001_FillTileRect(dst,aw,rem,x,y+ah*8,mode,tile,shift);dst=(u8 *)dst+n*8;tile+=((u32)(step*aw*rem))>>shift;count+=n;}
if(aw<(u32)w&&ah<(u32)h){n=Ov001_FillTileRect(dst,w-aw,h-ah,x+aw*8,y+ah*8,mode,tile,shift);count+=n;}
return count;
}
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

