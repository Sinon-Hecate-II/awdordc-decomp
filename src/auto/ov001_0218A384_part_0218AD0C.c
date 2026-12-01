/* Split from ov001_0218A384.c; original range 0x0218AD0C–0x0218AE84. */
#include "common.h"
#include "gx.h"
typedef struct { s8 x, y; } TextDirection;
static inline void get_obj_xy(void *base, s32 index, s32 *x, s32 *y) {
*x=(M2C_FIELD(base,u32 *,index*8)&0x1ff0000)>>16;
*y=M2C_FIELD(base,u32 *,index*8)&255;
}
static inline void set_obj_xy(void *base,s32 index,s32 x,s32 y) {
M2C_FIELD(base,u32 *,index*8)=(M2C_FIELD(base,u32 *,index*8)&0xfe00ff00)|(y&255)|((u32)(x<<23)>>7);
}

void Ov001_MoveSpriteLayout(void *layout, s32 index, s32 x, s32 y);

#pragma opt_strength_reduction off
/* Set the palette variant (0..3) of one sprite entry, or of every entry when
 * index is negative. */
void Ov001_SetSpritePalette(M2C_UNK spriteObj, s32 index, s32 variant);
#pragma opt_strength_reduction on
/* Read sprite entry `index` of a sprite object (its OAM entry array at +0x08):
 * writes the entry's packed x (bits 16..24) and y (low byte). */
void Ov001_GetSpritePosition(void *spriteObj, s32 index, u32 *x, s32 *y);

/* Load the character bank file at `path` and remember its pointer in
 * gOv001CharBanks[bank] (1 = top screen, 0 = bottom screen). */
void Ov001_LoadCharBank(s32 bank, M2C_UNK path);

/* Free the character-bank file of `bank` (1 = top screen, 0 = bottom screen) and
 * clear its slot. */
void Ov001_FreeCharBank(u8 bank);

void Ov001_LoadSpriteObjLayout(s32 arg0, s32 arg1, s32 arg2);

/* Create a sprite object from layout `layoutIndex` of character bank `bank`:
 * take a free OAM entry from that screen's pool and copy the layout's entries
 * into it; returns the entry.  (The queue helper is called without arguments,
 * so it picks its screen from the bank still in r0.) */
s32 Ov001_CreateSpriteFromLayout(M2C_UNK bank, M2C_UNK layoutIndex);

/* Create a sprite object from one layout of a character bank (1 = top screen,
 * 0 = bottom screen): look up the layout's OAM entry count in gOv001CharBanks,
 * allocate that many sprite entries from the pool (`fromHead` picks which end of
 * the arena it takes them from) and copy the layout's source entries into it. */
void *Ov001_CreateSprite(s32 bank, s32 layoutIndex, s32 fromHead);

/* Allocate an ov001 ring queue able to hold `count` values (its capacity is one
 * bigger, so a full queue is distinguishable from an empty one) and clear its read
 * and write indices. */
void *Ov001_QueueCreate(s32 count);

/* Create an ov001 ring queue already holding `count` values: `first`, then
 * `first + stride`, ...  Used to build an arena's free-node list (each entry is
 * the address of one node).  The queue comes back full, so only the write index
 * is set. */
void *Ov001_QueueCreateFromRange(s32 count, s32 first, s32 stride);

/* Free the queue block `queue` created by Ov001_QueueCreate; the trailing
 * arguments keep the original's argument-register save (it is variadic). */
void Ov001_QueueDestroy(s32 queue, ...);

/* Push a value into a fixed-size ring queue with interrupts masked; when the
 * next write slot is still the read slot the queue is full and the game halts. */
void Ov001_QueuePush(void *queue, s32 value);

/* Pop the most recently pushed value from the ring queue with interrupts masked;
 * returns 0 when the queue is empty. */
s32 Ov001_QueuePop(void *queue);

/* Allocate the ov001 screen-fade state block (the sub and main fade slots) and
 * reset both engines' blend control to full white: every plane blended, BLDY 16. */
void Ov001_InitFades(void);

/* Free the ov001 screen-fade state block allocated by Ov001_InitFades. */
void Ov001_FreeFades(void);

/* Whether the fade of the given engine (OV001_FADE_SUB or OV001_FADE_MAIN) is
 * still running. */
u8 Ov001_IsFadeActive(s32 engine);

/* Starts one ov001 screen fade: sets the engine's blend control to the mode's
 * starting BLDY value, then marks the engine's fade slot active and queues the
 * Ov001_UpdateFade task that ramps it over `duration` frames. `engine` 1 targets
 * the sub screen, anything else the main screen. Returns 0 when that engine is
 * already fading, else 1. */
s32 Ov001_StartFade(s32 mode,s32 engine,s32 blendControl,s32 duration);

/* Task callback of one ov001 screen fade: advance its frame counter, map the
 * progress to a BLDY blend value through the fade table and write it to the
 * engine's blend register; when the duration is reached write the mode's end
 * value, clear the fade and post the completion message. */
void Ov001_UpdateFade(M2C_UNK task, void *fadeArg);

/* Starts the ov001 step delay: reuses the sub-engine fade slot as a frame counter,
 * queues the Ov001_DelayStep task that counts down `frames` frames and posts task
 * message 1 when it elapses. Returns 0 when a delay is already running. */
s32 Ov001_StartDelay(s32 frames);

/* Frame step of the ov001 step delay: count one frame in the reused sub-engine
 * fade slot and, once its duration is reached, mark the delay idle and post task
 * message 1 back to the task. */
void Ov001_DelayStep(M2C_UNK task, void *delaySlot);

#pragma opt_strength_reduction off
/* Build the ov001 text context: allocate it, hand its 32 pooled text panels to a
 * from-buffer queue and load the two bitmap font sets, choosing the Korean font
 * file pair when the console language is Korean and the Latin pair otherwise. */
void Ov001_CreateTextContext(void);
#pragma opt_strength_reduction reset
/* Free the ov001 text context built by Ov001_CreateTextContext: its two font
 * files, its queue of pooled text panels and the context allocation itself. */
void Ov001_FreeTextContext(void);

/* Take a text panel object from the ov001 context's queue, set its size and font
 * and allocate its tile range in that screen's tile pool, point the panel's
 * bitmap at the range, run its draw operation and publish the range's tile
 * offset and the size-derived layout value.  Returns the panel. */
void *CreatePooledTextPanel(s32 screen, s32 width, s32 height, s32 forward, s32 *layoutOut, s32 fontSet);

/* Release a pooled text panel handed out by CreatePooledTextPanel: give its tile
 * range back to its screen's tile pool, then put the panel back on the context's
 * queue of free panels. */
void Ov001_ReleaseTextPanel(M2C_UNK panel);

#pragma optimization_level 3
void *CreateTextPanel(s32 arg0,s32 arg1) {
void *Ov001_Alloc(s32,s32); void SetTextPanelSurface(void*,void*,s32,s32,s32);
s32 GX_GetBG0ScrPtrSub(void); s32 GX_GetBG0ScrPtr(void);
void func_ov001_0216a230(s32,s32,s32,s32,s32,s32,s32,u32);
void TextPanel_ClearText(void*,s32); void *Ov001_AddTask(s32,M2C_UNK,void*,s32); void Ov001_UploadTextPanelTiles(M2C_UNK,void*);
extern M2C_UNK gOv001TextContext; extern u8 data_ov001_0218fd18[],data_ov001_0218fd1a[],data_ov001_0218fd14[];
void *base;
void *p=(u8*)(void*)gOv001TextContext+0x610+arg0*0x30;
u32 a=*(u16*)(data_ov001_0218fd1a+arg0*4);
u32 b=*(u16*)(data_ov001_0218fd18+arg0*4); s32 v; u16 c; s32 zero, stride;
*(void**)((u8*)p+0x28)=Ov001_Alloc((b*a)<<5,32);
if(arg0==1) { *(volatile u16*)0x4001008 &= ~0x40; *(volatile u16*)0x4001008=(*(volatile u16*)0x4001008&0x43)|0xc00; }
else { *(volatile u16*)0x4000008 &= ~0x40; *(volatile u16*)0x4000008=(*(volatile u16*)0x4000008&0x43)|0xc00; }
SetTextPanelSurface(p,*(void**)((u8*)p+0x28),b,a,4);
base=(void*)gOv001TextContext;
*(void**)((u8*)p+0x18)=p;
*(void**)((u8*)p+0x1c)=(u8*)base+arg1*8;
*(s32*)((u8*)p+0x20)=1; *(s32*)((u8*)p+0x24)=1;
if(arg0==1) v=GX_GetBG0ScrPtrSub(); else v=GX_GetBG0ScrPtr();
zero=0;
c=*(volatile u16*)(data_ov001_0218fd14+arg0*2);
stride=32;
func_ov001_0216a230(v,b,a,zero,zero,stride,c,15);
TextPanel_ClearText(p,0);
*(void**)((u8*)p+0x2c)=Ov001_AddTask(1,(M2C_UNK)Ov001_UploadTextPanelTiles,(u8*)(void*)gOv001TextContext+0x67c+arg0,200);
return p;
}
#pragma optimization_level reset
void Ov001_UploadTextPanelTiles(M2C_UNK taskArg, void *uploadPendingFlag);

/* Free a fixed full-screen text panel's page background: tear down its tile
 * refresh task, clear its screen's character VRAM (0x6000 bytes for the main
 * screen, 0x3000 for the sub screen) and free the panel's tile buffer. */
M2C_UNK Ov001_FreePanelBackground(s32 panel);

/* Free the page background of the fixed full-screen text panel for `screen`
 * (0 = main screen, 1 = sub screen). */
void Ov001_FreePageBackground(s32 screen);

/* Draw an anchored text block on a text panel: choose the run direction from the
 * font's direction byte (right, down, left or up) and draw the text anchored at
 * (x, y) with the given colour and anchor flags. */
void DrawPanelAnchoredText(void *panel,s32 x,s32 y,s32 colour,s32 flags,s32 text);

/* Draw the single character `ch` with the text context's font set `fontIndex`,
 * through the panel's glyph ops, in `color` at (x, y). */
void DrawFontSetGlyph(void *panel, s32 x, s32 y, s32 color, u16 ch, s32 fontIndex);

/* Draw a NUL-terminated UTF-16 string as one horizontal line of glyphs from the
 * context's font set `fontIndex`: each glyph is centred in a `cellWidth`-wide
 * cell, and the pen moves one cell per character. */
void DrawTextRun(void *panel, s32 x, s32 y, s32 color, s32 cellWidth, u16 *text, s32 fontIndex);

void DrawPanelText(void *panel, s32 x, s32 y, s32 blockWidth, s32 anchor, s32 color, s32 flags, s32 text);

/* Clear a text panel's surface by calling the panel's drawing ops' clear function. */
void TextPanel_ClearText(void *panel, s32 arg);

/* Draws a text panel's tile block into a sprite object: resets the object's
 * entry flags and draw attributes, applies the given palette, then fills its
 * width x height entries with the panel's tiles starting at the panel's first
 * tile, at pixel (x, y). */
void Ov001_DrawTextPanelToSprite(Ov001TextPanel *panel, s32 x, s32 y, void *spriteObj, s32 palette);

/* Mark the fixed full-screen text panel `panel` for a tile upload: raise its
 * screen's pending-upload flag (the main screen's panel uses the first byte of
 * OV001_CTX_PANEL_UPLOAD_FLAGS, the sub screen's panel the next one). */
void CloseTextPanel(s32 panel);

/* Store the 2D point (x, y) into the two 16-bit words at `point`. */
void SetPoint16(s16 x, s16 y, void *point);

/* Fill the four 16-bit window-rect words `rect` that SetWindowRect takes with
 * `left`, `top`, `right` and `bottom`. */
void SetRect16(s16 left, s16 top, s16 right, s16 bottom, u16 *rect);

/* Build the touch rectangle `rect` (left, top, right, bottom) of a key whose
 * top-left corner is `pos` (x, y) and whose size is `size` (width, height). */
void BuildTouchRect(void *pos, void *size, void *rect);

/* Turn on the display planes named by `planes` (GX_PLANEMASK_* bits) in the main
 * or sub engine's DISPCNT, keeping the planes that are already visible. */
void Ov001_EnableVisiblePlanes(s32 engine, s32 planes);

