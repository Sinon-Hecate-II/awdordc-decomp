/* Split from ov001_0218B368.c; original range 0x0218B368–0x0218B860. */
#include "common.h"
#include "gx.h"
void OS_EnableIrqMask(s32);
extern s32 gOv001TilePools;

/* A node of the overlay's circular doubly-linked lists (the Ov001_List* helpers),
 * which also serves as each list's sentinel.  prev/next are 0 on a removed node. */
typedef struct ListLink { struct ListLink *prev; struct ListLink *next; } ListLink;
extern s32 gOv001SavedVBlankIrq[2];


typedef struct InputXY { u16 x,y; } InputXY;
typedef struct TouchFlags {
    u8 active : 1;
    u8 pressed : 1;
    u8 released : 1;
    u8 lifted : 1;
    u8 unused : 4;
} TouchFlags;

typedef struct TouchSample { u16 x,y,active,status; } TouchSample;
typedef struct InputState {
    TouchSample samples[5];
    volatile u16 touchX;     /* current touch point x */
    volatile u16 touchY;     /* current touch point y */
    volatile u16 prevTouchX; /* last touch point x (copied before each sample scan) */
    volatile u16 prevTouchY; /* last touch point y */
    u16 pressed;
    u16 newPressed;
    u16 repeat;
    u16 released;
    TouchFlags flags;
} InputState;

static inline s32 TouchSampleValid(TouchSample *s) { return s->active==1 && s->status==0; }
typedef struct InputGlobal {
    s32 field0;
    InputState *state;
} InputGlobal;

/* Disable the display planes `planes` selects (GX_PLANEMASK_* bits) on the engine
 * `engine` picks: 1 = sub engine, anything else = main engine.  The other
 * planes keep their state. */
void Ov001_DisableVisiblePlanes(s32 engine, s32 planes) {
    if (engine == 1) {
        volatile u32 *p = (volatile u32 *)GX_SUB_DISPCNT;
        u32 visiblePlanes = *p & DISPCNT_PLANEMASK;
        *p = (*p & ~DISPCNT_PLANEMASK) | ((~planes & (visiblePlanes >> DISPCNT_PLANEMASK_SHIFT)) << DISPCNT_PLANEMASK_SHIFT);
        return;
    }
    {
        volatile u32 *p = (volatile u32 *)GX_MAIN_DISPCNT;
        u32 visiblePlanes = *p & DISPCNT_PLANEMASK;
        *p = (*p & ~DISPCNT_PLANEMASK) | ((~planes & (visiblePlanes >> DISPCNT_PLANEMASK_SHIFT)) << DISPCNT_PLANEMASK_SHIFT);
    }
}

/* Write a clip window rect into the selected display engine's window range
 * registers: rect[0],rect[2] is one packed range and rect[1],rect[3] the other.
 * `engine` picks the main (0) or sub (1) engine, `vertical` the horizontal (0)
 * or vertical (1) range register pair. */
void SetWindowRect(s32 engine, s32 vertical, u16 *rect) {
    if (engine == 1) {
        if (vertical == 0) {
            u32 left = rect[0], top = rect[1], right = rect[2], bottom = rect[3];
            *(volatile u16 *)GX_WIN0H_SUB = ((left << 8) & 0xff00) | (right & 255);
            *(volatile u16 *)(GX_WIN0H_SUB + 4) = ((top << 8) & 0xff00) | (bottom & 255);
        } else {
            u32 left = rect[0], top = rect[1], right = rect[2], bottom = rect[3];
            *(volatile u16 *)GX_WIN0V_SUB = ((left << 8) & 0xff00) | (right & 255);
            *(volatile u16 *)(GX_WIN0V_SUB + 4) = ((top << 8) & 0xff00) | (bottom & 255);
        }
    } else {
        if (vertical == 0) {
            u32 left = rect[0], top = rect[1], right = rect[2], bottom = rect[3];
            *(volatile u16 *)GX_WIN0H_MAIN = ((left << 8) & 0xff00) | (right & 255);
            *(volatile u16 *)(GX_WIN0H_MAIN + 4) = ((top << 8) & 0xff00) | (bottom & 255);
        } else {
            u32 left = rect[0], top = rect[1], right = rect[2], bottom = rect[3];
            *(volatile u16 *)GX_WIN0V_MAIN = ((left << 8) & 0xff00) | (right & 255);
            *(volatile u16 *)(GX_WIN0V_MAIN + 4) = ((top << 8) & 0xff00) | (bottom & 255);
        }
    }
}

/* Set the window IN/OUT control register fields for the selected display engine. */
void func_ov001_0218b4dc(s32 engine, u32 target, u32 value, s32 blend) {
    switch (target) {
    case 0:
        if (engine == 1) {
            u32 v = (*(volatile u16 *)0x04001048 & ~0x3f) | value;
            if (blend) v |= 0x20;
            *(volatile u16 *)0x04001048 = v;
            return;
        } else {
            u32 v = (*(volatile u16 *)0x04000048 & ~0x3f) | value;
            if (blend) v |= 0x20;
            *(volatile u16 *)0x04000048 = v;
            return;
        }
    case 1:
        if (engine == 1) {
            u32 v = (*(volatile u16 *)0x04001048 & ~0x3f00) | (value << 8);
            if (blend) v |= 0x2000;
            *(volatile u16 *)0x04001048 = v;
            return;
        } else {
            u32 v = (*(volatile u16 *)0x04000048 & ~0x3f00) | (value << 8);
            if (blend) v |= 0x2000;
            *(volatile u16 *)0x04000048 = v;
            return;
        }
    case 2:
        if (engine == 1) {
            u32 v = (*(volatile u16 *)0x0400104a & ~0x3f00) | (value << 8);
            if (blend) v |= 0x2000;
            *(volatile u16 *)0x0400104a = v;
            return;
        } else {
            u32 v = (*(volatile u16 *)0x0400004a & ~0x3f00) | (value << 8);
            if (blend) v |= 0x2000;
            *(volatile u16 *)0x0400004a = v;
            return;
        }
    case 3:
        if (engine == 1) {
            u32 v = (*(volatile u16 *)0x0400104a & ~0x3f) | value;
            if (blend) v |= 0x20;
            *(volatile u16 *)0x0400104a = v;
            return;
        } else {
            u32 v = (*(volatile u16 *)0x0400004a & ~0x3f) | value;
            if (blend) v |= 0x20;
            *(volatile u16 *)0x0400004a = v;
            return;
        }
    }
}

/* Clear the ov001 heap arena and create the expansion heap the rest of the
 * overlay allocates from; halts the system when the heap cannot be created. */
void Ov001_InitExpHeap(s32 arena) {
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, M2C_UNK);
    s32 CreateExpHeapInRange(s32, s32, s32);
    void SystemHalt(void);
    extern s32 gOv001Heap;
    MI_CpuFill8(arena, 0, OV001_HEAP_SIZE);
    gOv001Heap = CreateExpHeapInRange(arena, OV001_HEAP_SIZE, 0);
    if (gOv001Heap == 0) SystemHalt();
}

/* Tear down the overlay's expansion heap: destroy it and clear its handle. */
void Ov001_DestroyExpHeap(void) {
    M2C_UNK DestroyExpHeap(s32);
    extern s32 gOv001Heap;
    DestroyExpHeap(gOv001Heap);
    gOv001Heap = 0;
}

/* Allocate `size` bytes from the ov001 expansion heap with `align` (a negative
 * alignment allocates from the heap's tail), with IRQ 1 (DMA0) masked; the system
 * halts when the heap cannot satisfy the request. Returns the new block. */
s32 Ov001_HeapAlloc(s32 size, s32 align) {
    s32 OS_DisableIrqMask(s32);
    void OS_EnableIrqMask(s32);
    s32 AllocFromExpHeap(s32, s32, s32);
    void SystemHalt(void);
    extern s32 gOv001Heap;
    s32 block;
    s32 saved;

    saved = OS_DisableIrqMask(1);
    block = AllocFromExpHeap(gOv001Heap, size, align);
    if (!block) SystemHalt();
    OS_EnableIrqMask(saved);
    return block;
}

/* Allocate `size` bytes with alignment `align` from the ov001 expansion heap
 * and clear the new block. */
void *Ov001_Alloc(s32 size, s32 align) {
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, M2C_UNK);
    s32 Ov001_HeapAlloc(s32, s32);
    void *block;

    block = (void *) Ov001_HeapAlloc(size, align);
    MI_CpuFill8((s32) block, 0, size);
    return block;
}

/* Free the block that *p points at on the ov001 expansion heap and clear the
 * pointer, with IRQ 1 (DMA0) masked.  Returns 0 once freed, or the saved IRQ state
 * when there was nothing to free. */
s32 Ov001_FreeAlloc(s32 *p) {
    s32 OS_DisableIrqMask(s32);
    extern s32 gOv001Heap;
    s32 saved = OS_DisableIrqMask(1);

    if (*p == 0) return saved;
    FreeExpHeapBlock(gOv001Heap, *p);
    OS_EnableIrqMask(saved);
    *p = 0;
    return 0;
}

/* Free the block on the ov001 expansion heap with IRQ 1 (DMA0) masked.  Freeing a
 * null block does nothing - and, as in the original, leaves that IRQ masked. */
void Ov001_FreeHeapBlock(s32 block) {
    s32 OS_DisableIrqMask(s32);
    extern s32 gOv001Heap;
    s32 saved = OS_DisableIrqMask(1);
    if (block == 0) return;
    FreeExpHeapBlock(gOv001Heap, block);
    OS_EnableIrqMask(saved);
}

void Ov001_UpdateInput(void);
/* Start the shell's input: allocate the input block, take the touch screen's
 * factory calibration from the firmware, hand the block to the touch driver as a
 * five-sample buffer and start the ARM7's touch sampling.  The system halts when
 * the firmware has no usable calibration or the ARM7 does not start sampling,
 * and the input is then read once to prime the key and touch state. */
void Ov001_StartInput(void) {
    extern M2C_UNK gOv001Input;
    s32 calibration[2];
    M2C_FIELD(&gOv001Input, s32 *, 4) = ((s32 (*)())Ov001_Alloc)(0x3a, 4);
    if (TP_GetFirmwareCalibration(calibration) == 0) SystemHalt();
    SetTouchCalibration(calibration);
    TP_RequestAutoSamplingStartAsync(0, 4, M2C_FIELD(&gOv001Input, s32 *, 4), 5);
    TP_WaitBusy(2);
    if (TP_CheckBusy(2) != 0) SystemHalt();
    Ov001_UpdateInput();
}

/* Stop the shell's input: tell the ARM7's touch driver to stop auto-sampling and
 * wait until it reports that sampling has stopped, then free the input block (the
 * state field of gOv001Input, at +4) and clear its pointer. */
void Ov001_StopInput(void) {
    M2C_UNK TP_StopSampling();
    M2C_UNK TP_WaitBusy(M2C_UNK);
    s32 TP_CheckBusy(M2C_UNK);
    M2C_UNK Ov001_FreeAlloc(M2C_UNK *);
    extern M2C_UNK gOv001InputState;
    do {
        TP_StopSampling();
        TP_WaitBusy(4);
    } while (TP_CheckBusy(4) != 0);
    Ov001_FreeAlloc(&gOv001InputState);
}

/* Poll one frame of input: update the key state, then the touch state. */
void Ov001_UpdateInput(void) {
    void Ov001_UpdateKeyState(void);
    void Ov001_UpdateTouchState(void);
    Ov001_UpdateKeyState();
    Ov001_UpdateTouchState();
}

void Ov001_UpdateKeyState(void);

void Ov001_UpdateTouchState(void);

#pragma opt_peephole off
/* Whether `keys` contains a key newly pressed this frame: every bit in `keys` is
 * set in the input state's new-press mask. */
s32 KeyPressed(s32 keys);
#pragma opt_peephole reset
/* Whether all of `keys` (a KEY_* bit mask) are held: every requested bit is set
 * in the input state's auto-repeat key mask. */
s32 KeyHeld(s32 keys);

/* Whether all of `keys` (a KEY_* bit mask) were released this frame: every
 * requested bit is set in the input state's release mask. */
s32 KeyReleased(s32 keys);

/* Touch hit test: return 1 when the current touch point is inside rectangle
 * `rect` (left, top, right, bottom) and the input state's active flag is set,
 * i.e. the screen is being touched.  The four TouchRect* predicates share the
 * rectangle check and differ only in which touch flag they read. */
s32 TouchRectReleased(u16 *rect);

/* True while the current touch point lies inside rect (left, top, right, bottom)
 * and the touch was just pressed. */
s32 TouchRectPressed(u16 *rect);

/* True while the current touch point lies inside rect (left, top, right, bottom)
 * and the touch is pressed or auto-repeating (repeat bit of the touch flags). */
s32 TouchRectPressOrRepeat(u16 *rect);

/* Return 1 when the touch point is inside rectangle `rect` (left, top, right,
 * bottom) and the touch state's flag bit 3 is set; the four TouchRect*
 * predicates share the rectangle check and differ only in the flag bit. */
s32 TouchRectHeld(u16 *rect);

/* TouchRectPressed for a rectangle given as (x, y, width, height): expand it to
 * the (left, top, right, bottom) form and test the touch point. */
s32 TouchRectSizePressed(u16 *rect);

/* Read the current touch point into point: the current position with 1 while the
   stylus is down, or the last position with 0 when it is not. */
s32 Ov001_ReadTouchPoint(u16 *point);

/* Keep the LCD in step with the shell's lid switch: turn the display off while
 * the lid is closed and bring it back when it opens, latching the state in the
 * input global's +0 byte. */
void Ov001_UpdateLidState(void);

void Ov001_VBlankHandler(void);
/* Hook the ov001 VBlank handler into the OS IRQ system: save the current IE
 * mask and OS handler, route IRQ 1 (VBlank) to Ov001_VBlankHandler and enable
 * the IRQ lines it relies on, then unmask interrupts. */
void Ov001_InstallVBlankHandler(void);

/* Restore what Ov001_InstallVBlankHandler replaced: disable interrupts, then
 * put back the saved IE mask (gOv001SavedVBlankIrq[1]) and the saved VBlank
 * handler (gOv001SavedVBlankIrq[0]); IME is left off. */
void Ov001_RemoveVBlankHandler(void);

/* Every VBlank: run the overlay's per-frame task group (group 1) and set the
 * VBlank event flag so the front-end loop's frame wait returns. */
void Ov001_VBlankHandler(void);

/* Allocate and initialise an empty ov001 list: a 16-byte block whose back
 * sentinel link (at +0) points forward at the front sentinel link (at +8),
 * which points back at it, while both outer links are 0 to end a walk.  The
 * block is the list. */
s32 Ov001_ListCreate(void);

/* Free the list block `list` created by Ov001_ListCreate.  The trailing
 * arguments keep the original's argument-register save (it is variadic). */
void Ov001_ListDestroy(s32 list, ...);

/* Unlink `node` from its circular doubly-linked list with IRQ 1 (DMA0) masked, then
 * clear the node's own links so it can be reused. */
void Ov001_ListRemove(ListLink *node);

/* Insert `node` just before the list node `head` in one of the overlay's
 * doubly-linked lists, with IRQ 1 (DMA0) masked. */
M2C_UNK Ov001_ListInsertBefore();

/* Append `node` to the end of task list `list`: insert it before the list's
 * tail sentinel. */
void Ov001_ListPushBack(Ov001TaskList *list, Ov001TaskNode *node);

/* Insert `node` at the front of task `list`, just after its head sentinel (and so
 * before the current first node). */
void Ov001_ListPushFront(Ov001TaskList *list, Ov001TaskNode *node);

/* Set up the ov001 sprite-object arena: allocate both screens' OAM entry
 * areas, fill them with the disabled-entry pattern, create each screen's queue
 * of free 8-byte entries, and start the task that copies the arena to the
 * hardware OAM. */
void Ov001_InitSpriteObjs(void);

/* Copy both screens' sprite-object (OAM) entries to the hardware OAM: flush the
 * CPU cache over the whole two-screen arena, then load each screen's 1 KiB block
 * into its own OAM (main and sub engine).  Runs as the periodic flush task that
 * Ov001_InitSpriteObjs registers. */
void Ov001_FlushSpriteObjs(void);

#pragma pool_constants off
/* Tear down the ov001 sprite-object arena: give back the task that flushes the
 * arena to the hardware OAM, then free the arena block and clear its pointer.
 * The arena pointer sits just before gOv001TilePools, so it is spelled through
 * that neighbour: the literal pool must keep two separate address words, and
 * naming the arena directly makes CodeWarrior pool an absolute address. */
void Ov001_FreeSpriteObjs(void);
#pragma pool_constants reset
/* Pop the next free sprite-object entry off the free queue of screen `screen`
 * (0 = main screen, 1 = sub screen). */
void Ov001_PopFreeSpriteObj(s32 screen);

/* Release a sprite object back to its screen: mark its entry word hidden with the
 * draw-mode and matrix bits cleared, then push it onto the free-entry queue of
 * the screen the object lives in (objects at or past the arena's second half are
 * the sub screen's). */
void Ov001_ReleaseSprite(u32 *entry);

/* Address of OAM entry `index` in the sprite-object arena of `screen`
 * (0 = main screen, 1 = sub screen). */
s32 Ov001_SpriteObjAddr(s32 screen, s32 index);

/* Creates the two ov001 tile-range pools (one per tile screen): each gets a list
 * of the ranges in use, a queue of free range nodes and the initial free tile
 * range OV001_TILE_POOL_FREE_START .. OV001_TILE_POOL_FREE_END. */
void Ov001_InitTilePools(void);

