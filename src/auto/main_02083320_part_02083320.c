/* Split from main_02083320.c; original range 0x02083320–0x020835D4. */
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
u8 IsMapInLinkCategory(s32 mapId, s32 listCategory) {
    s32 IsLinkSessionActive();
    if (IsLinkSessionActive() == 0) return 1;
    return (u8)((s32)(u16)(mapId - MAP_CUSTOM_FIRST) / (MAP_CUSTOM_LOCAL_END - MAP_CUSTOM_FIRST)) == (u8)(listCategory - MAP_LIST_LINK_CUSTOM_FIRST);
}

/* Clear every generated text-label slot: each slot loses its used flag and its
 * two 12-glyph rows. */
void ResetTextLabelSlots(void) {
    extern s8 gTextLabelSlotState;
    s32 slot, i;
    s8 *flag, *row, *entry;

    flag = &gTextLabelSlotState;
    slot = 0;
    row = flag;
    do {
        i = 0;
        *flag = 0;
        do {
            entry = row + i;
            M2C_FIELD(entry, s8 *, TEXT_LABEL_ROW_B) = 0;
            ++i;
            M2C_FIELD(entry, s8 *, TEXT_LABEL_ROW_A) = 0;
        } while (i < TEXT_LABEL_ROW_BYTES);
        ++slot;
        ++flag;
        row += TEXT_LABEL_ROW_BYTES;
    } while (slot < TEXT_LABEL_SLOT_COUNT);
}

/* Clear the generated text state of the label slots the link player setup does
 * not keep: every slot except 0, 2, 7 and 8 loses its used flag (the one byte
 * per slot at the table base) and its 12 glyph entries in the two per-slot
 * tables at +0x0D and +0xA9. */
void ResetTextLabelSlotsPartial(void) {
 extern s8 gTextLabelSlotState;
 s32 slot,j; s8 *used,*row,*entry;
 used=&gTextLabelSlotState; slot=0; row=used;
 do { switch(slot) {
 case 1: case 3: case 4: case 5: case 6: case 9: case 10: case 11: case 12:
 j=0; *used=0;
 do { entry=row+j; M2C_FIELD(entry,s8 *,169)=0; ++j; M2C_FIELD(entry,s8 *,13)=0; }while(j<12);
 break; default: break;
 }
 ++slot; ++used; row+=12;
 }while(slot<13);
}

/* Blank the soft-keyboard text-entry line: clear its 14 characters and drop
 * the line-state bit that marks it as holding text. */
void ClearTextChars(void) {
    extern void *gTextInput;
    s32 i;

    ((TextInputLine *)gTextInput)->flags &= ~1;
    for (i = 0; i < 14; i++) ((TextInputLine *)gTextInput)->chars[i] = 0;
}

/* Select the soft keyboard's text-input mode: the low four bits of `textMode`
 * land in the high nibble of the input line's mode byte (+0x0F). */
void SetTextMode(s32 textMode) {
    extern void *gTextInput;
    ((TextInputLine *)gTextInput)->mode = (u8)textMode;
}

/* Reset the two text states: the first loses its text, its mode and its flag
 * bits; the second loses its text and gets its cursor fields (16, 16) and its
 * last byte cleared. */
void ResetTextState(void) {
 extern void *gTextInput;
 s32 charIndex;
 M2C_FIELD(gTextInput,u8 *,17)=0;
 SetTextMode(0); ClearTextChars();
 M2C_FIELD(M2C_FIELD(&gTextInput,void **,4),u8 *,15)=0;
 M2C_FIELD(M2C_FIELD(&gTextInput,void **,4),u8 *,16)=16;
 M2C_FIELD(M2C_FIELD(&gTextInput,void **,4),u8 *,17)=16;
 M2C_FIELD(M2C_FIELD(&gTextInput,void **,4),u8 *,18)=0;
 for(charIndex=0;charIndex<15;charIndex++) M2C_FIELD(M2C_FIELD(&gTextInput,void **,4),u8 *,charIndex)=0;
}

#pragma push
#pragma opt_strength_reduction off
/* Prepare a sprite-text label's reveal animation: reset the frame counter; an
 * inactive label just gets its idle animation, an active one gets a per-glyph
 * reveal start spread evenly over the label's length by averaging two eased
 * ramps. */
void InitSpriteTextReveal(SpriteText *text) {
    M2C_UNK GotoSpriteAnimationLabel(void *, M2C_UNK);
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    s32 i, count, delay;

    i = 0;
    text->timer = 0;
    if (text->active == 0) {
        GotoSpriteAnimationLabel(text, 0);
        return;
    }
    count = text->length;
    if (count <= 0) return;
    do {
        delay = EaseInterpolate(0, 0, 48, i, (s32)M2C_FIELD(text, volatile u16 *, 0x5a) - 1);
        delay = (delay + EaseInterpolate(4, 0, 48, i, count - 1)) >> 1;
        text->reveal[i] = (s8)delay;
        count = text->length;
        ++i;
    } while (i < count);
}
#pragma opt_strength_reduction off
void func_020835d4(void *obj);
void func_020837b4(void *obj);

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

