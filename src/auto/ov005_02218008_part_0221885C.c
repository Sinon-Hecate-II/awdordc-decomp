/* Split from ov005_02218008.c; original range 0x0221885C–0x02218FD0. */
#include "common.h"
#include "battle_map.h"
#include "ov005_menu.h"
void Ov005RefreshEntryLabel(void);
void Ov005RefreshEntryFace(void);
void Ov005RefreshNameGraphic(void);
void CreateSubWallpaperSprite(int,int,int);
void ResetSpriteSlots(void);
typedef struct Setup180 {u16 h[6];} Setup180;
typedef struct Pos180 {s16 h[4];} Pos180;
extern u16 data_ov005_02220058[];
extern void *gOv005MenuState, *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
void LoadUiGraphicsBank();
void GX_ReleaseBankGrants();
void GX_SetBankForBG();
void GX_SetBankForOBJ();
void GX_SetBankForSubBG();
void GX_SetBankForSubOBJ();
void GX_SetBankForBGExtPalette();
void GX_SetBankForObjExtPalette();
void GX_SetBankForBGExtPlttSub();
void GX_SetBankForOBJExtPlttSub();
void Apply3DSpriteLayout();
void OpenNarcArchive();
void LoadNarcFileDecompressed();
void LoadNarcFileDecompressedAndDrawTilemapBlock();
void CloseNarcArchive();
void LoadFileToSpriteBuffer();
void SetFileDirectory();
void LoadGraphicsBlock();
M2C_UNK HeapFreeBlock();
void LoadFaceTextureAndPaletteAt();
void CreateMenuTextSprite();
void Load3DSpritePattern();
void CreateMainWallpaperSprite();
void LoadSpriteResource(s32,s32,u8,void *);
void SetTextById();
void Show3DSpriteSlide();
void SetShogunInfoFileDirectory();
void SetShogunColorFileDirectory(void);
void *HeapAllocBlock(int);
void *GetLocalizedFileName(void *);
void *LoadFileToBuffer(void *,int);
int GetUiColor(int);
void *Create3DSprite(void *);
u32 GetSceneSpriteQuadTemplate(void *);
void *CreateScrollingTextSprite(void *);
void *GetShogunNameFileName(void);
extern u8 data_ov005_02220908[];
extern u8 data_ov005_0222091c[];
extern u8 data_ov005_0222092c[];
extern u8 data_ov005_02220944[];
extern u8 data_ov005_02220958[];
extern u8 data_ov005_02220960[];
extern u8 data_ov005_02220978[];
extern u8 data_ov005_0222098c[];
extern u8 data_ov005_022209a0[];
extern u8 data_ov005_022209b0[];
extern u8 data_ov005_022209c4[];


#pragma opt_strength_reduction off
void func_ov005_02218008(void *arg0);
#pragma opt_strength_reduction reset
/* Recreate the twelve page-0 CO grid slot sprites and select the slot of the
 * current list entry. */
void Ov005AddCoGridAndSelectEntry(void) {
    M2C_UNK SelectSpriteSlot(s16);
    M2C_UNK Ov005AddCoGridSprites();
    extern void *gOv005MenuState;
    Ov005AddCoGridSprites();
    SelectSpriteSlot(M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_INDEX));
}

/* Apply the menu page/index changes made since the last frame. */
void Ov005SyncMenuState(M2C_UNK arg0) {
    extern void *gOv005MenuState;
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineMain;
    extern u8 sSyogunColorArchive[],sSyogunColorDown00[],sSyogunColorDown01[];
    void LoadSpriteResource(s32,s32,u8,void *);
    void *GetLocalizedFileName(void *);
    void OpenNarcArchive(void *);
    void LoadNarcFileDecompressedAndDrawTilemapBlock(void *,void *,s32,s32);
    void CloseNarcArchive(void);
    void SetShogunColorFileDirectory(void);
    void Ov005RefreshEntryLabel(void);
    void *savedEngine;
    void *mainEngine;
    s32 pageIsList;
    if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PREV_PAGE)!=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)){
        if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)==OV005_PAGE_LIST) pageIsList=1; else pageIsList=0;
        savedEngine=gCur3DSpriteEngine;
        mainEngine=g3DSpriteEngineMain;
        gCur3DSpriteEngine=mainEngine;
        LoadSpriteResource(0,0,(u8)(s16)pageIsList,(u8 *)M2C_FIELD(mainEngine,void **,0x1c)+0x6b80);
        M2C_FIELD(M2C_FIELD(gOv005MenuState,void **,OV005_MENU_COLOR_OBJ),u16 *,0x3e)=0x35c;
        gCur3DSpriteEngine=savedEngine;
    }
    if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PREV_PAGE)!=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)){
        SetShogunColorFileDirectory();
        savedEngine=gCur3DSpriteEngine;
        gCur3DSpriteEngine=g3DSpriteEngineMain;
        OpenNarcArchive(GetLocalizedFileName(sSyogunColorArchive));
        if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)==OV005_PAGE_LIST) LoadNarcFileDecompressedAndDrawTilemapBlock(GetLocalizedFileName(sSyogunColorDown00),M2C_FIELD(gCur3DSpriteEngine,void **,0x28),0,0);
        else LoadNarcFileDecompressedAndDrawTilemapBlock(GetLocalizedFileName(sSyogunColorDown01),M2C_FIELD(gCur3DSpriteEngine,void **,0x28),0,0);
        CloseNarcArchive();
        M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
        gCur3DSpriteEngine=savedEngine;
    }
    if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PREV_INDEX)!=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_INDEX)) Ov005RefreshEntryLabel();
    if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)>0) M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)--;
    M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PREV_PAGE)=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE);
    M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PREV_INDEX)=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_INDEX);
}

/* Input handler of the menu's main list page.  It eases the 15-frame slide timer
 * into the two page-transition offsets, adds the detail sprites on the last
 * slide frame, and on B leaves the menu while A opens the highlighted entry's
 * detail page. */
void Ov005ListMenuInput(M2C_UNK arg0){
u32 _fflt(s32);u32 _fmul(u32,u32);u32 _fdiv(u32,u32);u32 _fadd(u32,u32);s32 _ffix(u32);
M2C_UNK Ov005AddCoGridSprites();M2C_UNK SelectSpriteSlot(s16);void Sprite_ResumeAnimation(s32);M2C_UNK HideAllSpriteSlots();void PlaySoundEffect(s32);s32 IsCoUnlocked(s16);void SetTextById(void *,u32);s16 GetCoSavedMode(s16);void Ov005SetDetailSelection(s16);
extern void *gOv005MenuState;extern u16 *gKeyState;
void *menu=gOv005MenuState;s32 animTimer=M2C_FIELD(menu,s16 *,OV005_MENU_ANIM);u32 eased;
eased=_fmul(OV005_FLOAT_NEG256,_fflt(animTimer));eased=_fmul(eased,_fflt(animTimer));eased=_fdiv(eased,_fflt(OV005_MENU_ANIM_FRAMES_SQ));M2C_FIELD(menu,s16 *,OV005_MENU_SLIDE_OUT)=_ffix(eased);
eased=_fmul(OV005_FLOAT_NEG256,_fflt(animTimer));eased=_fmul(eased,_fflt(animTimer));eased=_fdiv(eased,_fflt(OV005_MENU_ANIM_FRAMES_SQ));M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SLIDE_IN)=_ffix(_fadd(OV005_FLOAT_256,eased));
if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)==1){Ov005AddCoGridSprites();SelectSpriteSlot(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_INDEX));}
if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)>0)return;
if(*gKeyState&2){Sprite_ResumeAnimation(arg0);HideAllSpriteSlots();PlaySoundEffect(0x1000f);return;}
if((*gKeyState&1) && IsCoUnlocked(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX))){
SetTextById(M2C_FIELD(gOv005MenuState,void **,OV005_MENU_SPRITE),0x40000001);
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)=OV005_PAGE_DETAIL;M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)=OV005_MENU_ANIM_FRAMES;
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_CONFIRMED)=GetCoSavedMode(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX));
Ov005SetDetailSelection(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_CONFIRMED));HideAllSpriteSlots();PlaySoundEffect(0x10016);
}
}

/* Input handler of the menu's detail page.  It eases the 15-frame slide timer
 * into the two page-transition offsets (a quadratic curve), adds the detail
 * sprites on the last slide frame, and on B goes back to the list page while A
 * confirms the highlighted entry, closing the page again. */
void Ov005DetailMenuInput(M2C_UNK arg0){
extern void *gOv005MenuState;extern u16 *gKeyState;
u32 _fflt(s32);u32 _fmul(u32,u32);u32 _fdiv(u32,u32);u32 _fadd(u32,u32);s32 _ffix(u32);
void Ov005AddDetailSprites(void);M2C_UNK SelectSpriteSlot(s16);void SetCoSavedMode(s32,s32);void Ov005LoadEntryFacePalettes(s32);void SetTextById(void *,u32);M2C_UNK HideAllSpriteSlots();void PlaySoundEffect(s32);
void *menu=gOv005MenuState;s32 animTimer=M2C_FIELD(menu,s16 *,OV005_MENU_ANIM);u32 eased;
eased=_fmul(OV005_FLOAT_256,_fflt(animTimer));eased=_fmul(eased,_fflt(animTimer));eased=_fdiv(eased,_fflt(OV005_MENU_ANIM_FRAMES_SQ));
M2C_FIELD(menu,s16 *,OV005_MENU_SLIDE_OUT)=_ffix(_fadd(OV005_FLOAT_NEG256,eased));
eased=_fmul(OV005_FLOAT_256,_fflt(animTimer));eased=_fmul(eased,_fflt(animTimer));eased=_fdiv(eased,_fflt(OV005_MENU_ANIM_FRAMES_SQ));
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SLIDE_IN)=_ffix(eased);
if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)==1){Ov005AddDetailSprites();SelectSpriteSlot(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SELECTION));}
if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)>0)return;
if(*gKeyState&2){
SetCoSavedMode(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX),M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_CONFIRMED));
Ov005LoadEntryFacePalettes(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX));
SetTextById(M2C_FIELD(gOv005MenuState,void **,OV005_MENU_SPRITE),0x40000000);
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)=OV005_PAGE_LIST;M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)=OV005_MENU_ANIM_FRAMES;
HideAllSpriteSlots();PlaySoundEffect(0x1000f);return;
}
if(*gKeyState&1){
if(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_CONFIRMED)!=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SELECTION))M2C_FIELD(gOv005MenuState,u8 *,OV005_MENU_CHANGED)=1;
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_CONFIRMED)=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SELECTION);
SetTextById(M2C_FIELD(gOv005MenuState,void **,OV005_MENU_SPRITE),0x40000000);
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_PAGE)=OV005_PAGE_LIST;M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_ANIM)=OV005_MENU_ANIM_FRAMES;
HideAllSpriteSlots();PlaySoundEffect(0x10016);
}
}

/* Sync the menu state and run the input handler of the page the menu is on: the
 * main list page or the detail page. */
void Ov005MenuInput(M2C_UNK owner) {
    extern void *gOv005MenuState;

    Ov005SyncMenuState(owner);
    switch (M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_PAGE)) {
    case OV005_PAGE_LIST: Ov005ListMenuInput(owner); return;
    case OV005_PAGE_DETAIL: Ov005DetailMenuInput(owner); return;
    }
}

/* Tear down the ov005 two-page menu: delete its wallpaper and sub-screen sprite
 * objects, hide the touch slots, free the menu state and release the UI graphics
 * bank it loaded (bank 10). */
void Ov005_CloseMenu(void) {
    M2C_UNK DeleteWallpaperSpritesOnAllEngines();
    M2C_UNK DeleteSubScreenSpriteTextClasses();
    M2C_UNK HideAllSpriteSlots();
    M2C_UNK HeapFreeBlock();
    M2C_UNK FreeUiGraphicsBank(s32);
    extern void *gOv005MenuState;

    DeleteWallpaperSpritesOnAllEngines();
    DeleteSubScreenSpriteTextClasses();
    HideAllSpriteSlots();
    if (gOv005MenuState) {
        HeapFreeBlock();
        gOv005MenuState = 0;
    }
    FreeUiGraphicsBank(10);
}

/* Spawn the ov005 two-page CO selection menu object as a child sprite of `owner`:
 * its script runs the menu setup, Ov005MenuInput and Ov005_CloseMenu. */
void Ov005_CreateMenuObject(M2C_UNK owner) {
    void CreateSpriteObject(void *, s32);
    extern M2C_UNK gOv005MenuClass;
    CreateSpriteObject(&gOv005MenuClass, owner);
}

/* The face id of the CO who talks to the player: on a story map (map id
 * OV005_STORY_MAP_FIRST..OV005_STORY_MAP_END-1) the map's first speaker, once
 * the battle was won; otherwise the face of the CO the roster currently shows. */
u32 GetCurrentCoFaceId(void) {
 s32 DidPlayerWin(); extern void **gCurrentMap; extern u8 gCoMapFaces[]; extern u8 gCoState[]; extern u16 gCoPlayerSlots[];
 s32 a,b; u16 mapId;
 if(DidPlayerWin()) {
 a=0; mapId=M2C_FIELD(*gCurrentMap,u16 *,MAP_ID);
 if((u32)mapId>=OV005_STORY_MAP_FIRST && (u32)mapId<OV005_STORY_MAP_END) a=1;
 if(a) b=1; else b=0;
 if(b&255) return gCoMapFaces[(mapId-OV005_STORY_MAP_FIRST)*OV005_STORY_MAP_FACE_STRIDE+OV005_STORY_MAP_FACE_FIRST];
 }
 return *(u16 *)((u8 *)gCoPlayerSlots + (s16)gCoState[CO_STATE_CURRENT_SLOT]*(s16)CO_SLOT_STRIDE);
}

/* Use the map's second speaker portrait after a story victory. */
u32 GetResultSecondCoFaceId(void) {
    s32 DidPlayerWin();
    extern void **gCurrentMap;
    extern u8 gCoMapFaces[];
    s32 storyMap, useStoryFace;
    u16 mapId;

    if (DidPlayerWin()) {
        storyMap = 0;
        mapId = M2C_FIELD(*gCurrentMap, u16 *, MAP_ID);
        if ((u32)mapId >= OV005_STORY_MAP_FIRST && (u32)mapId < OV005_STORY_MAP_END) {
            storyMap = 1;
        }
        if (storyMap) {
            useStoryFace = 1;
        } else {
            useStoryFace = 0;
        }
        if (useStoryFace & 255) {
            return gCoMapFaces[(mapId - OV005_STORY_MAP_FIRST) * OV005_STORY_MAP_FACE_STRIDE + OV005_STORY_MAP_FACE_SECOND];
        }
    }
    return OV005_RESULT_SECOND_FACE_DEFAULT;
}

/* The id of the quote line the current CO speaks: on a story map (map id
 * OV005_STORY_MAP_FIRST..OV005_STORY_MAP_END-1) the map's own quote text id,
 * otherwise one of the current CO's three quote lines picked at random. */
s32 GetCoQuoteTextId(void) {
 s32 GetRandomCoQuoteTextId(u16); extern void **gCurrentMap; extern u32 gCoStoryMapQuoteTextIds[]; extern u8 gCoState[]; extern u16 gCoPlayerSlots[];
 s32 a,b; u16 mapId;
 a=0; mapId=M2C_FIELD(*gCurrentMap,u16 *,MAP_ID);
 if((u32)mapId>=OV005_STORY_MAP_FIRST && (u32)mapId<OV005_STORY_MAP_END) a=1;
 if(a) b=1; else b=0;
 if(b&255) return gCoStoryMapQuoteTextIds[mapId-OV005_STORY_MAP_FIRST];
 return GetRandomCoQuoteTextId(*(u16 *)((u8 *)gCoPlayerSlots + (s16)gCoState[CO_STATE_CURRENT_SLOT]*(s16)CO_SLOT_STRIDE));
}

