/* Split from ov004_02217F5C.c; original range 0x022188B8–0x02218BAC. */
#include "common.h"
#include "battle_map.h"
typedef struct { u16 a, b, c, d, e, f; } Ov004DisplayConfig;

#pragma opt_instruction_scheduling off
void func_ov004_02217f5c(void *arg0);
#pragma opt_instruction_scheduling reset
/* Mark the campaign map-progress view as shown (the scene object's +0x39 shown
 * flag), the class-script action run once its sprites are in place. */
void MapView_MarkShown(void *view) {
    M2C_FIELD(view, s8 *, 0x39) = 1;
}

/* Called when the battle map view is entered: play the mission sound, save the
 * map's story index in the progress word, switch to the non-story animation
 * when the map is not a story mission, and restart the fade transition. */
void MapView_StartBattle(void *view){extern void **gCurrentMap;extern u32 gSaveSlotSummary[2];PlaySoundEffect(0x10014);gSaveSlotSummary[1]=(gSaveSlotSummary[1]&~0xffff)|(u16)(M2C_FIELD(*gCurrentMap,u16 *,MAP_ID)-MAP_ID_STORY_FIRST);if(MapData_GetCategory(M2C_FIELD(*gCurrentMap,u16 *,MAP_ID)))GotoSpriteAnimationLabel(view,7);M2C_FIELD(view,u8 *,0x38)=2;M2C_FIELD(view,u8 *,0x36)=0;}

/* Advance a 16-frame transition, linearly raising the 3D sprite engine's visibility and setting its display flags. */
void func_ov004_02218950(void *transition) {
    void Sprite_ResumeAnimation(void *);
    s8 EaseInterpolate(M2C_UNK, M2C_UNK, M2C_UNK, u8, s32);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    u16 *volatile flagsC0;
    u16 *volatile flags01;
    u16 *volatile flags02;
    u16 *volatile flags04;
    u16 *volatile flags08;
    u16 *volatile flags10;
    u16 *volatile flags100;
    u16 *volatile flags200;
    u16 *volatile flags400;
    u16 *volatile flags800;
    u16 *volatile flags1000;
    s8 visibility;
    void **previousEngine;
    void *engine01;
    void *engine02;
    void *engine04;
    void *engine08;
    void *engine10;
    void *engine100;
    void *engine200;
    void *engine400;
    void *engine800;
    void *engine1000;
    void *engine;

    M2C_FIELD(transition, u8 *, 0x36) = (u8) (M2C_FIELD(transition, u8 *, 0x36) + 1);
    visibility = EaseInterpolate(0, 0, 8, M2C_FIELD(transition, u8 *, 0x36), 0x10);
    previousEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    engine = *g3DSpriteEngineMain;
    flagsC0 = engine + 0x12;
    *flagsC0 = (s16) ((*flagsC0 & ~0xC0) | 0xC0);
    M2C_FIELD(*gCur3DSpriteEngine, s8 *, 0x51) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s8 *, 0x52) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s8 *, 0x53) = visibility;
    engine01 = *gCur3DSpriteEngine;
    flags01 = engine01 + 0x12;
    *flags01 = (s16) ((*flags01 & ~1) | 1);
    engine02 = *gCur3DSpriteEngine;
    flags02 = engine02 + 0x12;
    *flags02 = (s16) (*flags02 | 2);
    engine04 = *gCur3DSpriteEngine;
    flags04 = engine04 + 0x12;
    *flags04 = (s16) (*flags04 | 4);
    engine08 = *gCur3DSpriteEngine;
    flags08 = engine08 + 0x12;
    *flags08 = (s16) (*flags08 | 8);
    engine10 = *gCur3DSpriteEngine;
    flags10 = engine10 + 0x12;
    *flags10 = (s16) (*flags10 | 0x10);
    engine100 = *gCur3DSpriteEngine;
    flags100 = engine100 + 0x12;
    *flags100 = (s16) (*flags100 & ~0x100);
    engine200 = *gCur3DSpriteEngine;
    flags200 = engine200 + 0x12;
    *flags200 = (s16) (*flags200 & ~0x200);
    engine400 = *gCur3DSpriteEngine;
    flags400 = engine400 + 0x12;
    *flags400 = (s16) (*flags400 & ~0x400);
    engine800 = *gCur3DSpriteEngine;
    flags800 = engine800 + 0x12;
    *flags800 = (s16) (*flags800 & ~0x800);
    engine1000 = *gCur3DSpriteEngine;
    flags1000 = engine1000 + 0x12;
    *flags1000 = (s16) (*flags1000 & ~0x1000);
    gCur3DSpriteEngine = previousEngine;
    if ((u32) M2C_FIELD(transition, u8 *, 0x36) < 0x10U) {
        return;
    }
    Sprite_ResumeAnimation(transition);
}

/* Close the ov003 map menu and open the ov004 battle-start window as a child of
 * `owner`. */
void Ov004_ShowBattleStartWindow(M2C_UNK owner) {
    M2C_UNK Ov003_DestroyMapMenu();
    M2C_UNK Ov004_CreateBattleStartWindow(M2C_UNK);
    Ov003_DestroyMapMenu();
    Ov004_CreateBattleStartWindow(owner);
}

/* Spawn the map-view screen object (the campaign map-progress view, with its rank
 * reveal and battle-start actions) as a child of `parent`. */
void CreateMapView(M2C_UNK parent) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapViewClass;
    CreateSpriteObject(&gMapViewClass, parent);
}

