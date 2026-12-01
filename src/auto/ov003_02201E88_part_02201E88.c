/* Split from ov003_02201E88.c; original range 0x02201E88–0x022024A8. */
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

void func_ov003_02201e88(void *spriteSlots, void *allocationGroup) {
    s32 IsLinkSessionActive();
    s32 GetSessionPlayerMask();
    void Hide3DSprite(void *);
    void *Create3DSprite(void *);
    void SetFaceChildTextureRow(void *, s32, s32);
    void SetFaceSpriteFace(void *, s32);
    void *CreateFaceChildSprite(void *);
    M2C_UNK GetPlayerCoId(s32);
    M2C_UNK GetPlayerArmyId(s32);
    M2C_UNK GetPlayerTeam(s32);
    M2C_UNK GetCurrentMapPlayerCount();
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern u8 data_ov003_02210484[];
    u8 participantSlots[4];
    s32 savedSpriteEngine;
    u32 playerCount;
    u8 slotCount;
    u8 slot;
    s8 participant;
    s32 player;
    u32 iconMode;
    u8 team;
    s32 appearance;
    s32 participantMask;
    void *sprite;
    u16 tileIndex;

    /* Create three setup icons per player, remapping participant icons when needed. */
    playerCount = (u32) GetCurrentMapPlayerCount();
    slotCount = 0;
    do {
        participantSlots[slotCount] = 0xFF;
        slotCount = slotCount + 1;
    } while ((u32) slotCount < 4);
    slotCount = 0;
    participantMask = GetSessionPlayerMask();
    participant = 0;
    do {
        if (participantMask & (1 << participant)) {
            participantSlots[slotCount] = (u8) participant;
            slotCount = slotCount + 1;
        }
        participant = participant + 1;
    } while (participant < 4);
    for (slot = 0; (u32) slot < playerCount; slot++) {
        u8 mappedSlot = participantSlots[slot];
        if (mappedSlot != 0xFF && slot != mappedSlot) {
            if ((s32) mappedSlot <= (s32) (playerCount - 1) && participantSlots[mappedSlot] == 0xFF) {
                participantSlots[mappedSlot] = mappedSlot;
                participantSlots[slot] = 0xFF;
            }
        }
    }
    savedSpriteEngine = (s32) gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    player = 0;
    do {
        appearance = (u8) GetPlayerCoId(player + 1);
        if (GetPlayerTeam(player + 1) == 2) {
            iconMode = 2;
        } else {
            iconMode = 1;
        }
        team = (u8) GetPlayerArmyId(player + 1);
        sprite = CreateFaceChildSprite(allocationGroup);
        ((void **) spriteSlots)[player + 1] = sprite;
        SetFaceChildTextureRow(sprite, (0x1D0 + (player << 4)) << 5, 7);
        sprite = ((void **) spriteSlots)[player + 1];
        SetFaceSpriteFace(sprite, appearance);
        sprite = ((void **) spriteSlots)[player + 1];
        *(u16 *) ((u8 *) sprite + 0x3C) = 0x800;
        sprite = ((void **) spriteSlots)[player + 1];
        Hide3DSprite(sprite);
        sprite = Create3DSprite(allocationGroup);
        ((void **) spriteSlots)[player + 5] = sprite;
        *(void **) ((u8 *) sprite + 0x44) = data_ov003_02210484;
        if ((u8) iconMode == 1) {
            if (IsLinkSessionActive() != 0) {
                tileIndex = (u16) ((participantSlots[player] << 4) + 0x180);
            } else {
                tileIndex = (u16) (0x180 + (player << 4));
            }
        } else {
            tileIndex = 0x1C0;
        }
        *(u16 *) ((u8 *) ((void **) spriteSlots)[player + 5] + 0x3E) = (u32) (tileIndex << 5) >> 5;
        *(u16 *) ((u8 *) ((void **) spriteSlots)[player + 5] + 0x3C) = 0x6800;
        Hide3DSprite(((void **) spriteSlots)[player + 5]);
        sprite = Create3DSprite(allocationGroup);
        ((void **) spriteSlots)[player + 9] = sprite;
        *(void **) ((u8 *) sprite + 0x44) = data_ov003_02210484;
        sprite = ((void **) spriteSlots)[player + 9];
        *(u16 *) ((u8 *) sprite + 0x3E) = (u32) ((((team - 1) * 0x10) + 0x140) << 5) >> 5;
        sprite = ((void **) spriteSlots)[player + 9];
        *(u16 *) ((u8 *) sprite + 0x3C) = 0x6800;
        sprite = ((void **) spriteSlots)[player + 9];
        Hide3DSprite(sprite);
        player++;
    } while (player < 4);
    gCur3DSpriteEngine = (void *) savedSpriteEngine;
}

/* Sets the setup panel's state: records it, hides the panel sprite while the
 * active state is shown and clears the 32x32 background tile rect, then draws
 * the 8x8 highlight of the selected entry and marks the engine dirty. */
void Ov003_SetSetupPanelState(void *panel, u32 state) {
    s32 Divide(u8, s32);
    s32 Modulo(u8, s32);
    void SetTileRectPalette(s32, s32, s32, s32);
    extern void *gCur3DSpriteEngine;
    s32 flag;
    u8 entryIndex;
    s32 tileX;

    M2C_FIELD(panel, u8 *, 0x39) = state;
    flag = state & 0xff;
    if (flag == 1) flag = 1; else flag = 0;
    if (flag & 255) M2C_FIELD(M2C_FIELD(panel, void **, 0x4c), s8 *, 0x59) = 0;
    else M2C_FIELD(M2C_FIELD(panel, void **, 0x4c), s8 *, 0x59) = 1;
    SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2c), 32, 32, 0);
    flag = E1E88IsOne(M2C_FIELD(panel, u8 *, 0x39));
    if (flag) {
        entryIndex = M2C_FIELD(M2C_FIELD(M2C_FIELD(panel, void **, 0x44), void **, 0x10c), u16 *, 0x2e);
        tileX = Modulo(entryIndex, 4);
        {
            s32 tileY = Divide(entryIndex, 4);
            tileX = (tileX * 8 + 0x60);
            SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2c) + ((u32)((tileY * 0x120 + tileX) << 16) >> 15), 8, 8, 1);
        }
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 8;
}

/* Whether the setup panel is open (its state byte is SETUP_PANEL_OPEN), so its
 * entry sprites act on a value change rather than on the menu. */
u8 IsSetupPanelOpen(void *panel) {
    u8 open;

    if (M2C_FIELD(panel, u8 *, SETUP_PANEL_STATE) == SETUP_PANEL_OPEN) {
        open = 1;
    } else {
        open = 0;
    }
    return open;
}

/* Return the option row (0..7) the setup menu currently has selected. */
u8 GetSetupSelectedOption(void *menu) {
    return (u8) M2C_FIELD(M2C_FIELD(menu, void **, SETUP_MENU_CURRENT), u16 *, SETUP_MENU_PREVIEW_OPTION);
}

/* Place the setup screen's target cursor over the preview unit sprite, sized to
 * that unit's sprite. */
void Ov003_PlaceSetupCursor(void *panel) {
s32 GetUnitSpriteWidth(void *);s32 GetUnitSpriteHeight(void *);
s32 width,height;void *unit;
unit=M2C_FIELD(M2C_FIELD(panel,void**,0x44),void**,SETUP_MENU_CURRENT);
height=GetUnitSpriteHeight(unit);width=GetUnitSpriteWidth(unit);
 SetSpriteActorRect(M2C_FIELD(panel,void**,0x4c),M2C_FIELD(unit,s16*,SPRITE_ACTOR_X),M2C_FIELD(unit,s16*,SPRITE_ACTOR_Y),width,height);
}

/* Point the panel's value-text label at the message for the entry it has
 * selected: entries 1, 2 and 6 show an option name resolved from the entry's
 * value, the others use a fixed message. */
void Ov003_UpdateSelectedEntryText(void *panel) {
M2C_UNK SetTextById(s32,s32); s32 Ov003_GetEntryValueTextId(u8,u8);
s32 entryValue; u8 entryIndex; void *menu;
if((u8)(((u32)(M2C_FIELD(panel,u8 *,0x3a)<<26)>>26)==1)) return;
menu=M2C_FIELD(panel,void **,0x44);
entryIndex=(u8)M2C_FIELD(M2C_FIELD(menu,void **,0x10c),u16 *,0x2e);
entryValue=M2C_FIELD((u8 *)menu+entryIndex*24,s32 *,12);
switch(entryIndex) {
case 0:SetTextById(M2C_FIELD(panel,s32 *,0x58),0x47000000);break;
case 1:SetTextById(M2C_FIELD(panel,s32 *,0x58),Ov003_GetEntryValueTextId(entryIndex,(u8)entryValue));break;
case 2:SetTextById(M2C_FIELD(panel,s32 *,0x58),Ov003_GetEntryValueTextId(entryIndex,(u8)entryValue));break;
case 3:SetTextById(M2C_FIELD(panel,s32 *,0x58),0x4700000b);break;
case 4:SetTextById(M2C_FIELD(panel,s32 *,0x58),0x47000014);break;
case 5:SetTextById(M2C_FIELD(panel,s32 *,0x58),0x4700000a);break;
case 6:SetTextById(M2C_FIELD(panel,s32 *,0x58),Ov003_GetEntryValueTextId(entryIndex,(u8)entryValue));break;
case 7:SetTextById(M2C_FIELD(panel,s32 *,0x58),0x47000015);break;
case 8:SetTextById(M2C_FIELD(panel,s32 *,0x58),0x47000018);break;
}}

/* Set the base tile index (TEXT_SPRITE_BASE_TILE) a scene-view text label's glyph
 * run starts at. */
void Ov003_SetLabelBaseTile(void *label, s16 baseTile) {
    M2C_FIELD(label, s16 *, TEXT_SPRITE_BASE_TILE) = baseTile;
}

/* Set how many tiles one glyph advances a scene-view text label's tile index. */
void Ov003_SetLabelGlyphTileStep(void *label, s8 tileStep) {
    M2C_FIELD(label, s8 *, TEXT_SPRITE_TILE_STEP) = tileStep;
}

/* Set the glyph cell width (TEXT_SPRITE_W) of a scene-view text label. */
void Ov003_SetLabelGlyphWidth(void *label, s8 width) {
    M2C_FIELD(label, s8 *, TEXT_SPRITE_W) = width;
}

/* Set the OBJ palette row a scene-view text label draws its glyphs with. */
void Ov003_SetLabelGlyphPalette(void *label, s8 palette) {
    M2C_FIELD(label, s8 *, TEXT_SPRITE_PALETTE) = palette;
}

/* Set the pixels the pen advances per glyph (TEXT_SPRITE_ADVANCE) of a scene-view
 * text label. */
void Ov003_SetLabelGlyphAdvance(void *label, s8 advance) {
    M2C_FIELD(label, s8 *, TEXT_SPRITE_ADVANCE) = advance;
}

/* Set the three flag bits at 5..7 of a scene-view label's +0x28 byte; the low
 * 3 bits of `priority` go there.  DrawTextSprite copies them into the glyph
 * sprites' tile word, where they are the sprites' OAM draw priority. */
void Ov003_SetLabelGlyphPriority(void *label, s32 priority) {
    M2C_FIELD(label, u8 *, 0x28) = (M2C_FIELD(label, u8 *, 0x28) & ~0xE0) | ((u32)((u8)priority << 29) >> 24);
}

/* Set the sprite descriptor (TEXT_SPRITE_DESC) a scene-view text label draws each
 * glyph with. */
void Ov003_SetLabelGlyphDesc(void *label, void *descriptor) {
    M2C_FIELD(label, void **, TEXT_SPRITE_DESC) = descriptor;
}

/* Set the scene-view label's three +0x20 flag bits 5..7 (its flags.third
 * field) to the low three bits of `value`. */
void func_ov003_022023cc(void *label, s32 value) {
    M2C_FIELD(label, u8 *, 0x20) = (M2C_FIELD(label, u8 *, 0x20) & ~0xE0) | ((u32)(value << 29) >> 24);
}

/* Load one sprite image (resource kind 0) of `family` at `index` into the
 * sprite engine's `destination` buffer. */
void LoadSetupSpriteImage(M2C_UNK family, M2C_UNK index, M2C_UNK destination) {
    int LoadSpriteResource(int, int, int, int);

    LoadSpriteResource(family, 0, index, destination);
}

/* Veneer for GetCurrentMapPlayerCount: return the current map's player count. */
M2C_UNK GetCurrentMapPlayerCountVeneer(void) {
    M2C_UNK GetCurrentMapPlayerCount(void);
    return GetCurrentMapPlayerCount();
}

/* Convert a pixel X offset to a tile column (8x8 tiles), i.e. divide by eight. */
s32 Ov003_PixelXToTileX(s32 pixels) {
    return (s32) (pixels << 0xD) >> 0x10;
}

/* Refresh the setup menu's network state packet from the local player's record,
 * clear its start flag and send it to the other players. */
void Ov003_SendSetupPlayerState(void *panel) {
    M2C_UNK Link_SendPacket(void *, M2C_UNK);
    M2C_UNK ReadActivePlayerRecord(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Link_FlushSend();

    ReadActivePlayerRecord(0, M2C_FIELD(panel, void **, SETUP_PANEL_MENU) + SETUP_MENU_PACKET, SETUP_MENU_PACKET_SIZE);
    M2C_FIELD(M2C_FIELD(panel, void **, SETUP_PANEL_MENU), s32 *, SETUP_MENU_PACKET) = 0;
    Link_SendPacket(M2C_FIELD(panel, void **, SETUP_PANEL_MENU) + SETUP_MENU_PACKET, SETUP_MENU_PACKET_SIZE);
    Link_FlushSend();
}

/* Hide every sprite of the setup panel: its two slide sprites, the four rows of
 * four slot sprites (each loop pass hides one sprite from two of the rows), and
 * the panel's highlight cursor. */
void Ov003_HideSetupPanelSprites(void *panel) {
    void *sprites;
    u8 i;
    sprites = M2C_FIELD(panel, void **, SETUP_PANEL_SPRITES);
    Hide3DSprite(M2C_FIELD(sprites, s32 *, 0)); Hide3DSprite(M2C_FIELD(sprites, s32 *, 4));
    for (i = 0; (u32)i < 8; i++) { Hide3DSprite(((s32 *)(sprites + 8))[i]); Hide3DSprite(((s32 *)(sprites + 0x28))[i]); }
    Hide3DSprite(M2C_FIELD(panel, s32 *, SETUP_PANEL_HIGHLIGHT));
}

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

void func_ov003_02202cc4(void *arg0);

