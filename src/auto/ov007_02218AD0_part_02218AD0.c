/* Split from ov007_02218AD0.c; original range 0x02218AD0–0x02219398. */
#include "common.h"
#include "ds3dsprite.h"
#include "ov007_map_editor.h"
#include "sound.h"

static inline s32 ov007_item_id(void *p) {
    void *q = M2C_FIELD(p, void **, 0);
    return q ? M2C_FIELD(q, u16 *, 8) : -1;
}


#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
void func_ov007_02218ad0(void *arg0) {
    M2C_UNK SetSpriteQuad(M2C_UNK, s32, s32, s32, s32);
    s32 Divide(s32, s32);
    extern M2C_UNK gSinCosTable;
    s32 sp4;
    volatile s32 sp8;
    s16 temp_r4; s16 sine;
    s32 temp_r0;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r8;
    s32 temp_r7;
    s32 temp_r8_2;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;
    s32 var_r9;
    s32 var_r9_2;
    s32 var_r9_3;

    var_r1 = M2C_FIELD(arg0, u16 *, 0x3C);
    if ((s32) var_r1 >= 2) {
        var_r7 = var_r1;
    } else if ((u32) var_r1 > 2U) {
        var_r7 = 2;
    } else {
        var_r7 = -2U;
        if ((s32) var_r1 >= -2) {
            var_r7 = var_r1;
        }
    }
    temp_r4 = M2C_FIELD(&gSinCosTable, s16 *, 2);
    if ((s32) var_r1 >= 2) {
        var_r8 = var_r1;
    } else if ((u32) var_r1 > 2U) {
        var_r8 = 2;
    } else {
        var_r8 = -2U;
        if ((s32) var_r1 >= -2) {
            var_r8 = var_r1;
        }
    }
    sine = M2C_FIELD(&gSinCosTable,s16 *,0);
    if ((s32) var_r1 >= 2) {
        var_r9 = var_r1;
    } else if ((u32) var_r1 > 2U) {
        var_r9 = 2;
    } else {
        var_r9 = -2U;
        if ((s32) var_r1 >= -2) {
            var_r9 = var_r1;
        }
    }
    if ((s32) var_r1 < 2) {
        if ((u32) var_r1 > 2U) {
            var_r1 = 2;
        } else if ((s32) var_r1 < -2) {
            var_r1 = -2U;
        }
    }
    temp_r11 = temp_r4 * 0x10;
    temp_r6 = (0 - sine) * 0x10;
    temp_r5 = sine * 0x10;
    sp8 = Divide(temp_r11, var_r1);
    temp_r8 = Divide(temp_r6, var_r9);
    temp_r7 = Divide(temp_r5, var_r8);
    temp_r0=Divide(temp_r11,var_r7);
    sp4=sp8;
    SetSpriteQuad(0,(s16)sp4,(s16)temp_r8,(s16)temp_r7,(s16)temp_r0);
    var_r1_2 = M2C_FIELD(arg0, u16 *, 0x3E);
    if ((s32) var_r1_2 >= 2) {
        var_r7_2 = var_r1_2;
    } else if ((u32) var_r1_2 > 2U) {
        var_r7_2 = 2;
    } else {
        var_r7_2 = -2U;
        if ((s32) var_r1_2 >= -2) {
            var_r7_2 = var_r1_2;
        }
    }
    if ((s32) var_r1_2 >= 2) {
        var_r8_2 = var_r1_2;
    } else if ((u32) var_r1_2 > 2U) {
        var_r8_2 = 2;
    } else {
        var_r8_2 = -2U;
        if ((s32) var_r1_2 >= -2) {
            var_r8_2 = var_r1_2;
        }
    }
    if ((s32) var_r1_2 >= 2) {
        var_r9_2 = var_r1_2;
    } else if ((u32) var_r1_2 > 2U) {
        var_r9_2 = 2;
    } else {
        var_r9_2 = -2U;
        if ((s32) var_r1_2 >= -2) {
            var_r9_2 = var_r1_2;
        }
    }
    if ((s32) var_r1_2 < 2) {
        if ((u32) var_r1_2 > 2U) {
            var_r1_2 = 2;
        } else if ((s32) var_r1_2 < -2) {
            var_r1_2 = -2U;
        }
    }
    temp_r0 = temp_r4 * 0x10;
    sp4 = temp_r0;
    temp_r11_2 = Divide(temp_r0, var_r1_2);
    temp_r8_2 = Divide(temp_r6, var_r9_2);
    temp_r7_2 = Divide(temp_r5, var_r8_2);
    SetSpriteQuad(1, (s16) temp_r11_2, (s16) temp_r8_2, (s16) temp_r7_2, (s32) (s16) Divide(temp_r0, var_r7_2));
    var_r9_3 = M2C_FIELD(arg0, u16 *, 0x40);
    if ((s32) var_r9_3 >= 2) {
        var_r8_3 = var_r9_3;
    } else if ((u32) var_r9_3 > 2U) {
        var_r8_3 = 2;
    } else {
        var_r8_3 = -2U;
        if ((s32) var_r9_3 >= -2) {
            var_r8_3 = var_r9_3;
        }
    }
    if ((s32) var_r9_3 < 2) {
        if ((u32) var_r9_3 > 2U) {
            var_r9_3 = 2;
        } else if ((s32) var_r9_3 < -2) {
            var_r9_3 = -2U;
        }
    }
    temp_r7_3 = temp_r4 * 0x10;
    temp_r4_2 = Divide(temp_r7_3, 0x100U);
    temp_r6_2 = Divide(temp_r6, var_r9_3);
    temp_r5_2 = Divide(temp_r5, 0x100U);
    SetSpriteQuad(2, (s16) temp_r4_2, (s16) temp_r6_2, (s16) temp_r5_2, (s32) (s16) Divide(temp_r7_3, var_r8_3));
}
#pragma pop
void func_ov007_02218d8c(void *arg0) {
    M2C_UNK AddSprite(u16, s32, u16, M2C_UNK *, s32);
    s32 MapEditor_GetPageOwnerColorCount();
    extern M2C_UNK data_02101f5c;
    extern u16 **data_027e01d8;
    extern M2C_UNK gSpriteDesc16x16;
    void *sp4;
    s32 temp_r7;
    u32 var_r10;
    long var_r8;
    s32 var_r9;

    sp4 = arg0;
    temp_r7 = MapEditor_GetPageOwnerColorCount();
    if (M2C_FIELD(sp4, u16 *, 0x3C) > 0x10U) {
        var_r8 = 0;
        if (temp_r7 > 0) {
            var_r9 = 0x39C;
            var_r10 = 8;
            do {
                AddSprite((u16) (var_r10 & 0x1FF), 0x58C, (u16) (0x3FF & (var_r9 >> ((u32) (**data_027e01d8 << 0x11) >> 0x1E))), &gSpriteDesc16x16, 0xF);
                var_r8 += 1;
                var_r9 += 4;
                var_r10 += 0x18;
            } while (temp_r7 > var_r8);
        }
    }
    if (M2C_FIELD(sp4, u16 *, 0x40) <= 0x10U) {
        return;
    }
    AddSprite(0x480U, 0x58C, (u16) (0x3FF & (0x3B0 >> ((u32) (**data_027e01d8 << 0x11) >> 0x1E))), &data_02101f5c, 0xF);
}

M2C_UNK MapEditor_DrawPalettePanel(void *arg0) {
    u8 *MapEditor_GetPaletteEntries(s32);
    void func_ov007_02218ad0(void *);
    void func_ov007_02218d8c(void *);
    M2C_UNK AddSprite(u16, s32, u16, M2C_UNK *, s32);
    extern u16 **gCur3DSpriteEngine, **g3DSpriteEngineMain;
    extern M2C_UNK gSpriteDesc16x32, gSpriteDesc32x16, gSpriteDesc16x16;
    u16 **saved;
    s32 x, y;
    s32 tile;
    s32 player;
    s32 selected;
    u8 *entries;
    u16 *tabs;
    s32 tab;
    u8 *panel = arg0;

    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    tile = 0x3dc;
    player = panel[0x37];
    selected = M2C_FIELD(panel + player, u8 *, 0x3a);
    entries = MapEditor_GetPaletteEntries(player);

    func_ov007_02218ad0(panel);
    func_ov007_02218d8c(panel);

    tabs = M2C_FIELD(panel, u16 **, 0x54);
    tab = M2C_FIELD(panel + panel[0x37], u8 *, 0x38);
    tabs[0x34 / 2] = tab * 24 + 8;
    tabs[0x36 / 2] = 140;

    switch (panel[0x37]) {
    case 0: {
        u8 *entry = entries + selected * 5;
        s32 col = entry[1];
        s32 row = entry[2];
        u16 *cursor = M2C_FIELD(panel, u16 **, 0x50);
        cursor[0x34 / 2] = col * 36 + 10;
        cursor[0x36 / 2] = row * 32 + 8;
        if ((s8)entries[0] >= 0) {
            do {
                x = entries[1] * 36 + 2;
                y = entries[2] * 32 + 8;
                if (*(volatile s8 *)entries == 15) {
                    if (M2C_FIELD(panel + panel[0x37], u8 *, 0x38) == 4) {
                        tile += 24;
                        goto nextLarge;
                    }
                }
                {
                    u32 id = entries[4];
                    if (M2C_FIELD(panel + id * 2, u16 *, 0x3c) > 16)
                        AddSprite((u16)(((x + 8) & 511) | ((id & 31) << 9)), (u16)(((y - 16) & 255) | 0x500), (u16)(((tile >> ((u32)(**gCur3DSpriteEngine << 17) >> 30)) & 1023) | (((entries[3] + 6) & 15) << 12)), &gSpriteDesc16x32, 15);
                }
                if (M2C_FIELD(panel, u16 *, 0x3c) > 16)
                    AddSprite((u16)(x & 511), (u16)(((y + 16) & 255) | 0x500), (u16)((((tile + 8) >> ((u32)(**gCur3DSpriteEngine << 17) >> 30)) & 1023) | 0x2000), &gSpriteDesc32x16, 15);
                tile += 24;
            nextLarge:
                entries += 5;
            } while ((s8)entries[0] >= 0);
        }
        break;
    }
    case 1: {
        u8 *entry = entries + selected * 5;
        s32 col = entry[1];
        s32 row = entry[2];
        u16 *cursor = M2C_FIELD(panel, u16 **, 0x50);
        cursor[0x34 / 2] = col * 36 + 10;
        cursor[0x36 / 2] = row * 32 + 8;
        if ((s8)entries[0] >= 0) {
            do {
                x = entries[1] * 36 + 2;
                y = entries[2] * 32 + 8;
                {
                    u32 id = entries[4];
                    if (M2C_FIELD(panel + id * 2, u16 *, 0x3c) > 16)
                        AddSprite((u16)(((x + 8) & 511) | ((id & 31) << 9)), (u16)(((y) & 255) | 0x500), (u16)(((tile >> ((u32)(**gCur3DSpriteEngine << 17) >> 30)) & 1023) | 0x6000), &gSpriteDesc16x16, 15);
                }
                if (M2C_FIELD(panel, u16 *, 0x3c) > 16)
                    AddSprite((u16)(x & 511), (u16)(((y + 16) & 255) | 0x500), (u16)((((tile + 4) >> ((u32)(**gCur3DSpriteEngine << 17) >> 30)) & 1023) | 0x2000), &gSpriteDesc32x16, 15);
                tile += 12;
                entries += 5;
            } while ((s8)entries[0] >= 0);
        }
        break;
    }
    }
    gCur3DSpriteEngine = saved;
}

M2C_UNK MapEditor_UpdatePalettePanel(void *arg) {
void MapEditor_ConfirmPaletteEntry(void *); s32 MapEditor_NextOwnerColor(void *); s32 MapEditor_PrevOwnerColor(void *); void CreatePaletteColorDriver(void *,s32); void GotoSpriteAnimationLabel(void *,s32); s32 func_ov007_02217d30(void *); M2C_UNK PlaySoundEffect(s32); void SpriteCellListUpdateTouch(void *);
extern u16 *gKeyState;
u32 keys; void *p; void *q; s32 v; s32 selected;
keys=*gKeyState;
if(keys&1) {MapEditor_ConfirmPaletteEntry(arg);return;}
if(keys&0x400) {CreatePaletteColorDriver(arg,MapEditor_NextOwnerColor(arg));return;}
if(keys&0x800) {CreatePaletteColorDriver(arg,MapEditor_PrevOwnerColor(arg));return;}
if(keys&0x304) {GotoSpriteAnimationLabel(arg,1);return;}
if(keys&2) {GotoSpriteAnimationLabel(arg,2);return;}
if(func_ov007_02217d30(arg)) {PlaySoundEffect(0x10019);return;}
SpriteCellListUpdateTouch(M2C_FIELD(arg,void **,0x58));
p=M2C_FIELD(arg,void **,0x58);
if((u8)(M2C_FIELD(p,s8 *,9)>=0)) {
q=M2C_FIELD(p,void **,0);
v=q?M2C_FIELD(q,u16 *,8):-1;
PlaySoundEffect(0x10019);
M2C_FIELD((u8 *)arg+M2C_FIELD(arg,u8 *,0x37),u8 *,0x3a)=v;
}
if((u8)(M2C_FIELD(M2C_FIELD(arg,void **,0x58),s8 *,11)>=0)) {MapEditor_ConfirmPaletteEntry(arg);return;}
SpriteCellListUpdateTouch(M2C_FIELD(arg,void **,0x5c));
p=M2C_FIELD(arg,void **,0x5c);
if((u8)(M2C_FIELD(p,s8 *,9)>=0)) {
q=M2C_FIELD(p,void **,0);
v=-1;
if(q) v=M2C_FIELD(q,u16 *,8);
selected=M2C_FIELD((u8 *)arg+M2C_FIELD(arg,u8 *,0x37),u8 *,0x38);
if(v!=selected) CreatePaletteColorDriver(arg,v);
}
}

/* Palette-panel class-script action: initialize the panel by forwarding it to
 * MapEditor_InitPalettePanel. */
void MapEditor_InitPalettePanelEntry(void *panel);

/* Class-script action thunk: forward the map editor in r0 to applying the
 * palette entry the cursor picked. */
void MapEditor_ApplyPaletteSelectionEntry(void *editor);

/* Class-script action thunk: forward the palette panel in r0 to its draw step. */
void MapEditor_DrawPalettePanelEntry(void *panel);

/* Palette-panel class-script action: rebuild the panel's palette page lists by
 * forwarding the panel to MapEditor_RebuildPaletteLists. */
void MapEditor_RebuildPaletteListsEntry(void *panel);

/* Palette-panel class-script action: free the panel's palette page lists by
 * forwarding the panel to MapEditor_FreePaletteLists. */
void MapEditor_FreePaletteListsEntry(void *panel);

/* Palette-panel class-script action: run the panel's per-frame input/update by
 * forwarding the panel to MapEditor_UpdatePalettePanel. */
void MapEditor_UpdatePalettePanelEntry(void *panel);

/* Palette-panel page tab: flip the panel between the unit and terrain palette
 * pages (MAP_EDITOR_PANEL_PAGE) and play the tab-change sound. */
M2C_UNK MapEditor_SwitchPalettePage(void *panel);

/* Spawn the map editor's palette panel: its sprite class builds the panel's
 * frame and its palette-page lists. */
void MapEditor_SpawnPanel(void);

/* The map editor's palette panel object, found by its sprite class (0 until
 * MapEditor_SpawnPanel has spawned it). */
M2C_UNK GetPanelObject(void);

/* Enter callback of the CO-power panel's open-animation driver: when the panel
 * uses its first graphic variant, set the main engine's split state (the bank's
 * OBJ priority, no rows above and the rows-below count the open starts from) and
 * start the three row sprites' slide-in over the eight open frames; then hide the
 * panel's two spare sprites and reset the driver's frame counter. */
void BeginPanelOpen(void *driver);

/* Panel-open animation step: ease the CO panel's three values from 0 to 256 over
 * 8 frames, drive the main engine's sprite split while it opens, and delete the
 * animation object once the 8 frames are up. */
void UpdatePanelOpen(void *arg);

/* Show the co-power panel without an animation: clear the main 3D sprite bank's
 * per-layer flags, make the panel's two sprites visible, snap them onto their
 * target position and size, and drop the panel's first graphic variant flag. */
void ShowCoPowerPanel(void);

/* Create the CO-power panel's open driver: a sprite object of
 * gCoPowerPanelOpenClass, owned by `owner`, whose child sprites
 * (BeginPanelOpen / ShowCoPowerPanel / UpdatePanelOpen) run the panel's
 * opening animation. */
void CreateCoPowerPanelOpen(void *owner);

/* BeginPanelClose: prepare the CO panel for its close animation — when the
   second panel variant is in use, configure the main 3D sprite bank's split and
   start sliding the panel's three row sprites out, then hide its two small
   sprites and reset the driver's frame counter. */
void BeginPanelClose(void *driver);

/* Per-frame driver of the ov007 CO-power panel's close animation: eases the
 * panel's three row scales from full size down to zero over six frames, glides
 * the 3D sprite bank's split down the sheet, and deletes the driver object once
 * the animation is over. */
void UpdatePanelClose(void *driver);

/* Applies the panel's 3D-sprite setup to the main engine: when the panel is visible
 * it enables sprite layers 1 and 2 and clears the split/blend state and the bank's
 * control bits; when it is hidden it marks the panel's two sprites dirty and clears
 * the bank's control bits. */
void UpdatePanelDisplay(void);

/* Create the CO-power panel's close driver: a sprite object of
 * gCoPowerPanelCloseClass, owned by `owner`, whose child sprites
 * (BeginPanelClose / UpdatePanelDisplay / UpdatePanelClose) run the panel's
 * closing animation. */
void CreateCoPowerPanelClose(void *owner);

