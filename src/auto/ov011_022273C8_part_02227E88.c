/* Split from ov011_022273C8.c; original range 0x02227E88–0x02227F08. */
#include "common.h"
#include "intro_menu.h"

#pragma opt_instruction_scheduling off
void func_ov011_022273c8(void *arg0);
#pragma opt_instruction_scheduling reset
/* Once the intro menu has been shown for more than 0x2A80 frames, switch its
 * menu sprite to animation label 1 (its idle animation). */
void IntroMenu_StartIdleAnimation(IntroMenu011 *menu) {
    M2C_UNK GotoSpriteAnimationLabel(void *, M2C_UNK);
    if ((u32) menu->timer <= 0x2A80U) {
        return;
    }
    GotoSpriteAnimationLabel(menu, 1);
}

/* Create one intro-menu entry sprite (a MenuEntry011) owned by `owner` and install
 * its vtable at offset 0. */
void SpawnIntroMenuEntry(M2C_UNK owner) {
    extern M2C_UNK gIntroMenuEntryVTable;
    extern M2C_UNK gIntroMenuEntryClass;
    M2C_UNK **entry;

    entry = CreateSpriteFromClass(&gIntroMenuEntryClass, owner);
    if (entry != NULL) {
        *entry = &gIntroMenuEntryVTable;
    }
}

/* Create the intro-menu object (gIntroMenuClass) owned by `owner` and initialise
 * its menu script; nothing happens if the sprite cannot be created. */
void CreateIntroMenu(M2C_UNK owner) {
    IntroMenu011 *InitIntroMenu(IntroMenu011 *);
    extern M2C_UNK gIntroMenuClass;
    IntroMenu011 *menu;

    menu = CreateSpriteObject(&gIntroMenuClass, owner);
    if (menu == 0) {
        return;
    }
    InitIntroMenu(menu);
}

/* Non-deleting destructor of an ov011 intro-menu entry sprite (slot 0 of
 * gIntroMenuEntryVTable, installed by SpawnIntroMenuEntry): it owns nothing to release. */
void IntroMenuEntry_Destroy(void) {

}

/* Deleting destructor of an ov011 intro-menu entry sprite (slot 1 of
 * gIntroMenuEntryVTable, installed by SpawnIntroMenuEntry): the entry owns
 * nothing, so just free it and hand the pointer back. */
s32 IntroMenuEntry_DestroyAndFree(s32 entry) {
    M2C_UNK MemFree();
    MemFree();
    return entry;
}

