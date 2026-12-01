/* Split from main_02083320.c; original range 0x020835D4–0x02083C5C. */
#include "common.h"
#include "map_selection.h"
extern s32 gCur3DSpriteEngine;
extern u8 gSpriteDesc16x32[];
extern u8 gGlyphAdvance[];
void AddSprite(u16,u16,u16,void *,s32);

typedef struct { u16 unused:13; u16 mode:2; u16 last:1; } DrawControl;

typedef struct { u8 pad[0x44]; s8 values[16]; } Unk0208352c;

/* The soft-keyboard text-entry line gTextInput points at: the typed characters,
 * a mode nibble and a line-state byte set while the line holds text. */
typedef struct TextInputLine {
    u8 chars[14];  /* +0x00 typed characters */
    u8 pad0E;      /* +0x0E */
    u8 low:4;      /* +0x0F low nibble */
    u8 mode:4;     /* +0x0F high nibble: soft-keyboard text-input mode */
    u8 pad10;      /* +0x10 */
    u8 flags;      /* +0x11 bit 0: the line holds pending text */
} TextInputLine;

/* A sprite-text label: up to 16 font glyphs drawn as 3D sprites, optionally
 * revealed by per-glyph offsets, framed by a left and a right end-cap sprite. */
typedef struct SpriteText {
    u8  filler_00[0x34];
    s8  glyphs[16];    /* +0x34 glyph index per character, -1 (255) = blank */
    s8  reveal[16];    /* +0x44 per-glyph reveal/fade offset */
    u16 timer;         /* +0x54 animation frame counter */
    u16 x;             /* +0x56 position */
    u16 y;             /* +0x58 position */
    u16 length;        /* +0x5A number of glyphs */
    u16 tileBase;      /* +0x5C first tile index of the font */
    u16 palette;       /* +0x5E palette row */
    u16 attr;          /* +0x60 attribute OR-ed into every sprite */
    u8  active;        /* +0x62 nonzero while the label is shown */
    s8  priority;      /* +0x63 draw priority of the end caps */
} SpriteText;

/* Whether a custom map belongs to the link block of the given map-list category:
   true when no link session is running, otherwise when the map's 50-map block
   (starting at MAP_CUSTOM_FIRST) matches the category's link block. */
u8 IsMapInLinkCategory(s32 mapId, s32 listCategory);

/* Clear every generated text-label slot: each slot loses its used flag and its
 * two 12-glyph rows. */
void ResetTextLabelSlots(void);

/* Clear the generated text state of the label slots the link player setup does
 * not keep: every slot except 0, 2, 7 and 8 loses its used flag (the one byte
 * per slot at the table base) and its 12 glyph entries in the two per-slot
 * tables at +0x0D and +0xA9. */
void ResetTextLabelSlotsPartial(void);

/* Blank the soft-keyboard text-entry line: clear its 14 characters and drop
 * the line-state bit that marks it as holding text. */
void ClearTextChars(void);

/* Select the soft keyboard's text-input mode: the low four bits of `textMode`
 * land in the high nibble of the input line's mode byte (+0x0F). */
void SetTextMode(s32 textMode);

/* Reset the two text states: the first loses its text, its mode and its flag
 * bits; the second loses its text and gets its cursor fields (16, 16) and its
 * last byte cleared. */
void ResetTextState(void);

#pragma push
#pragma opt_strength_reduction off
/* Prepare a sprite-text label's reveal animation: reset the frame counter; an
 * inactive label just gets its idle animation, an active one gets a per-glyph
 * reveal start spread evenly over the label's length by averaging two eased
 * ramps. */
void InitSpriteTextReveal(SpriteText *text);
#pragma opt_strength_reduction off
void func_020835d4(void *obj) {
 extern s16 gSinCosTable[];
 s32 Divide(s32,s32);s32 EaseInterpolate(s32,s32,s32,s32,s32);void SetSpriteQuad(s32,s16,s16,s16,s16);void Sprite_ResumeAnimation(void *);
 s32 i,e,d,a,b,s; u16 y,x; s32 c,offset,pos,glyph;
 x=M2C_FIELD(obj,u16 *,0x56);y=M2C_FIELD(obj,u16 *,0x58);
 c=gSinCosTable[1]<<4;s=*(volatile s16 *)gSinCosTable;
 M2C_FIELD(obj,u16 *,0x54)++;
 a=Divide(c,256);b=Divide((-s)<<4,64);d=Divide(s<<4,256);e=Divide(c,64);
 SetSpriteQuad(31,(s16)a,(s16)b,(s16)d,(s16)e);
 for(i=0;i<M2C_FIELD(obj,u16 *,0x5a);i++) {
 if(M2C_FIELD(obj,u16 *,0x54)<M2C_FIELD((u8 *)obj+i,u8 *,0x44))break;
 offset=M2C_FIELD(obj,u16 *,0x54)-M2C_FIELD((u8 *)obj+i,u8 *,0x44);
 if(offset>8)offset=0;else offset=EaseInterpolate(4,256,0,offset,8);
 pos=x+offset;if(pos>=256)break;
 AddSprite((u16)((pos&511)|0x3e00),(u16)((y&255)|256),(u16)(M2C_FIELD(obj,u16 *,0x60)|(((M2C_FIELD(obj,u16 *,0x5c)+(M2C_FIELD((u8 *)obj+i,s8 *,0x34)<<3))>>((DrawControl *)M2C_FIELD(gCur3DSpriteEngine,void **,0))->mode &1023)+((M2C_FIELD(obj,u16 *,0x5e)&15)<<12))),gSpriteDesc16x32,M2C_FIELD(obj,s8 *,0x63));
 glyph=M2C_FIELD((u8 *)obj+i,s8 *,0x34);
 if(glyph==255)x+=14;else x+=gGlyphAdvance[glyph]-2;
 }
 if(M2C_FIELD(obj,u16 *,0x54)==56) {M2C_FIELD(obj,u16 *,0x54)=0;Sprite_ResumeAnimation(obj);}
}
void func_020837b4(void *obj) {
extern s16 gSinCosTable[]; extern u8 gSpriteDesc64x64[];
s32 Divide(s32,s32);s32 EaseInterpolate(s32,s32,s32,s32,s32);void SetSpriteQuad(s32,s16,s16,s16,s16);void Sprite_ResumeAnimation(void *);
s32 s; s16 c; s32 scale2,scale1,a,b,d,e,i,offset,pos,glyph; u16 y; s32 x;
x=M2C_FIELD(obj,u16 *,0x56);y=M2C_FIELD(obj,u16 *,0x58);
M2C_FIELD(obj,u16 *,0x54)++;
scale1=((EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16)<0?-EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16):EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16))>=2?EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16):(EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16)>2?2:(EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16) < -2 ? -2:EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16))));
c=gSinCosTable[1];s=gSinCosTable[0];
scale2=((EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16)<0?-EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16):EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16))>=2?EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16):(EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16)>2?2:(EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16) < -2 ? -2:EaseInterpolate(0,64,256,M2C_FIELD(obj,u16 *,0x54),16))));

a=Divide(c<<4,256);b=Divide((-s)<<4,scale2);d=Divide(s<<4,256);e=Divide(c,scale1);
SetSpriteQuad(31,(s16)a,(s16)b,(s16)d,(s16)e);
offset=EaseInterpolate(4,128,0,M2C_FIELD(obj,u16 *,0x54),16);
pos=x-42-offset;
if(pos > -64){
AddSprite((u16)(pos&511),(u16)((y-16)&255),(u16)(M2C_FIELD(obj,u16 *,0x60)|(((M2C_FIELD(obj,u16 *,0x5c)+224)>>((DrawControl *)M2C_FIELD(gCur3DSpriteEngine,void **,0))->mode &1023)+(((M2C_FIELD(obj,u16 *,0x5e)+1)&15)<<12))),gSpriteDesc64x64,M2C_FIELD(obj,s8 *,0x63)+1);
}
for(i=0;i<M2C_FIELD(obj,u16 *,0x5a);i++) {
AddSprite((u16)((x&511)|0x3e00),(u16)((y&255)|256),(u16)(M2C_FIELD(obj,u16 *,0x60)|(((M2C_FIELD(obj,u16 *,0x5c)+(M2C_FIELD((u8 *)obj+i,s8 *,0x34)<<3))>>((DrawControl *)M2C_FIELD(gCur3DSpriteEngine,void **,0))->mode &1023)+((M2C_FIELD(obj,u16 *,0x5e)&15)<<12))),gSpriteDesc16x32,M2C_FIELD(obj,s8 *,0x63));
glyph=M2C_FIELD((u8 *)obj+i,s8 *,0x34);if(glyph==255)x=(u16)(x+14);else x=(u16)(x+(gGlyphAdvance[glyph]-2));
}
pos=x-19+offset;
if(pos<256){
AddSprite((u16)(pos&511),(u16)((y-16)&255),(u16)(M2C_FIELD(obj,u16 *,0x60)|(((M2C_FIELD(obj,u16 *,0x5c)+288)>>((DrawControl *)M2C_FIELD(gCur3DSpriteEngine,void **,0))->mode &1023)+(((M2C_FIELD(obj,u16 *,0x5e)+1)&15)<<12))),gSpriteDesc64x64,M2C_FIELD(obj,s8 *,0x63)+1);
}
if(M2C_FIELD(obj,u16 *,0x54)==16){M2C_FIELD(obj,u16 *,0x54)=0;Sprite_ResumeAnimation(obj);}
}

#pragma opt_strength_reduction off
/* Draw a sprite-text label without animation: a left cap, one 16x32 sprite per
 * glyph, then a right cap, advancing x by each glyph's width. */
void DrawSpriteText(SpriteText *obj);

#pragma opt_strength_reduction off
void func_02083e50(SpriteText *text);
#pragma opt_strength_reduction reset
/* Draw the glyph run of a sprite-text label from its own x position (no end caps):
 * one 16x32 sprite per glyph, advancing x by each glyph's width. */
void DrawSpriteTextGlyphs(void *a);

/* Delete every live sprite object of the sprite-text label classes: the labels
 * themselves and the glyph runs they draw. */
void DeleteSpriteTextClasses(void);

/* Delete the sprite-text label classes from the sub (top) screen: make the sub
 * 3D sprite engine current, delete them, and restore the engine that was current. */
void DeleteSubScreenSpriteTextClasses(void);

