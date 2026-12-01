/* Split from ov001_0217DC7C.c; original range 0x0217DF44–0x0217E238. */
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
void Ov001_CloseMapListScreen(void) {
extern M2C_UNK gMapListState, data_ov001_0219085c, data_ov001_02193db4;
extern M2C_UNK GX_LoadOBJPltt,InitNameEntryScreen,func_ov001_0217bf84,Ov001_OpenWfcConnectScreen,Ov001_ReopenMapListScreen,Ov001_OpenAccessPointMenu,Ov001_OpenIconMenu;
s32 Ov001_IsFadeActive(s32);
void *GetCurrentMapRecord(void);
s32 CountSetBits(void *);
s32 i,n; u8 *p;
if(Ov001_IsFadeActive(1))return;
if(Ov001_IsFadeActive(0))return;
Ov001_ReturnTaskNodeVeneer(0,M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,0));
Ov001_ReturnTaskNodeVeneer(1,M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,60));
for(i=0;i<7;i++)Ov001_ReleaseSprite(M2C_FIELD((u8 *)M2C_FIELD(&gMapListState,void **,8)+i*4,s32 *,24));
if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,52))Ov001_ReleaseSprite(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,52));
Ov001_DestroyScrollBar();Ov001_FreePageBackground(0);Ov001_FreeSpriteObjects();
if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,64)!=12)Ov001_FreeMessagePanel();
FreeMapPreview();
Ov001_FreeFile(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),s32 *,8));
for(i=0;i<2;i++)Ov001_FreeFile(M2C_FIELD((u8 *)M2C_FIELD(&gMapListState,void **,8)+i*4,s32 *,12));
Ov001_LoadAsset(&data_ov001_0219085c,&GX_LoadOBJPltt);
Ov001_DisableVisiblePlanes(1,1);Ov001_DisableVisiblePlanes(0,29);
*(volatile u32*)0x04000010=0;*(volatile u32*)0x04000018=0;
*(volatile u16*)0x0400000c=(*(volatile u16*)0x0400000c&0x43)|0xe10;
switch((u32)M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,64)){
case 0:case 1:Ov001_SetNameEntryMode();Ov001_SetNextScreenMode(2,0);Ov001_SetStepCallback(&InitNameEntryScreen);break;
case 4:case 5:case 6:case 9:case 10:
n=M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,64)-4;
if(M2C_FIELD(M2C_FIELD(&gMapListState,void **,8),u8 *,64)>=9)n-=2;
Ov001_SetNextScreenMode(2,0);Ov001_SetNameEntryMode(n,0);Ov001_SetStepCallback(&func_ov001_0217bf84);break;
case 11:p=GetCurrentMapRecord();p[0xd0]=CountSetBits(p+0xf0);
if(p[0xf5]){MI_CpuFill8(p+0xc0,0,4);MI_CpuFill8(p+0xc4,0,4);MI_CpuFill8(p+0xf0,0,4);p[0xd0]=0;}
if(p[0xf6])MI_CpuFill8(p+0xc8,0,8);
Ov001_SetNextScreenMode(2,0);Ov001_SetNameEntryMode(0,0);Ov001_SetStepCallback(&Ov001_OpenWfcConnectScreen);break;
case 12:Ov001_SetNextScreenMode(0,0);Ov001_SetStepCallback(&Ov001_ReopenMapListScreen);break;
case 13:if(M2C_FIELD(&gMapListState,u8 *,1)==0){Ov001_SetNextScreenMode(2,1);Ov001_SetStepCallback(&Ov001_OpenAccessPointMenu);}
else{p=GetCurrentMapRecord();LoadSaveSlot(p[0xf4]);Ov001_SetNextScreenMode(0,1);Ov001_SetStepCallback(&Ov001_OpenIconMenu);}break;
}
Ov001_FreeAlloc(&data_ov001_02193db4);
}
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
