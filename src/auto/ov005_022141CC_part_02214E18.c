/* Split from ov005_022141CC.c; original range 0x02214E18–0x02215168. */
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

void func_ov005_02214b98(void);

#pragma schedule off
void func_ov005_02214cdc(void);
#pragma schedule on
/* Rebuilds the records screen's shuffled list of available records: collects the
   indices of every available, enabled record, shuffles them, and, when firstRecord
   is not -1, moves that record to the front; then resets the list cursor. */
void RecordsMenu_ShuffleList(s32 firstRecord) {
extern M2C_UNK gRecordsMenuState;
s32 RecordsMenu_IsRecordAvailable(s32); s32 RandomIntRange(s32,s32);
s32 i; s16 slotA,slotB,tmp;
RECORDS_SCREEN->listCount=0;
for(i=0;i<RECORDS_SCREEN->count;i++){
if(RecordsMenu_IsRecordAvailable(i)&&RECORDS_SCREEN->enabled[i]==1){
RECORDS_SCREEN->list[RECORDS_SCREEN->listCount]=i;
RECORDS_SCREEN->listCount++;
}}
for(i=0;i<RECORDS_SCREEN->listCount*2;i++){
slotA=RandomIntRange(0,RECORDS_SCREEN->listCount-1);
slotB=RandomIntRange(0,RECORDS_SCREEN->listCount-1);
tmp=RECORDS_SCREEN->list[slotA];
RECORDS_SCREEN->list[slotA]=RECORDS_SCREEN->list[slotB];
RECORDS_SCREEN->list[slotB]=tmp;
}
if(firstRecord!=-1)for(i=0;i<RECORDS_SCREEN->listCount;i++){
s16 v=RECORDS_SCREEN->list[i];
if(firstRecord==v){void *p=M2C_FIELD(&gRecordsMenuState,void *volatile *,8);tmp=M2C_FIELD(p,s16 *,0xe6);M2C_FIELD(p,s16 *,0xe6)=v;RECORDS_SCREEN->list[i]=tmp;}
}
RECORDS_SCREEN->listCursor=0;
}

/* Select records-list entry `record`: play its track, mark it highlighted and arm
 * the pending action's delay (tab 0 has none), then redraw the list. */
void RecordsMenu_SelectRecord(s32 record) {
void *RecordsMenu_GetRecord(s32);
extern M2C_UNK gRecordsMenuState;
StartMusicTrack(((RecordTrack *)RecordsMenu_GetRecord(record))->trackId);
RECORDS_SCREEN->highlighted=record;
if(RECORDS_SCREEN->tab==0)
RECORDS_SCREEN->actionTimer=-1;
else RECORDS_SCREEN->actionTimer=((RecordTrack *)RecordsMenu_GetRecord(record))->length+RECORDS_ACTION_DELAY;
RecordsMenu_DrawList(RECORDS_SCREEN->scrollGoal);
}

/* Records tab 2 (the sorted list): picking a record selects it, or, when it is the
 * selected one already, toggles it off.  Tabs 0 and 1 only select it.  Selecting
 * reshuffles the enabled-record list so the record comes first, and then starts the
 * pending action on it. */
void RecordsMenu_HandlePick(s32 record) {
s32 RecordsMenu_IsRecordAvailable(s32);
void RecordsMenu_BeginAction(s32,s32);
extern M2C_UNK gRecordsMenuState;
switch(M2C_FIELD(M2C_FIELD(&gRecordsMenuState,void **,8),s16 *,0x92)) {
case 0: case 1:
if(RecordsMenu_IsRecordAvailable(record))RecordsMenu_BeginAction(record,1);
break;
case 2:
if(RecordsMenu_IsRecordAvailable(record)&&M2C_FIELD((char *)M2C_FIELD(&gRecordsMenuState,void **,8)+record,u8 *,0xa2)==1) {
RecordsMenu_ShuffleList(record);
RecordsMenu_BeginAction(M2C_FIELD((s16 *)M2C_FIELD(&gRecordsMenuState,void **,8)+M2C_FIELD(M2C_FIELD(&gRecordsMenuState,void **,8),s16 *,0xe2),s16 *,0xe6),1);
} else if(RecordsMenu_IsRecordAvailable(record)&&M2C_FIELD((char *)M2C_FIELD(&gRecordsMenuState,void **,8)+record,u8 *,0xa2)==0) {
RecordsMenu_ShuffleList(-1);
M2C_FIELD(M2C_FIELD(&gRecordsMenuState,void **,8),s16 *,0xe2)=-1;
RecordsMenu_BeginAction(record,1);
}
break;
}
}

/* Records screen D-pad up.  On tab 0 (the full list) move the highlight one
 * record up, skipping locked records and wrapping back to the current highlight
 * at the top of the table; tabs 1 and 2 step their enabled-only and shuffled
 * lists instead. */
void RecordsMenu_SelectPrevious(s16 record) {
 s32 RecordsMenu_IsRecordAvailable(s32);
 void RecordsMenu_BeginAction(s32,s32);
 void RecordsMenu_SelectPreviousEnabled(s16);
 void RecordsMenu_SelectPreviousInList(s16);
 extern M2C_UNK gRecordsMenuState;
 switch (RECORDS_SCREEN->tab) {
 case 0:
 RECORDS_SCREEN->highlighted = record;
 do {
 record--;
 if (record == -1) {
 record = RECORDS_SCREEN->highlighted;
 break;
 }
 } while (!RecordsMenu_IsRecordAvailable(record));
 RecordsMenu_BeginAction(record, 1); break;
 case 1: RecordsMenu_SelectPreviousEnabled(record); break;
 case 2: RecordsMenu_SelectPreviousInList(record); break;
 }
}

