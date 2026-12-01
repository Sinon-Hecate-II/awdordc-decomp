/* Split from ov001_0217332C.c; original range 0x0217355C–0x021737D8. */
#include "common.h"
typedef struct { u8 v[5]; } SpriteGroupCounts;
typedef struct { s32 x; u32 y; } Position;


void Ov001_LayoutKeyboardRow(u8 arg0, s32 arg1, s32 arg2, u32 arg3);
void Ov001_SetKeyboardKeySelected(s32 arg0, s32 arg1);
s32 *Ov001_GetSpriteObjEntry(s32 arg0, s32 arg1);
void Ov001_SetSlideStep(void *arg0, void *arg1);
extern void *gOv001MenuState;
extern u8 data_ov001_0218f314[];
extern u8 data_ov001_0218f318[];
extern u8 gKeyboardCharKeyPos[];
void Ov001_KeyboardCloseStep4(void *arg0);
void Ov001_KeyboardCloseStep3(void *arg0);
void Ov001_KeyboardCloseStep2(void *arg0);
void Ov001_KeyboardCloseStep1(void *arg0);
void Ov001_KeyboardCloseDone(int arg0);

/* Handle the on-screen keyboard: move the cursor, emit the highlighted character or action and
 * switch between the lowercase, symbols and uppercase pages with X/Y. */
void Ov001_KeyboardInput(void);

#pragma scheduling off
#pragma optimization_level 3
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Ov001_LayoutKeyboardRow(u8 arg0,s32 arg1,s32 arg2,u32 arg3){
extern u8 data_ov001_0218f328[];
extern u16 gKeyboardAuxKeyPos[],gKeyboardActionKeyPos[];
void Ov001_DrawTextPanelToSprite(s32,u16,s32,s32,s32);
s32 HardwareDivideRemainder(s32,s32);
void Ov001_SetSpriteEntryFlags(void *,s32,s32,s32);
M2C_UNK Ov001_MoveSpriteLayout(s32,M2C_UNK,u16,u16);
SpriteGroupCounts a,b,c;
s32 index=arg1*12; s32 i,j;void *p;u16 tile;
a=*(SpriteGroupCounts *)(data_ov001_0218f328+17);
b=*(SpriteGroupCounts *)(data_ov001_0218f328+22);
c=*(SpriteGroupCounts *)(data_ov001_0218f328+12);
i=0;j=index;
for(i=0;i<a.v[arg1];i++){
tile=*(u16 *)(gKeyboardCharKeyPos+j*4);
p=M2C_FIELD((u8 *)gOv001MenuState+j*4,void **,0x30);
M2C_FIELD(p,u32 *,0)=M2C_FIELD(p,u32 *,0)&~0x3e000300U;
p=M2C_FIELD((u8 *)gOv001MenuState+j*4,void **,0x30);
M2C_FIELD(p,u32 *,0)=(M2C_FIELD(p,u32 *,0)&0xfe00ff00)|((u32)(tile<<23)>>7)|(arg2&255);
j++;
}
if(arg1<4)Ov001_DrawTextPanelToSprite(M2C_FIELD((u8 *)gOv001MenuState+arg0*16+arg1*4,s32 *,0),*(u16 *)(gKeyboardCharKeyPos+index*4),arg2,M2C_FIELD((u8 *)gOv001MenuState+arg1*4,s32 *,0x104),2);
j=HardwareDivideRemainder(arg1+3,4);
i=0;
if(i<b.v[arg1]){
j*=4;
tile=*(u16 *)((u8 *)gKeyboardAuxKeyPos+j);
do{
p=M2C_FIELD((u8 *)gOv001MenuState+j,void **,0xec);
M2C_FIELD(p,u32 *,0)&=0xc1fffcff;
p=M2C_FIELD((u8 *)gOv001MenuState+j,void **,0xec);
M2C_FIELD(p,u32 *,0)=(M2C_FIELD(p,u32 *,0)&0xfe00ff00)|((tile&0x1ff)<<16)|(arg2&255);
i++;
}while(i<b.v[arg1]);
}
i=0;
for(i=0;i<c.v[arg1];i++){
Ov001_SetSpriteEntryFlags(M2C_FIELD((u8 *)gOv001MenuState+i*4,void **,0xfc),-1,0,0);
Ov001_MoveSpriteLayout(M2C_FIELD((u8 *)gOv001MenuState+i*4,s32 *,0xfc),-1,gKeyboardActionKeyPos[i*2],arg2);
}
}
#pragma opt_strength_reduction off
/* Switch the on-screen keyboard to a page (0 lowercase, 1 symbols, 2 uppercase):
 * remember it, lay every key row out at that page's position-table entry and set
 * the case/symbols toggle keys to show whether their page is the one now shown. */
void Ov001_SetKeyboardPage(s8 page);
#pragma scheduling off
#pragma opt_common_subs off
void Ov001_SetKeyboardKeySelected(s32 arg0,s32 arg1);
#pragma scheduling reset
#pragma opt_common_subs reset
/* Refreshes the on-screen keyboard's selection cursor: loads the obj layout that
 * matches the selected key's kind, sets its palette and moves it onto that key's
 * position from the per-key position table. */
void Ov001_UpdateKeyboardCursor(void);

/* Moves the ov001 menu cursor by `direction` (0..3) using the per-state
 * transition table, then repairs the remembered selection for the special action
 * entries and refreshes the cursor. */
void Ov001_MoveMenuSelection(s32 direction);

/* Last row of the keyboard close animation: slides the bottom action row 12
 * pixels to the right each frame until it has left the screen, then hands the
 * slide task to the row above it. */
void Ov001_KeyboardCloseStep5(void *task);

/* Slide the third letter row out, then switch the close task to the row above it. */
void Ov001_KeyboardCloseStep4(void *task);

/* Keyboard close animation, third step (the rows close from the top down): while
 * the third key row is still on screen leave it; once it has slid off the right
 * edge the animation moves on to the second row's step. */
void Ov001_KeyboardCloseStep3(void *arg0);

#pragma opt_strength_reduction off
/* Slide the first letter row out, then switch the close task to the number row. */
void Ov001_KeyboardCloseStep2(void *task);
#pragma opt_strength_reduction reset
/* Keyboard close animation, first step: while the first key row is still on
 * screen leave it where it is; once it has slid off the right edge
 * (x >= KBD_ROW_HIDDEN_X) the animation is finished. */
void Ov001_KeyboardCloseStep1(void *arg0);

void Ov001_KeyboardCloseDone(int arg0);

