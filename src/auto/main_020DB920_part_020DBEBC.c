/* Split from main_020DB920.c; original range 0x020DBEBC–0x020DC250. */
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
M2C_UNK SetupVersusRankMenuAlt(void *arg0) {
extern void **gCur3DSpriteEngine, **g3DSpriteEngineMain;
extern M2C_UNK data_0212d358, data_0212d360, data_0212d370, gVersusRankRowTemplate;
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
void *sp4;
void **sp0;
s32 i, x, test;
s32 i2;
void *item;
s32 y, end;
s32 color;
u8 selected;
void *p;
void **saved;
saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
Clear3DSpriteLayer(1);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
SetFileDirectory(&data_0212d358);
GetLocalizedFileName(&data_0212d360);
OpenNarcArchive();
LoadNarcFileDecompressed(GetLocalizedFileName(&data_0212d370),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x20));
CloseNarcArchive();
AddTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x20),32,24,5);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
gCur3DSpriteEngine=saved;
M2C_FIELD(arg0,u16 *,0x48)|=32;
if(FindSpriteSlotById(0)==0) test=1; else test=0;
if(test) {
i=0; x=0;
do {
p=AddSpriteSlot(0,x,&gVersusRankRowTemplate,i);
i++;
M2C_FIELD(p,void **,0x10)=arg0;
x+=40;
} while(i<2);
}
item=SelectSpriteSlot(M2C_FIELD(arg0,s32 *,0x3c));
if(item) {
sp4=M2C_FIELD(item,void **,0x10);
sp0=gCur3DSpriteEngine;
y=10;
gCur3DSpriteEngine=g3DSpriteEngineMain;
end=14; i2=0;
do {
if(M2C_FIELD(item,u8 *,0)!=i2) color=7; else color=8;
SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x20)+8+(y<<6),24,(u16)(end-y),(u16)color);
i2++; y=(s16)(y+5); end=(s16)(end+5);
} while(i2<2);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
gCur3DSpriteEngine=sp0;
selected=M2C_FIELD(item,u8 *,0);
if(selected!=M2C_FIELD(sp4,s32 *,0x3c)) {
M2C_FIELD(sp4,s32 *,0x3c)=selected;
PlaySoundEffect(0x10019);
}
}
SetSpriteSlotScroll(0,0);
p=M2C_FIELD(arg0,void **,0x50);
Show3DSpriteSlide(p);
p=M2C_FIELD(arg0,void **,0x50);
func_020dbe00(p);
M2C_FIELD(p,u8 *,0x5a)=0;
p=M2C_FIELD(arg0,void **,0x58);
Show3DSpriteSlide(p);
p=M2C_FIELD(arg0,void **,0x58);
func_020dbe10(p);
M2C_FIELD(p,u8 *,0x5a)=0;
do {
func_020dbe20(M2C_FIELD(arg0,void **,0x50));
} while(0);
SetTextById(M2C_FIELD(arg0,void **,0x64),0x4400000e);
Show3DSpriteSlide(M2C_FIELD(arg0,void **,0x64));
if(GetSpriteAnimValue(M2C_FIELD(arg0,s32 *,0x68))) {
s32 result=GetSpriteAnimValue(M2C_FIELD(arg0,s32 *,0x68));
p=M2C_FIELD(arg0,void **,0x68);
M2C_FIELD(p,u16 *,0xe)=result;
M2C_FIELD(p,u16 *,0x10)=0;
M2C_FIELD(p,u16 *,0xc)=12;
M2C_FIELD(p,u16 *,2)=M2C_FIELD(p,u16 *,4);
}
M2C_FIELD(arg0,u16 *,0x48)&=~4;
}
#pragma opt_instruction_scheduling off
/* Set up the versus-rank player-list menu: load its graphics from the
 * matching.narc archive into the main 3D sprite engine's layer 1, build the two
 * list rows, highlight the selected row's bar and reset the row sprites' press
 * animation.  Returns the menu's state word with its bit 2 cleared. */
M2C_UNK SetupVersusRankMenu();
#pragma opt_instruction_scheduling reset
/* Entry thunk: set up the versus-rank player-list menu for the entity passed in
 * r0, forwarded to SetupVersusRankMenuAlt. */
void SetupVersusRankMenuEntry(void *entity);

/* Second entry thunk: set up the versus-rank player-list menu for the entity
 * passed in r0, forwarded to SetupVersusRankMenuAlt. */
void SetupVersusRankMenuEntry2(void *entity);

/* Third entry thunk: set up the versus-rank player-list menu for the entity
 * passed in r0. */
void SetupVersusRankMenuEntry3(void);

/* Fourth entry thunk: set up the versus-rank player-list menu for the entity
 * passed in r0. */
void SetupVersusRankMenuEntry4(void);

/* Input handler of a menu screen: updates its sprites and turns the A/B presses
 * into the confirm and back animations of the highlighted option. */
void MenuConfirmInput(void *menu);

