/* Split from ov005_022141CC.c; original range 0x022147AC–0x02214B98. */
#include "common.h"
#include "sound.h"
static inline void *SwitchEngine1425c(void *p){extern void *gCur3DSpriteEngine;void *old=gCur3DSpriteEngine;gCur3DSpriteEngine=p;return old;}
static inline s32 Mul1425c(s32 a,s32 b){return ((s64)a*b+2048)>>12;}
typedef struct {s16 vals[8];} ShakeList1425c;
typedef struct {u16 pad:13,shift:2,last:1;} Mode1425c;
extern void *g3DSpriteEngineSub;
extern u8 gSpriteDesc64x8[],gSpriteDesc8x8[],data_ov005_02220486[];
extern s16 data_ov005_02220048[8],data_ov005_02220484,gSinCosTable[];
#define RECORDS_SCREEN ((RecordsScreen *)M2C_FIELD(&gRecordsMenuState, void **, 8))

/* Move the records list's top visible row down one, stopping when only the last
 * full page (six rows) would remain; plays the select sound when it moves. */
s32 RecordsMenu_ScrollDown(void);

/* Page the records list down by one screen: move its top visible row down six,
 * stop at the last full page, and return how many rows it actually moved. */
s16 RecordsMenu_PageDown(void);

void func_ov005_0221425c(void);

/* Draw one row of the records list: the row number, its colour bar (greyed out
 * when the record is locked and highlighted when it is the cursor's record) and
 * the 2x2 icon that marks a completed record. */
void RecordsMenu_DrawRow(s32 row,s32 record) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain; extern M2C_UNK gRecordsMenuState;
s32 RecordsMenu_IsRecordAvailable(s32); void *RecordsMenu_GetRecord(s32);
void DrawTilemapNumber(s32,s16,void *,s32,s32,s32);
void DrawLocalizedTextLine(s32,s16,s32,u32,s32,s32,u16);
void FillTileRect(void *,s32,s32,u16,s32);
s32 mode; u32 color; s32 barTile; void *saved; u16 iconTile;
barTile=(row+1)*50+0x134;saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
if(RecordsMenu_IsRecordAvailable(record)) {
color=M2C_FIELD(RecordsMenu_GetRecord(record),u32 *,4);
if(RECORDS_SCREEN->highlighted==record)mode=9;else mode=0;
} else {color=0x43000000; mode=3;}
DrawTilemapNumber(3,(s16)(row+3),M2C_FIELD(gCur3DSpriteEngine,void **,0x24),record+1,0x2000,mode);
DrawLocalizedTextLine(5,(s16)(row+3),1,color,0x2000,mode,(u16)barTile);
iconTile=RECORDS_SCREEN->enabled[record]?0x124:0x128;
FillTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x38+(row+3)*64,2,2,iconTile,0);
gCur3DSpriteEngine=saved;
}

/* Redraw the records screen's list: clear the 32x12 cell area, draw the visible
 * rows (seven when the scroll position is half a row off, six otherwise), then
 * redraw the selectable and total counters at the bottom. */
void RecordsMenu_DrawList(s32 scroll) {
void ClearTileRect(void *,s32,s32);void DrawTilemapNumber(s32,s16,void *,s32,s32,s32);void DrawTextToTilemap(s32,s16,void *,s32,s32,s32);s32 GetValueSeparatorText(void);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;extern M2C_UNK gRecordsMenuState;
s32 drawn,recordEven,recordOdd,rowEven,rowOdd,drawnEven;void *saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
ClearTileRect((u8 *)M2C_FIELD(g3DSpriteEngineMain,void **,0x24)+0xc0,0x20,12);
if(scroll&1){
drawn=0;recordOdd=scroll>>1;rowOdd=-1;
do{RecordsMenu_DrawRow(rowOdd,recordOdd);drawn++;recordOdd++;rowOdd+=2;}while(drawn<7);
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x80,32,1);
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x3c0,32,1);
}else{
drawnEven=0;rowEven=0;recordEven=scroll>>1;
do{RecordsMenu_DrawRow(rowEven,recordEven);drawnEven++;recordEven++;rowEven+=2;}while(drawnEven<6);
}
DrawTilemapNumber(27,1,M2C_FIELD(gCur3DSpriteEngine,void **,0x24),((RecordsScreen *)M2C_FIELD(&gRecordsMenuState,void **,8))->selectable,0x2000,0);
DrawTextToTilemap(28,1,M2C_FIELD(gCur3DSpriteEngine,void **,0x24),GetValueSeparatorText(),0x2000,0);
DrawTilemapNumber(30,1,M2C_FIELD(gCur3DSpriteEngine,void **,0x24),((RecordsScreen *)M2C_FIELD(&gRecordsMenuState,void **,8))->count,0x2000,0);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
gCur3DSpriteEngine=saved;
}

/* Advance the records screen's fade list cursor and start the main and/or sub screen
 * fade when the record it moves to has a different background id than the previous
 * one.  Does nothing while a fade or a menu action is running. */
void RecordsMenu_AdvanceFadeRecord(s32 enabled) {
    extern M2C_UNK gRecordsMenuState;
    extern s16 gRecordMainBgId[], gRecordSubBgId[];
    RecordsScreen *screen;
    s32 previous, current;
    s16 *list;

    if (!enabled) return;
    screen = M2C_FIELD(&gRecordsMenuState, RecordsScreen **, 8);
    if (screen->fadeTop != 0 || screen->fadeBottom != 0) return;
    if (screen->fadeCount <= 0) return;
    previous = screen->fadeCursor;
    list = screen->fadeList;
    screen->fadeCursor = previous + 1;
    screen = M2C_FIELD(&gRecordsMenuState, RecordsScreen **, 8);
    if (screen->fadeCursor >= screen->fadeCount) screen->fadeCursor = 0;
    screen = M2C_FIELD(&gRecordsMenuState, RecordsScreen **, 8);
    current = screen->fadeCursor;
    if (previous == -1) {
        if (gRecordMainBgId[list[current] * 2] != -1) screen->fadeTop = 16;
    } else if (gRecordMainBgId[list[previous] * 2] != gRecordMainBgId[list[current] * 2]) {
        screen->fadeTop = 16;
    }
    if (gRecordSubBgId[list[previous] * 2] != gRecordSubBgId[list[current] * 2])
        ((RecordsScreen *)M2C_FIELD(&gRecordsMenuState, RecordsScreen **, 8))->fadeBottom = 16;
}

void func_ov005_02214b98(void);

#pragma schedule off
void func_ov005_02214cdc(void);
#pragma schedule on
/* Rebuilds the records screen's shuffled list of available records: collects the
   indices of every available, enabled record, shuffles them, and, when firstRecord
   is not -1, moves that record to the front; then resets the list cursor. */
void RecordsMenu_ShuffleList(s32 firstRecord);

/* Select records-list entry `record`: play its track, mark it highlighted and arm
 * the pending action's delay (tab 0 has none), then redraw the list. */
void RecordsMenu_SelectRecord(s32 record);

/* Records tab 2 (the sorted list): picking a record selects it, or, when it is the
 * selected one already, toggles it off.  Tabs 0 and 1 only select it.  Selecting
 * reshuffles the enabled-record list so the record comes first, and then starts the
 * pending action on it. */
void RecordsMenu_HandlePick(s32 record);

/* Records screen D-pad up.  On tab 0 (the full list) move the highlight one
 * record up, skipping locked records and wrapping back to the current highlight
 * at the top of the table; tabs 1 and 2 step their enabled-only and shuffled
 * lists instead. */
void RecordsMenu_SelectPrevious(s16 record);

