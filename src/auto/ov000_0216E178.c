/* 7 functions from 0x0216E178 to 0x0216ECC8 (ov000), found by ds-decomp. */
#include "common.h"
#include "sound.h"
#include "battle_map.h"
#include "battle_map.h"
#include "battle_map.h"
typedef struct MenuDisplayConfig { u16 fields[6]; } MenuDisplayConfig;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_ov000_0216e178(void *arg0) {
extern s32 gArmyInfoState; extern void **gCurrentMap; extern void *gCur3DSpriteEngine; extern void *g3DSpriteEngineMain; extern void *g3DSpriteEngineSub; extern u16 data_ov000_021adcfc[];
s32 HeapAllocBlock(s32); s32 GetCurrentMapPlayerCount(void); s32 GetPlayerRecordArmyId(s32);
void ArmyInfo_ApplySelection(void);void ArmyInfo_RedrawContents(void);void ArmyInfo_SelectPlayer(s32); void *GetLocalizedFileName(void *); void *GetArmyStateTiles(s32);void *GetArmyIconPalette(s32);s32 GetUnitIconTileCount(void);void *GetUnitIconTileTable(void);void *Main_GetArmyPalette(s32);s32 GetUiColor(s32);
extern u8 data_ov000_021b88e8[];extern u8 data_ov000_021b88fc[];extern u8 data_ov000_021b890c[];extern u8 data_ov000_021b8924[];extern u8 data_ov000_021b8934[];extern u8 data_ov000_021b8948[];extern u8 data_ov000_021b8958[];extern u8 data_ov000_021b896c[];extern u8 data_ov000_021b897c[];extern u8 data_ov000_021b898c[];extern u8 data_ov000_021b89a0[];s32 i,n,t; void *p,*dest,*old; volatile MenuDisplayConfig a,b;
a=*(MenuDisplayConfig*)&data_ov000_021adcfc[9];b=*(MenuDisplayConfig*)&data_ov000_021adcfc[3];gArmyInfoState=HeapAllocBlock(36);GX_ReleaseBankGrants();GX_SetBankForBG(1);GX_SetBankForOBJ(2);GX_SetBankForSubBG(4);GX_SetBankForSubOBJ(8);GX_SetBankForBGExtPalette(16);GX_SetBankForObjExtPalette(32);GX_SetBankForBGExtPlttSub(128);GX_SetBankForOBJExtPlttSub(256);
M2C_FIELD(gArmyInfoState,u8*,16)=0;M2C_FIELD(gArmyInfoState,u8*,17)=0;M2C_FIELD(gArmyInfoState,u16*,18)=12;M2C_FIELD(gArmyInfoState,u16*,20)=0;M2C_FIELD(gArmyInfoState,u8*,12)=0;
n=0;for(i=0;i<GetCurrentMapPlayerCount();i++){p=(u8*)*gCurrentMap+0x67a4+(i+1)*140;if(M2C_FIELD(p,u8*,30)&&!M2C_FIELD(p,u8*,25)){M2C_FIELD(gArmyInfoState,u8*,n)=i+1;M2C_FIELD(gArmyInfoState,u8*,n+8)=M2C_FIELD(*gCurrentMap,u8*,0x67c1+(i+1)*140);M2C_FIELD(gArmyInfoState,u8*,n+4)=GetPlayerRecordArmyId(i+1);n++;M2C_FIELD(gArmyInfoState,u8*,12)++;}}
for(i=0;i<M2C_FIELD(gArmyInfoState,u8*,12);i++)if(M2C_FIELD(arg0,s16*,108)==M2C_FIELD(gArmyInfoState,u8*,i))ArmyInfo_SelectPlayer(i);
old=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;Apply3DSpriteLayout(&a);
{u16 *volatile q00; q00=*(u16**)gCur3DSpriteEngine;*q00=*q00|16;}
{u16 *volatile q01; q01=*(u16**)gCur3DSpriteEngine;*q01=*q01|32;}
{u16 *volatile q02; q02=*(u16**)gCur3DSpriteEngine;*q02=*q02|64;}
{u16 *volatile q03; q03=*(u16**)gCur3DSpriteEngine;*q03=*q03|128;}
{u16 *volatile q04; q04=*(u16**)gCur3DSpriteEngine;*q04=*q04|256;}
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,6)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,6)&~3)|0;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,8)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,8)&~3)|1;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,10)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,10)&~3)|2;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,12)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,12)&~3)|3;
{u16 *volatile q05; q05=(u16*)((u8*)*(void**)gCur3DSpriteEngine+18);*q05=*q05&~192;}M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,81)=0;M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,82)=0;M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,83)=0;InitTextTiles(1,0,0);SetArmyInfoFileDirectory();OpenNarcArchive(GetLocalizedFileName(&data_ov000_021b88e8));LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov000_021b88fc),M2C_FIELD(g3DSpriteEngineMain,void**,20));LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov000_021b890c),M2C_FIELD(g3DSpriteEngineMain,void**,40));CloseNarcArchive();LoadFileToSpriteBuffer(&data_ov000_021b8924,0,32);M2C_FIELD(gCur3DSpriteEngine,u8*,70)|=1;M2C_FIELD(gCur3DSpriteEngine,u8*,70)|=2;M2C_FIELD(gCur3DSpriteEngine,u8*,70)|=4;LoadDecompressedFileTo(&data_ov000_021b8934,(u8*)M2C_FIELD(g3DSpriteEngineMain,void**,28)+0x2e00);LoadFileToSpriteBuffer(&data_ov000_021b8948,0x2c0,32);
for(i=0,t=0x160;i<M2C_FIELD(gArmyInfoState,u8*,12);i++,t+=4){p=(u8*)*gCurrentMap+0x67a4+M2C_FIELD(gArmyInfoState,u8*,i)*140;dest=(u8*)M2C_FIELD(g3DSpriteEngineMain,void**,28)+(t<<5);MI_CpuCopy32(GetArmyStateTiles(M2C_FIELD(p,u8*,39)),dest,128);CopyToObjPaletteShadow(GetArmyIconPalette(M2C_FIELD(p,u8*,29)),(i+23)<<5,32);}
CreateMenuTextSprite(gArmyInfoState+24,220,0,15,320,3,256,arg0,1);CreateMenuTextSprite(gArmyInfoState+28,160,0,14,328,3,512,arg0,0);CreateMenuTextSprite(gArmyInfoState+24,224,160,2,336,3,2,arg0,0);
t=GetUnitIconTileCount()<<5;dest=(u8*)M2C_FIELD(g3DSpriteEngineMain,void**,28)+0x36a0;MI_CpuCopy32(GetUnitIconTileTable(),dest,t);CopyToObjPaletteShadow(Main_GetArmyPalette(1),0x360,128);LoadScenePanelPalette(1);Load3DSpritePattern(4096,1,GetUiColor(9),2);CreateMainWallpaperSprite(3,15,3);
gCur3DSpriteEngine=g3DSpriteEngineSub;Apply3DSpriteLayout(&b);{u16 *volatile q10; q10=*(u16**)gCur3DSpriteEngine;*q10=*q10|16;}
{u16 *volatile q11; q11=*(u16**)gCur3DSpriteEngine;*q11=*q11|32;}
{u16 *volatile q12; q12=*(u16**)gCur3DSpriteEngine;*q12=*q12|64;}
{u16 *volatile q13; q13=*(u16**)gCur3DSpriteEngine;*q13=*q13|128;}
{u16 *volatile q14; q14=*(u16**)gCur3DSpriteEngine;*q14=*q14|256;}
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,6)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,6)&~3)|0;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,8)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,8)&~3)|1;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,10)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,10)&~3)|2;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,12)=(M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,12)&~3)|3;
{u16 *volatile q15; q15=(u16*)((u8*)*(void**)gCur3DSpriteEngine+18);*q15=*q15&~192;}M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,81)=0;M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,82)=0;M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,83)=0;InitTextTiles(1,0,0);SetArmyInfoFileDirectory();OpenNarcArchive(GetLocalizedFileName(&data_ov000_021b8958));LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov000_021b896c),M2C_FIELD(g3DSpriteEngineSub,void**,20));CloseNarcArchive();LoadFileToSpriteBuffer(&data_ov000_021b897c,0,32);M2C_FIELD(gCur3DSpriteEngine,u8*,70)|=1;M2C_FIELD(gCur3DSpriteEngine,u8*,70)|=2;M2C_FIELD(gCur3DSpriteEngine,u8*,70)|=4;LoadDecompressedFileTo(&data_ov000_021b898c,(u8*)M2C_FIELD(g3DSpriteEngineSub,void**,28)+0x3480);LoadFileToSpriteBuffer(&data_ov000_021b89a0,0x2e0,32);SetShogunInfoFileDirectory();GetShogunNameFileName();LoadFileToSpriteBuffer(&data_ov000_021b8948,0x2c0,32);SetArmyInfoFileDirectory();LoadScenePanelPalette(1);LoadScenePanelPalette(18);ArmyInfo_DrawFaceSub();M2C_FIELD(gArmyInfoState,u8*,17)=1;ArmyInfo_RefreshNameGraphic();ArmyInfo_RefreshStateIcon();ArmyInfo_RefreshStateLabel();CreateSubWallpaperSprite(3,15,3);gCur3DSpriteEngine=old;ResetSpriteSlots();SetArmyInfoFileDirectory();ArmyInfo_ApplySelection();ArmyInfo_RedrawContents();M2C_FIELD(gArmyInfoState,u16*,20)=0;
}
#pragma opt_strength_reduction reset
#pragma opt_instruction_scheduling reset
// Tail-call thunk: build the army info window's per-player slots.
void ArmyInfo_CreatePlayerSlotsEntry(void) {
    M2C_UNK ArmyInfo_CreatePlayerSlots();
    ArmyInfo_CreatePlayerSlots();
}

/* Handles up/down/LR input while a unit list menu is open. */
void func_ov000_0216ea1c(void) {
    extern u16 *gKeyState;
    extern s32 gArmyInfoState;
    M2C_UNK PlaySoundEffect(s32);
    void ArmyInfo_SelectPlayer(s32);
    void ArmyInfo_ApplySelection(void);
    void ArmyInfo_RedrawContents(void);
    void ArmyInfo_BeginClose(void);
    u16 keys = gKeyState[0];
    if (keys & 2) { ArmyInfo_BeginClose(); return; }
    if (gKeyState[1] & 0x10) {
        if (M2C_FIELD(gArmyInfoState, u8 *, 0xd) == M2C_FIELD(gArmyInfoState, u8 *, 0xc) - 1) {
            if (keys & 0x10) { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(0); ArmyInfo_ApplySelection(); }
        } else { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(M2C_FIELD(gArmyInfoState, u8 *, 0xd) + 1); ArmyInfo_ApplySelection(); }
    }
    if (gKeyState[1] & 0x20) {
        if (M2C_FIELD(gArmyInfoState, u8 *, 0xd) == 0) {
            if (gKeyState[0] & 0x20) { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(M2C_FIELD(gArmyInfoState, u8 *, 0xc) - 1); ArmyInfo_ApplySelection(); }
        } else { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(M2C_FIELD(gArmyInfoState, u8 *, 0xd) - 1); ArmyInfo_ApplySelection(); }
    }
    if ((gKeyState[0] & 0x100) || (gKeyState[0] & 0x200)) {
        PlaySoundEffect(0x10020);
        M2C_FIELD(gArmyInfoState, u8 *, 0x10)++;
        M2C_FIELD(gArmyInfoState, u8 *, 0x10) &= 1;
        ArmyInfo_RedrawContents();
    }
}

/* Close the army info window: free its state block (gArmyInfoState) and delete
 * the text sprites it was drawn with. */
void ArmyInfo_Close(void) {
    M2C_UNK DeleteTextLineSprites();
    M2C_UNK HeapFreeBlock();
    extern s32 gArmyInfoState;
    if (gArmyInfoState != 0) {
        HeapFreeBlock();
        gArmyInfoState = 0;
    }
    DeleteTextLineSprites();
}

/* Leave the army info screen: play the back sound, lock and close the active
 * sprite slots, then start the screen's teardown script. */
void ArmyInfo_BeginClose(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK LockInactiveSpriteSlots();
    M2C_UNK CloseAllActiveSpriteSlots();
    extern M2C_UNK gArmyInfoCloseScript;
    PlaySoundEffect(SOUND_MENU_BACK);
    LockInactiveSpriteSlots();
    CloseAllActiveSpriteSlots();
    CreateSpriteFromClass(&gArmyInfoCloseScript, 7);
}

/* Open the army info screen for the player the map view belongs to: create the
 * screen entity in `layer` and set it to that player, sub-state 0. */
void ArmyInfo_OpenScreen(M2C_UNK layer) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern void **gCurrentMap;
    extern M2C_UNK gArmyInfoScreenClass;
    void *screen;

    screen = CreateSpriteObject(&gArmyInfoScreenClass, layer);
    if (screen == NULL) {
        return;
    }
    M2C_FIELD(screen, u16 *, 0x6C) = (u16) M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER);
    M2C_FIELD(screen, s16 *, 0x6E) = 0;
}

#pragma opt_lifetimes off
/* Clears the army info screen's 64-entry unit order list and counts how many of
 * the current player's unit slots hold a unit. */
s32 CountCurrentPlayerUnits(void) {
extern u8 *gUnitListRows[2];
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
s32 j,i,count;
u8 zero=0;
void *base;
u8 (*units)[MAP_UNIT_STRIDE];
u16 firstId;
for(j=0;j<64;j++)gUnitListRows[1][j]=zero;
count=zero;
base=*gCurrentMap;
firstId=gPlayerUnitIdBase[M2C_FIELD(base,u16 *,MAP_CURRENT_PLAYER)];
for(i=firstId+1;i<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+MAP_UNIT_GROUP_SCAN;i++){
units=base+MAP_UNIT_RECORDS;
if((u32)(units[i][MAP_UNIT_KIND]<<26)>>26)count++;
}
return count;
}
#pragma opt_lifetimes reset
