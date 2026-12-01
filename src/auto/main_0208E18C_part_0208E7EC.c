/* Split from main_0208E18C.c; original range 0x0208E7EC–0x0208EB80. */
#include "common.h"
#include "ds3dsprite.h"

typedef struct { s32 a; s32 b; } Pair;
typedef struct { u8 pad[0x60]; u64 v; u64 *p; } UnkNode0208EE1C;


void func_0208e18c(s32 a0, s32 a1, s16 a2, s32 a3, u16 a4, s32 a5);

/* Load the digit tiles and palette shared by timer and number displays. */
void LoadTimerSpriteGraphics(u32 textureOffset, s32 paletteSlot) {
    extern u8 sTimerGraphicsDirectory[], sTimerGraphicsArchive[];
    extern u8 sTimerTilesFile[], sTimerPaletteFile[];
    extern s32 gCur3DSpriteEngine;
    DS3DSpriteEngine *engine;

    SetFileDirectory(sTimerGraphicsDirectory);
    OpenNarcArchive(sTimerGraphicsArchive);
    LoadNarcFileDecompressed(sTimerTilesFile, DS3D_ENGINE(gCur3DSpriteEngine)->textureAddr + textureOffset);
    LoadNarcFileToSpriteBuffer(sTimerPaletteFile,
        (paletteSlot + DS3D_OBJ_PALETTE_BASE) << DS3D_PALETTE_SHIFT, DS3D_PALETTE_BYTES);
    CloseNarcArchive();
    engine = DS3D_ENGINE(gCur3DSpriteEngine);
    engine->layerDirty |= DS3D_DIRTY_PALETTE;
}

/* Draw a minutes:centiseconds readout with AddSprite digits at (x, y). */
void DrawTimerDigits(s16 x, s32 y, u16 baseTile, u8 priority, s32 value) {
s32 Divide(s32,s32);
void AddSprite(u16,u16,u16,void *,u8);
extern s32 gCur3DSpriteEngine;
extern u8 gSpriteDesc16x8[],gSpriteDesc8x8[];
s32 minutes,centis;
u16 sy;
enum { mask = 0x3ff };
minutes=Divide(value,60);
centis=Divide((value%60)*100,60);
if(value<600)baseTile+=(32>>(((u32)M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&mask;
sy=(u16)y;
AddSprite((u16)x,sy,(u16)(baseTile+((22>>(((u32)M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&mask)),gSpriteDesc16x8,priority);
x+=48;
AddSprite((u16)x,sy,(u16)(baseTile+(((centis%10)*2>>(((u32)M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&mask)),gSpriteDesc8x8,priority);
x-=8;
centis=Divide(centis,10);
AddSprite((u16)x,sy,(u16)(baseTile+(((centis%10)*2>>(((u32)M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&mask)),gSpriteDesc8x8,priority);
x-=8;
AddSprite((u16)x,sy,(u16)(baseTile+((20>>(((u32)M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&mask)),gSpriteDesc8x8,priority);
x-=8;
do{
AddSprite((u16)x,sy,(u16)(baseTile+(((minutes%10)*2>>(((u32)M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&mask)),gSpriteDesc8x8,priority);
minutes=Divide(minutes,10);
x-=8;
}while(minutes!=0);
}

/* Point a countdown-timer display at the shared timer digit graphics: set its
 * texture row from the graphics offset, store the OBJ palette row in the actor's
 * palette field and load the digit tiles and palette. */
void SetTimerDisplayGraphics(void *display, u32 textureOffset, s32 paletteSlot) {
    M2C_FIELD(display, s16 *, SPRITE_ACTOR_TILE_ROW) = (s16) (textureOffset >> 5);
    M2C_FIELD(display, s32 *, SPRITE_ACTOR_PALETTE) = (s32) ((M2C_FIELD(display, s32 *, SPRITE_ACTOR_PALETTE) & ~SPRITE_ACTOR_PALETTE_MASK) | ((u32) (paletteSlot << 0x18) >> 6));
    LoadTimerSpriteGraphics(textureOffset, paletteSlot);
}

/* Set the countdown timer display `timerDisplay` to `ticks` 1/60-second units left. */
void SetTimerDisplayTicks(void *timerDisplay, s32 ticks) {
    M2C_FIELD(timerDisplay, s32 *, TIMER_DISPLAY_TICKS) = ticks;
}

/* Return whether the countdown timer display has reached zero. */
u8 IsTimerDisplayExpired(void *timerDisplay) {
    u8 isExpired;

    if (M2C_FIELD(timerDisplay, s32 *, TIMER_DISPLAY_TICKS) == 0) {
        isExpired = 1;
    } else {
        isExpired = 0;
    }
    return isExpired;
}

void UpdateTimerDisplay(void *p);

/* Constructor of a countdown-timer display sprite: run the sprite actor's shared
 * base initialiser, install the timer display's class, draw on the main screen
 * (or both when created while the sub engine is current), and reset its position
 * and remaining time. */
void *InitTimerDisplay(void *display);

/* Non-deleting destructor of the countdown-timer display sprite
 * (gTimerDisplayVtable slot 0): it owns nothing to release, so it is empty. */
void TimerDisplay_Destroy(void);

/* Delete callback of a countdown-timer display sprite: free the object and
 * return it to the caller. */
s32 TimerDisplay_Delete(s32 display);

/* Timer display class action entry: run the display's per-frame update. */
void TimerDisplay_UpdateEntry(void *display);

/* Create the countdown-timer display sprite owned by `owner` and initialise it;
 * nothing is created when the sprite could not be made. */
void CreateTimerDisplay(void *owner);

/* Constructor of a number-display sprite: run the sprite actor's shared base
 * initialiser, install the number display's vtable, draw on the main screen (or
 * both when the display is created while the sub engine is current), and start
 * with no digits shown: cursor on digit 0, nine digits, value 0 and no source. */
void *InitNumberDisplay(void *display);

#pragma opt_propagation off
/* Non-deleting destructor of a number display: write the value it displays back
 * through its source pointer and return the display; DeleteNumberDisplay does
 * that and then frees it. */
void *DestroyNumberDisplay(void *display);
#pragma opt_propagation reset
/* Deleting destructor of a number-display sprite: write the value it displays
 * back through its NUMBER_DISPLAY_SOURCE pointer, then free the sprite. */
void *DeleteNumberDisplay(void *display);

#pragma opt_propagation reset
/* Point a number display at another digit graphics set: make its texture row
 * from the set's byte offset in the tiles area (32 bytes a tile) and its palette
 * row from the palette slot, then load that set's tiles and palette. */
void SetNumberDisplayGraphics(void *display, u32 tileOffset, s32 paletteSlot);

