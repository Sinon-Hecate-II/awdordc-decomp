/* 20 functions from 0x020DAA90 to 0x020DB920 (main), found by ds-decomp. */
#include "common.h"
typedef void DAACC_RET;
typedef void DAE_RET;
static inline u32 DisableUnitListIme(void) { u32 old=*(volatile u16 *)0x04000208; *(volatile u16 *)0x04000208=0; return old; }
static inline u32 RestoreUnitListIme(u32 old) { u16 previous; volatile u16 *reg=(volatile u16 *)0x04000208; previous=*reg; *reg=old; return previous; }

/* Entry thunk: run the scroll effect held in the incoming argument on the main
 * sprite engine, forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollEntry(void) {
    M2C_UNK UpdateMainEngineMapScroll();
    UpdateMainEngineMapScroll();
}

/* Veneer: run the scroll effect on the main sprite engine, forwarding it
 * unchanged to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollVeneer(void *scrollEffect) {
    M2C_UNK UpdateMainEngineMapScroll();
    UpdateMainEngineMapScroll(scrollEffect);
}

/* UI-mode dispatch thunk: run the scroll effect on the main sprite engine,
 * forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollThunkAlt(void *scrollEffect) {
    M2C_UNK UpdateMainEngineMapScroll();
    UpdateMainEngineMapScroll(scrollEffect);
}

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk5(void) {
    UpdateMainEngineMapScrollEntry();
}

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk4(void) {
    UpdateMainEngineMapScrollEntry();
}

#pragma opt_strength_reduction off
DAACC_RET DrawLinkUnitSlotList(void *arg0) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    M2C_UNK ClearTileRect(u16 *, s32, s32);
    M2C_UNK DrawGlyphString(u16 *, u32, u32, u32, u16, u16, u32);
    M2C_UNK StringFormat(void *, const char *, ...);
    M2C_UNK DrawTextLine(s32, s32, s32, void *, s32, s32);
    s32 GetLinkPlayerUnit(s32);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    extern s32 gUnitSlotIds[];
    extern s8 data_0212d244[];
    extern s8 data_0212d248[];
    extern char data_0212d24c[];
    extern u16 data_0212d258[];
    extern char data_0212d270[];
    void *saved;
    void *unit;
    s32 temp_r0;
    u16 temp_r3;
    volatile u32 ime;
    u8 v6b;
    u8 v6c;
    s32 x;
    s32 y;
    s32 i;
    s32 z;
    s32 j;
    s8 buf2[16];
    s8 buf[16];

    UpdateSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x68));
    temp_r0 = GetSpriteAnimValue(M2C_FIELD(arg0, s32 *, 0x68));
    SetSpriteSlotScroll(temp_r0, 0);
    saved = gCur3DSpriteEngine;
    temp_r3 = 0 - temp_r0;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, 0x3A) = temp_r3;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x38) = temp_r3;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x40) = 0;

    if (!(M2C_FIELD(arg0, u16 *, 0x48) & 2)) {
        M2C_FIELD(arg0, s8 *, 0x42) = 0;
        x = (*(s32 *)0x027ffc3c & 1) * 0x180 + 0x124;
        y = 2;
        z = 0x40;
        for (i = 0; i < 4; i++) {
            ime = *(volatile u16 *)0x04000208;
            *(volatile u16 *)0x04000208 = 0;
            unit = (void *)GetLinkPlayerUnit(i);
            if (unit == NULL) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (M2C_FIELD(unit, u8 *, 0x4A) != 0x60) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (!(M2C_FIELD(unit, u8 *, 0x4B) & 1)) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (!(M2C_FIELD(unit, u8 *, 0x66) & 2)) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (M2C_FIELD(arg0, s32 *, 0x38) != (s8)M2C_FIELD(unit, s8 *, 0x6D)) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            gUnitSlotIds[(s8)M2C_FIELD(arg0, s8 *, 0x42)] = i;
            v6b = M2C_FIELD(unit, u8 *, 0x6B);
            v6c = M2C_FIELD(unit, u8 *, 0x6C);
            ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 6 + (z << 1)), 0x14, 2);
            DrawGlyphString((u16 *)((u8 *)unit + 0x50), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(buf2, data_0212d24c, data_0212d248[0], data_0212d244[1] + v6b, data_0212d248[0], data_0212d244[1] + v6c);
            DrawTextLine(0x1A, (s16)y, 1, buf2, 0x9000, (u16)(x + 0x28));
            M2C_FIELD(arg0, s8 *, 0x42)++;
            x += 0x34;
            z += 0xA0;
            y += 5;
            if (M2C_FIELD(arg0, s8 *, 0x42) == 4) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                break;
            }
            (void)*(volatile u16 *)0x04000208;
            *(volatile u16 *)0x04000208 = ime;
        }
        for (j = M2C_FIELD(arg0, s8 *, 0x42); j < 4; j++) {
            gUnitSlotIds[j] = -1;
            DrawGlyphString(data_0212d258, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(buf, data_0212d270);
            DrawTextLine(0x1A, (s16)y, 1, buf, 0x9000, (u16)(x + 0x28));
            x += 0x34;
            y += 5;
        }
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    gCur3DSpriteEngine = saved;
    return;
}
M2C_UNK UpdateSpriteAnimation(s32);
/* Advance the unit-list menu sprite's animation (the sprite animation held at
 * menu+0x68) by one step. */
M2C_UNK UpdateUnitListAnimation(void *menu) {
    return UpdateSpriteAnimation(M2C_FIELD(menu, s32 *, 0x68));
}

#pragma opt_strength_reduction off
/* Draws the unit menu's four unit slots: walks the 60 candidate units, keeps those
 * matching the menu's variant (+0x38) and draws each one's portrait and two-glyph
 * name, then fills the unused rows with the empty-slot name. */
DAE_RET DrawUnitSlotList(void *menu) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    M2C_UNK ClearTileRect(u16 *, s32, s32);
    M2C_UNK DrawGlyphString(u16 *, u32, u32, u32, u16, u16, u32);
    M2C_UNK StringFormat(void *, const char *, ...);
    M2C_UNK DrawTextLine(s32, s32, s32, void *, s32, s32);
    s32 GetBattleSlotSummary(s32);
    s32 GetBattleSlotPlayerType(s32);
    s32 GetMatchPlayerRecordInfo(s32, s32);
    void InitOnlinePlayerRecord(void *);
    s32 GetMatchPlayerName(s32, u8 *, u8 *, void *, s32 *);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    extern s32 gUnitSlotIds[];
    extern s8 data_0212d278[];
    extern s8 data_0212d27c[];
    extern char gUnitListNameFormat[];
    extern u16 data_0212d28c[];
    extern char gUnitListEmptyName[];
    void *savedEngine;
    s32 unit, animValue;
    u16 scroll;
    u8 glyphA, glyphB;
    s32 code;
    s32 x, y, i, z, j;
    s8 nameBuf[16], emptyBuf[16];
    u8 info[108];

    UpdateSpriteAnimation(M2C_FIELD(menu, s32 *, 0x68));
    animValue = GetSpriteAnimValue(M2C_FIELD(menu, s32 *, 0x68));
    SetSpriteSlotScroll(animValue, 0);
    savedEngine = gCur3DSpriteEngine;
    scroll = -animValue;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, 0x3a) = scroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x38) = scroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x40) = 0;
    if (!(M2C_FIELD(menu, u16 *, 0x48) & 2)) {
        M2C_FIELD(menu, s8 *, 0x42) = 0;
        x = (*(s32 *)0x027ffc3c & 1) * 0x180 + 0x124;
        y = 2;
        z = 0x40;
        for (i = 0; i < 60; i++) {
            unit = GetBattleSlotSummary(i);
            if (!unit) continue;
            if (GetBattleSlotPlayerType(unit) != 3) continue;
            if (GetMatchPlayerRecordInfo(unit, 0) != 6) continue;
            InitOnlinePlayerRecord(info);
            if (GetMatchPlayerName(unit, &glyphA, &glyphB, info, &code) != 6) continue;
            if (!(info[0x1a] & 2) || glyphA == glyphB) continue;
            if (M2C_FIELD(menu, s32 *, 0x38) != M2C_FIELD(info, s8 *, 0x28)) continue;
            gUnitSlotIds[M2C_FIELD(menu, s8 *, 0x42)] = i;
            ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 6 + (z << 1)), 20, 2);
            DrawGlyphString((u16 *)info, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(nameBuf, gUnitListNameFormat, data_0212d27c[0], data_0212d278[1] + glyphB, data_0212d27c[0], data_0212d278[1] + glyphA);
            DrawTextLine(26, (s16)y, 1, nameBuf, 0x9000, (u16)(x + 0x28));
            M2C_FIELD(menu, s8 *, 0x42)++;
            x += 0x34;
            z += 0xa0;
            y += 5;
            if (M2C_FIELD(menu, s8 *, 0x42) == 4) break;
        }
        for (j = M2C_FIELD(menu, s8 *, 0x42); j < 4; j++) {
            gUnitSlotIds[j] = -1;
            DrawGlyphString(data_0212d28c, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(emptyBuf, gUnitListEmptyName);
            DrawTextLine(26, (s16)y, 1, emptyBuf, 0x9000, (u16)(x + 0x28));
            x += 0x34;
            y += 5;
        }
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    gCur3DSpriteEngine = savedEngine;
}
/* Veneer: draw the unit-list menu's four unit slots, forwarded unchanged to
 * DrawUnitSlotList. */
void DrawUnitSlotListVeneer(void) {
    ((void (*)())DrawUnitSlotList)();
}

/* Entry thunk: draw the connected players' unit slots for `menu`, forwarded to
 * DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListEntry(void *menu) {
    DAACC_RET DrawLinkUnitSlotList();
    DrawLinkUnitSlotList(menu);
}

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded to DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListThunk2(void *menu) {
    DAACC_RET DrawLinkUnitSlotList();
    DrawLinkUnitSlotList(menu);
}

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationThunk(void *menu) {
    M2C_UNK UpdateUnitListAnimation();
    UpdateUnitListAnimation(menu);
}

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationEntry(void *menu) {
    UpdateUnitListAnimation(menu);
}

/* Thunk: draw the unit-slot list for `menu`, forwarded to DrawUnitSlotList. */
void DrawUnitSlotListThunk(void *menu) {
    DrawUnitSlotList(menu);
}

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer2(void) {
    DrawUnitSlotListVeneer();
}

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * to DrawUnitSlotList. */
void DrawUnitSlotListVeneer5(void) {
    ((void (*)())DrawUnitSlotList)();
}

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer6(void) {
    DrawUnitSlotListVeneer();
}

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
void DrawOnlinePlayerListPanelThunkAlt(void) {
    M2C_UNK DrawOnlinePlayerListPanel();
    DrawOnlinePlayerListPanel();
}

