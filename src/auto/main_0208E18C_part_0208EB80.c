/* Split from main_0208E18C.c; original range 0x0208EB80–0x0208ECC0. */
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

void UpdateTimerDisplay(void *p) {
extern s32 gCur3DSpriteEngine,g3DSpriteEngineSub,g3DSpriteEngineMain;
void DrawTimerDigits(s16,s32,u16,u8,s32);
s32 saved,bank,i,clamped;
u32 mode,shift;
u16 pal,base,tile,bankVal;
void **bankPtr;
if(M2C_FIELD(p,s32 *,0x58)>0)M2C_FIELD(p,s32 *,0x58)--;
if(M2C_FIELD(p,s32 *,0x58)<0)M2C_FIELD(p,s32 *,0x58)=0;
saved=gCur3DSpriteEngine;
for(i=0;i<2;i++){
if(i==0)bank=g3DSpriteEngineMain;else bank=g3DSpriteEngineSub;
gCur3DSpriteEngine=bank;
mode=(u32)(M2C_FIELD(p,u8 *,0x48)<<28)>>29;
if((mode!=0||bank==g3DSpriteEngineMain)&&(mode!=1||bank==g3DSpriteEngineSub)&&(mode!=3||bank==saved)){
bankPtr=(void **)bank;
bankVal=M2C_FIELD(bankPtr,u16 *,0);
shift=(((u32)bankVal)<<17)>>30;
pal=(u16)((u32)(M2C_FIELD(p,u32 *,0x40)<<6)>>24);
base=M2C_FIELD(p,u16 *,0x3c);
tile=M2C_FIELD(p,u16 *,0x3e);
clamped=M2C_FIELD(p,s32 *,0x58);
DrawTimerDigits((s16)((M2C_FIELD(p,s16 *,0x34)+M2C_FIELD(p,s16 *,0x38))&511),
(M2C_FIELD(p,s16 *,0x36)+M2C_FIELD(p,s16 *,0x3a))&255,
(u16)(base|((u16)(pal<<12))|(((u32)tile>>shift)&1023)),
M2C_FIELD(p,u8 *,0x49),clamped);
}}
gCur3DSpriteEngine=saved;
}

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

