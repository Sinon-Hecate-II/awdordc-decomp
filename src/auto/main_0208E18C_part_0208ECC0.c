/* Split from main_0208E18C.c; original range 0x0208ECC0–0x0208EE90. */
#include "common.h"
#include "ds3dsprite.h"

typedef struct { s32 a; s32 b; } Pair;
typedef struct { u8 pad[0x60]; u64 v; u64 *p; } UnkNode0208EE1C;


void func_0208e18c(s32 a0, s32 a1, s16 a2, s32 a3, u16 a4, s32 a5);

/* Load the digit tiles and palette shared by timer and number displays. */
void LoadTimerSpriteGraphics(u32 textureOffset, s32 paletteSlot);

/* Draw a minutes:centiseconds readout with AddSprite digits at (x, y). */
void DrawTimerDigits(s16 x, s32 y, u16 baseTile, u8 priority, s32 value);

/* Point a countdown-timer display at the shared timer digit graphics: set its
 * texture row from the graphics offset, store the OBJ palette row in the actor's
 * palette field and load the digit tiles and palette. */
void SetTimerDisplayGraphics(void *display, u32 textureOffset, s32 paletteSlot);

/* Set the countdown timer display `timerDisplay` to `ticks` 1/60-second units left. */
void SetTimerDisplayTicks(void *timerDisplay, s32 ticks);

/* Return whether the countdown timer display has reached zero. */
u8 IsTimerDisplayExpired(void *timerDisplay);

void UpdateTimerDisplay(void *p);

/* Constructor of a countdown-timer display sprite: run the sprite actor's shared
 * base initialiser, install the timer display's class, draw on the main screen
 * (or both when created while the sub engine is current), and reset its position
 * and remaining time. */
void *InitTimerDisplay(void *display) {
    M2C_UNK Init3DSpriteActor();
    extern M2C_UNK gTimerDisplayVtable;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    u8 isMain;
    u8 target;

    Init3DSpriteActor();
    M2C_FIELD(display, M2C_UNK **, 0) = &gTimerDisplayVtable;
    if (gCur3DSpriteEngine == g3DSpriteEngineMain) {
        isMain = 1;
    } else {
        isMain = 0;
    }
    if (isMain != 1) {
        target = 1;
    } else {
        target = 0;
    }
    M2C_FIELD(display, u8 *, SPRITE_ACTOR_STATE) = (u8) ((M2C_FIELD(display, u8 *, SPRITE_ACTOR_STATE) & ~0xE) | ((u32) (target << 0x1D) >> 0x1C));
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_X) = 0;
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_Y) = 0;
    M2C_FIELD(display, s32 *, TIMER_DISPLAY_TICKS) = 0;
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_TILE) = 0;
    return display;
}

/* Non-deleting destructor of the countdown-timer display sprite
 * (gTimerDisplayVtable slot 0): it owns nothing to release, so it is empty. */
void TimerDisplay_Destroy(void) {

}

/* Delete callback of a countdown-timer display sprite: free the object and
 * return it to the caller. */
s32 TimerDisplay_Delete(s32 display) {
    M2C_UNK MemFree();
    MemFree();
    return display;
}

/* Timer display class action entry: run the display's per-frame update. */
void TimerDisplay_UpdateEntry(void *display) {
    UpdateTimerDisplay(display);
}

/* Create the countdown-timer display sprite owned by `owner` and initialise it;
 * nothing is created when the sprite could not be made. */
void CreateTimerDisplay(void *owner) {
    s32 CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *InitTimerDisplay();
    extern M2C_UNK gTimerDisplayClass;

    if (CreateSpriteFromClass(&gTimerDisplayClass, owner) == 0) {
        return;
    }
    InitTimerDisplay();
}

/* Constructor of a number-display sprite: run the sprite actor's shared base
 * initialiser, install the number display's vtable, draw on the main screen (or
 * both when the display is created while the sub engine is current), and start
 * with no digits shown: cursor on digit 0, nine digits, value 0 and no source. */
void *InitNumberDisplay(void *display) {
    M2C_UNK Init3DSpriteActor();
    extern M2C_UNK gNumberDisplayVtable;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    u8 isMain;
    u8 target;

    Init3DSpriteActor();
    M2C_FIELD(display, M2C_UNK **, 0) = &gNumberDisplayVtable;
    if (gCur3DSpriteEngine == g3DSpriteEngineMain) {
        isMain = 1;
    } else {
        isMain = 0;
    }
    if (isMain != 1) {
        target = 1;
    } else {
        target = 0;
    }
    M2C_FIELD(display, u8 *, SPRITE_ACTOR_STATE) = (u8) ((M2C_FIELD(display, u8 *, SPRITE_ACTOR_STATE) & ~0xE) | ((u32) (target << 0x1D) >> 0x1C));
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_X) = 0;
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_Y) = 0;
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_TILE) = 0;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_DIGIT) = 0;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_DIGITS) = 9;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_VALUE) = 0;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_HIGH) = 0;
    M2C_FIELD(display, s32 *, NUMBER_DISPLAY_SOURCE) = 0;
    return display;
}

#pragma opt_propagation off
/* Non-deleting destructor of a number display: write the value it displays back
 * through its source pointer and return the display; DeleteNumberDisplay does
 * that and then frees it. */
void *DestroyNumberDisplay(void *display) {
    u64 *source = M2C_FIELD(display, u64 **, NUMBER_DISPLAY_SOURCE);
    if (source != 0) {
        *source = M2C_FIELD(display, u64 *, NUMBER_DISPLAY_VALUE);
    }
    return display;
}
#pragma opt_propagation reset
/* Deleting destructor of a number-display sprite: write the value it displays
 * back through its NUMBER_DISPLAY_SOURCE pointer, then free the sprite. */
void *DeleteNumberDisplay(void *display) {
    void *source;

    source = M2C_FIELD(display, void **, NUMBER_DISPLAY_SOURCE);
    if (source != 0) {
        *(u64 *)source = M2C_FIELD(display, u64 *, NUMBER_DISPLAY_VALUE);
    }
    MemFree(display);
    return display;
}

#pragma opt_propagation reset
/* Point a number display at another digit graphics set: make its texture row
 * from the set's byte offset in the tiles area (32 bytes a tile) and its palette
 * row from the palette slot, then load that set's tiles and palette. */
void SetNumberDisplayGraphics(void *display, u32 tileOffset, s32 paletteSlot) {
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_TILE_ROW) = (s16) (tileOffset >> 5);
    M2C_FIELD(display, s32 *, SPRITE_ACTOR_PALETTE) = (s32) ((M2C_FIELD(display, s32 *, SPRITE_ACTOR_PALETTE) & ~SPRITE_ACTOR_PALETTE_MASK) | ((u32) (paletteSlot << 0x18) >> 6));
    LoadTimerSpriteGraphics(tileOffset, paletteSlot);
}

