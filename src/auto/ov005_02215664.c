/* 2 functions from 0x02215664 to 0x02216518 (ov005), found by ds-decomp. */
#include "common.h"
typedef struct ScreenConfig02215664 { u16 values[6]; } ScreenConfig02215664;
extern u8 data_ov005_0222071c[],data_ov005_02220730[],data_ov005_02220744[],data_ov005_02220754[],data_ov005_02220764[],data_ov005_02220774[],data_ov005_02220784[],data_ov005_02220794[],data_ov005_022207a4[],data_ov005_022207b0[],data_ov005_022207c0[],data_ov005_022207c8[],data_ov005_022207dc[],data_ov005_022207e8[],data_ov005_022207f0[];
void *GetLocalizedFileName(void *);void OpenNarcArchive(void *);void LoadNarcFileDecompressed(void *,s32);void LoadNarcFileAndDrawTilemapBlock(void *,s32,s32,s32);void CloseNarcArchive(void);
void LoadFileToSpriteBuffer(void *,s32,s32);void LoadNarcFileToSpriteBuffer(void *,s32,s32);void LoadDecompressedFileTo(void *,s32);
void InitTextTiles(s32,s32,s32);void func_ov005_02214b98(void);s32 GetUiColor(s32);void Load3DSpritePattern(s32,s32,s32,s32);
void CreateMenuTextSprite(void *,s32,s32,s32,s32,s32,s32,void *,s32);void func_ov005_02214cdc(s32);void *Create3DSprite(void *);s32 GetSceneSpriteQuadTemplate(void *);void LoadSpriteResource(s32,s32,s32,s32);void LoadScenePanelGraphicsOnBothEngines(void);void RecordsMenu_DrawList(s32);

extern const u16 data_ov005_02220030[];
extern u8 gRecordsMenuState[],data_ov005_02220484[],gRecordSubBgId[];
extern s32 gCur3DSpriteEngine,g3DSpriteEngineMain,g3DSpriteEngineSub;
void LoadUiGraphicsBank(s32);void *HeapAllocBlock(s32);void GX_ReleaseBankGrants(void);
void GX_SetBankForBG(s32);void GX_SetBankForOBJ(s32);void GX_SetBankForSubBG(s32);void GX_SetBankForSubOBJ(s32);void GX_SetBankForBGExtPalette(s32);void GX_SetBankForBGExtPlttSub(s32);
void MI_CpuFill32(s32,void *,s32);s32 RecordsMenu_GetTrackCount(void);s32 RecordsMenu_IsRecordAvailable(s32);s32 RecordsMenu_IsSubRecordAvailable(s32);
s32 RandomIntRange(s32,s32);void FadeOutMusic(s32);void SetSoundRoomFileDirectory(void);void Apply3DSpriteLayout(void *);


void func_ov005_02215664(void *arg0){
volatile ScreenConfig02215664 first=*(const ScreenConfig02215664 *)(data_ov005_02220030+6);
volatile ScreenConfig02215664 second=*(const ScreenConfig02215664 *)data_ov005_02220030;
s32 i,j,k,t,saved;void *w;
LoadUiGraphicsBank(7);M2C_FIELD(gRecordsMenuState,u8 **,8)=HeapAllocBlock(0x188);GX_ReleaseBankGrants();GX_SetBankForBG(1);GX_SetBankForOBJ(2);GX_SetBankForSubBG(4);GX_SetBankForSubOBJ(8);GX_SetBankForBGExtPalette(16);GX_SetBankForBGExtPlttSub(128);MI_CpuFill32(0,M2C_FIELD(gRecordsMenuState,u8 **,8),0x188);
M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,0)=1;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,2)=-1;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,136)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,134)=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,136);M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u8 *,138)=0;
M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,144)=-1;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,142)=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,144);M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,140)=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,142);
M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,146)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,148)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,150)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,152)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,154)=RecordsMenu_GetTrackCount();M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,158)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,156)=0;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,160)=-1;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,226)=-1;
for(i=0;i<M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,154);i++){if(RecordsMenu_IsRecordAvailable(i)){M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,156)=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,156)+1;M2C_FIELD(gRecordsMenuState,u8 **,8)[i+162]=1;}else M2C_FIELD(gRecordsMenuState,u8 **,8)[i+162]=0;}
M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,4)=0;
i=0;if(M2C_FIELD(data_ov005_02220484,s16 *,236)!=-1)do{if(RecordsMenu_IsSubRecordAvailable(M2C_FIELD(gRecordSubBgId,s16 *,(u32)i*4))){M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8)+M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,4)*2,s16 *,6)=i;M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),u16 *,4)=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,4)+1;}i++;}while(M2C_FIELD(gRecordSubBgId,s16 *,(u32)i*4)!=-1);
for(i=0;i<M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,4)*2;i++){j=RandomIntRange(0,M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,4)-1);k=RandomIntRange(0,M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),s16 *,4)-1);t=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8)+j*2,s16 *,6);M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8)+j*2,s16 *,6)=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8)+k*2,s16 *,6);M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8)+k*2,s16 *,6)=t;}
FadeOutMusic(15);SetSoundRoomFileDirectory();
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;Apply3DSpriteLayout(&first);
{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|16;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|32;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|64;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|128;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|256;}w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,6)=(M2C_FIELD(w,u16 *,6)&~3)|0;w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,8)=(M2C_FIELD(w,u16 *,8)&~3)|1;w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,10)=(M2C_FIELD(w,u16 *,10)&~3)|2;w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,12)=(M2C_FIELD(w,u16 *,12)&~3)|3;{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~1);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~2);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~4);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=*reg|8;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~16);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~32);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~256);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~512);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~1024);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~2048);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~4096);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=*reg|8192;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~192)|64;}M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u8 *,81)=16;M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u8 *,82)=0;InitTextTiles(1,0,0);
OpenNarcArchive(GetLocalizedFileName(data_ov005_0222071c));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220730),M2C_FIELD(gCur3DSpriteEngine,s32 *,20));
LoadNarcFileAndDrawTilemapBlock(GetLocalizedFileName(data_ov005_02220744),M2C_FIELD(gCur3DSpriteEngine,s32 *,40),0,0);CloseNarcArchive();
LoadFileToSpriteBuffer(data_ov005_02220754,0,32);
M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=4;M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=2;
OpenNarcArchive(data_ov005_02220764);
LoadNarcFileDecompressed(data_ov005_02220774,M2C_FIELD(gCur3DSpriteEngine,s32 *,12));
LoadNarcFileAndDrawTilemapBlock(data_ov005_02220784,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),0,1);
LoadNarcFileToSpriteBuffer(data_ov005_02220794,32,32);CloseNarcArchive();
M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=1;func_ov005_02214b98();
LoadDecompressedFileTo(data_ov005_022207a4,M2C_FIELD(gCur3DSpriteEngine,s32 *,16)+0x2480);LoadDecompressedFileTo(data_ov005_022207b0,M2C_FIELD(gCur3DSpriteEngine,s32 *,16)+0x2500);
Load3DSpritePattern(0x1000,1,GetUiColor(9),2);
LoadFileToSpriteBuffer(data_ov005_022207c0,64,32);
Load3DSpritePattern(0x2800,6,GetUiColor(12),2);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+364,158,166,17,384,3,256,arg0,1);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+368,66,166,16,396,3,512,arg0,0);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+372,94,122,10,408,3,-1,arg0,0);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+376,130,122,11,416,3,-1,arg0,0);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+380,112,160,47,424,3,1,arg0,0);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+384,224,160,2,440,3,2,arg0,0);CreateMenuTextSprite(M2C_FIELD(gRecordsMenuState,u8 **,8)+388,20,160,49,456,3,1024,arg0,0);w=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),void **,372);j=M2C_FIELD(w,u32 *,64)&~0x3fc0000;t=(u16)(((u32)(M2C_FIELD(w,u8 *,89)<<28)>>28)+2);M2C_FIELD(w,u32 *,64)=j|((u32)(t<<24)>>6);M2C_FIELD(w,u8 *,90)=0;w=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),void **,364);j=M2C_FIELD(w,u32 *,64)&~0x3fc0000;t=(u16)(((u32)(M2C_FIELD(w,u8 *,89)<<28)>>28)+2);M2C_FIELD(w,u32 *,64)=j|((u32)(t<<24)>>6);M2C_FIELD(w,u8 *,90)=0;w=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),void **,368);j=M2C_FIELD(w,u32 *,64)&~0x3fc0000;t=(u16)(((u32)(M2C_FIELD(w,u8 *,89)<<28)>>28)+2);M2C_FIELD(w,u32 *,64)=j|((u32)(t<<24)>>6);M2C_FIELD(w,u8 *,90)=0;w=(void *)&gCur3DSpriteEngine;M2C_FIELD(w,s32 *,0)=g3DSpriteEngineSub;Apply3DSpriteLayout(&second);{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=(*reg&~16);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=(*reg&~32);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=(*reg&~64);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|128;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+0);*reg=*reg|256;}w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,6)=(M2C_FIELD(w,u16 *,6)&~3)|0;w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,8)=(M2C_FIELD(w,u16 *,8)&~3)|1;w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,10)=(M2C_FIELD(w,u16 *,10)&~3)|2;w=M2C_FIELD(gCur3DSpriteEngine,void **,0);M2C_FIELD(w,u16 *,12)=(M2C_FIELD(w,u16 *,12)&~3)|3;{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~1);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~2);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~4);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=*reg|8;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~16);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~32);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~256);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~512);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~1024);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~2048);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~4096);}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=*reg|8192;}{u16 *volatile reg=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+18);*reg=(*reg&~192)|64;}M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u8 *,81)=16;M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u8 *,82)=0;func_ov005_02214cdc(0);
OpenNarcArchive(GetLocalizedFileName(data_ov005_022207c8));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_022207dc),M2C_FIELD(gCur3DSpriteEngine,s32 *,28)+0x2800);CloseNarcArchive();
LoadDecompressedFileTo(data_ov005_022207e8,M2C_FIELD(gCur3DSpriteEngine,s32 *,28)+0x2c40);
LoadFileToSpriteBuffer(data_ov005_022207f0,0x2c0,32);
M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),void **,0x168)=Create3DSprite(arg0);
w=M2C_FIELD(M2C_FIELD(gRecordsMenuState,u8 **,8),void **,0x168);
M2C_FIELD(w,u8 *,88)=13;
j=gCur3DSpriteEngine;LoadSpriteResource(2,0,13,M2C_FIELD(j,s32 *,28)+0x2e40);
j=gCur3DSpriteEngine;LoadSpriteResource(2,2,13,M2C_FIELD(j,s32 *,48)+0x2e0);
M2C_FIELD(w,s32 *,68)=GetSceneSpriteQuadTemplate(w);
M2C_FIELD(w,u16 *,62)=0x172;
M2C_FIELD(w,u32 *,64)=(M2C_FIELD(w,u32 *,64)&~0x3fc0000)|0x5c0000;
M2C_FIELD(w,u16 *,60)=0xc00;
gCur3DSpriteEngine=saved;LoadScenePanelGraphicsOnBothEngines();RecordsMenu_DrawList(0);}

/* Creates the records screen's six list rows: each row's wide selectable
 * sprite on the left and its enable toggle on the right. */
void RecordsMenu_CreateRowSlots(void) {
    M2C_UNK SetSpriteSlotFrameRect(s32, s32, s32, s32);
    M2C_UNK SelectSpriteSlot(s32);
    M2C_UNK UnlockInactiveSpriteSlots(void);
    M2C_UNK AddSpriteSlot(s32, s32, M2C_UNK *, s32);
    extern M2C_UNK sRecordsRowSlotDef;
    extern M2C_UNK sRecordsToggleSlotDef;
    s32 row;
    s32 y;

    UnlockInactiveSpriteSlots();
    SetSpriteSlotFrameRect(0, -0x10, 0x100, -0x10);
    row = 0;
    y = 0x18;
    do {
        AddSpriteSlot(4, y, &sRecordsRowSlotDef, row);
        AddSpriteSlot(0xE0, y, &sRecordsToggleSlotDef, row);
        row += 1;
        y += 0x10;
    } while (row < 6);
    SelectSpriteSlot(0);
}
