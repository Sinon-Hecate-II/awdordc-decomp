/* Split from ov001_0217DC7C.c; original range 0x0217DC7C–0x0217DF44. */
#include "common.h"
static inline void GetSpriteXY(u32 *p,s32 *y,s32 *x){u32 v=*p;*y=v&255;*x=(v&0x1ff0000)>>16;}
static inline void SetSpriteXY(u32 *p,s32 y,s32 x){*p=(*p&0xfe00ff00)|(u8)y|((u32)(x<<23)>>7);}

/* Applies the map-list menu's current state: snaps the scroll position, plays
 * the move/bump sound, redraws the list, and schedules the scroll-snap callbacks
 * that finish the movement. */
void MapListHandleState(void) {
 extern M2C_UNK gMapListState;
 extern M2C_UNK MapListScrollUp,MapListScrollDown;
 s32 Ov001_GetScrollBarEvent(void);
 s32 Ov001_GetScrollBarHandlePos(void);
 s32 HardwareDivideRemainder(u16,s32);
 void Ov001_FreeSpriteObjects(void);
 void MapListRedrawInfoPanel(void);
 void MapList_UpdateStateFromRow(void);
 M2C_UNK Ov001_PlaySound(s32);
 s32 Ov001_AddTask(s32,s32,s32,s32);
 s32 remainder;
 if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,56))return;
 if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,65))--M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,65);
 switch(Ov001_GetScrollBarEvent()){
 case 1:M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,69)=1;return;
 case 2:
 if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,65))return;
 Ov001_FreeSpriteObjects();
 M2C_FIELD(&gMapListState,u16 *,4)=Ov001_GetScrollBarHandlePos()*145/55;
 MapListRedrawInfoPanel();M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,65)=4;return;
 case 3:
 M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,69)=0;
 M2C_FIELD(&gMapListState,u16 *,4)=Ov001_GetScrollBarHandlePos()*145/55;
 Ov001_PlaySound(19);MapListRedrawInfoPanel();
 remainder=HardwareDivideRemainder(M2C_FIELD(&gMapListState,u16 *,4),29);
 if(remainder==0){MapList_UpdateStateFromRow();return;}
 if(remainder<16){M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,56)=Ov001_AddTask(0,(s32)&MapListScrollUp,0,120);return;}
 M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,56)=Ov001_AddTask(0,(s32)&MapListScrollDown,0,120);return;
 case 4:
 if(M2C_FIELD(&gMapListState,u16 *,4)==0){
 if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,70))return;
 Ov001_PlaySound(9);M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,70)=1;return;}
 Ov001_PlaySound(19);
 M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,56)=Ov001_AddTask(0,(s32)&MapListScrollUp,0,120);return;
 case 6:
 if(M2C_FIELD(&gMapListState,u16 *,4)==145){
 if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,70))return;
 Ov001_PlaySound(9);M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,70)=1;return;}
 Ov001_PlaySound(19);
 M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,56)=Ov001_AddTask(0,(s32)&MapListScrollDown,0,120);return;
 case 5:case 7:M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,70)=0;return;
 default:return;
 }
}

/* Map-list screen exit step (back chosen): block its scroll bar, hold for a few
 * frames, then hand the step over to the screen's fade-out. */
void MapList_BeginExit(void) {
    M2C_UNK Ov001_BlockScrollBar();
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    M2C_UNK Ov001_StartDelay(M2C_UNK);
    extern M2C_UNK Ov001_FadeOutMapList;
    Ov001_BlockScrollBar();
    Ov001_StartDelay(8);
    Ov001_SetStepCallback(&Ov001_FadeOutMapList);
}

/* Wait for the map list's fade-in to finish, then fade the sub screen's BG0 and
 * the main screen's BG0/BG2/BG3 and OBJ out to white over eight frames and move
 * on to closing the screen. */
void Ov001_FadeOutMapList(void) {
    s32 Ov001_IsFadeActive(M2C_UNK);
    M2C_UNK Ov001_StartFade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK Ov001_CloseMapListScreen;

    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_SUB, OV001_BLEND_BG0, 8);
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_MAIN,
                    OV001_BLEND_BG0 | OV001_BLEND_BG2 | OV001_BLEND_BG3 | OV001_BLEND_OBJ, 8);
    Ov001_SetStepCallback(&Ov001_CloseMapListScreen);
}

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
