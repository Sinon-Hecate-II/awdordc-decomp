/* Split from ov001_02174F68.c; original range 0x02175290–0x02175600. */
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
void Ov001_PositionKeypadStep(s32 arg0, u16 arg1);
#pragma pop
void Ov001_SetKeypadKeySelected(s32 arg0, s32 arg1);

/* Refreshes the keypad's selection cursor: loads the obj layout that matches the
 * selected key's kind (the clear and confirm keys use the larger one), sets the
 * cursor's palette and moves it onto that key's position from the per-key table. */
void Ov001_UpdateKeypadCursor(void) {
    s32 Ov001_GetSpriteObjEntry(s32, M2C_UNK);
    M2C_UNK Ov001_MoveSpriteLayout(s32, M2C_UNK, u16, u16);
    M2C_UNK Ov001_SetSpritePalette(s32, M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_LoadSpriteObjLayout(M2C_UNK, M2C_UNK, s32);
    extern u16 gKeypadKeyCursorPosX[];
    extern u16 gKeypadKeyCursorPosY[];
    extern void *gOv001Keypad;
    M2C_UNK layout;
    s32 keyIndex;
    if (M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) <= KEYPAD_NEXT) layout = 0x44;
    else layout = 0x45;
    Ov001_LoadSpriteObjLayout(0, layout, Ov001_GetSpriteObjEntry(M2C_FIELD(gOv001Keypad, s32 *, KEYPAD_CURSOR_SPRITE), 0));
    Ov001_SetSpritePalette(M2C_FIELD(gOv001Keypad, s32 *, KEYPAD_CURSOR_SPRITE), -1, 2);
    keyIndex = M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) * 2;
    Ov001_MoveSpriteLayout(M2C_FIELD(gOv001Keypad, s32 *, KEYPAD_CURSOR_SPRITE), -1, gKeypadKeyCursorPosX[keyIndex], gKeypadKeyCursorPosY[keyIndex]);
}

/* Move the keypad selection one step in `direction` (one of OV001_DIR_*).
 * gKeypadNeighborTable maps [currentKey][direction] to the key to select; its
 * KEYPAD_NAV_WRAP_* markers mean the d-pad left the grid vertically and the
 * column remembered in KEYPAD_NAV_KEY picks the key to land on.  Entering the
 * confirm key from above or below remembers that column. */
void Ov001KeypadMoveSelection(s32 direction) {
    void Ov001_UpdateKeypadCursor(void);
    void Ov001_PlaySound(s32);
    extern s8 gKeypadNeighborTable[][4];
    extern void *gOv001Keypad;
    s8 previousKey;
    s8 newKey;
    previousKey = M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY);
    M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) = gKeypadNeighborTable[previousKey][direction];
    newKey = M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY);
    if (newKey == KEYPAD_CONFIRM && (direction == OV001_DIR_UP || direction == OV001_DIR_DOWN)) {
        M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_NAV_KEY) = previousKey;
    } else if (newKey == KEYPAD_NAV_WRAP_UP) {
        if (M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_NAV_KEY) == 1 || M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_NAV_KEY) == KEYPAD_DELETE)
            M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) = KEYPAD_DELETE;
        else M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) = KEYPAD_NEXT;
    } else if (newKey == KEYPAD_NAV_WRAP_DOWN) {
        if (M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_NAV_KEY) == 1 || M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_NAV_KEY) == KEYPAD_DELETE)
            M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) = 1;
        else M2C_FIELD(gOv001Keypad, s8 *, KEYPAD_LAST_KEY) = 2;
    }
    Ov001_UpdateKeypadCursor();
    Ov001_PlaySound(8); /* cursor-move blip */
}

#pragma scheduling off
/* First row of the keypad close animation: slide the bottom action row (clear and
 * confirm) 12 pixels to the right each frame until it has left the screen, then
 * hand the slide task to the number row above it. */
void Ov001_KeypadCloseStep5(M2C_UNK task) {
    #pragma scheduling off
    M2C_UNK Ov001_SetSlideStep(M2C_UNK, void (*)(M2C_UNK));
    void Ov001_KeypadCloseStep4(M2C_UNK);
    extern void *gOv001Keypad;
    Position pos;
    s32 packed;

    packed = *(s32 *)Ov001_GetSpriteObjEntry(M2C_FIELD(gOv001Keypad, s32 *, KEYPAD_ACTION_SPRITES), 0);
    pos.y = (u32)(packed & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    pos.x = (u8)packed + 12;
    ((void(*)(s32,s32,u32))Ov001_PositionKeypadStep)(4, pos.x, pos.y);
    if (*(volatile s32 *)&pos.x < KPAD_ROW_HIDDEN_X) return;
    Ov001_SetSlideStep(task, Ov001_KeypadCloseStep4);
}
#pragma scheduling reset
/* Keypad close step for the "0" number row: keep sliding the key 12 pixels to
 * the right each frame; once it has left the screen, hand the slide task to the
 * "1 2 3" row above it. */
void Ov001_KeypadCloseStep4(M2C_UNK task) {
    M2C_UNK Ov001_SetSlideStep(M2C_UNK, void (*)(M2C_UNK));
    void Ov001_KeypadCloseStep3(M2C_UNK);
    extern void *gOv001Keypad;
    s32 packed = *M2C_FIELD(gOv001Keypad, s32 **, KEYPAD_KEY_SPRITE(9));
    Position pos;
    pos.y = (u32)(packed & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    pos.x = (u8)packed + KPAD_SLIDE_STEP_X;
    ((void(*)(s32))Ov001_PositionKeypadStep)(3);
    if (*(volatile s32 *)&pos.x < KPAD_ROW_HIDDEN_X) return;
    Ov001_SetSlideStep(task, Ov001_KeypadCloseStep3);
}

/* Keypad close step for the "1 2 3" number row: keep sliding the row 12
 * pixels to the right each frame; once its first key has left the screen, hand
 * the slide task to the "4 5 6" row above it. */
void Ov001_KeypadCloseStep3(M2C_UNK task) {
    M2C_UNK Ov001_SetSlideStep(M2C_UNK, void (*)(M2C_UNK));
    void Ov001_KeypadCloseStep2(M2C_UNK);
    extern void *gOv001Keypad;
    s32 packed = *M2C_FIELD(gOv001Keypad, s32 **, KEYPAD_KEY_SPRITE(6));
    Position pos;
    pos.y = (u32)(packed & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    pos.x = (u8)packed + KPAD_SLIDE_STEP_X;
    ((void(*)(s32))Ov001_PositionKeypadStep)(2);
    if (*(volatile s32 *)&pos.x < KPAD_ROW_HIDDEN_X) return;
    Ov001_SetSlideStep(task, Ov001_KeypadCloseStep2);
}

/* Keypad close step for the "4 5 6" number row: keep sliding the row 12 pixels right
 * each frame; once its first key has left the screen, hand the slide task to the
 * "7 8 9" row above it. */
void Ov001_KeypadCloseStep2(M2C_UNK task) {
    M2C_UNK Ov001_SetSlideStep(M2C_UNK, void (*)(M2C_UNK));
    void Ov001_KeypadCloseStep1(M2C_UNK);
    extern void *gOv001Keypad;
    s32 packed = *M2C_FIELD(gOv001Keypad, s32 **, KEYPAD_KEY_SPRITE(3));
    Position pos;
    pos.y = (u32)(packed & OV001_SPRITE_POS_Y_MASK) >> OV001_SPRITE_POS_Y_SHIFT;
    pos.x = (u8)packed + KPAD_SLIDE_STEP_X;
    ((void(*)(s32))Ov001_PositionKeypadStep)(1);
    if (*(volatile s32 *)&pos.x < KPAD_ROW_HIDDEN_X) return;
    Ov001_SetSlideStep(task, Ov001_KeypadCloseStep1);
}

/* Last step of the keypad close animation: slide the top number-key row (7 8 9)
 * 12 pixels to the right each frame until it has left the screen, then finish
 * the close. */
void Ov001_KeypadCloseStep1(M2C_UNK task) {
M2C_UNK Ov001_SetSlideStep(M2C_UNK,void(*)(M2C_UNK));void Ov001_KeypadCloseDone(M2C_UNK);extern void *gOv001Keypad;
s32 packed=*M2C_FIELD(gOv001Keypad,s32 **,KEYPAD_KEY_SPRITES);
Position pos;
pos.y=(u32)(packed&OV001_SPRITE_POS_Y_MASK)>>OV001_SPRITE_POS_Y_SHIFT;pos.x=(u8)packed+12;
((void(*)(s32))Ov001_PositionKeypadStep)(0);
if(*(volatile s32*)&pos.x<KPAD_ROW_HIDDEN_X)return;Ov001_SetSlideStep(task,Ov001_KeypadCloseDone);
}

