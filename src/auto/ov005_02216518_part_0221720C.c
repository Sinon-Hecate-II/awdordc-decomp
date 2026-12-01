/* Split from ov005_02216518.c; original range 0x0221720C–0x022174F4. */
#include "common.h"
#include "ov005_menu.h"
#include "ds3dsprite.h"



#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_ov005_02216518(u32 arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Tear down the records screen: release the sprite draw pause it may hold,
 * delete the sub-screen sprite objects, hide the touch slots, free the menu
 * state and its graphics bank, clear the pending screen-off request and
 * restart the menu music. */
void RecordsMenu_Close(void) {
    s32 IsSpriteDrawPaused(void);
    void ResumeSpriteDraw(void);
    void DeleteSubScreenSpriteTextClasses(void);
    void HideAllSpriteSlots(void);
    void HeapFreeBlock(void *);
    void FreeUiGraphicsBank(s32);
    void ClearScreenOffRequest(void);
    void StartMusicTrack(s32);
    extern M2C_UNK gRecordsMenuState;

    if (IsSpriteDrawPaused()) ResumeSpriteDraw();
    DeleteSubScreenSpriteTextClasses();
    HideAllSpriteSlots();
    if (M2C_FIELD(&gRecordsMenuState, void **, RECORDS_MENU_SCREEN)) {
        HeapFreeBlock(M2C_FIELD(&gRecordsMenuState, void **, RECORDS_MENU_SCREEN));
        M2C_FIELD(&gRecordsMenuState, void **, RECORDS_MENU_SCREEN) = 0;
    }
    FreeUiGraphicsBank(7);
    ClearScreenOffRequest();
    StartMusicTrack(4);
}

/* Spawn the ov005 records (music/sound test) menu scene object as a child sprite of
 * `owner`: its script runs the menu init, func_ov005_02216518 and RecordsMenu_Close. */
void RecordsMenu_CreateObject(M2C_UNK owner) {
    void CreateSpriteObject(void *, s32);
    extern M2C_UNK gRecordsMenuClass;
    CreateSpriteObject(&gRecordsMenuClass, owner);
}

/* Clear the records screen's highlighted record and fade out the music that was
 * playing for it. */
void RecordsMenu_ClearHighlight(void) {
    M2C_UNK FadeOutMusic(M2C_UNK);
    extern M2C_UNK gRecordsMenuState;

    FadeOutMusic(0xF);
    M2C_FIELD(&gRecordsMenuState, RecordsScreen **, RECORDS_MENU_SCREEN)->highlighted = -1;
}

/* Records screen: finish the action RecordsMenu_BeginAction started: select the
 * record the action was begun on, clear the pending record and advance the
 * background fade the action's mode asks for. */
void RecordsMenu_FinishAction(void) {
    void RecordsMenu_SelectRecord(s16);
    void RecordsMenu_AdvanceFadeRecord(u8);
    extern M2C_UNK gRecordsMenuState;
    s16 record = M2C_FIELD(&gRecordsMenuState, RecordsScreen **, RECORDS_MENU_SCREEN)->pending;

    RecordsMenu_SelectRecord(record);
    M2C_FIELD(&gRecordsMenuState, RecordsScreen **, RECORDS_MENU_SCREEN)->pending = -1;
    RecordsMenu_AdvanceFadeRecord((u8) M2C_FIELD(&gRecordsMenuState, RecordsScreen **, RECORDS_MENU_SCREEN)->actionMode);
}

/* Begin the pending records-screen action: remember the record it applies to and
 * its mode, then create the action menu's sprite under the list's action row (if
 * that row exists). */
void RecordsMenu_BeginAction(s16 record, s8 mode) {
    void CreateSpriteFromClass(void *, s32);
    s32 RecordsMenu_FindObject(void);
    extern M2C_UNK gRecordsMenuState;
    extern M2C_UNK data_ov005_022204e0;
    M2C_FIELD(&gRecordsMenuState, RecordsScreen **, RECORDS_MENU_SCREEN)->pending = record;
    M2C_FIELD(&gRecordsMenuState, RecordsScreen **, RECORDS_MENU_SCREEN)->actionMode = mode;
    CreateSpriteFromClass(&data_ov005_022204e0, RecordsMenu_FindObject());
}

/* Point the file loader at the CO (shogun) color archive's directory,
 * "/info/syogun_color". */
void SetShogunColorFileDirectory(void) {
    M2C_UNK SetFileDirectory(M2C_UNK *);
    extern M2C_UNK sShogunColorDir;
    SetFileDirectory(&sShogunColorDir);
}

/* Whether the ov005 CO menu's confirmed selection has changed (its
 * OV005_MENU_CHANGED flag). */
u8 Ov005Menu_GetChanged(void) {
    extern u8 *gOv005MenuState;
    return *gOv005MenuState;
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Highlight entry `selection` of the detail row: its sprite shows the alternate
 * pose frame (base frame + 1), all the others their base frame. */
void Ov005SetDetailSelection(s16 selection) {
    extern u8 *gOv005MenuState;
    s32 i;
    void *sprite;
    u32 frame;
    u32 word;

    M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_SELECTION) = selection;
    for (i = 0; i < OV005_MENU_DETAIL_COUNT; i++) {
        if (i == selection) {
            sprite = M2C_FIELD(gOv005MenuState + i * 4, void **, OV005_MENU_DETAIL_SPRITES);
            frame = ((u32)(M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 28) >> 28) + 1;
            word = M2C_FIELD(sprite, u32 *, MENU_SPRITE_FRAME);
        } else {
            sprite = M2C_FIELD(gOv005MenuState + i * 4, void **, OV005_MENU_DETAIL_SPRITES);
            frame = ((u32)(M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 28) >> 28);
            word = M2C_FIELD(sprite, u32 *, MENU_SPRITE_FRAME);
        }
        M2C_FIELD(sprite, u32 *, MENU_SPRITE_FRAME) = (word & ~MENU_SPRITE_FRAME_MASK) | ((u32)(((u16)frame) << 24) >> 6);
    }
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Load the face palettes of the CO the detail list starts at
 * (OV005_MENU_BASE_INDEX): the info portrait into the main screen's OBJ
 * palette page after the base slot and the body portrait into the sub screen's
 * second BG palette slot. */
void Ov005LoadEntryFacePalettes(void) {
    void LoadFacePaletteAt(s32, s32, s32, s32);
    void LoadFacePalette(s32, s32, s32, s32, u8);
    extern u8 *gOv005MenuState;
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineMain;
    extern void *g3DSpriteEngineSub;
    void *savedEngine = gCur3DSpriteEngine;
    s32 coId = M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX);

    gCur3DSpriteEngine = g3DSpriteEngineMain;
    LoadFacePaletteAt(coId, FACE_LAYOUT_INFO, (u16)(M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX) - 1), 0);
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    LoadFacePalette(coId, FACE_LAYOUT_BODY_N, 2, 0, 0);
    gCur3DSpriteEngine = savedEngine;
    SetShogunColorFileDirectory();
}

/* Loads the selected CO's name graphic from shogun_name.narc into the sub
 * screen's texture bank, or clears that bank while the CO is still locked. */
void Ov005RefreshNameGraphic(void) {
    M2C_UNK MI_CpuFill32(M2C_UNK, s32, M2C_UNK);
    M2C_UNK OpenNarcArchive();
    M2C_UNK CloseNarcArchive();
    M2C_UNK LoadNarcFileDecompressed(s32, s32);
    void SetShogunInfoFileDirectory();
    void *GetNameFileForFace(s32);
    s32 GetLocalizedFileName(M2C_UNK *);
    u32 IsCoUnlocked(s32);
    void SetShogunColorFileDirectory(void);
    extern u8 *gOv005MenuState;
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern M2C_UNK data_ov005_022208f4;
    void *nameFile;
    void *savedEngine;

    nameFile = GetNameFileForFace(M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX));
    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    if (IsCoUnlocked(M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX))) {
        SetShogunInfoFileDirectory();
        GetLocalizedFileName(&data_ov005_022208f4);
        OpenNarcArchive();
        LoadNarcFileDecompressed(GetLocalizedFileName(nameFile), M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x1C) + 0x2800);
        CloseNarcArchive();
        SetShogunColorFileDirectory();
    } else {
        MI_CpuFill32(0, M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x1C) + 0x2800, 0x800);
    }
    gCur3DSpriteEngine = savedEngine;
}

