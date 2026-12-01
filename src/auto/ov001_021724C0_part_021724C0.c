/* Split from ov001_021724C0.c; original range 0x021724C0–0x02172824. */
#include "common.h"
#include "ov001_wh.h"

#pragma cplusplus on
class KeyboardLabelRect {
public:
    u16 x, y, w, h;

    KeyboardLabelRect() {
        w = 0;
        h = 0;
        x = 0;
        y = 0;
    }
};
#pragma cplusplus off
void Ov001_HandleKeyboardKeyPress(void);
typedef struct SpritePosition { s32 x, y; } SpritePosition;
static inline void GetSpritePosition(const u32 *sprite, SpritePosition *pos) {
    u32 value = *sprite;
    pos->y = (value & 0x1ff0000) >> 16;
    pos->x = value & 255;
}

#pragma cplusplus on
extern "C" void Ov001_OpenKeyboard(void)
{
    extern const u8 data_ov001_0218f324[], data_ov001_0218f31c[];
    extern const u16 *data_ov001_02190104[];
    extern void *gOv001MenuState;
    void *Ov001_Alloc(s32, s32);
    void *Ov001_CreateSpriteFromLayout(s32, s32);
    void *Ov001_CreateSprite(s32, s32, s32);
    void Ov001_SetSpriteEntryFlags(void *, s32, s32, s32);
    void Ov001_SetSpritePalette(void *, s32, s32);
    void *CreatePooledTextPanel(s32, s32, s32, s32, s32 *, s32);
    void DrawPanelText(void *, s32, s32, s32, s32, s32, s32, u16 *);
    void *Ov001_AllocSpriteBlock(s32, s32, s32);
    s32 Ov001_AddTask(s32, void (*)(s32), s32, s32);
    void Ov001_KeyboardSlideStep1(s32);
    void Ov001_LayoutKeyboardRow(s32, s32, s32);
    void *sprite;
    s32 i;
    const u8 *auxIds;
    const u8 *actionIds;
    s32 action, label, col, row, page;
    struct {
        s32 firstLabel;
        u16 text[2];
        s32 layout;
        KeyboardLabelRect rect;
    } work;

    work.rect.w = 17;
    work.rect.h = 18;

    gOv001MenuState = Ov001_Alloc(0x128, 4);
    ((Ov001KeyboardState *)gOv001MenuState)->key = 0xFF;
    ((Ov001KeyboardState *)gOv001MenuState)->selectedKey = 0;
    ((Ov001KeyboardState *)gOv001MenuState)->canDelete = 1;
    ((Ov001KeyboardState *)gOv001MenuState)->canAdd = 1;

    for (i = 0; i < 47; ++i) {
        ((Ov001KeyboardState *)gOv001MenuState)->charKeys[i] = Ov001_CreateSpriteFromLayout(0, 0x34);
        sprite = ((Ov001KeyboardState *)gOv001MenuState)->charKeys[i];
        *(u32 *)sprite = (*(u32 *)sprite & 0xC1FFFCFF) | 0x200;
        sprite = ((Ov001KeyboardState *)gOv001MenuState)->charKeys[i];
        M2C_FIELD(sprite, u16 *, 4) = (M2C_FIELD(sprite, u16 *, 4) & ~0xC00) | 0xC00;
    }
    auxIds = data_ov001_0218f324;
    for (i = 0; i < 4; ++i) {
        ((Ov001KeyboardState *)gOv001MenuState)->auxKeys[i] = Ov001_CreateSpriteFromLayout(0, *auxIds++);
        sprite = ((Ov001KeyboardState *)gOv001MenuState)->auxKeys[i];
        *(u32 *)sprite = (*(u32 *)sprite & 0xC1FFFCFF) | 0x200;
        sprite = ((Ov001KeyboardState *)gOv001MenuState)->auxKeys[i];
        M2C_FIELD(sprite, u16 *, 4) = (M2C_FIELD(sprite, u16 *, 4) & ~0xC00) | 0xC00;
    }
    for (action = 0, actionIds = data_ov001_0218f31c; action < 2; ++action, ++actionIds) {
        ((Ov001KeyboardState *)gOv001MenuState)->actionKeys[action] = Ov001_CreateSprite(0, *actionIds, 1);
        Ov001_SetSpriteEntryFlags(((Ov001KeyboardState *)gOv001MenuState)->actionKeys[action], -1, 0x200, 0);
        Ov001_SetSpritePalette(((Ov001KeyboardState *)gOv001MenuState)->actionKeys[action], -1, 3);
    }

    work.text[1] = 0;
    for (page = 0; page < 3; ++page) {
        for (row = 0, work.firstLabel = 0; row < 4; ++row) {
            ((Ov001KeyboardState *)gOv001MenuState)->rowPanels[page][row] = CreatePooledTextPanel(0, 28, 2, 0, &work.layout, 0);
            work.rect.x = 0;
            label = work.firstLabel;
            col = 0;
            do {
                work.text[0] = data_ov001_02190104[page][label];
                DrawPanelText(((Ov001KeyboardState *)gOv001MenuState)->rowPanels[page][row], work.rect.x, work.rect.y, work.rect.w, work.rect.h, 2, 0x480, work.text);
                ++col;
                work.rect.x += 18;
                ++label;
            } while (col < 12);
            if (page == 0) {
                ((Ov001KeyboardState *)gOv001MenuState)->textSprites[row] = Ov001_AllocSpriteBlock(0, work.layout, 1);
            }
            work.firstLabel += 12;
        }
    }
    ((Ov001KeyboardState *)gOv001MenuState)->cursor = Ov001_CreateSprite(0, 0x40, 1);
    Ov001_SetSpriteEntryFlags(((Ov001KeyboardState *)gOv001MenuState)->cursor, -1, 0x200, 0);
    Ov001_SetSpritePalette(((Ov001KeyboardState *)gOv001MenuState)->cursor, -1, 2);
    ((Ov001KeyboardState *)gOv001MenuState)->slideTask = Ov001_AddTask(0, Ov001_KeyboardSlideStep1, 0, 0x78);
    Ov001_LayoutKeyboardRow(((Ov001KeyboardState *)gOv001MenuState)->page, 0, KBD_ROW_HIDDEN_X);
}
#pragma cplusplus off
/* Begin closing the ov001 on-screen keyboard: destroy the cursor sprite that marks
 * the selected key and hand the still-running slide-in task over to the closing step. */
void Ov001_StartKeyboardClose(void);

/* Return the character/action produced by the last key press, 0xFF when none. */
u8 Ov001_GetKeyboardKey(void);

/* Enable or disable the ov001 on-screen keyboard's delete key: it is disabled while
 * the entered text is empty. */
void Ov001_SetKeyboardCanDelete(s8 enabled);

/* Enable or disable the ov001 on-screen keyboard's character keys: they are
 * disabled while the entered text is full. */
void Ov001_SetKeyboardCanAdd(s8 enabled);

/* True while the ov001 on-screen keyboard is up (gOv001MenuState holds its state). */
s32 Ov001_IsMenuActive(void);

#pragma opt_common_subs off
void Ov001_KeyboardSlideStep1(s32 task);
#pragma optimization_level 2
/* Slide-in step for the second keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the third row just off the
 * right edge and queue that row's step. */
void Ov001_KeyboardSlideStep2(s32 task);
#pragma optimization_level 3
/* Slide-in step for the third keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the fourth row just off the
 * right edge and queue that row's step. */
void Ov001_KeyboardSlideStep3(s32 task);
#pragma peephole off
/* Slide-in step for the fourth keyboard row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, park the bottom action row just
 * off the right edge and queue that row's step. */
void Ov001_KeyboardSlideStep4(s32 task);
#pragma peephole reset
/* Slide-in step for the bottom action row: while its leftmost key is still to
 * the right of where the row comes to rest, move the whole row along with it;
 * once it has arrived, snap the row into place, update the cursor and finish
 * the slide-in. */
void Ov001_KeyboardSlideStep5(s32 task);

/* The keyboard's slide-in has finished: catch up with the touch state as it
 * stands (keys moved under a finger still down during the slide) by running the
 * keyboard's touch handlers once — press, hold, release — and then hand over to
 * the keyboard's regular key input. */
void Ov001_KeyboardSlideDone(void);

/* Handles the stylus being pressed on the on-screen keyboard: records the key under the press,
 * buzzing instead when the text is full and the key cannot be added, or the delete key when
 * nothing can be deleted. */
void Ov001_HandleKeyboardKeyPress(void);

#pragma opt_strength_reduction off
void func_ov001_02172d8c(void);
#pragma opt_strength_reduction reset
/* Switch the on-screen keyboard between its lowercase and uppercase pages:
 * uppercase drops back to lowercase, and either other page becomes uppercase. */
void Ov001_ToggleKeyboardCase(void);

/* Switch the on-screen keyboard between its symbol page and its lowercase page,
 * away from whichever of the two is showing, and play the key sound. */
void Ov001_ToggleKeyboardSymbols(void);

/* Handles the stylus being released over the on-screen keyboard: selects the key
 * under the release, and while the delete key is held repeats the deletion after
 * a delay until the text can no longer be deleted. */
void Ov001_HandleKeyboardKeyRelease(void);

/* Moves the keyboard's touch highlight to `key`: clears the selected flag on the
 * key that had it, sets it on the new one and remembers it. */
void Ov001_SetSelectedKeyboardKey(s32 key);


