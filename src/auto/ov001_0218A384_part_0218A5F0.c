/* Split from ov001_0218A384.c; original range 0x0218A5F0–0x0218ABB8. */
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
s32 Ov001_CreateSpriteFromLayout(M2C_UNK bank, M2C_UNK layoutIndex) {
    void Ov001_LoadSpriteObjLayout(M2C_UNK, M2C_UNK, s32);
    s32 Ov001_PopFreeSpriteObj();
    s32 entry;

    entry = Ov001_PopFreeSpriteObj();
    Ov001_LoadSpriteObjLayout(bank, layoutIndex, entry);
    return entry;
}

/* Create a sprite object from one layout of a character bank (1 = top screen,
 * 0 = bottom screen): look up the layout's OAM entry count in gOv001CharBanks,
 * allocate that many sprite entries from the pool (`fromHead` picks which end of
 * the arena it takes them from) and copy the layout's source entries into it. */
void *Ov001_CreateSprite(s32 bank, s32 layoutIndex, s32 fromHead) {
extern M2C_UNK gOv001CharBanks;
M2C_UNK Ov001_AllocSpriteBlock(s32,s32,s32);
s32 Ov001_GetSpriteObjEntry(s32,s32);
void Ov001_LoadSpriteObjLayout(s32,s32,s32);
Ov001SpriteLayout *layouts=(Ov001SpriteLayout *)((M2C_UNK *)&gOv001CharBanks)[bank];
u16 count=layouts[layoutIndex].count;
M2C_UNK block=Ov001_AllocSpriteBlock(bank,count,fromHead);
Ov001_LoadSpriteObjLayout(bank,layoutIndex,Ov001_GetSpriteObjEntry(block,0));
return block;
}

/* Allocate an ov001 ring queue able to hold `count` values (its capacity is one
 * bigger, so a full queue is distinguishable from an empty one) and clear its read
 * and write indices. */
void *Ov001_QueueCreate(s32 count) {
    void *Ov001_Alloc(s32, M2C_UNK);
    void *queue;

    queue = Ov001_Alloc(((count + 1) * 4) + 8, 4);
    M2C_FIELD(queue, s16 *, OV001_QUEUE_CAPACITY) = (s16) (count + 1);
    M2C_FIELD(queue, s8 *, OV001_QUEUE_READ) = 0;
    M2C_FIELD(queue, s8 *, OV001_QUEUE_WRITE) = 0;
    return queue;
}

/* Create an ov001 ring queue already holding `count` values: `first`, then
 * `first + stride`, ...  Used to build an arena's free-node list (each entry is
 * the address of one node).  The queue comes back full, so only the write index
 * is set. */
void *Ov001_QueueCreateFromRange(s32 count, s32 first, s32 stride) {
    void *Ov001_QueueCreate(s32);
    M2C_UNK *queue = (M2C_UNK *)Ov001_QueueCreate(count);
    s32 i;
    s32 value = first;
    for (i = 0; i < count; i++) {
        queue[i + 1] = (M2C_UNK)value;
        value += stride;
    }
    ((u8 *)queue)[OV001_QUEUE_WRITE] = (u8)count;
    return queue;
}

/* Free the queue block `queue` created by Ov001_QueueCreate; the trailing
 * arguments keep the original's argument-register save (it is variadic). */
void Ov001_QueueDestroy(s32 queue, ...) {
    s32 Ov001_FreeAlloc(s32 *);
    Ov001_FreeAlloc(&queue);
}

/* Push a value into a fixed-size ring queue with interrupts masked; when the
 * next write slot is still the read slot the queue is full and the game halts. */
void Ov001_QueuePush(void *queue, s32 value) {
    u8 HardwareDivideRemainder(s32, u16);
    M2C_UNK OS_EnableIrqMask(s32);
    s32 OS_DisableIrqMask(M2C_UNK);
    M2C_UNK SystemHalt();
    s32 saved;
    u8 next;

    saved = OS_DisableIrqMask(1);
    next = HardwareDivideRemainder(M2C_FIELD(queue, u8 *, OV001_QUEUE_WRITE) + 1, M2C_FIELD(queue, u16 *, OV001_QUEUE_CAPACITY));
    if (next == M2C_FIELD(queue, u8 *, OV001_QUEUE_READ)) {
        SystemHalt();
    }
    M2C_FIELD((queue + (M2C_FIELD(queue, u8 *, OV001_QUEUE_WRITE) * 4)), s32 *, OV001_QUEUE_ENTRIES) = value;
    M2C_FIELD(queue, u8 *, OV001_QUEUE_WRITE) = next;
    OS_EnableIrqMask(saved);
}

/* Pop the most recently pushed value from the ring queue with interrupts masked;
 * returns 0 when the queue is empty. */
s32 Ov001_QueuePop(void *queue) {
    M2C_UNK OS_EnableIrqMask(M2C_UNK);
    s32 OS_DisableIrqMask(M2C_UNK);
    u8 HardwareDivideRemainder(s32, u16);
    s32 result = 0, saved, value;
    u8 head, tail, index;
    u16 capacity;

    saved = OS_DisableIrqMask(1);
    head = M2C_FIELD(queue, u8 *, OV001_QUEUE_WRITE);
    tail = M2C_FIELD(queue, u8 *, OV001_QUEUE_READ);
    if (tail != head) {
        capacity = M2C_FIELD(queue, u16 *, OV001_QUEUE_CAPACITY);
        value = HardwareDivideRemainder(head + capacity - 1, capacity);
        M2C_FIELD(queue, u8 *, OV001_QUEUE_WRITE) = value;
        index = M2C_FIELD(queue, u8 *, OV001_QUEUE_WRITE);
        result = M2C_FIELD((u8 *)queue + (index << 2), s32 *, OV001_QUEUE_ENTRIES);
    }
    OS_EnableIrqMask(saved);
    return result;
}

/* Allocate the ov001 screen-fade state block (the sub and main fade slots) and
 * reset both engines' blend control to full white: every plane blended, BLDY 16. */
void Ov001_InitFades(void) {
    extern M2C_UNK gOv001FadeStates;
    void *Ov001_Alloc(s32, M2C_UNK);
    void GX_SetBlendControl(M2C_UNK, s32, s32);

    gOv001FadeStates = (M2C_UNK)Ov001_Alloc(sizeof(Ov001FadeStates), 4);
    GX_SetBlendControl(GX_BLDCNT_MAIN, OV001_BLEND_ALL, 0x10);
    GX_SetBlendControl(GX_BLDCNT_SUB, OV001_BLEND_ALL, 0x10);
}

/* Free the ov001 screen-fade state block allocated by Ov001_InitFades. */
void Ov001_FreeFades(void) {
    M2C_UNK Ov001_FreeAlloc(M2C_UNK *);
    extern M2C_UNK gOv001FadeStates;
    Ov001_FreeAlloc(&gOv001FadeStates);
}

/* Whether the fade of the given engine (OV001_FADE_SUB or OV001_FADE_MAIN) is
 * still running. */
u8 Ov001_IsFadeActive(s32 engine) {
    extern M2C_UNK gOv001FadeStates;
    Ov001Fade *fade;
    if (engine == OV001_FADE_SUB) {
        fade = (Ov001Fade *)gOv001FadeStates;
    } else {
        fade = (Ov001Fade *)((u8 *)gOv001FadeStates + 0xc);
    }
    return fade->active;
}

/* Starts one ov001 screen fade: sets the engine's blend control to the mode's
 * starting BLDY value, then marks the engine's fade slot active and queues the
 * Ov001_UpdateFade task that ramps it over `duration` frames. `engine` 1 targets
 * the sub screen, anything else the main screen. Returns 0 when that engine is
 * already fading, else 1. */
s32 Ov001_StartFade(s32 mode,s32 engine,s32 blendControl,s32 duration) {
extern u8 gOv001FadeTable[];
extern M2C_UNK gOv001FadeStates;
void GX_SetBlendControl(s32,s32,s32);
void Ov001_UpdateFade(M2C_UNK, void *);
void *Ov001_AddTask(s32,s32,void *,s32);
s8 startBlend[4];
Ov001Fade *fade;
startBlend[0]=gOv001FadeTable[8]; startBlend[1]=gOv001FadeTable[9]; startBlend[2]=gOv001FadeTable[10]; startBlend[3]=gOv001FadeTable[11];
if(engine==1) fade=(Ov001Fade *)gOv001FadeStates; else fade=(Ov001Fade *)((u8 *)gOv001FadeStates+12);
if(fade->active) return 0;
if(engine==1) GX_SetBlendControl(0x4001050,blendControl,startBlend[mode]); else GX_SetBlendControl(0x4000050,blendControl,startBlend[mode]);
fade->task=(s32)Ov001_AddTask(1,(s32)Ov001_UpdateFade,fade,200);
fade->counter=0;
fade->mode=mode;
fade->duration=duration;
fade->active=1;
return 1;
}

/* Task callback of one ov001 screen fade: advance its frame counter, map the
 * progress to a BLDY blend value through the fade table and write it to the
 * engine's blend register; when the duration is reached write the mode's end
 * value, clear the fade and post the completion message. */
void Ov001_UpdateFade(M2C_UNK task, void *fadeArg) {
    s32 HardwareDivide(s32, u16);
    void GX_SetBlendY(s32, s32);
    void Ov001_PostTaskMessage(s32, s32);
    extern u8 gOv001FadeTable[];
    extern M2C_UNK gOv001FadeStates;

    u8 table[8];
    Ov001Fade *fade;
    s32 ramp;
    u16 duration;
    s32 value;
    u8 mode;
    u8 flags;
    u8 *flagTable;
    s16 elapsed;
    u16 limit;
    u8 endMode;

    fade = fadeArg;

    table[4] = gOv001FadeTable[OV001_FADE_FLAGS + 0];
    table[5] = gOv001FadeTable[OV001_FADE_FLAGS + 1];
    table[6] = gOv001FadeTable[OV001_FADE_FLAGS + 2];
    table[7] = gOv001FadeTable[OV001_FADE_FLAGS + 3];
    table[0] = gOv001FadeTable[OV001_FADE_END_BLEND + 0];
    table[1] = gOv001FadeTable[OV001_FADE_END_BLEND + 1];
    table[2] = gOv001FadeTable[OV001_FADE_END_BLEND + 2];
    table[3] = gOv001FadeTable[OV001_FADE_END_BLEND + 3];

    fade->counter = fade->counter + 1;
    ramp = (s32)fade->counter << 4;
    duration = fade->duration;
    value = HardwareDivide(ramp, duration);

    mode = fade->mode;
    flagTable = table + OV001_FADE_MODE_COUNT;
    flags = flagTable[mode];
    if (flags & OV001_FADE_INVERT) {
        value = 0x10 - value;
    }
    if (flags & OV001_FADE_NEGATE) {
        value = -value;
    }

    if (fade == (Ov001Fade *)gOv001FadeStates) {
        GX_SetBlendY(GX_BLDCNT_SUB, value);
    } else {
        GX_SetBlendY(GX_BLDCNT_MAIN, value);
    }

    elapsed = fade->counter;
    limit = fade->duration;
    if (elapsed >= (s32)limit) {
        endMode = fade->mode;
        if (fade == (Ov001Fade *)gOv001FadeStates) {
            GX_SetBlendY(GX_BLDCNT_SUB, (s32)(s8)table[endMode]);
        } else {
            GX_SetBlendY(GX_BLDCNT_MAIN, (s32)(s8)table[endMode]);
        }
        fade->active = 0;
        Ov001_PostTaskMessage(1, (s32)task);
    }
}

/* Starts the ov001 step delay: reuses the sub-engine fade slot as a frame counter,
 * queues the Ov001_DelayStep task that counts down `frames` frames and posts task
 * message 1 when it elapses. Returns 0 when a delay is already running. */
s32 Ov001_StartDelay(s32 frames) {
    void *Ov001_AddTask(s32, M2C_UNK, void *, s32);
    void Ov001_DelayStep(M2C_UNK, void *);
    extern M2C_UNK gOv001FadeStates;
    Ov001FadeStates *states = (Ov001FadeStates *)gOv001FadeStates;
    s32 delay = frames;
    if (states->sub.active != 0) {
        return 0;
    }
    states->sub.task = Ov001_AddTask(1, (M2C_UNK)Ov001_DelayStep, states, 0xc8);
    states->sub.counter = 0;
    states->sub.duration = (u16)delay;
    states->sub.active = 1;
    return 1;
}

/* Frame step of the ov001 step delay: count one frame in the reused sub-engine
 * fade slot and, once its duration is reached, mark the delay idle and post task
 * message 1 back to the task. */
void Ov001_DelayStep(M2C_UNK task, void *delaySlot) {
    void Ov001_PostTaskMessage(M2C_UNK, M2C_UNK);
    Ov001Fade *delay = (Ov001Fade *)delaySlot;
    delay->counter = (s16) (delay->counter + 1);
    if ((s32) delay->counter < (s32) delay->duration) {
        return;
    }
    delay->active = 0;
    Ov001_PostTaskMessage(1, task);
}

#pragma opt_strength_reduction off
/* Build the ov001 text context: allocate it, hand its 32 pooled text panels to a
 * from-buffer queue and load the two bitmap font sets, choosing the Korean font
 * file pair when the console language is Korean and the Latin pair otherwise. */
void Ov001_CreateTextContext(void) {
    void *Ov001_Alloc(s32, M2C_UNK);
    void *Ov001_QueueCreateFromRange(s32, s32, s32);
    s32 Ov001_GetLanguage(void);
    s32 Ov001_LoadFile(M2C_UNK, M2C_UNK *, M2C_UNK);
    void Ov001_InitFontSet(void *, M2C_UNK);
    extern M2C_UNK gOv001TextContext;
    extern M2C_UNK gOv001KoreanFontFilePaths;
    extern M2C_UNK gOv001DefaultFontFilePaths;
    M2C_UNK context;

    context = (M2C_UNK)Ov001_Alloc(OV001_CTX_SIZE, 4);
    gOv001TextContext = context;
    M2C_FIELD((void *)gOv001TextContext, void **, OV001_CTX_PANEL_QUEUE) =
        Ov001_QueueCreateFromRange(OV001_TEXT_PANEL_COUNT,
            (s32)context + OV001_CTX_PANEL_BUFFER, OV001_TEXT_PANEL_SIZE);

    if (Ov001_GetLanguage() == LANGUAGE_KOREAN) {
        s32 i;
        s32 fontOffset;
        for (i = 0, fontOffset = 0; i < 2; i++) {
            M2C_FIELD((void *)gOv001TextContext + i * 4, M2C_UNK *, OV001_CTX_FONT_FILES) =
                (M2C_UNK)Ov001_LoadFile((&gOv001KoreanFontFilePaths)[i], 0, 4);
            Ov001_InitFontSet((void *)gOv001TextContext + fontOffset,
                M2C_FIELD((void *)gOv001TextContext + i * 4, M2C_UNK *, OV001_CTX_FONT_FILES));
            fontOffset += 8;
        }
    } else {
        s32 fontOffset;
        s32 i;
        for (i = 0, fontOffset = 0; i < 2; i++) {
            M2C_FIELD((void *)gOv001TextContext + i * 4, M2C_UNK *, OV001_CTX_FONT_FILES) =
                (M2C_UNK)Ov001_LoadFile((&gOv001DefaultFontFilePaths)[i], 0, 4);
            Ov001_InitFontSet((void *)gOv001TextContext + fontOffset,
                M2C_FIELD((void *)gOv001TextContext + i * 4, M2C_UNK *, OV001_CTX_FONT_FILES));
            fontOffset += 8;
        }
    }
}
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
void *CreateTextPanel(s32 arg0,s32 arg1);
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

