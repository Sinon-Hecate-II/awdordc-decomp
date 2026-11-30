/* 9 functions from 0x02221320 to 0x02222204 (ov011), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"

/* Install the intro sprite vtable and the presentation mode it was created for. */
void InitIntroObject(void *sprite, s32 mode) {
    extern M2C_UNK gIntroSpriteVTable;
    M2C_FIELD(sprite, M2C_UNK **, 0) = &gIntroSpriteVTable;
    M2C_FIELD(sprite, s32 *, INTRO_MODE) = mode;
}

/* Non-deleting destructor of an ov011 intro presentation sprite (slot 0 of
 * gIntroSpriteVTable, installed by InitIntroObject): it owns nothing to release. */
void IntroSprite_Destroy(void) {

}

/* Deleting destructor of an ov011 intro presentation sprite (slot 1 of
 * gIntroSpriteVTable, installed by InitIntroObject): the sprite owns nothing, so
 * just free it and hand the pointer back. */
s32 IntroSprite_Delete(s32 sprite) {
    M2C_UNK MemFree();
    MemFree();
    return sprite;
}

#pragma scheduling off
void ConfigureIntroScreens(void *arg0) {
    M2C_UNK Apply3DSpriteLayout(u16 *);
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    extern M2C_UNK data_ov011_02227f08;
    typedef struct { u16 a, b, c, d, e, f; } T;
    T first;
    s32 mainEngine;
    T second;
    s32 temp_r4;
    mainEngine = g3DSpriteEngineMain;
    first = M2C_FIELD(&data_ov011_02227f08, T *, 0x12);
    second = M2C_FIELD(&data_ov011_02227f08, T *, 6);
    temp_r4 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = mainEngine;
    Apply3DSpriteLayout((u16 *)&first);
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    Apply3DSpriteLayout((u16 *)&second);
    gCur3DSpriteEngine = temp_r4;
}
#pragma scheduling reset
/* Initialise the intro overlay's display: configure the VRAM banks, both 3D
   sprite engines and the intro screen configurations, then start the logo
   animation in its initial state. */
void InitIntroScene(void *logo) {
    M2C_UNK GX_ReleaseBankGrants(void);
    M2C_UNK GX_SetBankForBG(s32);
    M2C_UNK GX_SetBankForSubBG(s32);
    M2C_UNK GX_SetBankForSubOBJ(s32);
    M2C_UNK GX_SetBankForOBJ(s32);
    M2C_UNK GX_SetBankForBGExtPalette(s32);
    M2C_UNK GX_SetBankForBGExtPlttSub(s32);
    M2C_UNK GX_SetBankForOBJExtPlttSub(s32);
    M2C_UNK ApplyScreenMode(s32);
    M2C_UNK Reset3DSpriteBankState(void);
    M2C_UNK Apply3DSpriteBanks(void);
    void ConfigureIntroScreens(void *);
    void InitIntroLogo(void *);

    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;

    s32 savedEngine;
    s32 engineIndex;
    s32 engine;

    GX_ReleaseBankGrants();
    GX_SetBankForBG(3);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForOBJ(0x10);
    GX_SetBankForBGExtPalette(0x60);
    GX_SetBankForBGExtPlttSub(0x80);
    GX_SetBankForOBJExtPlttSub(0x100);
    ConfigureIntroScreens(logo);

    savedEngine = gCur3DSpriteEngine;
    for (engineIndex = 0; engineIndex < 2; engineIndex++) {
        if (engineIndex == 0) {
            gCur3DSpriteEngine = engine = g3DSpriteEngineMain;
        } else {
            gCur3DSpriteEngine = engine = g3DSpriteEngineSub;
        }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)engine; *bankFlags=*bankFlags | 0x10; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags | 0x20; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags | 0x40; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags | 0x80; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags | 0x100; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags & ~0x200; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags & ~0x400; }
        { u16 *volatile bankFlags=(u16 *)*(s32 *)gCur3DSpriteEngine; *bankFlags=*bankFlags & ~0x800; }
        { u16 *volatile oamAttr=(u16 *)(*(s32 *)gCur3DSpriteEngine+0x12); *oamAttr=*oamAttr&~0xC0; }
        ((DS3DSpriteBank *)*(s32 *)gCur3DSpriteEngine)->rowsAbove = 0;
        ((DS3DSpriteBank *)*(s32 *)gCur3DSpriteEngine)->rowsBelow = 0;
        ((DS3DSpriteBank *)*(s32 *)gCur3DSpriteEngine)->filler_53 = 0;
        *(volatile u16 *)((char *)gCur3DSpriteEngine + 0x44) = 0;
        ApplyScreenMode(3);
        Reset3DSpriteBankState();
        Apply3DSpriteBanks();
    }
    gCur3DSpriteEngine = savedEngine;
    *((u8 *)logo + 0x38) = 0;
    InitIntroLogo(logo);
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Start the intro logo's first animation: if it has not started yet (INTRO_STATE
 * 0) begin the opening animation (state 1); otherwise the initial call already
 * picked the opening, so advance to state 2.  Either way the state timer is
 * reset, the stage and sub-state cleared and animation 0x20 selected. */
void InitIntroLogo(void *logo) {
    if (M2C_FIELD(logo, u8 *, INTRO_STATE) == 0) {
        M2C_FIELD(logo, u16 *, INTRO_TIMER) = 0;
        M2C_FIELD(logo, u8 *, INTRO_STAGE) = 0;
        M2C_FIELD(logo, u8 *, INTRO_SUBSTATE) = 0;
        M2C_FIELD(logo, u8 *, INTRO_ANIM) = 0x20;
        M2C_FIELD(logo, u8 *, INTRO_STATE) = 1U;
        return;
    }
    M2C_FIELD(logo, u16 *, INTRO_TIMER) = 0x20;
    M2C_FIELD(logo, u8 *, INTRO_STAGE) = 0;
    M2C_FIELD(logo, u8 *, INTRO_SUBSTATE) = 0;
    M2C_FIELD(logo, u8 *, INTRO_ANIM) = 0x20;
    M2C_FIELD(logo, u8 *, INTRO_STATE) = 2U;
}

/* Pick the intro logo's next state and animation from its presentation mode:
 * in stage 0 mode 1 goes to the title (state 2, animation 2), any other mode
 * except 2 to the opening (state 1), and mode 2 to the stage sequence (state 3,
 * animation 6); on the later stages only mode 2 does anything, playing
 * animation 4. */
void AdvanceIntroLogo(void *logo) {
    M2C_UNK GotoSpriteAnimationLabel(void *, s32);
    s32 mode;
    if (M2C_FIELD(logo, u8 *, INTRO_STAGE) == 0) {
        mode = M2C_FIELD(logo, s32 *, INTRO_MODE);
        if (mode == 1) {
            M2C_FIELD(logo, u8 *, INTRO_STATE) = 2;
            M2C_FIELD(logo, s16 *, INTRO_TIMER) = 0x10;
            GotoSpriteAnimationLabel(logo, 2);
            return;
        }
        if (mode != 2) {
            M2C_FIELD(logo, u8 *, INTRO_STATE) = 1;
            return;
        }
        M2C_FIELD(logo, u8 *, INTRO_STATE) = 3;
        GotoSpriteAnimationLabel(logo, 6);
        return;
    }
    if (M2C_FIELD(logo, s32 *, INTRO_MODE) != 2) return;
    GotoSpriteAnimationLabel(logo, 4);
}

/* Load one opening-sequence image set from its NARC archives into the 3D
 * sprite engines' texture and palette banks.  The asset id picks the archives
 * and the files inside them; the screen argument limits the load to the main
 * engine (0), the sub engine (1) or the engine already selected (3), and any
 * other value loads both.  slot selects the engine's image slot and palette
 * destination.  Both engines are walked, and the engine's asset-loaded bit for
 * the slot is set afterwards. */
void LoadOpeningAssetSet(void *unused, u32 asset, s32 screen, s32 slot) {
M2C_UNK SetFileDirectory(M2C_UNK *); M2C_UNK OpenNarcArchive(M2C_UNK *); M2C_UNK LoadNarcFileDecompressed(M2C_UNK *,s32); M2C_UNK LoadNarcFileToSpriteBuffer(M2C_UNK *,s32,s32); M2C_UNK LoadNarcFileToBGExtPltt(M2C_UNK *,s32,s32,s32); M2C_UNK QueueNarcFileToBGExtPltt(M2C_UNK *,s32,s32,s32); M2C_UNK CloseNarcArchive(void); s32 GetLanguage(void); M2C_UNK *GetLocalizedFileName(M2C_UNK *);
extern s32 gCur3DSpriteEngine, g3DSpriteEngineSub, g3DSpriteEngineMain;
extern M2C_UNK data_ov011_022282a0, data_ov011_022282ac, data_ov011_022282bc, data_ov011_022282c8, data_ov011_022282d4, data_ov011_022282e0, data_ov011_022282f4, data_ov011_02228308, data_ov011_0222831c, data_ov011_02228330, data_ov011_02228344, data_ov011_02228358, data_ov011_0222836c, data_ov011_02228380, data_ov011_02228398, data_ov011_022283ac, data_ov011_022283c0, data_ov011_022283d4, data_ov011_022283e4, data_ov011_022283f0, data_ov011_022283fc, data_ov011_0222840c, data_ov011_02228418, data_ov011_02228424, data_ov011_02228438, data_ov011_0222844c, data_ov011_02228460, data_ov011_02228474, data_ov011_02228488, data_ov011_0222849c, data_ov011_022284b0, data_ov011_022284c4, data_ov011_022284dc, data_ov011_022284f0, data_ov011_02228504, data_ov011_02228518, data_ov011_0222852c, data_ov011_02228540, data_ov011_02228554, data_ov011_02228568, data_ov011_02228580, data_ov011_02228594, data_ov011_022285a8, data_ov011_022285bc, data_ov011_022285d0, data_ov011_022285e4, data_ov011_022285f8, data_ov011_0222860c, data_ov011_02228624, data_ov011_02228638, data_ov011_0222864c, data_ov011_02228660, data_ov011_02228674, data_ov011_02228688, data_ov011_0222869c, data_ov011_022286b0, data_ov011_022286c8, data_ov011_022286dc, data_ov011_022286f0, data_ov011_02228704, data_ov011_02228718, data_ov011_0222872c, data_ov011_02228740, data_ov011_02228754, data_ov011_0222876c, data_ov011_02228780, data_ov011_02228794, data_ov011_022287a8, data_ov011_022287bc, data_ov011_022287d0, data_ov011_022287e4, data_ov011_022287f8, data_ov011_02228804, data_ov011_0222880c, data_ov011_02228814, data_ov011_0222881c, data_ov011_02228838, data_ov011_02228850, data_ov011_02228868, data_ov011_02228880, data_ov011_02228898, data_ov011_022288b0, data_ov011_022288c8, data_ov011_022288e0, data_ov011_022288ec, data_ov011_022288f4, data_ov011_022288fc, data_ov011_02228904, data_ov011_02228910, data_ov011_0222891c, data_ov011_02228928;
s32 savedEngine, engineIndex, engine, language;
SetFileDirectory(&data_ov011_022282a0); savedEngine=gCur3DSpriteEngine; engineIndex=0;
do { if(engineIndex==0) engine=g3DSpriteEngineMain; else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
if(screen==0 && engine!=g3DSpriteEngineMain) goto inc;
if(screen==1 && engine!=g3DSpriteEngineSub) goto inc;
if(screen==3 && engine!=savedEngine) goto inc;
switch((u32)asset) {
/* logo_is: uncompressed .cg and .sc images, .cl palette to the sprite buffer. */
case 0:
OpenNarcArchive(&data_ov011_022282ac);
LoadNarcFileDecompressed(&data_ov011_022282bc,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022282c8,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToSpriteBuffer(&data_ov011_022282d4,0,32);CloseNarcArchive(); break;

/* logo_nintendo: uncompressed .cg and .sc images, .cl palette to the sprite buffer. */
case 1:
OpenNarcArchive(&data_ov011_022282e0);
LoadNarcFileDecompressed(&data_ov011_022282f4,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228308,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToSpriteBuffer(&data_ov011_0222831c,0,32);CloseNarcArchive(); break;

/* title main background: .cg and .sc images, .cl palette to BG extended palette. */
case 3:
OpenNarcArchive(&data_ov011_02228330);
LoadNarcFileDecompressed(&data_ov011_02228344,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228358,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_0222836c,slot,0,512);CloseNarcArchive(); break;

/* title sub background: .cg and .sc images, .cl palette to BG extended palette. */
case 4:
OpenNarcArchive(&data_ov011_02228380);
LoadNarcFileDecompressed(&data_ov011_02228398,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022283ac,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_022283c0,slot,0,512);CloseNarcArchive(); break;

/* meteor01: .cg image and .cl palette to BG extended palette. */
case 5:
OpenNarcArchive(&data_ov011_022283d4);
LoadNarcFileDecompressed(&data_ov011_022283e4,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileToBGExtPltt(&data_ov011_022283f0,slot,0,512);CloseNarcArchive(); break;

/* meteor01 again: .cg image and .cl palette to BG extended palette. */
case 6:
OpenNarcArchive(&data_ov011_022283fc);
LoadNarcFileDecompressed(&data_ov011_0222840c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileToBGExtPltt(&data_ov011_02228418,slot,0,512);CloseNarcArchive(); break;

/* BG_meteor_main: .cg and .sc images, .cl palette to BG extended palette. */
case 11:
OpenNarcArchive(&data_ov011_02228424);
LoadNarcFileDecompressed(&data_ov011_02228438,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_0222844c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_02228460,slot,0,512);CloseNarcArchive(); break;

/* BG_meteor_sub: .cg and .sc images, .cl palette to BG extended palette. */
case 12:
OpenNarcArchive(&data_ov011_02228474);
LoadNarcFileDecompressed(&data_ov011_02228488,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_0222849c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_022284b0,slot,0,512);CloseNarcArchive(); break;

/* OP_2_meteor_down: .cg and .sc images, .cl palette to BG extended palette. */
case 7:
OpenNarcArchive(&data_ov011_022284c4);
LoadNarcFileDecompressed(&data_ov011_022284dc,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022284f0,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_02228504,slot,0,512);CloseNarcArchive(); break;

/* OP_2_meteor_up: .cg and .sc images, .cl palette to BG extended palette. */
case 8:
OpenNarcArchive(&data_ov011_02228518);
LoadNarcFileDecompressed(&data_ov011_0222852c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228540,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_02228554,slot,0,512);CloseNarcArchive(); break;

/* OP_3_city_down1: .cg and .sc images, .cl palette to BG extended palette. */
case 9:
OpenNarcArchive(&data_ov011_02228568);
LoadNarcFileDecompressed(&data_ov011_02228580,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228594,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_022285a8,slot,0,512);CloseNarcArchive(); break;

/* OP_3_city_up1: .cg and .sc images, .cl palette to BG extended palette. */
case 10:
OpenNarcArchive(&data_ov011_022285bc);
LoadNarcFileDecompressed(&data_ov011_022285d0,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022285e4,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_022285f8,slot,0,512);CloseNarcArchive(); break;

/* OP_3_city_down2: .cg and .sc images, .cl palette to BG extended palette. */
case 13:
OpenNarcArchive(&data_ov011_0222860c);
LoadNarcFileDecompressed(&data_ov011_02228624,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228638,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_0222864c,slot,0,512);CloseNarcArchive(); break;

/* OP_3_city_up (screen 2): .cg and .sc images, .cl palette to BG extended palette. */
case 14:
OpenNarcArchive(&data_ov011_02228660);
LoadNarcFileDecompressed(&data_ov011_02228674,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228688,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_0222869c,slot,0,512);CloseNarcArchive(); break;

/* OP_3_down_flash: .cg and .sc images, .cl palette queued to BG extended palette. */
case 15:
OpenNarcArchive(&data_ov011_022286b0);
LoadNarcFileDecompressed(&data_ov011_022286c8,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022286dc,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
QueueNarcFileToBGExtPltt(&data_ov011_022286f0,slot,0,512);CloseNarcArchive(); break;

/* OP_3_up_flash: .cg and .sc images, .cl palette queued to BG extended palette. */
case 16:
OpenNarcArchive(&data_ov011_02228704);
LoadNarcFileDecompressed(&data_ov011_02228718,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_0222872c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
QueueNarcFileToBGExtPltt(&data_ov011_02228740,slot,0,512);CloseNarcArchive(); break;

/* BG_meteor2_main: .cg and .sc images, .cl palette to BG extended palette. */
case 17:
OpenNarcArchive(&data_ov011_02228754);
LoadNarcFileDecompressed(&data_ov011_0222876c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228780,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_02228794,slot,0,512);CloseNarcArchive(); break;

/* BG_meteor2_sub: .cg and .sc images, .cl palette to BG extended palette. */
case 18:
OpenNarcArchive(&data_ov011_022287a8);
LoadNarcFileDecompressed(&data_ov011_022287bc,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022287d0,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToBGExtPltt(&data_ov011_022287e4,slot,0,512);CloseNarcArchive(); break;

/* kumo: .cg and .sc images, .cl palette to the sprite buffer. */
case 19:
OpenNarcArchive(&data_ov011_022287f8);
LoadNarcFileDecompressed(&data_ov011_02228804,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_0222880c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToSpriteBuffer(&data_ov011_02228814,0,32);CloseNarcArchive(); break;

/* BG_title_main_flash: .cg and .sc images, .cl palette queued to BG extended palette. */
case 20:
OpenNarcArchive(&data_ov011_0222881c);
LoadNarcFileDecompressed(&data_ov011_02228838,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_02228850,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
QueueNarcFileToBGExtPltt(&data_ov011_02228868,slot,0,512);CloseNarcArchive(); break;

/* BG_title_sub_flash: .cg and .sc images, .cl palette queued to BG extended palette. */
case 21:
OpenNarcArchive(&data_ov011_02228880);
LoadNarcFileDecompressed(&data_ov011_02228898,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_022288b0,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
QueueNarcFileToBGExtPltt(&data_ov011_022288c8,slot,0,512);CloseNarcArchive(); break;

/* ESRB screen: localized ESRB archive in English, French or Spanish, else e_ESRB. */
case 22:
language=GetLanguage(); if(language==1||language==2||language==5) {
OpenNarcArchive(GetLocalizedFileName(&data_ov011_022288e0));
LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov011_022288ec), M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov011_022288f4), M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToSpriteBuffer(GetLocalizedFileName(&data_ov011_022288fc),0,32); CloseNarcArchive(); break; }
OpenNarcArchive(&data_ov011_02228904);
LoadNarcFileDecompressed(&data_ov011_02228910,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,12));
LoadNarcFileDecompressed(&data_ov011_0222891c,M2C_FIELD(gCur3DSpriteEngine+slot*4,s32 *,32));
LoadNarcFileToSpriteBuffer(&data_ov011_02228928,0,32);CloseNarcArchive(); break;
} M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46) |= 1<<slot;
inc: engineIndex++; }while(engineIndex<2); gCur3DSpriteEngine=savedEngine;
}

void LoadOpeningScreenAssets(s32 unused, u32 asset, s32 screen) {
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK LoadDecompressedFileTo(M2C_UNK *, s32);
    M2C_UNK LoadFileToSpriteBuffer(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK LoadFileToOBJExtPltt(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK *GetLocalizedFileName(M2C_UNK *);
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern M2C_UNK gOpeningDirectoryPath;
    extern M2C_UNK gPressStartCgPath;
    extern M2C_UNK gPressStartClPath;
    extern M2C_UNK gCopyrightCgPath;
    extern M2C_UNK gCopyrightClPath;
    extern M2C_UNK gPrologueText01CgPath;
    extern M2C_UNK gPrologueText01ClPath;
    extern M2C_UNK gPrologueText02CgPath;
    extern M2C_UNK gPrologueText02ClPath;
    extern M2C_UNK gPrologueText03CgPath;
    extern M2C_UNK gPrologueText03ClPath;
    extern M2C_UNK gPrologueText04CgPath;
    extern M2C_UNK gPrologueText04ClPath;
    extern M2C_UNK gTitleNoaCgPath;
    extern M2C_UNK gTitleNoaClPath;

    s32 savedEngine;
    s32 engineIndex;
    s32 engine;

    /* Load one opening-sequence image and its palette on the requested
       engine (0 main, 1 sub, 3 the one in use), or on both when screen
       is something else. */
    SetFileDirectory(&gOpeningDirectoryPath);

    savedEngine = gCur3DSpriteEngine;

    engineIndex = 0;
    do {
        if (engineIndex == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }

        gCur3DSpriteEngine = engine;

        if (screen == 0 && engine != g3DSpriteEngineMain) goto inc;
        if (screen == 1 && engine != g3DSpriteEngineSub) goto inc;
        if (screen == 3 && engine != savedEngine) goto inc;

        switch (asset) {
            case 0:
                LoadDecompressedFileTo(GetLocalizedFileName(&gPressStartCgPath), M2C_FIELD(engine, s32 *, 0x1C));
                LoadFileToSpriteBuffer(&gPressStartClPath, 0x200, 0x20);
                break;
            case 1:
                LoadDecompressedFileTo(&gCopyrightCgPath, M2C_FIELD(engine, s32 *, 0x1C) + 0x800);
                LoadFileToSpriteBuffer(&gCopyrightClPath, 0x2C0, 0x20);
                break;
            case 3:
                LoadDecompressedFileTo(GetLocalizedFileName(&gPrologueText01CgPath), M2C_FIELD(engine, s32 *, 0x1C));
                LoadFileToSpriteBuffer(&gPrologueText01ClPath, 0x200, 0x20);
                break;
            case 4:
                LoadDecompressedFileTo(GetLocalizedFileName(&gPrologueText02CgPath), M2C_FIELD(engine, s32 *, 0x1C));
                LoadFileToSpriteBuffer(&gPrologueText02ClPath, 0x200, 0x20);
                break;
            case 5:
                LoadDecompressedFileTo(GetLocalizedFileName(&gPrologueText03CgPath), M2C_FIELD(engine, s32 *, 0x1C));
                LoadFileToSpriteBuffer(&gPrologueText03ClPath, 0x200, 0x20);
                break;
            case 6:
                LoadDecompressedFileTo(GetLocalizedFileName(&gPrologueText04CgPath), M2C_FIELD(engine, s32 *, 0x1C));
                LoadFileToSpriteBuffer(&gPrologueText04ClPath, 0x200, 0x20);
                break;
            case 7:
                LoadDecompressedFileTo(&gTitleNoaCgPath, M2C_FIELD(engine, s32 *, 0x1C));
                LoadFileToOBJExtPltt(&gTitleNoaClPath, 0, 0, 0x200);
                break;
            default:
                break;
        }

inc:
        engineIndex += 1;
    } while (engineIndex < 2);

    gCur3DSpriteEngine = savedEngine;
}

