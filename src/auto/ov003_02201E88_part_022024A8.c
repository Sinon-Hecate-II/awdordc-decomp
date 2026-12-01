/* Split from ov003_02201E88.c; original range 0x022024A8–0x02202B68. */
#include "common.h"
#include "coordinate_bits.h"
#include "sound.h"
static inline void E1E88Apply(void *p,u8 v) { s32 flag; s8 a; if(v==1)flag=1;else flag=0; M2C_FIELD(p,u8 *,0x39)=v; if(flag&255)a=0;else a=1; M2C_FIELD(M2C_FIELD(p,void **,0x4C),s8 *,0x59)=a; }
#pragma cplusplus on
struct SetupPanel {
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
extern "C" static inline void E1E88Virtual(void *p) {
    ((SetupPanel *)p)->Slot20();
}
#pragma cplusplus off
static inline u8 E1E88IsZero(u8 v) { return v == 0; }
static inline u8 E1E88IsOne(u8 v) { return v == 1; }
static inline void E1E88Set(void *p, u8 v) { M2C_FIELD(p,s8*,0x59)=v; }
static inline void E1E88Toggle(void *p, u8 v) { u8 a; if(v)a=0;else a=1; M2C_FIELD(p,s8*,0x59)=a; }

void func_ov003_02201e88(void *spriteSlots, void *allocationGroup);

/* Sets the setup panel's state: records it, hides the panel sprite while the
 * active state is shown and clears the 32x32 background tile rect, then draws
 * the 8x8 highlight of the selected entry and marks the engine dirty. */
void Ov003_SetSetupPanelState(void *panel, u32 state);

/* Whether the setup panel is open (its state byte is SETUP_PANEL_OPEN), so its
 * entry sprites act on a value change rather than on the menu. */
u8 IsSetupPanelOpen(void *panel);

/* Return the option row (0..7) the setup menu currently has selected. */
u8 GetSetupSelectedOption(void *menu);

/* Place the setup screen's target cursor over the preview unit sprite, sized to
 * that unit's sprite. */
void Ov003_PlaceSetupCursor(void *panel);

/* Point the panel's value-text label at the message for the entry it has
 * selected: entries 1, 2 and 6 show an option name resolved from the entry's
 * value, the others use a fixed message. */
void Ov003_UpdateSelectedEntryText(void *panel);

/* Set the base tile index (TEXT_SPRITE_BASE_TILE) a scene-view text label's glyph
 * run starts at. */
void Ov003_SetLabelBaseTile(void *label, s16 baseTile);

/* Set how many tiles one glyph advances a scene-view text label's tile index. */
void Ov003_SetLabelGlyphTileStep(void *label, s8 tileStep);

/* Set the glyph cell width (TEXT_SPRITE_W) of a scene-view text label. */
void Ov003_SetLabelGlyphWidth(void *label, s8 width);

/* Set the OBJ palette row a scene-view text label draws its glyphs with. */
void Ov003_SetLabelGlyphPalette(void *label, s8 palette);

/* Set the pixels the pen advances per glyph (TEXT_SPRITE_ADVANCE) of a scene-view
 * text label. */
void Ov003_SetLabelGlyphAdvance(void *label, s8 advance);

/* Set the three flag bits at 5..7 of a scene-view label's +0x28 byte; the low
 * 3 bits of `priority` go there.  DrawTextSprite copies them into the glyph
 * sprites' tile word, where they are the sprites' OAM draw priority. */
void Ov003_SetLabelGlyphPriority(void *label, s32 priority);

/* Set the sprite descriptor (TEXT_SPRITE_DESC) a scene-view text label draws each
 * glyph with. */
void Ov003_SetLabelGlyphDesc(void *label, void *descriptor);

/* Set the scene-view label's three +0x20 flag bits 5..7 (its flags.third
 * field) to the low three bits of `value`. */
void func_ov003_022023cc(void *label, s32 value);

/* Load one sprite image (resource kind 0) of `family` at `index` into the
 * sprite engine's `destination` buffer. */
void LoadSetupSpriteImage(M2C_UNK family, M2C_UNK index, M2C_UNK destination);

/* Veneer for GetCurrentMapPlayerCount: return the current map's player count. */
M2C_UNK GetCurrentMapPlayerCountVeneer(void);

/* Convert a pixel X offset to a tile column (8x8 tiles), i.e. divide by eight. */
s32 Ov003_PixelXToTileX(s32 pixels);

/* Refresh the setup menu's network state packet from the local player's record,
 * clear its start flag and send it to the other players. */
void Ov003_SendSetupPlayerState(void *panel);

/* Hide every sprite of the setup panel: its two slide sprites, the four rows of
 * four slot sprites (each loop pass hides one sprite from two of the rows), and
 * the panel's highlight cursor. */
void Ov003_HideSetupPanelSprites(void *panel);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void Ov003_DrawSetupMapPlayers(void *arg0) {
    void AddSprite(u16, u8, u16, void *, s32);
    s32 GetCurrentMapPlayerCount(void);
    void UpdateSpriteAnimation(void *);
    s16 GetSpriteAnimValue(void *);
    s32 GetWaypointSlotX(u8);
    s32 GetWaypointSlotBaseX();
    s32 GetWaypointSlotOffsetX(M2C_UNK);
    s32 Ov003_IsLinkSessionGuest();
    M2C_UNK func_ov003_0220501c(void *, s16, M2C_UNK);
    extern M2C_UNK gSpriteDesc64x32;
    extern void *g3DSpriteEngineSub;
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK data_ov003_022104c8;
    s32 temp_r0_2;
    s32 adjustedY;
    s16 temp_r1;
    s32 temp_r5;
    s16 temp_r6;
    s32 temp_r10;
    s32 temp_r2;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 screenX;
    s32 temp_r8;
    void *temp_r4, *temp_r11;
    u32 temp_r0;
    u32 var_r0;
    s32 var_r9;
    void *temp_r0_3;
    void *temp_r0_4;
    void *temp_r2_2;
    void *temp_r3;

    temp_r0 = (u32) (M2C_FIELD(arg0, u8 *, 0x3A) << 0x19) >> 0x1F;
    if (temp_r0 == 0) {
        return;
    }
    UpdateSpriteAnimation(M2C_FIELD(arg0, void **, 0x3C));
    UpdateSpriteAnimation(M2C_FIELD(arg0, void **, 0x48));
    temp_r6 = GetSpriteAnimValue(M2C_FIELD(arg0, void **, 0x3C));
    temp_r4 = gCur3DSpriteEngine;
    temp_r5 = 0 - temp_r6;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*(void **)g3DSpriteEngineMain, s16 *, 0x3E) = temp_r5;
    M2C_FIELD(*(void **)gCur3DSpriteEngine, u16 *, 0x46) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s16 *, 0x38) = temp_r6;
    AddSprite(0, (u8) GetSpriteAnimValue(M2C_FIELD(arg0, void **, 0x48)), (u16) ((0x3FF & (0x1C0 >> ((u32) (**(u16 **)gCur3DSpriteEngine << 0x11) >> 0x1E))) | 0x7C00), &data_ov003_022104c8, 0xB);
    func_ov003_0220501c(arg0, temp_r6, 0);
    if (Ov003_IsLinkSessionGuest() != 0) {
        temp_r2 = (s32)((u32)GetSpriteAnimValue(M2C_FIELD(arg0, void **, 0x48)) << 5);
        adjustedY = -(temp_r2 / 32);
        AddSprite(0xC0, (u8)(s16)(adjustedY + 0xA0), (u16) ((0x3FF & (0x320 >> ((u32) (**(u16 **)gCur3DSpriteEngine << 0x11) >> 0x1E))) | 0x7000), &gSpriteDesc64x32, 0xB);
    }
    gCur3DSpriteEngine = temp_r4;
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x3A) << 0x1A) >> 0x1A) == 1) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 & 0xFF) {
        return;
    }
    temp_r11 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    temp_r4_2 = temp_r6 - 8;
    M2C_FIELD(*(void **)g3DSpriteEngineSub, s16 *, 0x3E) = temp_r5;
    M2C_FIELD(*(void **)gCur3DSpriteEngine, u16 *, 0x46) = 0xFFD0;
    M2C_FIELD(*(void **)gCur3DSpriteEngine, s16 *, 0x38) = (s16) (0 - (temp_r4_2 + GetWaypointSlotBaseX()));
    M2C_FIELD(*(void **)gCur3DSpriteEngine, u16 *, 0x40) = 0xFFC0;
    temp_r5_2 = GetWaypointSlotBaseX();
    M2C_FIELD(*(void **)gCur3DSpriteEngine, s16 *, 0x3A) = (s16) (0 - (temp_r4_2 + temp_r5_2 + GetWaypointSlotOffsetX(1)));
    M2C_FIELD(*(void **)gCur3DSpriteEngine, u16 *, 0x42) = 0xFFC0;
    temp_r10 = GetCurrentMapPlayerCount();
    screenX = (s16)(temp_r6 - 4);
    temp_r8 = M2C_FIELD(arg0, s32 *, 0x50);
    var_r9 = 0;
    do {
        temp_r0_2 = (s16)(GetWaypointSlotX((u8)var_r9) + screenX);
        if ((s32) var_r9 < temp_r10) {
            temp_r3 = temp_r8 + (var_r9 * 4);
            temp_r2_2 = M2C_FIELD(temp_r3, void **, 4);
            temp_r1 = (s16)temp_r0_2;
            M2C_FIELD(temp_r2_2, s16 *, 0x34) = temp_r1;
            M2C_FIELD(temp_r2_2, s16 *, 0x36) = 0x30;
            temp_r0_3 = M2C_FIELD(temp_r3, void **, 0x14);
            M2C_FIELD(temp_r0_3, s16 *, 0x34) = temp_r1;
            M2C_FIELD(temp_r0_3, s16 *, 0x36) = 0x78;
            temp_r0_4 = M2C_FIELD(temp_r3, void **, 0x24);
            M2C_FIELD(temp_r0_4, s16 *, 0x34) = temp_r1;
            M2C_FIELD(temp_r0_4, s16 *, 0x36) = 0x88;
        } else {
            Hide3DSprite(M2C_FIELD((temp_r8 + (var_r9 * 4)), void **, 4));
            Hide3DSprite(M2C_FIELD((temp_r8 + (var_r9 * 4)), void **, 0x14));
            Hide3DSprite(M2C_FIELD((temp_r8 + (var_r9 * 4)), void **, 0x24));
        }
        var_r9 += 1;
    } while ((s32) var_r9 < 4);
    gCur3DSpriteEngine = temp_r11;
}
#pragma opt_common_subs on
#pragma opt_strength_reduction on
void Ov003_BattleSetupScene_Update(void *arg0) {
    void Ov003_UpdateSetupPanelSprites(void *);
    M2C_UNK MenuSpriteIsClicked(M2C_UNK);
    M2C_UNK PressWaypointSprite(M2C_UNK);
    u8 GetSetupSelectedOption(void *);
    void Ov003_CancelSetupPanel();
    void Ov003_IncreaseSelectedEntry(void *, s32);
    u8 func_ov003_02202e94(s32, s32);
    void Ov003_UpdateSelectedEntryText(void *);
    u8 IsSetupPanelOpen(void *);
    void func_ov003_02202ec0(void *, u32);
    void Ov003_RefreshSelectedEntry();
    void Ov003_DecreaseSelectedEntry(void *, s32);
    void Ov003_UpdateSetupMenuButtons(void *);
    u8 SetupMenuHasClickedEntry(void *);
    s8 GetSetupMenuClickedEntry(void *);
    u8 SetupMenuHasPressedEntry(void *);
    s8 GetSetupMenuPressedEntry(void *);
    void func_ov003_02203710(void *, s32);
    s32 Ov003_IsValueInRange3(s32, s32, s32);
    M2C_UNK IsSessionHostAlt();
    M2C_UNK func_ov003_02204ec4(void *);
    M2C_UNK PlaySoundEffect(s32);

    extern void *gKeyState;
    extern void *gTouchState;

    u8 sp0 = M2C_FIELD(gTouchState, u8 *, 0x12);
    u16 r6 = M2C_FIELD(gKeyState, u16 *, 0);
    u8 r8;
    s32 r7 = 1;
    s32 r5 = 0x10011;
    s32 r11 = 0;
    s32 r4 = 0;
    u16 r9 = M2C_FIELD(gKeyState, u16 *, 2);

    Ov003_UpdateSetupPanelSprites(M2C_FIELD(arg0, void **, 0x40));
    if (MenuSpriteIsClicked(M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), void **, 0)) != 0) {
        PressWaypointSprite(M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), void **, 0));
        Ov003_CancelSetupPanel(arg0, GetSetupSelectedOption(M2C_FIELD(arg0, void **, 0x44)));
        r7 = 0;
    }

    for (r8 = 0; r8 < 8; r8++) {
        if (r7 != 0) {
            if (MenuSpriteIsClicked(M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 0x40) + r8 * 4, void **, 8)) != 0) {
                Ov003_IncreaseSelectedEntry(M2C_FIELD(arg0, void **, 0x44), r8);
                PressWaypointSprite(M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 0x40) + r8 * 4, void **, 8));
                if (func_ov003_02202e94((s32)arg0, r8) != 0) {
                    Ov003_UpdateSelectedEntryText(arg0);
                    if (IsSetupPanelOpen(arg0) != 0) {
                        func_ov003_02202ec0(arg0, r8);
                    } else {
                        Ov003_RefreshSelectedEntry(arg0, r8);
                    }
                }
                PlaySoundEffect(r5);
                r7 = r4;
            }
        }
        if (r7 != 0) {
            if (MenuSpriteIsClicked(M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 0x40) + r8 * 4, void **, 0x28)) != 0) {
                Ov003_DecreaseSelectedEntry(M2C_FIELD(arg0, void **, 0x44), r8);
                PressWaypointSprite(M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 0x40) + r8 * 4, void **, 0x28));
                if (IsSetupPanelOpen(arg0) != 0) {
                    func_ov003_02202ec0(arg0, r8);
                } else {
                    Ov003_RefreshSelectedEntry(arg0, r8);
                }
                if (func_ov003_02202e94((s32)arg0, r8) != 0) {
                    Ov003_UpdateSelectedEntryText(arg0);
                }
                PlaySoundEffect(r5);
                r7 = r11;
            }
        }
    }

    Ov003_UpdateSetupMenuButtons(M2C_FIELD(arg0, void **, 0x44));

    if (r7 != 0) {
        if (SetupMenuHasClickedEntry(M2C_FIELD(arg0, void **, 0x44)) != 0) {
            func_ov003_02202ec0(arg0, (u8)GetSetupMenuClickedEntry(M2C_FIELD(arg0, void **, 0x44)));
            r7 = 0;
        }
    } else {
        if (SetupMenuHasPressedEntry(M2C_FIELD(arg0, void **, 0x44)) != 0) {
            Ov003_RefreshSelectedEntry(arg0, (u8)GetSetupMenuPressedEntry(M2C_FIELD(arg0, void **, 0x44)));
        }
    }

    if (sp0 == 0) {
        if (r7 != 0 && (r6 & 0x1)) {
            func_ov003_02202ec0(arg0, GetSetupSelectedOption(M2C_FIELD(arg0, void **, 0x44)));
            r7 = 0;
        }
        if (r7 != 0 && (r6 & 0x8)) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x1C)(arg0);
            r7 = 0;
        }
        if (r7 != 0 && (r6 & 0x2)) {
            Ov003_CancelSetupPanel(arg0, GetSetupSelectedOption(M2C_FIELD(arg0, void **, 0x44)));
            r7 = 0;
        }
        if (r9 & 0x40) {
            func_ov003_02203710(arg0, 1);
        } else if (r9 & 0x80) {
            func_ov003_02203710(arg0, 2);
        }
        if (r9 & 0x20) {
            func_ov003_02203710(arg0, 4);
        } else if (r9 & 0x10) {
            func_ov003_02203710(arg0, 8);
        }
        r4 = (s32)GetSetupSelectedOption(M2C_FIELD(arg0, void **, 0x44));
        if (r7 != 0 && (r9 & 0x100)) {
            if (Ov003_IsValueInRange3((r4 << 16) >> 16, 0, 7) != 0) {
                Ov003_IncreaseSelectedEntry(M2C_FIELD(arg0, void **, 0x44), r4 & 0xFF);
                PressWaypointSprite(M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 0x40) + r4 * 4, void **, 8));
                if (func_ov003_02202e94((s32)arg0, r4 & 0xFF) != 0) {
                    Ov003_UpdateSelectedEntryText(arg0);
                }
                PlaySoundEffect(r5);
            }
        }
        if (r7 != 0 && (r9 & 0x200)) {
            if (Ov003_IsValueInRange3((r4 << 16) >> 16, 0, 7) != 0) {
                Ov003_DecreaseSelectedEntry(M2C_FIELD(arg0, void **, 0x44), r4 & 0xFF);
                PressWaypointSprite(M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 0x40) + r4 * 4, void **, 0x28));
                if (func_ov003_02202e94((s32)arg0, r4 & 0xFF) != 0) {
                    Ov003_UpdateSelectedEntryText(arg0);
                }
                PlaySoundEffect(r5);
            }
        }
    }

    if (IsSessionHostAlt() == 0) {
        return;
    }
    func_ov003_02204ec4(arg0);
}

/* Animate every sprite of the setup panel's sprite set (the two slide sprites
 * and the four rows of four slot sprites) by one frame. */
void Ov003_UpdateSetupPanelSprites(void *sprites);

/* Cancel the setup panel: play the cancel sound; if the panel is already closed,
 * leave the screen through its interface, otherwise close the panel, clear the
 * tile-rect palette behind it and re-highlight the selected entry's cell. */
void Ov003_CancelSetupPanel(void *panel);

void func_ov003_02202cc4(void *arg0);

