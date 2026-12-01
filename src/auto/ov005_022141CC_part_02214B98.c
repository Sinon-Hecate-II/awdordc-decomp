/* Split from ov005_022141CC.c; original range 0x02214B98–0x02214E18. */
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
void RecordsMenu_DrawRow(s32 row,s32 record);

/* Redraw the records screen's list: clear the 32x12 cell area, draw the visible
 * rows (seven when the scroll position is half a row off, six otherwise), then
 * redraw the selectable and total counters at the bottom. */
void RecordsMenu_DrawList(s32 scroll);

/* Advance the records screen's fade list cursor and start the main and/or sub screen
 * fade when the record it moves to has a different background id than the previous
 * one.  Does nothing while a fade or a menu action is running. */
void RecordsMenu_AdvanceFadeRecord(s32 enabled);

void func_ov005_02214b98(void) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
extern M2C_UNK data_ov005_02221304,data_ov005_02220658,data_ov005_02220670,data_ov005_02220688,data_ov005_022206a0,data_ov005_022206b8;
extern s16 gRecordMainBgId[];
void OpenNarcArchive(void *);void LoadNarcFileDecompressed(void *,s32);void LoadNarcFileAndDrawTilemapBlock(void *,s32,s32,s32);void LoadNarcFileToBGExtPltt(void *,s32,s32,s32);
void CloseNarcArchive(void);void SetFileDirectory(void *);void SetSoundRoomFileDirectory(void);
void *BuildMapBackgroundNarcName(s32);void *BuildMapBackgroundCgName(s32);void *BuildMapBackgroundScName(s32);void *BuildMapBackgroundClName(s32);
void *saved=(unsigned short)gCur3DSpriteEngine; void *engine=*(void *volatile *)&g3DSpriteEngineMain; void *p=M2C_FIELD(&data_ov005_02221304,void **,8);s32 id;
gCur3DSpriteEngine=engine;
if(M2C_FIELD(p,s16 *,2)==-1 || (id=gRecordMainBgId[M2C_FIELD((u8 *)p+M2C_FIELD(p,s16 *,2)*2,s16 *,6)*2])==-1) {
OpenNarcArchive(&data_ov005_02220658);
LoadNarcFileDecompressed(&data_ov005_02220670,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x18));
LoadNarcFileAndDrawTilemapBlock(&data_ov005_02220688,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x2c),0,0);
LoadNarcFileToBGExtPltt(&data_ov005_022206a0,3,0,0x200);CloseNarcArchive();
} else {
SetFileDirectory(&data_ov005_022206b8);
OpenNarcArchive(BuildMapBackgroundNarcName(id));
LoadNarcFileDecompressed(BuildMapBackgroundCgName(id),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x18));
LoadNarcFileDecompressed(BuildMapBackgroundScName(id),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x2c));
LoadNarcFileToBGExtPltt(BuildMapBackgroundClName(id),3,0,0x200);CloseNarcArchive();
SetSoundRoomFileDirectory();
}
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=8;
gCur3DSpriteEngine=saved;
}

#pragma schedule off
void func_ov005_02214cdc(void) {
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern M2C_UNK gRecordsMenuState, data_ov005_022206c0, data_ov005_022206d8, data_ov005_022206ec, data_ov005_02220700, data_ov005_02220714;
    extern s16 gRecordSubBgId[];
    void OpenNarcArchive(void *);
    void LoadNarcFileDecompressed(void *, s32);
    void LoadNarcFileAndDrawTilemapBlock(void *, s32, s32, s32);
    void LoadNarcFileToBGExtPltt(void *, s32, s32, s32);
    void SetFileDirectory(void *);
    void *BuildMapBackgroundNarcName(s32);
    void *BuildMapBackgroundCgName(s32);
    void *BuildMapBackgroundScName(s32);
    void *BuildMapBackgroundClName(s32);
    void *saved = gCur3DSpriteEngine;
    void *engine = *(void *volatile *)&g3DSpriteEngineSub;
    void *p;
    s16 selected;
    s32 none;
    p = M2C_FIELD(&gRecordsMenuState, void **, 8);
    *(void *volatile *)&gCur3DSpriteEngine = engine;
    selected = M2C_FIELD(p, s16 *, 2);
    none = -1;
    if ((u16)selected == (u16)none) {
        OpenNarcArchive(&data_ov005_022206c0);
        LoadNarcFileDecompressed(&data_ov005_022206d8, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x18));
        LoadNarcFileAndDrawTilemapBlock(&data_ov005_022206ec, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C), 0, 0);
        LoadNarcFileToBGExtPltt(&data_ov005_02220700, 3, 0, 512);
        CloseNarcArchive();
    } else {
        s32 id = gRecordSubBgId[M2C_FIELD(p + selected * 2, s16 *, 6) * 2];
        SetFileDirectory(&data_ov005_02220714);
        OpenNarcArchive(BuildMapBackgroundNarcName(id));
        LoadNarcFileDecompressed(BuildMapBackgroundCgName(id), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x18));
        LoadNarcFileDecompressed(BuildMapBackgroundScName(id), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C));
        LoadNarcFileToBGExtPltt(BuildMapBackgroundClName(id), 3, 0, 512);
        CloseNarcArchive();
        SetSoundRoomFileDirectory();
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 8;
    gCur3DSpriteEngine = saved;
}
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

