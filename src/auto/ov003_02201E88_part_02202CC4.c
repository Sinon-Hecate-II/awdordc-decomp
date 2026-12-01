/* Split from ov003_02201E88.c; original range 0x02202CC4–0x02202DC8. */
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
void Ov003_DrawSetupMapPlayers(void *arg0);
#pragma opt_common_subs on
#pragma opt_strength_reduction on
void Ov003_BattleSetupScene_Update(void *arg0);

/* Animate every sprite of the setup panel's sprite set (the two slide sprites
 * and the four rows of four slot sprites) by one frame. */
void Ov003_UpdateSetupPanelSprites(void *sprites);

/* Cancel the setup panel: play the cancel sound; if the panel is already closed,
 * leave the screen through its interface, otherwise close the panel, clear the
 * tile-rect palette behind it and re-highlight the selected entry's cell. */
void Ov003_CancelSetupPanel(void *panel);

/* Handle confirmation of the map setup selection: play the sound, disable map confirmation, update the sprite/scene state and notify peers when the session requires it.
 * Unlinked C draft: canonical global addresses confirmed by original relocations;
 * exact instruction generation is still under review. */
void func_ov003_02202cc4(void *arg0) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK Hide3DSprite(s32);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK DisableMapConfirm();
    M2C_UNK SetOv003SceneState(M2C_UNK);
    M2C_UNK Ov003_SetMapConfirmDisabled();
    s32 IsSessionHostAlt();
    M2C_UNK SendSetupMenuConfirm(void *);
    extern u16 gMapConfig;
    s32 temp_r6;
    s32 var_r0;
    u8 var_r7;
    void **temp_r0_2;
    void *temp_r0;

    PlaySoundEffect(0x1000F);
    DisableMapConfirm();
    temp_r0 = *M2C_FIELD(arg0, void ***, 0x40);
    if ((s32) M2C_FIELD(temp_r0, s8 *, 0x5A) >= 0) {
        M2C_FIELD(temp_r0, s32 *, 0x40) = (s32) ((M2C_FIELD(temp_r0, s32 *, 0x40) & ~0x03FC0000) | ((u32) ((u16) (((u32) (M2C_FIELD(temp_r0, u8 *, 0x59) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
        M2C_FIELD(temp_r0, s8 *, 0x5A) = 0xC;
    }
    Ov003_SetMapConfirmDisabled();
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x3A) << 0x1A) >> 0x1A) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 & 0xFF) {
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x44);
        var_r7 = 0;
        do {
            temp_r0_2 = M2C_FIELD((temp_r6 + (var_r7 * 4)), void ***, 0xC8);
            M2C_FIELD(*temp_r0_2, M2C_UNK (**)(void **, s32), 0x1C)(temp_r0_2, M2C_FIELD(((var_r7 * 0x18) + temp_r6), s32 *, 0xC));
            var_r7 += 1;
        } while ((u32) var_r7 < 8U);
        gMapConfig |= 0x2000;
    }
    Hide3DSprite(M2C_FIELD(arg0, s32 *, 0x4C));
    SetOv003SceneState(2);
    M2C_FIELD(arg0, s8 *, 0x38) = 0;
    Sprite_ResumeAnimation(arg0);
    if (IsSessionHostAlt() == 0) {
        return;
    }
    SendSetupMenuConfirm(arg0);
}

