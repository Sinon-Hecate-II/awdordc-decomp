/* Split from ov001_0217332C.c; original range 0x02173924–0x0217408C. */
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
void Ov001_UpdateKeyboardCursor(void) {
    s32 *Ov001_GetSpriteObjEntry(s32, s32);
    M2C_UNK Ov001_MoveSpriteLayout(s32, M2C_UNK, u16, u16);
    M2C_UNK Ov001_SetSpritePalette(s32, M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_LoadSpriteObjLayout(M2C_UNK, M2C_UNK, s32);
    extern void *gOv001MenuState;
    extern u16 gKeyboardKeyCursorPosX[];
    extern u16 gKeyboardKeyCursorPosY[];
    M2C_UNK layout;
    s32 keyIndex;

    switch (M2C_FIELD(gOv001MenuState, s8 *, 0x121) - 0x2F) {
    case 0:
        layout = 0x42;
        break;
    case 1:
        layout = 0x41;
        break;
    case 2:
        layout = 0x43;
        break;
    case 3:
        layout = 0x41;
        break;
    case 4:
    case 5:
        layout = 0x45;
        break;
    default:
        layout = 0x40;
        break;
    }
    Ov001_LoadSpriteObjLayout(0, layout, Ov001_GetSpriteObjEntry(M2C_FIELD(gOv001MenuState, s32 *, 0x114), 0));
    Ov001_SetSpritePalette(M2C_FIELD(gOv001MenuState, s32 *, 0x114), -1, 2);
    keyIndex = M2C_FIELD(gOv001MenuState, s8 *, 0x121) * 2;
    Ov001_MoveSpriteLayout(M2C_FIELD(gOv001MenuState, s32 *, 0x114), -1, gKeyboardKeyCursorPosX[keyIndex], gKeyboardKeyCursorPosY[keyIndex]);
}

/* Moves the ov001 menu cursor by `direction` (0..3) using the per-state
 * transition table, then repairs the remembered selection for the special action
 * entries and refreshes the cursor. */
void Ov001_MoveMenuSelection(s32 direction) {
extern s8 gOv001MenuTransitions[];
void Ov001_PlaySound(s32);
s32 fromState = M2C_FIELD(gOv001MenuState,s8 *,0x121);
void *state; s32 toState;
M2C_FIELD(gOv001MenuState,s8 *,0x121)=*(gOv001MenuTransitions+fromState*4+direction);
state=gOv001MenuState;toState=M2C_FIELD(state,s8 *,0x121);
if(toState==46 && direction==3) M2C_FIELD(state,s8 *,0x120)=fromState;
else if(toState==51 && (direction==1 || direction==3)) M2C_FIELD(state,s8 *,0x120)=fromState;
else if(toState==52 && (direction==1 || direction==3)) {if(fromState!=46) M2C_FIELD(state,s8 *,0x120)=fromState;}
else if(toState==-1) {if(M2C_FIELD(state,s8 *,0x120)==35 || M2C_FIELD(state,s8 *,0x120)==50) M2C_FIELD(state,s8 *,0x121)=35;else M2C_FIELD(state,s8 *,0x121)=34;}
else if(toState==-2) {switch(M2C_FIELD(state,s8 *,0x120)) {case 0:case 49:M2C_FIELD(state,s8 *,0x121)=49;break;case 1:case 36:M2C_FIELD(state,s8 *,0x121)=36;break;case 3:case 38:M2C_FIELD(state,s8 *,0x121)=38;break;case 4:case 39:M2C_FIELD(state,s8 *,0x121)=39;break;case 5:case 40:M2C_FIELD(state,s8 *,0x121)=40;break;default:M2C_FIELD(state,s8 *,0x121)=37;break;}}
else if(toState==-3) {switch(M2C_FIELD(state,s8 *,0x120)) {case 6:case 41:M2C_FIELD(state,s8 *,0x121)=41;break;case 7:case 42:M2C_FIELD(state,s8 *,0x121)=42;break;case 9:case 44:M2C_FIELD(state,s8 *,0x121)=44;break;case 10:case 45:M2C_FIELD(state,s8 *,0x121)=45;break;case 11:case 34:case 35:case 50:M2C_FIELD(state,s8 *,0x121)=46;break;default:M2C_FIELD(state,s8 *,0x121)=43;break;}}
else if(toState==-4) {switch(M2C_FIELD(state,s8 *,0x120)) {case 0:case 49:M2C_FIELD(state,s8 *,0x121)=0;break;case 1:case 36:M2C_FIELD(state,s8 *,0x121)=1;break;case 3:case 38:M2C_FIELD(state,s8 *,0x121)=3;break;case 4:case 39:M2C_FIELD(state,s8 *,0x121)=4;break;case 5:case 40:M2C_FIELD(state,s8 *,0x121)=5;break;default:M2C_FIELD(state,s8 *,0x121)=2;break;}}
else if(toState==-5) {switch(M2C_FIELD(state,s8 *,0x120)) {case 6:case 41:M2C_FIELD(state,s8 *,0x121)=6;break;case 7:case 42:M2C_FIELD(state,s8 *,0x121)=7;break;case 9:case 44:M2C_FIELD(state,s8 *,0x121)=9;break;case 10:case 45:M2C_FIELD(state,s8 *,0x121)=10;break;case 11:case 34:M2C_FIELD(state,s8 *,0x121)=11;break;case 35:case 50:M2C_FIELD(state,s8 *,0x121)=50;break;default:M2C_FIELD(state,s8 *,0x121)=8;break;}}
Ov001_UpdateKeyboardCursor();Ov001_PlaySound(8);}

/* Last row of the keyboard close animation: slides the bottom action row 12
 * pixels to the right each frame until it has left the screen, then hands the
 * slide task to the row above it. */
void Ov001_KeyboardCloseStep5(void *task) {
    Position pos;
    s32 bits;

    bits = *Ov001_GetSpriteObjEntry((s32)((Ov001KeyboardState *)gOv001MenuState)->actionKeys[0], 0);
    pos.x = (u8)bits + 0xC;
    pos.y = (u32)(bits & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, KBD_ROW_ACTION, pos.x, pos.y);
    if (*(volatile s32 *)&pos.x < KBD_ROW_HIDDEN_X) {
        return;
    }
    Ov001_SetSlideStep(task, &Ov001_KeyboardCloseStep4);
}

/* Slide the third letter row out, then switch the close task to the row above it. */
void Ov001_KeyboardCloseStep4(void *task) {
    Position pos;
    Ov001KeyboardState *keyboard = gOv001MenuState;
    u32 spritePosition = *(u32 *)keyboard->charKeys[KBD_THIRD_LETTER_ROW_KEY];
    u8 page = keyboard->page;

    pos.y = (spritePosition & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    pos.x = (u8)spritePosition + KBD_ROW_CLOSE_STEP_PIXELS;
    Ov001_LayoutKeyboardRow(page, KBD_ROW_THIRD_LETTERS, pos.x, pos.y);
    if (*(volatile s32 *)&pos.x < KBD_ROW_HIDDEN_X) {
        return;
    }
    Ov001_SetSlideStep(task, Ov001_KeyboardCloseStep3);
}

/* Keyboard close animation, third step (the rows close from the top down): while
 * the third key row is still on screen leave it; once it has slid off the right
 * edge the animation moves on to the second row's step. */
void Ov001_KeyboardCloseStep3(void *arg0) {
Position pos;
Ov001KeyboardState *state=(Ov001KeyboardState *)gOv001MenuState;
u32 sprite=*(u32 *)state->charKeys[24];
u8 page=state->page;
pos.y=(sprite&0x01ff0000U)>>16;pos.x=(u8)sprite+12;
Ov001_LayoutKeyboardRow(page,2,pos.x,pos.y);
if(*(volatile s32 *)&pos.x<KBD_ROW_HIDDEN_X)return;
Ov001_SetSlideStep(arg0,Ov001_KeyboardCloseStep2);
}

#pragma opt_strength_reduction off
/* Slide the first letter row out, then switch the close task to the number row. */
void Ov001_KeyboardCloseStep2(void *task) {
    Position pos;
    Ov001KeyboardState *keyboard = gOv001MenuState;
    u32 spritePosition = *(u32 *)keyboard->charKeys[KBD_FIRST_LETTER_KEY];
    u8 page = keyboard->page;

    pos.y = (spritePosition & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    pos.x = (u8)spritePosition + KBD_ROW_CLOSE_STEP_PIXELS;
    Ov001_LayoutKeyboardRow(page, KBD_ROW_FIRST_LETTERS, pos.x, pos.y);
    if (*(volatile s32 *)&pos.x < KBD_ROW_HIDDEN_X) {
        return;
    }
    Ov001_SetSlideStep(task, Ov001_KeyboardCloseStep1);
}
#pragma opt_strength_reduction reset
/* Keyboard close animation, first step: while the first key row is still on
 * screen leave it where it is; once it has slid off the right edge
 * (x >= KBD_ROW_HIDDEN_X) the animation is finished. */
void Ov001_KeyboardCloseStep1(void *arg0) {
    void Ov001_SetSlideStep(void *, void *);
    void Ov001_LayoutKeyboardRow(u8, s32, s32, u32);
    Position pos;
    Ov001KeyboardState *state = (Ov001KeyboardState *)gOv001MenuState;
    u32 sprite = *(u32 *)state->charKeys[0];
    u8 page = state->page;
    pos.y = (sprite & 0x01ff0000U) >> 16;
    pos.x = (u8)sprite + 12;
    Ov001_LayoutKeyboardRow(page, 0, pos.x, pos.y);
    if (*(volatile s32 *)&pos.x < KBD_ROW_HIDDEN_X) return;
    Ov001_SetSlideStep(arg0, &Ov001_KeyboardCloseDone);
}

void Ov001_KeyboardCloseDone(int arg0);

