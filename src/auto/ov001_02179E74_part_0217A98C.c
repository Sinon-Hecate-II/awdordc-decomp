/* Split from ov001_02179E74.c; original range 0x0217A98C–0x0217AE38. */
#include "common.h"
void MapSelectList_HandleIconRowChoice(void);

/* Hold the save screen for 120 frames: advance its timer once per frame, then
 * hand over to the step that fades the screen out. */
void Ov001_TickSaveDelay(void);

/* Enter the map-select list screen: allocate and initialise its list object,
 * load its backgrounds and row label sprites, create its text panel and scroll
 * task, then hand over to the fade-in step. */
void MapSelectList_Init(void);

/* Set up the map-select screen's graphics: load the list-background tilemap and
 * the step-31 background tiles into VRAM, upload the tilemap, then point the
 * layered background control registers at the new layers. */
void InitMapSelectGraphics(void);

/* Creates the map-select list's scroll bar: sets how far the list can scroll from
 * the number of maps, picks the bar's handle size, and places the handle at the
 * position that matches the list's current scroll. */
void MapSelectList_InitScrollBar(void);

#pragma opt_common_subs off
/* Create the map-select list's row sprites: up to MAPSELECT_ROWS row-label and
 * map-name objects, into whose first one the label and name tile sets are loaded;
 * the resulting tile words fill the list's label and name tile tables, and every
 * created row gets its priority bits set. */
void MapSelectList_InitRows(void);
#pragma opt_common_subs reset
/* Fade the map-select list screen in from white and show its planes: the sub
 * screen blends BG0, the main screen BG0/BG2/BG3 and the sprites. */
void MapSelectList_FadeIn(void);

/* Step that runs once the map-select list's fade-in has finished: wait for the
 * sub and main engine fades, then put up the shared back/confirm icon row and
 * hand over to the step that waits for it to slide in. */
void MapSelectList_FadeInDone(void);

/* Step that waits for the map-select list's icon row to finish sliding in,
 * then unlocks it and hands over to the list's input-update step. */
void MapSelectList_WaitIconRow(void);

/* Per-frame update step of the map-select list: poll and apply this frame's
 * input, then act on any icon-row choice latched during it. */
void MapSelectList_Update(void);

/* Polls the map-select list's touch rows and keys: a tapped/held row becomes the
 * selected map, A confirms, B cancels, and L/R or the D-pad scroll or switch the
 * list panel. */
void MapSelectList_PollInput(void);

/* Per-frame input handler for the map-select list: handles page jumps and
 * row-by-row scrolling, plays the cursor-move or bump sound, and schedules
 * the scroll-snap callback that finishes the scroll animation. */
void MapSelectList_HandleInput(void);

#pragma optimize_for_speed off
void MapSelectList_HandleIconRowChoice(void);
#pragma optimize_for_speed reset
/* Map-select list exit step (a map was chosen): lock the icon row, hold it for a
 * few frames, then hand the step over to the screen's fade-out. */
void MapSelectList_BeginExit(void) {
    M2C_UNK Ov001_LockIconRow();
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    M2C_UNK Ov001_StartDelay(M2C_UNK);
    extern M2C_UNK MapSelectList_FadeOut;
    Ov001_LockIconRow();
    Ov001_StartDelay(8);
    Ov001_SetStepCallback(&MapSelectList_FadeOut);
}

/* Fade the map-select list out: once the previous fade has finished, slide the
 * icon row away when a map was chosen (otherwise lock it), then start the white
 * fade over both screens and hand over to MapSelectList_Leave. */
void MapSelectList_FadeOut(void) {
    M2C_UNK Ov001_StartIconRowSlideOut();
    M2C_UNK Ov001_StartFade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK gMapSelectState;
    extern M2C_UNK MapSelectList_Leave;
    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, MAPSELECT_STATE_OBJ), u8 *, MAPSELECT_CHOSEN) != 0) {
        Ov001_StartIconRowSlideOut();
    } else {
        Ov001_LockIconRow();
    }
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_SUB, 1, 8);
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_MAIN, 0x1D, 8);
    Ov001_SetStepCallback(&MapSelectList_Leave);
}

#pragma optimization_level 4
#pragma opt_strength_reduction off
/* Leaves the map-select list: once the fades have finished, frees the list's
 * row sprites and loaded backgrounds and starts the selected map's preview,
 * the match, or the cancel path. */
void MapSelectList_Leave(void) {
extern s32 gMapSelectState,data_ov001_02193d9c;
extern s32 Ov001_OpenIconMenu,Ov001_OpenFriendListScreen,InitNameEntryScreen,Ov001_PrepareSaveSlotMenu;
s32 Ov001_IsFadeActive(s32);s32 Ov001_IsIconRowIdle(void);void *GetCurrentMapRecord(void);
s32 i; void *obj;
if(Ov001_IsFadeActive(1))return;
if(Ov001_IsFadeActive(0))return;
if(!Ov001_IsIconRowIdle())return;
Ov001_ReturnTaskNodeVeneer(1,M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4),s32 *,0x3c));
for(i=0;i<MAPSELECT_ROWS;i++){
obj=M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4)+i*4,void **,MAPSELECT_ROW_OBJS_A);if(obj)Ov001_ReleaseSprite(obj);
obj=M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4)+i*4,void **,MAPSELECT_ROW_OBJS_B);if(obj)Ov001_ReleaseSprite(obj);
}
Ov001_FreePanelBackground(M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4),void **,12));
Ov001_DestroyScrollBar();Ov001_FreeSpriteObjects();Ov001_FreeMessagePanel();FreeMapPreview();
Ov001_FreeFile(M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4),void **,4));
Ov001_FreeFile(M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4),void **,8));
Ov001_DisableVisiblePlanes(1,1);Ov001_DisableVisiblePlanes(0,29);
*(u32 *)0x04000010=0;*(u32 *)0x04000018=0;
if(M2C_FIELD(M2C_FIELD(&gMapSelectState,void **,4),u8 *,MAPSELECT_CHOSEN)==0){
Ov001_FreeFriendRoster();LoadSaveSlot(M2C_FIELD(GetCurrentMapRecord(),u8 *,0xf4));Ov001_SetNextScreenMode(2,0);Ov001_SetStepCallback(&Ov001_OpenIconMenu);
}else if(M2C_FIELD(&gMapSelectState,u8 *,0)==4){
Ov001_FreeFriendRoster();Ov001_SetNextScreenMode(0,1);Ov001_SetStepCallback(&Ov001_OpenFriendListScreen);
}else{
obj=M2C_FIELD(&gMapSelectState,void **,4);
Ov001_SetSaveMapName(M2C_FIELD(obj,void **,MAPSELECT_ENTRIES)+M2C_FIELD(obj,u8 *,MAPSELECT_INDEX)*MAPSELECT_ENTRY_SIZE);
Ov001_SetNextScreenMode(0,0);
obj=M2C_FIELD(&gMapSelectState,void **,4);
if(M2C_FIELD(M2C_FIELD(obj,void **,MAPSELECT_ENTRIES)+M2C_FIELD(obj,u8 *,MAPSELECT_INDEX)*MAPSELECT_ENTRY_SIZE,u8 *,MAPSELECT_ENTRY_FLAG)){
Ov001_SetNextScreenMode(0,1);Ov001_SetNameEntryMode(1,1);Ov001_SetStepCallback(&InitNameEntryScreen);
}else{
Ov001_SetNextScreenMode(0,1);Ov001_SetNameEntryMode(0,1);Ov001_SetStepCallback(&Ov001_PrepareSaveSlotMenu);
}
}
Ov001_FreeAlloc(&data_ov001_02193d9c);
}
/* Redraws the map-select list's visible rows: clears the row-name panel, draws
 * each visible map's name into it, points each row's label and name sprites at
 * that map's tiles, then closes the panel and lays the rows out again. */
void MapSelectList_Redraw(void) {
    s32 HardwareDivide(s32, u16); /* hardware divide unit: quotient */
    void MapSelectList_DrawMapName(s32, s32);
    M2C_UNK MapSelectList_SetRowTiles(s32, s32);
    M2C_UNK MapSelectList_PositionRows();
    M2C_UNK TextPanel_ClearText(M2C_UNK, M2C_UNK);
    M2C_UNK CloseTextPanel(M2C_UNK);
    extern M2C_UNK gMapSelectState;
    s32 visibleRows;
    s32 firstRow;
    s32 row;
    s32 mapIndex;

    mapIndex = HardwareDivide(M2C_FIELD(&gMapSelectState, u16 *, MAPSELECT_STATE_SCROLL), MAPSELECT_ROW_UNITS);
    visibleRows = M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, MAPSELECT_STATE_OBJ), u8 *, MAPSELECT_COUNT);
    TextPanel_ClearText(M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, MAPSELECT_STATE_OBJ), s32 *, MAPSELECT_TEXT_PANEL), 0);
    if (visibleRows > MAPSELECT_ROWS) {
        visibleRows = MAPSELECT_ROWS;
    }
    firstRow = mapIndex;
    row = 0;
    if (visibleRows > 0) {
        do {
            MapSelectList_DrawMapName(firstRow, row);
            row += 1;
            firstRow += 1;
        } while (row < visibleRows);
    }
    row = 0;
    if (visibleRows > 0) {
        do {
            MapSelectList_SetRowTiles(mapIndex, row);
            row += 1;
            mapIndex += 1;
        } while (row < visibleRows);
    }
    CloseTextPanel(M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, MAPSELECT_STATE_OBJ), s32 *, MAPSELECT_TEXT_PANEL));
    MapSelectList_PositionRows();
}

/* Draws the name of the map at list position `index` on row `row` of the
   map-select list: up to 16 characters on the first line and, when the name is
   longer, the next 16 on a second line 12 pixels below. */
void MapSelectList_DrawMapName(s32 index, s32 row) {
extern M2C_UNK gMapSelectState;
s32 StringLengthUpTo(u8 *,s32);
M2C_UNK MI_CpuFill8(void *,s32,s32);
M2C_UNK DrawTextRun(void *,s32,s32,s32,s32,u16 *,s32);
u16 buf[17];
s32 offset=index*MAPSELECT_ENTRY_SIZE;
s32 len=StringLengthUpTo(M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, 4),u8 **,MAPSELECT_ENTRIES)+offset,32);
s32 y=row*28;
s32 n,i;
void *ctx;
if(index>=M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, 4),u8 *,MAPSELECT_COUNT))return;
if(len<=16)y+=6;
MI_CpuFill8(buf,0,34);
n=len<=16?len:16;
i=0;
if(n>0){ctx=M2C_FIELD(&gMapSelectState, void **, 4);
do {buf[i]=M2C_FIELD(ctx,u8 **,MAPSELECT_ENTRIES)[offset+i];}while(++i<n);
}
DrawTextRun(M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, 4),void **,MAPSELECT_TEXT_PANEL),10,y,2,10,buf,1);
if(len<=16)return;
MI_CpuFill8(buf,0,34);
len-=16;
index=0;
if(len>0){ctx=M2C_FIELD(&gMapSelectState, void **, 4);
do {buf[index]=M2C_FIELD(ctx,u8 **,MAPSELECT_ENTRIES)[offset+index+16];}while(++index<len);
}
DrawTextRun(M2C_FIELD(M2C_FIELD(&gMapSelectState, void **, 4),void **,MAPSELECT_TEXT_PANEL),10,y+12,2,10,buf,1);
}

