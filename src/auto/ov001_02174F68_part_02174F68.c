/* Split from ov001_02174F68.c; original range 0x02174F68–0x02175290. */
#include "common.h"
#include "ov001_keypad.h"
typedef struct { u8 v[5]; } Counts4F68;
extern u8 gKeypadLayout[];
extern u16 gKeypadDigitRects[], gKeypadAuxRects[], gKeypadActionRects[];
extern void *gOv001Keypad;

typedef struct { s32 x; u32 y; } Position;


#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
void Ov001_PositionKeypadStep(s32 arg0, u16 arg1) {
 void Ov001_DrawTextPanelToSprite(s32,u16,s32,s32,s32);
 void Ov001_SetSpriteEntryFlags(s32,s32,s32,s32);
 s32 Ov001_MoveSpriteLayout(s32,s32,u16,u16);
 volatile u8 a[5]={gKeypadLayout[21],gKeypadLayout[22],gKeypadLayout[23],gKeypadLayout[24],gKeypadLayout[25]};
 volatile u8 b[5]={gKeypadLayout[26],gKeypadLayout[27],gKeypadLayout[28],gKeypadLayout[29],gKeypadLayout[30]};
 volatile u8 c[5]={gKeypadLayout[16],gKeypadLayout[17],gKeypadLayout[18],gKeypadLayout[19],gKeypadLayout[20]};
 s32 j, first, i;
 void *p;
 u32 y;
 u32 attributes;
 first = arg0 * 3;
 j = first;
 for(i=0;i<a[arg0];i++){
 y=gKeypadDigitRects[j*2];
 p=M2C_FIELD((u8 *)gOv001Keypad+j*4,void **,0x10);
 *(u32 *)p &= 0xc1fffcff;
 p=M2C_FIELD((u8 *)gOv001Keypad+j*4,void **,0x10);
 attributes = *(u32 *)p;
 attributes &= 0xfe00ff00;
 attributes |= arg1 & 255;
 *(u32 *)p = attributes | ((y & 511) << 16);
 j++;
 }
 if(arg0<4) Ov001_DrawTextPanelToSprite(M2C_FIELD((u8 *)gOv001Keypad+arg0*4,s32 *,0),gKeypadDigitRects[first*2],arg1,M2C_FIELD((u8 *)gOv001Keypad+arg0*4,s32 *,0x48),2);
 for(i=0;i<b[arg0];i++){
 y=gKeypadAuxRects[i*2];
 p=M2C_FIELD((u8 *)gOv001Keypad+i*4,void **,0x38);
 *(u32 *)p &= 0xc1fffcff;
 p=M2C_FIELD((u8 *)gOv001Keypad+i*4,void **,0x38);
 attributes = *(u32 *)p;
 attributes &= 0xfe00ff00;
 attributes |= arg1 & 255;
 *(u32 *)p = attributes | ((y & 511) << 16);
 }
 i = 0;
 if (i >= c[arg0]) return;
 do {
 Ov001_SetSpriteEntryFlags(M2C_FIELD((u8 *)gOv001Keypad+i*4,s32 *,0x40),-1,0,0);
 Ov001_MoveSpriteLayout(M2C_FIELD((u8 *)gOv001Keypad+i*4,s32 *,0x40),-1,gKeypadActionRects[i*2],arg1);
 } while (++i < c[arg0]);
}
#pragma pop
void Ov001_SetKeypadKeySelected(s32 arg0, s32 arg1) {
void Ov001_SetSpriteAttrs(s32,s32,s32,u8);
extern void *gOv001Keypad;
extern u8 data_ov001_0218f5e4[],data_ov001_0218f5d8[];
void *p;u32 color;s32 index;
if(arg0<0)return;
if(arg0<10){
p=M2C_FIELD((u8 *)gOv001Keypad+arg0*4,void **,0x10);
color=((volatile u8 *)data_ov001_0218f5e4)[arg1];
M2C_FIELD(p,u32 *,0)&=~0xc00;
M2C_FIELD(p,u16 *,4)=(M2C_FIELD(p,u16 *,4)&~0xf000)|(color<<12);
return;
}
index=arg0-10;
if(index<2){
p=M2C_FIELD((u8 *)gOv001Keypad+index*4,void **,0x38);
color=((volatile u8 *)data_ov001_0218f5e4)[arg1];
M2C_FIELD(p,u32 *,0)&=~0xc00;
M2C_FIELD(p,u16 *,4)=(M2C_FIELD(p,u16 *,4)&~0xf000)|(color<<12);
return;
}
Ov001_SetSpriteAttrs(M2C_FIELD((u8 *)gOv001Keypad+(arg0-12)*4,s32 *,0x40),-1,0,data_ov001_0218f5d8[arg1]);
}

/* Refreshes the keypad's selection cursor: loads the obj layout that matches the
 * selected key's kind (the clear and confirm keys use the larger one), sets the
 * cursor's palette and moves it onto that key's position from the per-key table. */
void Ov001_UpdateKeypadCursor(void);

/* Move the keypad selection one step in `direction` (one of OV001_DIR_*).
 * gKeypadNeighborTable maps [currentKey][direction] to the key to select; its
 * KEYPAD_NAV_WRAP_* markers mean the d-pad left the grid vertically and the
 * column remembered in KEYPAD_NAV_KEY picks the key to land on.  Entering the
 * confirm key from above or below remembers that column. */
void Ov001KeypadMoveSelection(s32 direction);

#pragma scheduling off
/* First row of the keypad close animation: slide the bottom action row (clear and
 * confirm) 12 pixels to the right each frame until it has left the screen, then
 * hand the slide task to the number row above it. */
void Ov001_KeypadCloseStep5(M2C_UNK task);
#pragma scheduling reset
/* Keypad close step for the "0" number row: keep sliding the key 12 pixels to
 * the right each frame; once it has left the screen, hand the slide task to the
 * "1 2 3" row above it. */
void Ov001_KeypadCloseStep4(M2C_UNK task);

/* Keypad close step for the "1 2 3" number row: keep sliding the row 12
 * pixels to the right each frame; once its first key has left the screen, hand
 * the slide task to the "4 5 6" row above it. */
void Ov001_KeypadCloseStep3(M2C_UNK task);

/* Keypad close step for the "4 5 6" number row: keep sliding the row 12 pixels right
 * each frame; once its first key has left the screen, hand the slide task to the
 * "7 8 9" row above it. */
void Ov001_KeypadCloseStep2(M2C_UNK task);

/* Last step of the keypad close animation: slide the top number-key row (7 8 9)
 * 12 pixels to the right each frame until it has left the screen, then finish
 * the close. */
void Ov001_KeypadCloseStep1(M2C_UNK task);

