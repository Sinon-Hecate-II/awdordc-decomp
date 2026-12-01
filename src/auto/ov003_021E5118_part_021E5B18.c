/* Split from ov003_021E5118.c; original range 0x021E5B18–0x021E5E24. */
#include "common.h"
#include "ov003_scene.h"
static inline void CallSlot20(void *p) { M2C_FIELD(M2C_FIELD(p,void **,0),void (**)(void *),32)(p); }

void func_ov003_021e5118(void *arg0);

void Ov003_DrawUnitCategoryGrid(void *,s16,s16);
void func_ov003_021e583c(void *a);

#pragma cplusplus on
/* Confirm input handler of the ov003 map-info scene: update its option sprite
 * every frame and, while the option is enabled (or a B press arrives), play the
 * confirm sound, step the sprite's press animation and invoke the scene's
 * virtual confirm method. */
extern "C" void Ov003_MapInfoConfirmInput(void *arg0) {
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK MenuSpriteUpdate(void *);
    extern u16 *gKeyState;
    extern void *gTouchState;
    struct MapInfoScene {
        virtual void Slot00();
        virtual void Slot04();
        virtual void Slot08();
        virtual void Slot0C();
        virtual void Slot10();
        virtual void Slot14();
        virtual void Slot18();
        virtual void Slot1C();
        virtual void Slot20();
    };
    register u8 touchActive;
    s32 check;
    u16 keys;
    unsigned int optionEnabled;
    void *sprite;
    void *sprite2;
    void *owner;
    void *optionSprite;

    touchActive = M2C_FIELD(gTouchState, u8 *, TOUCH_ACTIVE);
    keys = *gKeyState;
    MenuSpriteUpdate(*M2C_FIELD(arg0, void ***, 0x48));
    optionEnabled = 1;
    optionSprite = *M2C_FIELD(arg0, void ***, 0x48);
    owner = M2C_FIELD(optionSprite, void **, 0x64);
    check = M2C_FIELD(owner, s8 *, 0xB);
    if ((check != 1) && ((check = (u32) ((u32) (M2C_FIELD(optionSprite, u8 *, MENU_SPRITE_BASE) << 0x1B) >> 0x1F), (!check)) || (check = M2C_FIELD(owner, s8 *, 0xC), (check != 1)))) {
        optionEnabled = 0;
    }
    if (optionEnabled & 0xFF) {
        PlaySoundEffect(0x1000F);
        sprite = *M2C_FIELD(arg0, void ***, 0x48);
        if (M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) >= 0) {
            M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~0x03FC0000) | ((u32) ((u16) (((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
            M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) = 0xC;
        }
        ((MapInfoScene *)arg0)->Slot20();
    }
    if (touchActive != 0) {
        return;
    }
    if (!(keys & KEY_B)) {
        return;
    }
    PlaySoundEffect(0x1000F);
    sprite2 = *M2C_FIELD(arg0, void ***, 0x48);
    if ((s32) M2C_FIELD(sprite2, s8 *, MENU_SPRITE_TIMER) >= 0) {
        M2C_FIELD(sprite2, s32 *, (unsigned)MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite2, s32 *, MENU_SPRITE_FRAME) & ~0x03FC0000) | ((u32) ((u16) (((u32) (M2C_FIELD(sprite2, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
        M2C_FIELD(sprite2, s8 *, MENU_SPRITE_TIMER) = 0xC;
    }
    ((MapInfoScene *)arg0)->Slot20();
}
#pragma cplusplus off
/* Close the map-info scene: return the scene state to the map-select phase (2),
 * clear the scene's sub-state and let its paused sprite animation run again. */
void Ov003_CloseMapInfoScene(Ov003Object *scene) {
    M2C_UNK SetOv003SceneState(M2C_UNK);
    SetOv003SceneState(2);
    scene->field38 = 0;
    Sprite_ResumeAnimation(scene);
}

// Class-method thunk: resume the map-info scene's paused sprite animation.
void Ov003_MapInfoScene_ResumeAnimationEntry(void *scene) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    Sprite_ResumeAnimation(scene);
}

/* Draws the eight unit-category icons of the ov003 map-info screen in a
 * three-column grid and prints, in front of each icon, how many units of that
 * category are on the current map (summed over all player bands). */
void Ov003_DrawUnitCategoryGrid(void *arg0, s16 arg1, s16 arg2) {
    void AddSprite(u16, u8, u16, void *, s32);
    s32 Divide(s32, s32);
    s32 Modulo(s32, s32);
    void SetTextSpriteValue(void *, s16);
    void DrawTextSprite(void *);
    s32 GetUnitCategoryCount(void *, s32, s32);
    s32 GetPropertyGridCountIndex(u8);
    extern u8 gSpriteDesc16x32[];
    extern u16 **gCur3DSpriteEngine, **g3DSpriteEngineSub;
    s32 xMask, tileMask, allPlayers, baseY, baseX;
    s16 x, y, count;
    void *ptr;
    s32 i, palette, tile;
    u16 **savedEngine;

    baseX = arg1;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x3A) = -arg1;
    i = 0;
    tile = 0x210;
    baseY = arg2;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    allPlayers = -1;
    xMask = 0x1FF;
    tileMask = 0x3FF;
    do {
        x = Modulo(i, 3) * 22 + baseX;
        y = Divide(i, 3) * 28 + baseY;
        ptr = M2C_FIELD(arg0, u8 **, OV003_UNIT_COUNT_GRID);
        count = GetUnitCategoryCount((u8 *)ptr + 4, GetPropertyGridCountIndex(i), allPlayers);
        if (count) {
            savedEngine = gCur3DSpriteEngine;
            gCur3DSpriteEngine = g3DSpriteEngineSub;
            SetTextSpriteValue(M2C_FIELD(arg0, void **, OV003_UNIT_COUNT_TEXT), count);
            ptr = M2C_FIELD(arg0, void **, OV003_UNIT_COUNT_TEXT);
            M2C_FIELD(ptr, s16 *, 6) = x + 20;
            M2C_FIELD(ptr, s16 *, 8) = y + 102;
            DrawTextSprite(M2C_FIELD(arg0, void **, OV003_UNIT_COUNT_TEXT));
            gCur3DSpriteEngine = savedEngine;
        }
        palette = count ? 7 : 8;
        AddSprite((x + 4) & xMask, y + 78,
            (tileMask & (tile >> ((u32)(**gCur3DSpriteEngine << 17) >> 30))) | (u16)(palette << 12) | 0x400,
            gSpriteDesc16x32, 17);
        tile += 8;
        i++;
    } while (i < 8);
}

