/* Split from ov005_022141CC.c; original range 0x0221425C–0x022147AC. */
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

void func_ov005_0221425c(void){
s32 FX_Div(s32,s32);void DrawFrameBorder(s16,s16,s16,s16,u16,s32,s32);void AddSprite(s32,u16,u16,void *,s32);
s32 EaseInterpolate(s32,s32,s32,s16,s32);s32 Divide(s32,s32);void SetSpriteQuad(s32,s16,s16,s16,s16);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;extern M2C_UNK gRecordsMenuState;
s32 h,fy,fx;void *saved=gCur3DSpriteEngine;void *engine=g3DSpriteEngineMain;u8 *p; s32 a,b,c,d,x,y,t,u,v,w,n,z; ShakeList1425c list;
p=M2C_FIELD(&gRecordsMenuState,u8 **,8);
gCur3DSpriteEngine=engine;
if(M2C_FIELD(p,u16 *,0)&1){
fy=M2C_FIELD(p,s16 *,0x9a)<<12;fx=M2C_FIELD(p,s16 *,0x98)<<12;
h=(s64)(FX_Div(0x60000,fy)) * 0x6000LL +0x800 >>12;
z=Mul1425c(FX_Div(0x60000-h,fy-0x6000),fx);
a=h>>12;if(a>96)a=96;else if(a<1)a=1;
DrawFrameBorder(248,(z>>12)+25,2,a,(u16)(((0x140>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),0,2);
}
gCur3DSpriteEngine=g3DSpriteEngineSub;
AddSprite(120,176,(u16)(((0x140>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),gSpriteDesc64x8,0);
AddSprite(184,176,(u16)(((0x148>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),gSpriteDesc64x8,0);
AddSprite(248,176,(u16)(((0x150>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),gSpriteDesc8x8,0);
AddSprite(120,184,(u16)(((0x151>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),gSpriteDesc64x8,0);
AddSprite(184,184,(u16)(((0x159>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),gSpriteDesc64x8,0);
AddSprite(248,184,(u16)(((0x161>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),gSpriteDesc8x8,0);
if(M2C_FIELD(M2C_FIELD(&gRecordsMenuState,void **,8),s16 *,0x8e)!=-1){
list=*(ShakeList1425c *)data_ov005_02220048;
if(M2C_FIELD(&gRecordsMenuState,s16 *,0)==0){
M2C_FIELD(&gRecordsMenuState,s16 *,0)=6;
M2C_FIELD(&gRecordsMenuState,s16 *,6)=data_ov005_02220484;
{s32 index=M2C_FIELD(&gRecordsMenuState,s16 *,4);M2C_FIELD(&gRecordsMenuState,s16 *,2)=list.vals[index];M2C_FIELD(&gRecordsMenuState,s16 *,4)=index+1;}
if(M2C_FIELD(&gRecordsMenuState,s16 *,4)>=8)M2C_FIELD(&gRecordsMenuState,s16 *,4)=0;
}
M2C_FIELD(&gRecordsMenuState,s16 *,0)--;
data_ov005_02220484=EaseInterpolate(0,M2C_FIELD(&gRecordsMenuState,s16 *,2),M2C_FIELD(&gRecordsMenuState,s16 *,6),M2C_FIELD(&gRecordsMenuState,s16 *,0),6);
n=data_ov005_02220484;
a=((n<0?-n:n)>=2?n:n>2?2:n<-2?-2:n);y=gSinCosTable[1];b=((n<0?-n:n)>=2?n:n>2?2:n<-2?-2:n);x=gSinCosTable[0];c=((n<0?-n:n)>=2?n:n>2?2:n<-2?-2:n);d=((n<0?-n:n)>=2?n:n>2?2:n<-2?-2:n);
t=Divide(y<<4,d);u=Divide((-x)<<4,c);v=Divide(x<<4,b);w=Divide(y<<4,a);SetSpriteQuad(0,t,u,v,w);
AddSprite(204,0,(u16)(((0x162>>((*(Mode1425c **)gCur3DSpriteEngine)->shift))&1023)|0x6000),data_ov005_02220486,0);
}
gCur3DSpriteEngine=saved;
}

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

