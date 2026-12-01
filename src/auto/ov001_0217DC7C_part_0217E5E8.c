/* Split from ov001_0217DC7C.c; original range 0x0217E5E8–0x0217E67C. */
#include "common.h"
static inline void GetSpriteXY(u32 *p,s32 *y,s32 *x){u32 v=*p;*y=v&255;*x=(v&0x1ff0000)>>16;}
static inline void SetSpriteXY(u32 *p,s32 y,s32 x){*p=(*p&0xfe00ff00)|(u8)y|((u32)(x<<23)>>7);}

/* Applies the map-list menu's current state: snaps the scroll position, plays
 * the move/bump sound, redraws the list, and schedules the scroll-snap callbacks
 * that finish the movement. */
void MapListHandleState(void);

/* Map-list screen exit step (back chosen): block its scroll bar, hold for a few
 * frames, then hand the step over to the screen's fade-out. */
void MapList_BeginExit(void);

/* Wait for the map list's fade-in to finish, then fade the sub screen's BG0 and
 * the main screen's BG0/BG2/BG3 and OBJ out to white over eight frames and move
 * on to closing the screen. */
void Ov001_FadeOutMapList(void);

#pragma push
#pragma opt_strength_reduction off
void Ov001_CloseMapListScreen(void);
#pragma pop
/* Redraw the map list's info panel: work out the list's top row from its pixel
 * scroll position, redraw the five visible rows' text and icon sprites, copy the
 * matching slice of the list background into the map-preview tilemap, queue that
 * tilemap's upload and place the row sprites. */
void MapListRedrawInfoPanel(void);

#pragma opt_common_subs off
/* Draws the text of one row of the map-list info panel at the given screen
 * line: the map name (row 0), a bar of '*' characters whose length is the map
 * size class (row 1), or one of the record's dotted 4-byte values (rows 3-5 and
 * 7-8, each gated by its presence flag).  Rows with nothing to show are skipped. */
void DrawMapInfoRowText(s32 row,s32 line);

void DrawMapInfoRowIcon(s32 row, s32 slot);

#pragma opt_common_subs reset
/* Test whether a map-list choice can be taken with the current working save
 * slot: choices 0/1 need a slot that is not written, the choices that edit the
 * +0xc0/+0xc4 codes need those codes present (SAVE_SLOT_EMPTY_A clear) and the
 * ones that edit the +0xc8/+0xcc codes need the other pair present.  Choices
 * with no such requirement are always available. */
s32 IsMapListChoiceAvailable(u32 choice) {
    void *GetCurrentMapRecord();
    s32 available;
    void *record;

    record = GetCurrentMapRecord();
    available = 1;
    switch (choice) {
    default:
        break;
    case 7:
        if (M2C_FIELD(record, u8 *, SAVE_SLOT_EMPTY_A) == 0) {
            available = 0;
        }
        break;
    case 0:
    case 1:
        if ((u32) (u8) (M2C_FIELD(record, u8 *, SAVE_SLOT_STATUS_REL) + 0xFF) <= 1U) {
            available = 0;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (M2C_FIELD(record, u8 *, SAVE_SLOT_EMPTY_A) != 0) {
            available = 0;
        }
        break;
    case 9:
    case 10:
        if (M2C_FIELD(record, u8 *, SAVE_SLOT_EMPTY_B) != 0) {
            available = 0;
        }
        break;
    }
    return available;
}

void MapList_UpdateRowIcon(s32 arg0, s32 arg1, s32 arg2);

/* Draws a map name on the map-list info panel, wrapping onto a second line 12
 * pixels below: up to 16 characters per line (a shorter name is centred one line
 * further down), rendered through the panel's text context. */
void DrawMapInfoString(u8 *text,s32 line);

/* Draws one row of the map-list info panel's dotted 4-byte value (an address
 * or code) as "%3d.%3d.%3d.%3d." at the given panel line. */
void DrawMapInfoDottedValue(void *value, s32 line);

#pragma push
#pragma opt_strength_reduction off
void MapListUpdateRowSprites(void);
#pragma pop
