/* Split from ov001_0217332C.c; original range 0x0217332C–0x0217355C. */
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
void Ov001_KeyboardInput(void) {
s32 KeyHeld(s32);s32 KeyPressed(s32);s32 KeyReleased(s32);
void Ov001_MoveMenuSelection(s32);void Ov001_SetKeyboardPage(s8);
void Ov001_ToggleKeyboardCase(void);void Ov001_ToggleKeyboardSymbols(void);void Ov001_PlaySound(s32);
extern u8 *gKeyboardCharTables[];
extern u8 gKeyboardSpecialChars[],gKeyboardActionChars[];
s32 selected;Ov001KeyboardState *p;
if(KeyHeld(KEY_LEFT))Ov001_MoveMenuSelection(0);
if(KeyHeld(KEY_UP))Ov001_MoveMenuSelection(1);
if(KeyHeld(KEY_RIGHT))Ov001_MoveMenuSelection(2);
if(KeyHeld(KEY_DOWN))Ov001_MoveMenuSelection(3);
if(KeyPressed(KEY_A)){
p=(Ov001KeyboardState *)gOv001MenuState;
selected=p->selectedKey;
if(selected<47){
if(!p->canAdd){Ov001_PlaySound(9);return;}
p->key=gKeyboardCharTables[p->page][selected];
if(((Ov001KeyboardState *)gOv001MenuState)->page==1)Ov001_SetKeyboardPage(0);
return;
}
if(selected-47<4){
switch(selected-47){
case 0:Ov001_ToggleKeyboardCase();return;
case 1:Ov001_ToggleKeyboardSymbols();return;
case 2:if(!p->canAdd){Ov001_PlaySound(9);return;}break;
case 3:if(!p->canDelete){Ov001_PlaySound(9);return;}break;
}
if(p->page==1)Ov001_SetKeyboardPage(0);
((Ov001KeyboardState *)gOv001MenuState)->key=gKeyboardSpecialChars[selected-47];
return;
}
p->key=gKeyboardActionChars[selected-51];
}
if(KeyHeld(KEY_B)){
p=(Ov001KeyboardState *)gOv001MenuState;
if(!p->canDelete){
if(p->deleteBuzzed)return;
Ov001_PlaySound(9);
((Ov001KeyboardState *)gOv001MenuState)->deleteBuzzed=1;
return;
}
p->key=KBD_KEY_DELETE;
}else if(KeyReleased(KEY_B))((Ov001KeyboardState *)gOv001MenuState)->deleteBuzzed=0;
if(KeyPressed(KEY_X))Ov001_ToggleKeyboardCase();
if(KeyPressed(KEY_Y))Ov001_ToggleKeyboardSymbols();
}

#pragma scheduling off
#pragma optimization_level 3
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Ov001_LayoutKeyboardRow(u8 arg0,s32 arg1,s32 arg2,u32 arg3);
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

