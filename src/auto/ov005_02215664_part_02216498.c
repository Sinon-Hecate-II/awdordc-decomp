/* Split from ov005_02215664.c; original range 0x02216498–0x02216518. */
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


void func_ov005_02215664(void *arg0);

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
