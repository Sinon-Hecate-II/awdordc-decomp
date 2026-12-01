/* Split from main_020DB920.c; original range 0x020DB920–0x020DBEBC. */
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
void DrawPlayerListPanel(void *arg0) {
extern void **gCur3DSpriteEngine, **g3DSpriteEngineMain;
extern s8 sLocalCountUnits[],sLocalCountTens[],sLocalCountFormat[],sOnlineCountUnits[],sOnlineCountTens[],sOnlineCountFormat[],sZeroPlayerText[];
extern s32 gUnitSlotIds[];
M2C_UNK UpdateSpriteAnimation(s32),SetSpriteSlotScroll(s32,s32),ClearTileRect(void *,s32,s32),DrawGlyphString(void *,s32,void *,s32,s32,u16,s32),StringFormat(char *,void *,s32,...),DrawTextLine(s32,s32,s32,char *,s32,u16),InitOnlinePlayerRecord(void *);
s32 GetSpriteAnimValue(s32),GetBattleSlotSummary(s32),GetMatchPlayerName(s32,u8 *,u8 *,void *,s32 *),IsOnlineSessionFlagSet(s32);
void *GetLocalPlayerStatus(void),*GetOnlinePlayerRecord(s32);
u32 GetLinkPlayerCount(void),GetConnectedPlayerCount(void);
void **savedEngine;
u8 playerCount, connectedCount;
s32 fitWidth;
char localText[16],onlineText[16];
u8 playerInfo[0x6c];
s32 anim, tile, rowY, rowIndex, row;
u16 scroll;
void *player;
UpdateSpriteAnimation(M2C_FIELD(arg0,s32 *,0x68));
anim=GetSpriteAnimValue(M2C_FIELD(arg0,s32 *,0x68));
SetSpriteSlotScroll(anim,0);
scroll=-anim;
savedEngine=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
M2C_FIELD(*g3DSpriteEngineMain,u16 *,0x3a)=scroll;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x42)=0;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x38)=scroll;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x40)=0;
tile=0x124+(*(u32 *)0x027ffc3c&1)*0x180;
if(M2C_FIELD(arg0,u16 *,0x48)&1){
player=GetLocalPlayerStatus();
playerCount=GetLinkPlayerCount();
connectedCount=GetConnectedPlayerCount();
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x86,20,2);
DrawGlyphString(player,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,void **,0x24),9,3,2,tile);
StringFormat(localText,sLocalCountFormat,sLocalCountTens[0],sLocalCountUnits[1]+connectedCount,sLocalCountTens[0],sLocalCountUnits[1]+playerCount);
DrawTextLine(26,2,1,localText,0x9000,(u16)(tile+40));
tile+=52;
}else{
anim=GetBattleSlotSummary(gUnitSlotIds[M2C_FIELD(arg0,s8 *,0x43)]);
InitOnlinePlayerRecord(playerInfo);
if(GetMatchPlayerName(anim,&playerCount,&connectedCount,playerInfo,&fitWidth)!=6){M2C_FIELD(arg0,u16 *,0x48)|=0x100;return;}
if(!IsOnlineSessionFlagSet(3)&&(!(playerInfo[0x1a]&2)||playerCount==connectedCount)){M2C_FIELD(arg0,u16 *,0x48)|=0x200;return;}
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x86,20,2);
DrawGlyphString(playerInfo,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,void **,0x24),9,3,2,tile);
StringFormat(onlineText,sOnlineCountFormat,sOnlineCountTens[0],sOnlineCountUnits[1]+connectedCount,sOnlineCountTens[0],sOnlineCountUnits[1]+playerCount);
DrawTextLine(26,2,1,onlineText,0x9000,(u16)(tile+40));
tile+=52;
}
for(rowY=7,rowIndex=0;rowIndex<playerCount;rowY+=3,rowIndex++){
player=GetOnlinePlayerRecord(rowIndex);
if(player&&GetConnectedPlayerCount()>=2){
ClearTileRect((u16 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+7+(rowY<<5),20,2);
DrawGlyphString(player,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,void **,0x24),9,7,(u16)rowY,tile);
tile+=40;
}else{
ClearTileRect((u16 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+7+(rowY<<5),20,2);
DrawGlyphString(sZeroPlayerText,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,void **,0x24),9,7,(u16)rowY,tile);
tile+=40;
}}
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
gCur3DSpriteEngine=savedEngine;
}

/* Thunk: draw the link-mode player-list panel, forwarded to
 * DrawLinkPlayerListPanel. */
void DrawLinkPlayerListPanelThunk(void) {
    M2C_UNK DrawLinkPlayerListPanel();
    DrawLinkPlayerListPanel();
}

/* Entry thunk: draw the link-mode player-list panel for the entity passed in r0,
 * forwarded to DrawLinkPlayerListPanel. */
void DrawLinkPlayerListPanelThunk4(void) {
    DrawLinkPlayerListPanel();
}

/* Thunk: draw the online-mode player-list panel, forwarded to
 * DrawOnlinePlayerListPanel. */
void DrawOnlinePlayerListPanelThunk(void) {
    M2C_UNK DrawOnlinePlayerListPanel();
    DrawOnlinePlayerListPanel();
}

/* Entry thunk: draw the online player-list panel for the entity passed in r0. */
void DrawOnlinePlayerListPanelEntry(void) {
    M2C_UNK DrawOnlinePlayerListPanel();
    DrawOnlinePlayerListPanel();
}

/* Entry thunk: draw the online player-list panel, forwarded to DrawOnlinePlayerListPanelThunkAlt. */
void DrawOnlinePlayerListPanelThunkAltEntry(void) {
    M2C_UNK DrawOnlinePlayerListPanelThunkAlt();
    DrawOnlinePlayerListPanelThunkAlt();
}

/* Entry thunk: draw the online player-list panel, forwarded to DrawOnlinePlayerListPanelThunkAlt. */
void DrawOnlinePlayerListPanelThunkAlt2(void) {
    DrawOnlinePlayerListPanelThunkAlt();
}

/* Thunk: draw the communication player-list panel for the given panel entity. */
void DrawPlayerListPanelThunk(void *panel) {
    DrawPlayerListPanel(panel);
}

/* Second thunk: draw the communication player-list panel for the given panel entity. */
void DrawPlayerListPanelThunkAlt(void *panel) {
    DrawPlayerListPanel(panel);
}

/* Step the player-list panel's scroll animation and shift the main engine's
 * sprite-bank layer offsets by the opposite amount. */
void UpdatePlayerListPanelScroll(void *panel) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    s32 scrollValue;
    u16 inverseScroll;
    void **savedEngine;

    UpdateSpriteAnimation(M2C_FIELD(panel, s32 *, 0x68));
    scrollValue = GetSpriteAnimValue(M2C_FIELD(panel, s32 *, 0x68));
    SetSpriteSlotScroll(scrollValue, 0);
    savedEngine = gCur3DSpriteEngine;
    inverseScroll = 0 - scrollValue;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, DS3D_SCROLL_LAYER_Y) = inverseScroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_OFFSET2_Y) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, DS3D_SCROLL_LAYER_X) = inverseScroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_OFFSET2_X) = 0;
    gCur3DSpriteEngine = savedEngine;
}

/* Step the second player-list view's scroll animation and shift the main engine's
 * sprite-bank layer offsets by the opposite amount (same as the first view). */
void UpdatePlayerListPanelScrollAlt(void *panel) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    s32 scrollValue;
    u16 inverseScroll;
    void **savedEngine;

    UpdateSpriteAnimation(M2C_FIELD(panel, s32 *, 0x68));
    scrollValue = GetSpriteAnimValue(M2C_FIELD(panel, s32 *, 0x68));
    SetSpriteSlotScroll(scrollValue, 0);
    savedEngine = gCur3DSpriteEngine;
    inverseScroll = 0 - scrollValue;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, DS3D_SCROLL_LAYER_Y) = inverseScroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_OFFSET2_Y) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, DS3D_SCROLL_LAYER_X) = inverseScroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_OFFSET2_X) = 0;
    gCur3DSpriteEngine = savedEngine;
}

/* Entry thunk: step the second player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollAltEntry(void *panel) {
    void UpdatePlayerListPanelScrollAlt(void *);
    UpdatePlayerListPanelScrollAlt(panel);
}

/* Entry thunk: step the player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollThunk(void *panel) {
    void UpdatePlayerListPanelScroll(void *);
    UpdatePlayerListPanelScroll(panel);
}

/* Entry thunk: step the player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollThunkAlt(void *panel) {
    UpdatePlayerListPanelScroll(panel);
}

/* Entry thunk: step the second player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollAltEntry2(void *panel) {
    UpdatePlayerListPanelScrollAlt(panel);
}

/* Entry thunk: step the second player-list view's scroll for the given panel. */
void UpdatePlayerListPanelScrollAltEntry3(void *panel) {
    UpdatePlayerListPanelScrollAlt(panel);
}

/* Entry thunk: step the second player-list view's scroll for the given panel,
 * forwarded through UpdatePlayerListPanelScrollAltEntry. */
void UpdatePlayerListPanelScrollAltEntry4(void *panel) {
    UpdatePlayerListPanelScrollAltEntry(panel);
}

/* Entry thunk: step the second player-list view's scroll for the given panel,
 * forwarded through UpdatePlayerListPanelScrollAltEntry (alias 5). */
void UpdatePlayerListPanelScrollAltEntry5(void *panel) {
    UpdatePlayerListPanelScrollAltEntry(panel);
}

#pragma push
#pragma opt_lifetimes off
M2C_UNK SetupVersusRankMenuAlt(void *arg0);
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

