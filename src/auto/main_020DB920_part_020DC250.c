/* Split from main_020DB920.c; original range 0x020DC250–0x020DC838. */
#include "common.h"
#include "ds3dsprite.h"

static inline void func_020dbe00(void *q) {
    s32 next;
    u32 base;
    u32 value;
    s32 test;
    base = (u32) (M2C_FIELD(q, u8 *, 0x59) << 28) >> 28;
    next = base + 2;
    if (next != (u16) ((u32) (M2C_FIELD(q, s32 *, 0x40) << 6) >> 24)) test = 1; else test = 0;
    if (test & 255) value = base << 16; else value = next << 16;
    M2C_FIELD(q, u32 *, 0x40) = (M2C_FIELD(q, u32 *, 0x40) & ~0x3fc0000) | (((value >> 16) << 24) >> 6);
}

static inline void func_020dbe10(void *q) {
    s32 next;
    u32 base;
    u32 value;
    s32 test;
    base = (u32) (M2C_FIELD(q, u8 *, 0x59) << 28) >> 28;
    next = base + 2;
    if (next != (u16) ((u32) (M2C_FIELD(q, s32 *, 0x40) << 6) >> 24)) test = 1; else test = 0;
    if (test & 255) value = base << 16; else value = next << 16;
    M2C_FIELD(q, u32 *, 0x40) = (M2C_FIELD(q, u32 *, 0x40) & ~0x3fc0000) | (((value >> 16) << 24) >> 6);
}

static inline void func_020dbe20(void *q) {
    u32 base;
    s32 next;
    s32 test;
    base = (u32) (M2C_FIELD(q, u8 *, 0x59) << 28) >> 28;
    next = base + 2;
    if (next != (u16) ((u32) (M2C_FIELD(q, s32 *, 0x40) << 6) >> 24)) test = 1; else test = 0;
    if (!(test & 255)) {
        M2C_FIELD(q, u32 *, 0x40) = (M2C_FIELD(q, u32 *, 0x40) & ~0x3fc0000) | ((u32) ((u16) base << 24) >> 6);
        *(volatile u8 *)((u8 *)q + 0x5a) = 0;
    }
}

typedef struct MenuSprite {
    u8 pad[0x40];
    unsigned field0:18;
    unsigned frame:8;
    unsigned field26:6;
    u8 pad44[0x15];
    u8 baseFrame:4;
    u8 alternate:1;
    u8 otherFlags:3;
} MenuSprite;
static inline u8 MenuSpriteIsActive(void *p) { return ((MenuSprite *)p)->baseFrame + 2 != (u16)((MenuSprite *)p)->frame; }
static inline void MenuSpriteSetFrame(void *p, u16 frame, s8 timer) { ((MenuSprite *)p)->frame = frame; M2C_FIELD(p, s8 *, 0x5a) = timer; }

/* Draw the communication player-list panel: scroll with the sprite animation,
   then draw the header record (our own when bit 0 of the flags is set, else the
   selected online player's) with its player counts, followed by one name row per
   player.  Sets bit 8/9 of the flags when the online record cannot be shown. */
void DrawPlayerListPanel(void *arg0);

/* Thunk: draw the link-mode player-list panel, forwarded to
 * DrawLinkPlayerListPanel. */
void DrawLinkPlayerListPanelThunk(void);

/* Entry thunk: draw the link-mode player-list panel for the entity passed in r0,
 * forwarded to DrawLinkPlayerListPanel. */
void DrawLinkPlayerListPanelThunk4(void);

/* Thunk: draw the online-mode player-list panel, forwarded to
 * DrawOnlinePlayerListPanel. */
void DrawOnlinePlayerListPanelThunk(void);

/* Entry thunk: draw the online player-list panel for the entity passed in r0. */
void DrawOnlinePlayerListPanelEntry(void);

/* Entry thunk: draw the online player-list panel, forwarded to DrawOnlinePlayerListPanelThunkAlt. */
void DrawOnlinePlayerListPanelThunkAltEntry(void);

/* Entry thunk: draw the online player-list panel, forwarded to DrawOnlinePlayerListPanelThunkAlt. */
void DrawOnlinePlayerListPanelThunkAlt2(void);

/* Thunk: draw the communication player-list panel for the given panel entity. */
void DrawPlayerListPanelThunk(void *panel);

/* Second thunk: draw the communication player-list panel for the given panel entity. */
void DrawPlayerListPanelThunkAlt(void *panel);

/* Step the player-list panel's scroll animation and shift the main engine's
 * sprite-bank layer offsets by the opposite amount. */
void UpdatePlayerListPanelScroll(void *panel);

/* Step the second player-list view's scroll animation and shift the main engine's
 * sprite-bank layer offsets by the opposite amount (same as the first view). */
void UpdatePlayerListPanelScrollAlt(void *panel);

/* Entry thunk: step the second player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollAltEntry(void *panel);

/* Entry thunk: step the player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollThunk(void *panel);

/* Entry thunk: step the player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollThunkAlt(void *panel);

/* Entry thunk: step the second player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollAltEntry2(void *panel);

/* Entry thunk: step the second player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollAltEntry3(void *panel);

/* Entry thunk: step the second player-list view's scroll for the given panel,
 * forwarded through UpdatePlayerListPanelScrollAltEntry. */
void UpdatePlayerListPanelScrollAltEntry4(void *panel);

/* Entry thunk: step the second player-list view's scroll for the given panel,
 * forwarded through UpdatePlayerListPanelScrollAltEntry (alias 5). */
void UpdatePlayerListPanelScrollAltEntry5(void *panel);

#pragma push
#pragma opt_lifetimes off
M2C_UNK SetupVersusRankMenuAlt(void *arg0);
#pragma opt_instruction_scheduling off
/* Set up the versus-rank player-list menu: load its graphics from the
 * matching.narc archive into the main 3D sprite engine's layer 1, build the two
 * list rows, highlight the selected row's bar and reset the row sprites' press
 * animation.  Returns the menu's state word with its bit 2 cleared. */
M2C_UNK SetupVersusRankMenu(entity)
void *entity;
{
    M2C_UNK Clear3DSpriteLayer(s32), SetFileDirectory(void *);
    s32 GetLocalizedFileName(void *);
    M2C_UNK OpenNarcArchive(void), CloseNarcArchive(void);
    M2C_UNK LoadNarcFileDecompressed(s32,s32), AddTileRectPalette(s32,s32,s32,s32);
    s32 FindSpriteSlotById(s32);
    void *AddSpriteSlot(s32,s32,void *,s32), *SelectSpriteSlot(s32);
    M2C_UNK SetTileRectPalette(s32,s32,u16,u16);
    M2C_UNK PlaySoundEffect(s32), SetSpriteSlotScroll(s32,s32);
    M2C_UNK Show3DSpriteSlide(void *), SetTextById(void *,s32);
    s32 GetSpriteAnimValue(s32);
    extern void **gCur3DSpriteEngine, **g3DSpriteEngineMain;
    extern M2C_UNK gVersusRankPath, gVersusRankNarcName, gVersusRankScName, gVersusRankRowTemplate;
    void **savedEngine;
    void *panel;
    void **savedBarEngine;
    s32 row, rowX, hasRows;
    s32 bar;
    void *selectedRow;
    s32 barX, barEnd;
    s32 barColor;
    s32 selectedId;
    void *sprite;
    savedEngine=gCur3DSpriteEngine;
    gCur3DSpriteEngine=g3DSpriteEngineMain;
    Clear3DSpriteLayer(1);
    M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
    SetFileDirectory(&gVersusRankPath);
    GetLocalizedFileName(&gVersusRankNarcName);
    OpenNarcArchive();
    LoadNarcFileDecompressed(GetLocalizedFileName(&gVersusRankScName),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x20));
    CloseNarcArchive();
    AddTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x20),32,24,5);
    M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
    gCur3DSpriteEngine=savedEngine;
    M2C_FIELD(entity,u16 *,0x48)|=32;
    if(FindSpriteSlotById(0)==0) hasRows=1; else hasRows=0;
    if(hasRows) {
        row=0; rowX=0;
        do {
            sprite=AddSpriteSlot(0,rowX,&gVersusRankRowTemplate,row);
            row++;
            M2C_FIELD(sprite,void **,0x10)=entity;
            rowX+=40;
        } while(row<2);
    }
    selectedRow=SelectSpriteSlot(M2C_FIELD(entity,s32 *,0x3c));
    if(selectedRow) {
        panel=M2C_FIELD(selectedRow,void **,0x10);
        savedBarEngine=gCur3DSpriteEngine;
        barX=10;
        gCur3DSpriteEngine=g3DSpriteEngineMain;
        barEnd=14; bar=0;
        do {
            if(M2C_FIELD(selectedRow,u8 *,0)!=bar) barColor=7; else barColor=8;
            SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x20)+8+(barX<<6),24,(u16)(barEnd-barX),(u16)barColor);
            bar++; barX=(s16)(barX+5); barEnd=(s16)(barEnd+5);
        } while(bar<2);
        M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
        gCur3DSpriteEngine=savedBarEngine;
        selectedId=M2C_FIELD(selectedRow,u8 *,0);
        if(selectedId!=M2C_FIELD(panel,s32 *,0x3c)) {
            M2C_FIELD(panel,s32 *,0x3c)=selectedId;
            PlaySoundEffect(0x10019);
        }
    }
    SetSpriteSlotScroll(0,0);
    sprite=M2C_FIELD(entity,void **,0x50);
    Show3DSpriteSlide(sprite);
    sprite=M2C_FIELD(entity,void **,0x50);
    func_020dbe00(sprite);
    M2C_FIELD(sprite,u8 *,MENU_SPRITE_TIMER)=0;
    sprite=M2C_FIELD(entity,void **,0x58);
    Show3DSpriteSlide(sprite);
    sprite=M2C_FIELD(entity,void **,0x58);
    {
        u32 base = (u32)(M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 28) >> 28;
        s32 next = base + 2;
        s32 active;
        u32 frame;
        if (next != (u16)((u32)(M2C_FIELD(sprite,s32 *,MENU_SPRITE_FRAME) << 6) >> 24)) active = 1; else active = 0;
        if (active & 255) frame = base << 16; else frame = next << 16;
        M2C_FIELD(sprite,u32 *,MENU_SPRITE_FRAME) = (M2C_FIELD(sprite,u32 *,MENU_SPRITE_FRAME) & ~0x3fc0000) | (((frame >> 16) << 24) >> 6);
        M2C_FIELD(sprite,u8 *,MENU_SPRITE_TIMER) = (u8)((u64)(u32)next << 32);
    }
    func_020dbe20(M2C_FIELD(entity,void **,0x50));
    SetTextById(M2C_FIELD(entity,void **,0x64),0x4400000e);
    Show3DSpriteSlide(M2C_FIELD(entity,void **,0x64));
    if(GetSpriteAnimValue(M2C_FIELD(entity,s32 *,0x68))) {
        s32 result=GetSpriteAnimValue(M2C_FIELD(entity,s32 *,0x68));
        sprite=M2C_FIELD(entity,void **,0x68);
        M2C_FIELD(sprite,u16 *,0xe)=result;
        M2C_FIELD(sprite,u16 *,0x10)=0;
        M2C_FIELD(sprite,u16 *,0xc)=12;
        M2C_FIELD(sprite,u16 *,2)=M2C_FIELD(sprite,u16 *,4);
    }
    { u32 flags = M2C_FIELD(entity,u16 *,0x48) & ~4;
      M2C_FIELD(entity,u16 *,0x48) = flags;
      return flags; }
}
#pragma opt_instruction_scheduling reset
/* Entry thunk: set up the versus-rank player-list menu for the entity passed in
 * r0, forwarded to SetupVersusRankMenuAlt. */
void SetupVersusRankMenuEntry(void *entity) {
    M2C_UNK SetupVersusRankMenuAlt(void *);
    SetupVersusRankMenuAlt(entity);
}

/* Second entry thunk: set up the versus-rank player-list menu for the entity
 * passed in r0, forwarded to SetupVersusRankMenuAlt. */
void SetupVersusRankMenuEntry2(void *entity) {
    SetupVersusRankMenuAlt(entity);
}

/* Third entry thunk: set up the versus-rank player-list menu for the entity
 * passed in r0. */
void SetupVersusRankMenuEntry3(void) {
    M2C_UNK SetupVersusRankMenu();
    SetupVersusRankMenu();
}

/* Fourth entry thunk: set up the versus-rank player-list menu for the entity
 * passed in r0. */
void SetupVersusRankMenuEntry4(void) {
    SetupVersusRankMenu();
}

/* Input handler of a menu screen: updates its sprites and turns the A/B presses
 * into the confirm and back animations of the highlighted option. */
void MenuConfirmInput(void *menu) {
    void MenuSpriteUpdate(void *);
    void DisableMapConfirm(void);
    void GotoSpriteAnimationLabel(void *, s32);
    s32 PlaySoundEffect(s32);
    void Sprite_ResumeAnimation(void *);
    extern u16 *gKeyState;
    typedef struct { u32 low:18; u32 frame:8; u32 high:6; } SpriteFrameBits;
    typedef struct { unsigned char base:4; } SpriteBaseBits;

    u32 keys;
    void *backSprite;
    u8 optionEnabled;

    if (M2C_FIELD(menu, void **, 0x50)) MenuSpriteUpdate(M2C_FIELD(menu, void **, 0x50));
    if (M2C_FIELD(menu, void **, 0x54)) MenuSpriteUpdate(M2C_FIELD(menu, void **, 0x54));
    if (M2C_FIELD(menu, void **, 0x58)) MenuSpriteUpdate(M2C_FIELD(menu, void **, 0x58));

    keys = *gKeyState;
    M2C_FIELD(menu, u16 *, 0x48) &= ~0x20;

    backSprite = M2C_FIELD(menu, void **, 0x58);
    optionEnabled = 1;
    if (M2C_FIELD(M2C_FIELD(backSprite, void **, MENU_SPRITE_OWNER), s8 *, 0xb) != 1) {
        if (!((u32)(M2C_FIELD(backSprite, u8 *, MENU_SPRITE_BASE) << 27) >> 31) || M2C_FIELD(M2C_FIELD(backSprite, void **, MENU_SPRITE_OWNER), s8 *, 0xc) != 1)
            optionEnabled = 0;
    }

    if ((u8)(optionEnabled & 0xff) == 0) {
        if (!(keys & 0x2)) goto skip1;
    }
    if (M2C_FIELD(menu, u16 *, 0x48) & 0x4) goto skip1;

    if (M2C_FIELD(backSprite, s8 *, MENU_SPRITE_TIMER) >= 0) {
        M2C_FIELD(backSprite, SpriteFrameBits *, MENU_SPRITE_FRAME).frame = (u16)(M2C_FIELD(backSprite, SpriteBaseBits *, MENU_SPRITE_BASE).base + 1);
        M2C_FIELD(backSprite, u8 *, MENU_SPRITE_TIMER) = 12;
    }
    DisableMapConfirm();
    switch(M2C_FIELD(menu,s32*,0x38)){
    case 0: M2C_FIELD(menu,u8*,0x40)=0x1c; break;
    case 1: M2C_FIELD(menu,u8*,0x40)=0x1d; break;
    }
    M2C_FIELD(menu, u16 *, 0x48) |= 0x20;
    GotoSpriteAnimationLabel(menu, 0x44);
    PlaySoundEffect(0x1000f);
    return;

skip1:
    {
        void *optionSprite = M2C_FIELD(menu, void **, 0x50);
        u32 baseFrame = M2C_FIELD(optionSprite, SpriteBaseBits *, MENU_SPRITE_BASE).base;
        u16 frame = (M2C_FIELD(optionSprite, u32 *, MENU_SPRITE_FRAME) << 6) >> 24;
        s32 changed;
        if (baseFrame + 2 != frame) changed=1; else changed=0;
        if (changed & 0xff) {
            u8 optionEnabled2 = 1;
            void *owner = M2C_FIELD(optionSprite, void **, MENU_SPRITE_OWNER);
            if (M2C_FIELD(owner, s8 *, 0xb) != 1) {
                if (!((u32)(M2C_FIELD(optionSprite, u8 *, MENU_SPRITE_BASE) << 27) >> 31) || M2C_FIELD(owner, s8 *, 0xc) != 1)
                    optionEnabled2 = 0;
            }
            if ((u8)(optionEnabled2 & 0xff) == 0) {
                if (!(keys & 0x1)) return;
            }
            if (M2C_FIELD(menu, u16 *, 0x48) & 0x4) return;
            if (M2C_FIELD(optionSprite, s8 *, MENU_SPRITE_TIMER) >= 0) {
                M2C_FIELD(optionSprite, SpriteFrameBits *, MENU_SPRITE_FRAME).frame = (u16)(baseFrame + 1);
                M2C_FIELD(optionSprite, u8 *, MENU_SPRITE_TIMER) = 12;
            }
            if (M2C_FIELD(menu, u16 *, 0x48) & 0x4) return;
            PlaySoundEffect(0x1000e);
            M2C_FIELD(menu, u16 *, 0x48) |= 0x4;
            Sprite_ResumeAnimation(menu);
        }
    }
}

