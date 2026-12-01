/* Split from main_020DAA90.c; original range 0x020DB1A0–0x020DB914. */
#include "common.h"
typedef void DAACC_RET;
typedef void DAE_RET;
static inline u32 DisableUnitListIme(void) { u32 old=*(volatile u16 *)0x04000208; *(volatile u16 *)0x04000208=0; return old; }
static inline u32 RestoreUnitListIme(u32 old) { u16 previous; volatile u16 *reg=(volatile u16 *)0x04000208; previous=*reg; *reg=old; return previous; }

/* Entry thunk: run the scroll effect held in the incoming argument on the main
 * sprite engine, forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollEntry(void);

/* Veneer: run the scroll effect on the main sprite engine, forwarding it
 * unchanged to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollVeneer(void *scrollEffect);

/* UI-mode dispatch thunk: run the scroll effect on the main sprite engine,
 * forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollThunkAlt(void *scrollEffect);

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk5(void);

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk4(void);

#pragma opt_strength_reduction off
DAACC_RET DrawLinkUnitSlotList(void *arg0);
M2C_UNK UpdateSpriteAnimation(s32);
/* Advance the unit-list menu sprite's animation (the sprite animation held at
 * menu+0x68) by one step. */
M2C_UNK UpdateUnitListAnimation(void *menu);

#pragma opt_strength_reduction off
/* Draws the unit menu's four unit slots: walks the 60 candidate units, keeps those
 * matching the menu's variant (+0x38) and draws each one's portrait and two-glyph
 * name, then fills the unused rows with the empty-slot name. */
DAE_RET DrawUnitSlotList(void *menu);
/* Veneer: draw the unit-list menu's four unit slots, forwarded unchanged to
 * DrawUnitSlotList. */
void DrawUnitSlotListVeneer(void);

/* Entry thunk: draw the connected players' unit slots for `menu`, forwarded to
 * DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListEntry(void *menu);

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded to DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListThunk2(void *menu);

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationThunk(void *menu);

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationEntry(void *menu);

/* Thunk: draw the unit-slot list for `menu`, forwarded to DrawUnitSlotList. */
void DrawUnitSlotListThunk(void *menu);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer2(void);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * to DrawUnitSlotList. */
void DrawUnitSlotListVeneer5(void);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer6(void);

#pragma opt_propagation off
void DrawLinkPlayerListPanel(void *arg0) {
 M2C_UNK UpdateSpriteAnimation(s32);s32 GetSpriteAnimValue(s32);
 M2C_UNK SetSpriteSlotScroll(s32,M2C_UNK);M2C_UNK ClearTileRect(u16 *,s32,s32);
 M2C_UNK DrawGlyphString(u16 *,u32,u32,u32,u16,u16,u32);
 M2C_UNK StringFormat(void *,const char *,...);M2C_UNK DrawTextLine(s32,s32,s32,void *,s32,s32);
 s32 GetLinkLocalPlayerInfo(void);s32 GetLinkPlayerUnit(s32);s32 GetLinkConnectedPlayerCount(void);s32 GetLinkPhase(void);s32 GetLinkResultCode(void);s32 GetActiveLinkPlayerSlot(s32);
 extern void **gCur3DSpriteEngine,**g3DSpriteEngineMain;
 extern s32 gUnitSlotIds[];
 extern s8 data_0212d2ac[],data_0212d2b0[],data_0212d2c0[],data_0212d2c4[];
 extern char data_0212d2b4[],data_0212d2c8[];extern u16 data_0212d2d4[];
 s8 buf0[16],buf1[16];
 volatile s32 ime;
 void *saved,*unit;
 s32 anim,x,glyphA,glyphB,y,i,z,count,mode;
 u16 scroll;
 UpdateSpriteAnimation(M2C_FIELD(arg0,s32 *,0x68));anim=GetSpriteAnimValue(M2C_FIELD(arg0,s32 *,0x68));
 SetSpriteSlotScroll(anim,0);scroll=-anim;
 saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
 M2C_FIELD(*g3DSpriteEngineMain,u16 *,0x3a)=scroll;
 M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x42)=0;
 M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x38)=scroll;
 M2C_FIELD(*gCur3DSpriteEngine,u16 *,0x40)=0;
 x=(*(s32 *)0x027ffc3c&1)*0x180+0x124;
 if(M2C_FIELD(arg0,u16 *,0x48)&1) {
 unit=(void *)GetLinkLocalPlayerInfo();count=M2C_FIELD(unit,u8 *,0x1c);glyphA=M2C_FIELD(unit,u8 *,0x1b);
 ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24)+0x86),20,2);
 DrawGlyphString(unit,M2C_FIELD(gCur3DSpriteEngine,u32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24),9,3,2,x);
 StringFormat(buf0,data_0212d2b4,data_0212d2b0[0],data_0212d2ac[1]+glyphA,data_0212d2b0[0],data_0212d2ac[1]+count);
 DrawTextLine(26,2,1,buf0,0x9000,(u16)(x+40));x+=52;
 } else {
 ime=DisableUnitListIme();
 unit=(void *)GetLinkPlayerUnit(gUnitSlotIds[M2C_FIELD(arg0,s8 *,0x43)]);
 if(!unit) {M2C_FIELD(arg0,u16 *,0x48)|=0x100;{u32 oldIme=ime;RestoreUnitListIme(oldIme);}return;}
 if((u32)M2C_FIELD(unit,u8 *,0x4a)!=0x60U){{u32 oldIme=ime;RestoreUnitListIme(oldIme);}return;}
 count=M2C_FIELD(unit,u8 *,0x6c);glyphA=GetLinkConnectedPlayerCount();
 if(GetLinkPhase()==7) {
 switch(GetLinkResultCode()) {case 12:M2C_FIELD(arg0,u16 *,0x48)|=0x200;break;case 1:case 11:case 21:M2C_FIELD(arg0,u16 *,0x48)|=0x100;break;default:M2C_FIELD(arg0,u16 *,0x48)|=0x200;break;}
 {u32 oldIme=ime;RestoreUnitListIme(oldIme);}return;
 }
 ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24)+0x86),20,2);
 DrawGlyphString((u16 *)((u8 *)unit+0x50),M2C_FIELD(gCur3DSpriteEngine,u32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24),9,3,2,x);
 StringFormat(buf1,data_0212d2c8,data_0212d2c4[0],data_0212d2c0[1]+glyphA,data_0212d2c4[0],data_0212d2c0[1]+count);
 DrawTextLine(26,2,1,buf1,0x9000,(u16)(x+40));
 {u32 oldIme=ime;RestoreUnitListIme(oldIme);}x+=52;
 }
 y=7;i=0;
 if(count>0){ z=0xe0;
 do {
 unit=(void *)GetActiveLinkPlayerSlot(i);
 if(unit&&GetLinkConnectedPlayerCount()>=2U) {
 ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24)+14+(z<<1)),20,2);
 DrawGlyphString(unit,M2C_FIELD(gCur3DSpriteEngine,u32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24),9,7,(u16)y,x);
 x+=40;
 } else {
 ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24)+14+(z<<1)),20,2);
 DrawGlyphString(data_0212d2d4,M2C_FIELD(gCur3DSpriteEngine,u32 *,0x10),M2C_FIELD(gCur3DSpriteEngine,u32 *,0x24),9,7,(u16)y,x);
 x+=40;
 }
 z+=0x60;y+=3;i++;
 }while(i<count);
 }
 M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;gCur3DSpriteEngine=saved;
}
#pragma opt_propagation reset
M2C_UNK DrawOnlinePlayerListPanel(void *arg0) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    M2C_UNK ClearTileRect(u16 *, s32, s32);
    M2C_UNK DrawGlyphString(u16 *, u32, u32, u32, u16, u16, u32);
    M2C_UNK StringFormat(void *, const char *, ...);
    M2C_UNK DrawTextLine(s32, s32, s32, void *, s32, s32);
    M2C_UNK GetLocalPlayerStatus(void);
    s32 GetLinkPlayerCount(void);
    u32 GetConnectedPlayerCount(void);
    s32 GetOnlinePlayerRecord(s32);
    s32 IsOnlineSessionFlagSet(s32);
    s32 IsOnlineSessionHost(void);
    M2C_UNK DrawTimerDigits(s32, s32, u16, s32, s32);
    extern void **gCur3DSpriteEngine;
    extern void **g3DSpriteEngineMain;
    extern void **g3DSpriteEngineSub;
    extern s8 data_0212d2ec[];
    extern s8 data_0212d2f0[];
    extern char data_0212d2f4[];
    extern u16 data_0212d300[];

    void *savedEngine;
    void *player;
    s32 animValue;
    u16 scroll;
    s32 x, y, i, z;
    s32 playerCount;
    s32 connectedCount;
    void *engine;
    s8 nameBuf[16];
    s16 timeValue;
    u16 f0;
    u32 r3;
    u32 r2;

    UpdateSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x68));
    animValue = GetSpriteAnimValue(M2C_FIELD(arg0, s32 *, 0x68));
    SetSpriteSlotScroll(animValue, 0);
    savedEngine = gCur3DSpriteEngine;
    engine = g3DSpriteEngineMain;
    scroll = -animValue;
    gCur3DSpriteEngine = engine;
    M2C_FIELD(*(void **)engine, u16 *, 0x3a) = scroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x38) = scroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x40) = 0;
    x = (*(s32 *)0x027ffc3c & 1) * 0x180 + 0x124;
    player = (void *)GetLocalPlayerStatus();
    playerCount = GetLinkPlayerCount();
    connectedCount = GetConnectedPlayerCount();
    ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 0x86), 0x14, 2);
    DrawGlyphString((u16 *)player, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, 2, x);
    StringFormat(nameBuf, data_0212d2f4, data_0212d2f0[0], data_0212d2ec[1] + connectedCount, data_0212d2f0[0], data_0212d2ec[1] + playerCount);
    DrawTextLine(0x1a, 2, 1, nameBuf, 0x9000, (u16)(x + 0x28));
    x += 0x34;
    y = 7;
    i = 0;
    if (playerCount > 0) {
        z = 0xe0;
        do {
            player = (void *)GetOnlinePlayerRecord(i);
            if (player != NULL && GetConnectedPlayerCount() >= 2) {
                ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 0x0e + (z << 1)), 0x14, 2);
                DrawGlyphString((u16 *)player, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 7, (u16)y, x);
                x += 0x28;
            } else {
                ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 0x0e + (z << 1)), 0x14, 2);
                DrawGlyphString(data_0212d300, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 7, (u16)y, x);
                x += 0x28;
            }
            z += 0x60;
            y += 3;
            i++;
        } while (i < playerCount);
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    if (GetConnectedPlayerCount() >= 2) {
        if (IsOnlineSessionFlagSet(3) != 0) {
            if (IsOnlineSessionHost() != 0) {
                timeValue = (s16)M2C_FIELD(arg0, s16 *, 0x4c);
                if (timeValue < 0x708) {
                    f0 = M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x00);
                    r3 = ((u32)f0 << 17) >> 30;
                    r2 = 0x3ff & (0x1e0 >> (s32)r3);
                    r2 = r2 | 0x7000;
                    DrawTimerDigits(0xc0, 0xa4, (u16)r2, 0, timeValue);
                }
            }
        }
    }
    gCur3DSpriteEngine = savedEngine;
    if (GetConnectedPlayerCount() >= 2) {
        return;
    }
    if (IsOnlineSessionFlagSet(3) != 0) {
        M2C_FIELD(arg0, u16 *, 0x48) = M2C_FIELD(arg0, u16 *, 0x48) | 0x100;
    }
    return;
}
/* Thunk: draw the online-mode player-list panel, forwarded to
 * DrawOnlinePlayerListPanel. */
void DrawOnlinePlayerListPanelThunkAlt(void);

