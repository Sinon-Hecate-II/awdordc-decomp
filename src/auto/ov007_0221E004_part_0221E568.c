/* Split from ov007_0221E004.c; original range 0x0221E568–0x0221E6BC. */
#include "common.h"
#include "sound.h"
#include "mapedit.h"
#include "ds3dsprite.h"
extern M2C_UNK gMapEditObjectList;
int Mb_StringCompare(const void *, const void *);
static inline void SetTextIndex(void *p, s8 n) {
    if (n < 0 || n >= 17) return;
    if (n < 17 && ((u32 *)&gMapEditObjectList)[n] != 0) goto valid;
    if (n <= 0) return;
    if (((u32 *)&gMapEditObjectList)[n-1] == 0) return;
valid: M2C_FIELD(p,s8 *,0x3c) = n;
}
static inline int FindTextIndex(void *p) {
    s32 result; u32 *needle; s32 i; u32 *table;
    if (M2C_FIELD(p,s8 *,0x3c) == 0) return -1;
    table=M2C_FIELD(p,u32 **,0x34);
    needle=(u32 *)&gMapEditObjectList + (M2C_FIELD(p,s8 *,0x3c)-1);
    result=-1;
    for(i=0;i<75;i++) if(Mb_StringCompare(needle,(void *)table[i])==0){result=i;break;}
    return result;
}

/* Class-script action thunk: forward the glyph-keyboard object-name label in r0
 * to its per-frame update. */
void MapEditorKeyboard_UpdateObjectLabelEntry(void *label);

/* Types one glyph into the map editor's text line. A combining voiced or
 * semi-voiced mark rewrites the previous character to its combined form; a
 * full line or a line wider than 64 pixels is rejected with an error dialog,
 * otherwise the glyph is appended and the cursor advanced. */
M2C_UNK MapEditorTypeCharacter(void *arg0);

#pragma opt_common_subs off
/* A selects the current glyph; the D-pad navigates a 15-column grid and consults the special row-transition table at vertical edges. */
void MapEditorKeyboard_HandleGridInput(u8 *arg0) {
    s32 Divide(s32, s32);
    s32 Modulo(s32, s32);
    M2C_UNK FocusSpriteSlotById(u8);
    extern u16 *gKeyState;
    M2C_UNK MapEditorTypeCharacter(void *arg0);
    extern u8 data_ov007_0221f5a4[];
    u16 temp_r5;
    u16 temp_r6;
    u8 var_r7;

    var_r7 = *arg0;
    temp_r5 = gKeyState[0];
    temp_r6 = gKeyState[1];
    if (temp_r5 & 1) {
        MapEditorTypeCharacter(arg0);
        return;
    }
    if (temp_r6 & 0x40) {
        if (Divide(var_r7, 0xF) == 0) {
            if (temp_r6 == temp_r5) {
                var_r7 = data_ov007_0221f5a4[Modulo(var_r7, 0xF)];
            }
        } else {
            var_r7 -= 0xF;
        }
        if (0x4BU > var_r7) {
            goto block_15;
        }
    } else if (temp_r6 & 0x80) {
        if (Divide(var_r7, 0xF) == 4) {
            if (temp_r6 == temp_r5) {
                var_r7 = data_ov007_0221f5a4[Modulo(var_r7, 0xF)];
            }
        } else {
            var_r7 += 0xF;
        }
        if ((u32) var_r7 < 0x4BU) {
            goto block_15;
        }
    } else {
block_15:
        if (temp_r6 & 0x20) {
            if (Modulo(var_r7, 0xF) == 0) {
                if (temp_r6 == temp_r5) {
                    var_r7 += 0xE;
                }
            } else {
                var_r7 -= 1;
            }
        } else if (temp_r6 & 0x10) {
            if (Modulo(var_r7, 0xF) == 0xE) {
                if (temp_r6 == (int) temp_r5) {
                    var_r7 -= 0xE;
                }
            } else {
                ++var_r7;
            }
        }
    }
    if (*arg0 == var_r7) {
        return;
    }
    FocusSpriteSlotById(var_r7);
}

/* Map editor glyph-keyboard callback: play the sound for a changed or chosen key. */
void MapEditorKeyboardPlaySelectSound(void);

/* Creates the sprite slots of the map editor's glyph keyboard: a 15x5 grid of
 * glyph keys (ids 0..74) followed by three groups of wider key cells (ids
 * 100..106), each tagged with the editor object.  Finally draws the 17-cell
 * text line that sits above the keyboard. */
void MapEditorInitGlyphKeyboard(void *editor);

/* Tear down the map editor's glyph keyboard: hide its sprite slots, clear the
 * 17-cell text line's sprite cell list and drop the focused slot. */
void MapEditorFreeGlyphKeyboard(void *editor);

/* Set up the map editor's entry-list screen: style the panel's text sprite, put
 * the 3D sprite engine on the shared screen layout, load the softkey CG, the
 * softkey_<region>.sc graphics named by the list's layout (looked up in
 * gSoftKeyLayouts), the softkey palette and tiles, the wallpaper, panel palettes
 * and the glyph pattern, then restore the engine that was current on entry. */
void MapEditorInitScreen(void *arg0);

/* Class-script action thunk: forward to deleting the main-screen wallpaper
 * sprites. */
void DeleteMainWallpaperSpritesEntry(void);

extern u16 **g3DSpriteEngineMain;
extern u16 **data_027e01d8;
extern u16 **gCur3DSpriteEngine;
/* Draw the map editor's entry list onto the main 3D sprite engine: a pulsing
 * highlight frame at the list's scroll position and then every object-name entry
 * of gMapEditObjectList as a centred tile row, eight pixels apart. */
void DrawMapEditList(MapEditList *list);

