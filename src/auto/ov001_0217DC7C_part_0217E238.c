/* Split from ov001_0217DC7C.c; original range 0x0217E238–0x0217E494. */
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
void MapListRedrawInfoPanel(void) {
    s32 HardwareDivide(u16, s32);
    void DrawMapInfoRowText(s32, s32);
    void DrawMapInfoRowIcon(s32, s32);
    void MapListUpdateRowSprites(void);
    M2C_UNK RequestMapPreviewUpdate();
    M2C_UNK CopyMapPreviewRows(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK TextPanel_ClearText(s32, M2C_UNK);
    M2C_UNK CloseTextPanel(s32);
    extern u16 gMapPreviewRowOffsets[];
    extern M2C_UNK gMapListState;
    s32 topRow;
    s32 row;
    s32 line;

    topRow = HardwareDivide(M2C_FIELD(&gMapListState, u16 *, OV001_MAP_LIST_SCROLL), OV001_MAP_LIST_ROW_HEIGHT);
    TextPanel_ClearText(M2C_FIELD(M2C_FIELD(&gMapListState, void **, OV001_MAP_LIST_OBJECT), s32 *, OV001_MAP_LIST_TEXT_PANEL), 0);
    row = topRow;
    line = 0;
    do {
        DrawMapInfoRowText(row, line);
        line += 1;
        row += 1;
    } while (line < 5);
    CopyMapPreviewRows(M2C_FIELD(M2C_FIELD(&gMapListState, void **, OV001_MAP_LIST_OBJECT), s32 *, OV001_MAP_LIST_BG_TILEMAP) + (gMapPreviewRowOffsets[topRow] * 2), 0, 0x1E, 0x13);
    line = 0;
    do {
        DrawMapInfoRowIcon(topRow, line);
        line += 1;
        topRow += 1;
    } while (line < 5);
    RequestMapPreviewUpdate();
    CloseTextPanel(M2C_FIELD(M2C_FIELD(&gMapListState, void **, OV001_MAP_LIST_OBJECT), s32 *, OV001_MAP_LIST_TEXT_PANEL));
    MapListUpdateRowSprites();
}

#pragma opt_common_subs off
/* Draws the text of one row of the map-list info panel at the given screen
 * line: the map name (row 0), a bar of '*' characters whose length is the map
 * size class (row 1), or one of the record's dotted 4-byte values (rows 3-5 and
 * 7-8, each gated by its presence flag).  Rows with nothing to show are skipped. */
void DrawMapInfoRowText(s32 row,s32 line){
void *GetCurrentMapRecord(void);
void DrawMapInfoString(u8*,s32);void DrawMapInfoDottedValue(void*,s32);
u8 *record=GetCurrentMapRecord();s32 barLength;u8 text[33];
switch((u32)row){
case 0:DrawMapInfoString(record+0x40,line);break;
case 1:
switch((u32)(record[0xe6]<<30)>>30){case 0:return;case 1:barLength=10;break;case 2:barLength=26;break;case 3:barLength=32;break;}
if(((u32)(record[0xe6]<<24)>>26)==1)barLength/=2;
MI_CpuFill8(text,0,33);MemSet(text,42,barLength);DrawMapInfoString(text,line);break;
case 3:if(record[0xf5])return;DrawMapInfoDottedValue(record+0xc0,line);break;
case 4:if(record[0xf5])return;DrawMapInfoDottedValue(record+0xf0,line);break;
case 5:if(record[0xf5])return;DrawMapInfoDottedValue(record+0xc4,line);break;
case 7:if(record[0xf6])return;DrawMapInfoDottedValue(record+0xc8,line);break;
case 8:if(record[0xf6])return;DrawMapInfoDottedValue(record+0xcc,line);break;
}
}

void DrawMapInfoRowIcon(s32 row, s32 slot);

#pragma opt_common_subs reset
/* Test whether a map-list choice can be taken with the current working save
 * slot: choices 0/1 need a slot that is not written, the choices that edit the
 * +0xc0/+0xc4 codes need those codes present (SAVE_SLOT_EMPTY_A clear) and the
 * ones that edit the +0xc8/+0xcc codes need the other pair present.  Choices
 * with no such requirement are always available. */
s32 IsMapListChoiceAvailable(u32 choice);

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
