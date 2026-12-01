/* Split from ov003_021E5E24.c; original range 0x021E6204–0x021E6C2C. */
#include "common.h"
#include "ov003_scene.h"
typedef struct { u32 played:1;u32 rest:31; } MapPlayedFlag;
typedef struct {u32 first:8;u32 second:6;u32 third:6;u32 rest:12;} MapStampCounts;

void func_ov003_021e5e24(void *arg0,s32 slide);

/* Scene entry method: mark the ov003 scene active and create the ov006
 * map-list object attached to `parent`. */
M2C_UNK Ov003_ShowMapListScene(M2C_UNK parent) {
    M2C_UNK SetOv003SceneState(s32);
    M2C_UNK CreateMapListObject(M2C_UNK);
    SetOv003SceneState(1);
    return CreateMapListObject(parent);
}

/* Class-script action of the ov003 map-info scene: forward to the scene
 * object's virtual init method at vtable offset 0xC. */
void Ov003_MapInfoScene_CallInit(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), 0xC)(scene);
}

/* Sets up rendering layer 0xE1 and its dimensions for the given object. */
void func_ov003_021e6234(void *obj) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK ClearTileRect(s32, M2C_UNK, M2C_UNK);
    M2C_UNK DrawTextLine(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32);
    M2C_UNK ResetMapUnits();
    M2C_UNK SetTextSpriteValue(s32, s32);
    M2C_UNK DrawMapPreviewLayer(s32, s32, s32, M2C_UNK);
    M2C_UNK CountMapProperties(s32);
    M2C_UNK LoadBattleMap(M2C_UNK);
    M2C_UNK PreloadMapTileset(M2C_UNK);
    s32 GetMapName(M2C_UNK);
    s32 GetReceivedMapDisplayValue();
    extern void **gCurrentMap;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    void *savedContext;

    ResetMapUnits();
    PreloadMapTileset(0xE1);
    LoadBattleMap(0xE1);
    M2C_FIELD(obj, s16 *, 0x62) = (s16) (M2C_FIELD(*gCurrentMap, u16 *, 0x5144) * 4);
    M2C_FIELD(obj, s16 *, 0x64) = (s16) (M2C_FIELD(*gCurrentMap, u16 *, 0x5146) * 4);
    CountMapProperties(M2C_FIELD(obj, s32 *, 0x68) + 4);
    savedContext = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    ClearTileRect(M2C_FIELD(g3DSpriteEngineSub, s32 *, 0x2C), 9, 2);
    DrawTextLine(0, 0, 3, GetMapName(0xE1), 0x9000, 0x11);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 8);
    Clear3DSpriteLayer(0);
    DrawMapPreviewLayer(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xC), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20), 0x143, 5);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 1);
    gCur3DSpriteEngine = savedContext;
    SetTextSpriteValue(M2C_FIELD(obj, s32 *, 0x58), GetReceivedMapDisplayValue());
}

/* Class-script action: redraw the ov003 map-info scene (tail-call thunk). */
void Ov003_RedrawMapInfoScene(void) {
    M2C_UNK func_ov003_021e583c();
    func_ov003_021e583c();
}

/* Class-script action of the ov003 map-info scene: forward to the scene object's
 * virtual show/enter method at vtable offset 0x14. */
void Ov003_MapInfoScene_CallShow(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_SHOW)(scene);
}

/* Show the ov003 map-info scene: start its three 12-frame intro tweens (the
 * map, its heading and the unit-category strip slide into place), show the map
 * and unit sprites and mark the scene visible. */
void Ov003_ShowMapInfoScene(void *scene) {
    M2C_UNK Show3DSpriteSlide(s32);
    SpriteTween *tween;
    void *spriteHolder;

    tween = M2C_FIELD(scene, SpriteTween **, 0x3C);
    tween->from = 0x100;
    tween->to = 0;
    tween->duration = 0xC;
    tween->current = tween->start;
    tween = M2C_FIELD(scene, SpriteTween **, 0x40);
    tween->from = 0xC0;
    tween->to = 0x68;
    tween->duration = 0xC;
    tween->current = tween->start;
    tween = M2C_FIELD(scene, SpriteTween **, 0x44);
    tween->from = 0xC0;
    tween->to = 0x90;
    tween->duration = 0xC;
    tween->current = tween->start;
    Show3DSpriteSlide(M2C_FIELD(scene, s32 *, 0x5C));
    spriteHolder = M2C_FIELD(scene, void **, 0x48);
    Show3DSpriteSlide(M2C_FIELD(spriteHolder, s32 *, 0));
    M2C_FIELD(scene, s8 *, 0x39) = 1;
}

/* Class-script action of the ov003 map-info scene: run its confirm-input
 * handler on the carried scene object. */
void Ov003_MapInfoScene_CallConfirmInput(void) {
    M2C_UNK Ov003_MapInfoConfirmInput();
    Ov003_MapInfoConfirmInput();
}

/* Class-script action of the ov003 map-info scene: forward to the scene object's
 * virtual hide method at vtable offset 0x18, which slides the scene out again. */
void Ov003_MapInfoScene_CallHide(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_HIDE)(scene);
}

/* Map-info scene interface method: do nothing while the battle map's A-button
 * confirm prompt is disabled (the scene caches that state in its +0x60 flag). */
void Ov003_MapInfoScene_SkipIfConfirmDisabled(void *scene) {
    if (M2C_FIELD(scene, u8 *, 0x60)) return;
}

/* Class-script action of the ov003 map-info scene: forward to the scene object's
 * virtual resume method at vtable offset 0x10, which restarts the map-info
 * sprites' animation after it was paused. */
void Ov003_MapInfoScene_CallResume(void **scene) {
    M2C_FIELD(*scene, void (**)(void *), OV003_SCENE_VT_RESUME)(scene);
}

/* Whether the map-info scene's top intro tween is still running (its frame
 * counter has not reached its duration). */
u8 Ov003_IsMapInfoSceneTweenRunning(void *scene) {
    s32 finished;
    u8 running;
    SpriteTween *tween;

    tween = M2C_FIELD(scene, SpriteTween **, 0x3C);
    if (tween->current == tween->duration) {
        finished = 1;
    } else {
        finished = 0;
    }
    if (!(finished & 0xFF)) {
        running = 1;
    } else {
        running = 0;
    }
    return running;
}

/* Class-script action: show the ov003 map-list scene. */
void Ov003_MapListScene_ShowAction(void) {
    M2C_UNK Ov003_ShowMapListScene();
    Ov003_ShowMapListScene();
}

/* Scene method of the map-info scene: cache in the scene's flag byte (+0x60)
 * whether the battle map's A-button confirm prompt is currently disabled (the
 * scene takes it away while it is up) and return that value. */
u8 Ov003_UpdateMapConfirmFlag(void *scene) {
    s32 IsMapConfirmEnabled();

    M2C_FIELD(scene, u8 *, 0x60) = 0;
    M2C_FIELD(scene, u8 *, 0x60) = IsMapConfirmEnabled() == 0;
    return M2C_FIELD(scene, u8 *, 0x60);
}

/* Build an ov003 scene object (class gOv003SceneClass): install the base and
 * ov003 scene vtables, then attach its three slide tweens, a one-sprite holder,
 * four number labels and the 0x40-byte map-list child. */
void CreateOv003Scene(M2C_UNK arg0) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    M2C_UNK **MemAlloc(M2C_UNK);
    M2C_UNK AcquireUsernameFont();
    M2C_UNK SetOv003SceneClass(M2C_UNK *);
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK gOv003SceneClass;
    extern M2C_UNK data_ov003_0220f6f8;
    extern M2C_UNK data_ov003_0220f700;
    extern M2C_UNK gOv003SceneChildVTable;
    extern M2C_UNK gOv003SceneVTable;
    extern M2C_UNK gOv003SceneIfaceVTable;
    M2C_UNK **label50Flags2;
    M2C_UNK **label50Flags;
    M2C_UNK **label54;
    M2C_UNK **mapList;
    M2C_UNK **tween3C;
    M2C_UNK **tween40;
    M2C_UNK **tween44;
    M2C_UNK **spriteHolder;
    M2C_UNK **label4C;
    M2C_UNK **label50;
    M2C_UNK **label58;
    M2C_UNK **label4CFlags;
    M2C_UNK **label4CFlags2;
    M2C_UNK **label58Flags;
    M2C_UNK **label54Flags;
    void *scene;

    SetOv003SceneClass(&gOv003SceneClass);
    scene = CreateSpriteFromClass(&gOv003SceneClass, arg0);
    if (scene == NULL) {
        return;
    }
    M2C_FIELD(scene, M2C_UNK **, 0) = &gSceneBaseVTable;
    M2C_FIELD(scene, M2C_UNK **, 0x34) = &gSceneBaseIfaceVTable;
    M2C_FIELD(scene, M2C_UNK **, 0) = &gOv003SceneVTable;
    M2C_FIELD(scene, M2C_UNK **, 0x34) = &gOv003SceneIfaceVTable;
    M2C_FIELD(scene, s8 *, 0x38) = 0;
    M2C_FIELD(scene, s8 *, 0x39) = 0;
    M2C_FIELD(scene, M2C_UNK ***, 0x3C) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x40) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x44) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x48) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x4C) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x50) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x54) = NULL;
    M2C_FIELD(scene, M2C_UNK ***, 0x58) = NULL;
    M2C_FIELD(scene, s32 *, 0x5C) = 0;
    M2C_FIELD(scene, s8 *, 0x60) = 0;
    M2C_FIELD(scene, M2C_UNK ***, 0x68) = NULL;
    AcquireUsernameFont();
    mapList = MemAlloc(0x40);
    if (mapList != NULL) {
        *mapList = &gOv003SceneChildVTable;
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x68) = mapList;
    tween3C = MemAlloc(0x12);
    if (tween3C != NULL) {
        M2C_FIELD(tween3C, s8 *, 0) = 4;
        M2C_FIELD(tween3C, s8 *, 1) = 0;
        M2C_FIELD(tween3C, u16 *, 2) = 0U;
        M2C_FIELD(tween3C, u16 *, 4) = 0U;
        M2C_FIELD(tween3C, s16 *, 6) = 1;
        M2C_FIELD(tween3C, s16 *, 8) = 0;
        M2C_FIELD(tween3C, s16 *, 0xA) = 1;
        M2C_FIELD(tween3C, s16 *, 0xC) = 1;
        M2C_FIELD(tween3C, s16 *, 0xE) = 0;
        M2C_FIELD(tween3C, s16 *, 0x10) = 0;
        M2C_FIELD(tween3C, u16 *, 2) = (u16) M2C_FIELD(tween3C, u16 *, 4);
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x3C) = tween3C;
    tween40 = MemAlloc(0x12);
    if (tween40 != NULL) {
        M2C_FIELD(tween40, s8 *, 0) = 4;
        M2C_FIELD(tween40, s8 *, 1) = 0;
        M2C_FIELD(tween40, u16 *, 2) = 0U;
        M2C_FIELD(tween40, u16 *, 4) = 0U;
        M2C_FIELD(tween40, s16 *, 6) = 1;
        M2C_FIELD(tween40, s16 *, 8) = 0;
        M2C_FIELD(tween40, s16 *, 0xA) = 1;
        M2C_FIELD(tween40, s16 *, 0xC) = 1;
        M2C_FIELD(tween40, s16 *, 0xE) = 0;
        M2C_FIELD(tween40, s16 *, 0x10) = 0;
        M2C_FIELD(tween40, u16 *, 2) = (u16) M2C_FIELD(tween40, u16 *, 4);
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x40) = tween40;
    tween44 = MemAlloc(0x12);
    if (tween44 != NULL) {
        M2C_FIELD(tween44, s8 *, 0) = 4;
        M2C_FIELD(tween44, s8 *, 1) = 0;
        M2C_FIELD(tween44, u16 *, 2) = 0U;
        M2C_FIELD(tween44, u16 *, 4) = 0U;
        M2C_FIELD(tween44, s16 *, 6) = 1;
        M2C_FIELD(tween44, s16 *, 8) = 0;
        M2C_FIELD(tween44, s16 *, 0xA) = 1;
        M2C_FIELD(tween44, s16 *, 0xC) = 1;
        M2C_FIELD(tween44, s16 *, 0xE) = 0;
        M2C_FIELD(tween44, s16 *, 0x10) = 0;
        M2C_FIELD(tween44, u16 *, 2) = (u16) M2C_FIELD(tween44, u16 *, 4);
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x44) = tween44;
    spriteHolder = MemAlloc(4);
    if (spriteHolder != NULL) {
        *spriteHolder = NULL;
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x48) = spriteHolder;
    label4C = MemAlloc(0x2C);
    if (label4C != NULL) {
        M2C_FIELD(label4C, M2C_UNK **, 0) = &gHeapObjectVTable;
        M2C_FIELD(label4C, s8 *, 4) = 0;
        M2C_FIELD(label4C, s16 *, 0x12) = 0;
        M2C_FIELD(label4C, s8 *, 0x14) = 8;
        M2C_FIELD(label4C, s8 *, 0x15) = 8;
        M2C_FIELD(label4C, s8 *, 0x16) = 1;
        M2C_FIELD(label4C, s8 *, 0x17) = 8;
        M2C_FIELD(label4C, s8 *, 0x18) = 8;
        ((SceneViewLabel *)label4C)->flags.first = 0;
        ((SceneViewLabel *)label4C)->flags.second = 0;
        ((SceneViewLabel *)label4C)->flags.third = 2;
        M2C_FIELD(label4C, s8 *, 0x21) = 0;
        M2C_FIELD(label4C, s32 *, 0x24) = 0;
        M2C_FIELD(label4C, u8 *, 0x28) = (u8) (M2C_FIELD(label4C, u8 *, 0x28) & ~0xE0);
        M2C_FIELD(label4C, s8 *, 0x29) = 0;
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x4C) = label4C;
    M2C_FIELD(label4C, s8 *, 0x16) = 2;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x4C), s8 *, 0x14) = 8;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x4C), s8 *, 0x17) = 8;
    SetTextSpriteValue(M2C_FIELD(scene, M2C_UNK ***, 0x4C), 0);
    label4CFlags = M2C_FIELD(scene, M2C_UNK ***, 0x4C);
    M2C_FIELD(label4CFlags, u8 *, 0x20) = (u8) ((M2C_FIELD(label4CFlags, u8 *, 0x20) & ~0xE0) | 0x40);
    label4CFlags2 = M2C_FIELD(scene, M2C_UNK ***, 0x4C);
    M2C_FIELD(label4CFlags2, u8 *, 0x28) = (u8) ((M2C_FIELD(label4CFlags2, u8 *, 0x28) & ~0xE0) | 0x20);
    label50 = MemAlloc(0x2C);
    if (label50 != NULL) {
        M2C_FIELD(label50, M2C_UNK **, 0) = &gHeapObjectVTable;
        M2C_FIELD(label50, s8 *, 4) = 0;
        M2C_FIELD(label50, s16 *, 0x12) = 0;
        M2C_FIELD(label50, s8 *, 0x14) = 8;
        M2C_FIELD(label50, s8 *, 0x15) = 8;
        M2C_FIELD(label50, s8 *, 0x16) = 1;
        M2C_FIELD(label50, s8 *, 0x17) = 8;
        M2C_FIELD(label50, s8 *, 0x18) = 8;
        ((SceneViewLabel *)label50)->flags.first = 0;
        ((SceneViewLabel *)label50)->flags.second = 0;
        ((SceneViewLabel *)label50)->flags.third = 2;
        M2C_FIELD(label50, s8 *, 0x21) = 0;
        M2C_FIELD(label50, s32 *, 0x24) = 0;
        M2C_FIELD(label50, u8 *, 0x28) = (u8) (M2C_FIELD(label50, u8 *, 0x28) & ~0xE0);
        M2C_FIELD(label50, s8 *, 0x29) = 0;
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x50) = label50;
    M2C_FIELD(label50, s8 *, 0x16) = 2;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x50), s8 *, 0x14) = 8;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x50), s8 *, 0x17) = 8;
    SetTextSpriteValue(M2C_FIELD(scene, M2C_UNK ***, 0x50), 0);
    label50Flags = M2C_FIELD(scene, M2C_UNK ***, 0x50);
    M2C_FIELD(label50Flags, u8 *, 0x20) = (u8) ((M2C_FIELD(label50Flags, u8 *, 0x20) & ~0xE0) | 0x40);
    label50Flags2 = M2C_FIELD(scene, M2C_UNK ***, 0x50);
    M2C_FIELD(label50Flags2, u8 *, 0x28) = (u8) (M2C_FIELD(label50Flags2, u8 *, 0x28) & ~0xE0);
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x50), s16 *, 0x12) = 0x270;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x50), s8 *, 0x21) = 9;
    label58 = MemAlloc(0x2C);
    if (label58 != NULL) {
        M2C_FIELD(label58, M2C_UNK **, 0) = &gHeapObjectVTable;
        M2C_FIELD(label58, s8 *, 4) = 0;
        M2C_FIELD(label58, s16 *, 0x12) = 0;
        M2C_FIELD(label58, s8 *, 0x14) = 8;
        M2C_FIELD(label58, s8 *, 0x15) = 8;
        M2C_FIELD(label58, s8 *, 0x16) = 1;
        M2C_FIELD(label58, s8 *, 0x17) = 8;
        M2C_FIELD(label58, s8 *, 0x18) = 8;
        ((SceneViewLabel *)label58)->flags.first = 0;
        ((SceneViewLabel *)label58)->flags.second = 0;
        ((SceneViewLabel *)label58)->flags.third = 2;
        M2C_FIELD(label58, s8 *, 0x21) = 0;
        M2C_FIELD(label58, s32 *, 0x24) = 0;
        M2C_FIELD(label58, u8 *, 0x28) = (u8) (M2C_FIELD(label58, u8 *, 0x28) & ~0xE0);
        M2C_FIELD(label58, s8 *, 0x29) = 0;
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x58) = label58;
    M2C_FIELD(label58, s16 *, 0x12) = 0x1E8;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s8 *, 0x16) = 0x10;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s8 *, 0x14) = 0x1A;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s8 *, 0x15) = 0x20;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s8 *, 0x17) = 0x22;
    label58Flags = M2C_FIELD(scene, M2C_UNK ***, 0x58);
    M2C_FIELD(label58Flags, u8 *, 0x20) = (u8) (M2C_FIELD(label58Flags, u8 *, 0x20) & ~0xE0);
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s8 *, 0x21) = 7;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s8 *, 0x29) = 2;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), s16 *, 8) = 0x80;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x58), M2C_UNK **, 0x24) = &data_ov003_0220f700;
    label54 = MemAlloc(0x2C);
    if (label54 != NULL) {
        M2C_FIELD(label54, M2C_UNK **, 0) = &gHeapObjectVTable;
        M2C_FIELD(label54, s8 *, 4) = 0;
        M2C_FIELD(label54, s16 *, 0x12) = 0;
        M2C_FIELD(label54, s8 *, 0x14) = 8;
        M2C_FIELD(label54, s8 *, 0x15) = 8;
        M2C_FIELD(label54, s8 *, 0x16) = 1;
        M2C_FIELD(label54, s8 *, 0x17) = 8;
        M2C_FIELD(label54, s8 *, 0x18) = 8;
        ((SceneViewLabel *)label54)->flags.first = 0;
        ((SceneViewLabel *)label54)->flags.second = 0;
        ((SceneViewLabel *)label54)->flags.third = 2;
        M2C_FIELD(label54, s8 *, 0x21) = 0;
        M2C_FIELD(label54, s32 *, 0x24) = 0;
        M2C_FIELD(label54, u8 *, 0x28) = (u8) (M2C_FIELD(label54, u8 *, 0x28) & ~0xE0);
        M2C_FIELD(label54, s8 *, 0x29) = 0;
    }
    M2C_FIELD(scene, M2C_UNK ***, 0x54) = label54;
    M2C_FIELD(label54, s16 *, 0x12) = 0x1B4;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x54), s8 *, 0x16) = 4;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x54), s8 *, 0x14) = 0x10;
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x54), s8 *, 0x17) = 0xB;
    label54Flags = M2C_FIELD(scene, M2C_UNK ***, 0x54);
    M2C_FIELD(label54Flags, u8 *, 0x20) = (u8) ((M2C_FIELD(label54Flags, u8 *, 0x20) & ~0xE0) | 0x40);
    M2C_FIELD(M2C_FIELD(scene, M2C_UNK ***, 0x54), M2C_UNK **, 0x24) = &data_ov003_0220f6f8;
}

/* The ov003 scene's destructor slot: install the destruction vtables, release the
 * scene's heap reference, destroy each attached sub-object through the vtable
 * pointer at its start, free the owned buffers and sprites, and leave the scene
 * in state 4 without freeing the object itself. */
void *Ov003Scene_Destructor(void *scene) {
    M2C_UNK DeleteSpriteObject();
    M2C_UNK RemoveMapViewSprites();
    M2C_UNK LoadCampaignMapHeaders();
    M2C_UNK ReleaseUsernameFont();
    extern M2C_UNK gOv003SceneVTable;
    extern M2C_UNK gOv003SceneIfaceVTable;
    M2C_UNK SetOv003SceneState(s32);
    M2C_UNK MemFree();
    s32 *spriteHolder;
    void **child68;
    void **child4C;
    void **child50;
    void **child58;
    void **child54;

    M2C_FIELD(scene, M2C_UNK **, 0) = &gOv003SceneVTable;
    M2C_FIELD(scene, M2C_UNK **, 0x34) = &gOv003SceneIfaceVTable;
    ReleaseUsernameFont();
    child68 = M2C_FIELD(scene, void ***, 0x68);
    if (child68 != NULL) {
        M2C_FIELD(*child68, void (**)(void *), 4)(child68);
    }
    if (M2C_FIELD(scene, s32 *, 0x3C) != 0) {
        MemFree();
    }
    if (M2C_FIELD(scene, s32 *, 0x40) != 0) {
        MemFree();
    }
    if (M2C_FIELD(scene, s32 *, 0x44) != 0) {
        MemFree();
    }
    spriteHolder = M2C_FIELD(scene, s32 **, 0x48);
    if (spriteHolder != NULL) {
        if (*spriteHolder != 0) {
            DeleteSpriteObject();
        }
        MemFree(spriteHolder);
    }
    child4C = M2C_FIELD(scene, void ***, 0x4C);
    if (child4C != NULL) {
        M2C_FIELD(*child4C, void (**)(void *), 4)(child4C);
    }
    child50 = M2C_FIELD(scene, void ***, 0x50);
    if (child50 != NULL) {
        M2C_FIELD(*child50, void (**)(void *), 4)(child50);
    }
    child58 = M2C_FIELD(scene, void ***, 0x58);
    if (child58 != NULL) {
        M2C_FIELD(*child58, void (**)(void *), 4)(child58);
    }
    child54 = M2C_FIELD(scene, void ***, 0x54);
    if (child54 != NULL) {
        M2C_FIELD(*child54, void (**)(void *), 4)(child54);
    }
    if (M2C_FIELD(scene, s32 *, 0x5C) != 0) {
        DeleteSpriteObject();
    }
    RemoveMapViewSprites();
    SetOv003SceneState(4);
    LoadCampaignMapHeaders();
    return scene;
}

/* Deleting destructor of the ov003 scene's +0x68 child object (slot 1 of
 * gOv003SceneChildVTable): free the object and return it, as a delete
 * expression expects. */
s32 Ov003SceneChild_Delete(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Class-vtable action of the ov003 map-info scene at the slot the battle scene
 * uses for OpenWaypointPanel; this scene has no waypoint panel, so it does
 * nothing. */
void Ov003_MapInfoScene_OpenPanelNoOp(void *scene) {

}

/* Tear down an ov003 scene object: install the destruction vtables, release the
 * scene's heap reference, destroy each attached sub-object through the vtable
 * pointer at its start, free the owned buffers, set the scene back to state 4
 * and finally free the scene itself. */
void *DestroyOv003Scene(void *scene) {
    M2C_UNK DeleteSpriteObject();
    M2C_UNK RemoveMapViewSprites();
    M2C_UNK LoadCampaignMapHeaders();
    M2C_UNK ReleaseUsernameFont();
    extern M2C_UNK gOv003SceneVTable;
    extern M2C_UNK gOv003SceneIfaceVTable;
    M2C_UNK SetOv003SceneState(s32);
    M2C_UNK MemFree();
    s32 *spriteHolder;
    void **child68;
    void **child4C;
    void **child50;
    void **child58;
    void **child54;

    M2C_FIELD(scene, M2C_UNK **, 0) = &gOv003SceneVTable;
    M2C_FIELD(scene, M2C_UNK **, 0x34) = &gOv003SceneIfaceVTable;
    ReleaseUsernameFont();
    child68 = M2C_FIELD(scene, void ***, 0x68);
    if (child68 != NULL) {
        M2C_FIELD(*child68, void (**)(void *), 4)(child68);
    }
    if (M2C_FIELD(scene, s32 *, 0x3C) != 0) {
        MemFree();
    }
    if (M2C_FIELD(scene, s32 *, 0x40) != 0) {
        MemFree();
    }
    if (M2C_FIELD(scene, s32 *, 0x44) != 0) {
        MemFree();
    }
    spriteHolder = M2C_FIELD(scene, s32 **, 0x48);
    if (spriteHolder != NULL) {
        if (*spriteHolder != 0) {
            DeleteSpriteObject();
        }
        MemFree(spriteHolder);
    }
    child4C = M2C_FIELD(scene, void ***, 0x4C);
    if (child4C != NULL) {
        M2C_FIELD(*child4C, void (**)(void *), 4)(child4C);
    }
    child50 = M2C_FIELD(scene, void ***, 0x50);
    if (child50 != NULL) {
        M2C_FIELD(*child50, void (**)(void *), 4)(child50);
    }
    child58 = M2C_FIELD(scene, void ***, 0x58);
    if (child58 != NULL) {
        M2C_FIELD(*child58, void (**)(void *), 4)(child58);
    }
    child54 = M2C_FIELD(scene, void ***, 0x54);
    if (child54 != NULL) {
        M2C_FIELD(*child54, void (**)(void *), 4)(child54);
    }
    if (M2C_FIELD(scene, s32 *, 0x5C) != 0) {
        DeleteSpriteObject();
    }
    RemoveMapViewSprites();
    SetOv003SceneState(4);
    LoadCampaignMapHeaders();
    MemFree(scene);
    return scene;
}

/* Non-deleting destructor of the ov003 scene's +0x68 child object (slot 0 of
 * gOv003SceneChildVTable): its class has nothing to tear down, so this only
 * returns `this`.  Ov003SceneChild_Delete is its deleting twin. */
void Ov003SceneChild_Destroy(void) {

}

#pragma opt_strength_reduction off
void *func_ov003_021e6c2c(void *p);
#pragma opt_strength_reduction reset
void Ov003_CloseMapInfoScene(void *);
void func_ov003_021e6c3c(void *p);

#pragma opt_peephole off
void Ov003_MapInfoScene_OpenPanelAction(s32 arg0);
#pragma opt_peephole reset
void Ov003_MapInfoScene_ResumeAnimationEntry(s32);
void func_ov003_021e6c5c(s32 arg0);

void func_ov003_021e6c6c(void *arg0);

void func_ov003_021e6c7c(void *arg0);

s32 func_ov003_021e6c8c(s32 arg0);

void *func_ov003_021e6c9c(void *arg0);

/* True (1) when `value` lies between `lower` and `upper`, both ends included. */
u8 InRange(s32 value, s32 lower, s32 upper);

/* Whether the rectangle at (x, y) with the given width and height overlaps the
 * 256x192 screen at all (a rectangle entirely off any side does not). */
s32 IsRectOnScreen(s32 x, s32 y, s32 width, s32 height);

/* True when the local console hosts an active network session (a session is up
 * and this console is its host); 0 with no session, or when it is a guest. */
u8 IsSessionHost(void);

/* Whether this console plays in a guest role: a link/online session is active and
 * the local side joined it as a guest rather than hosting it. */
u8 IsSessionGuest(void);

/* Post the ov003 battle scene's match start request ('BSLM') with `owner` as the
 * request's owner.  Second copy of the same helper in the overlay (see
 * RequestBattleSceneMatchStart). */
void RequestBattleSceneMatchStart2(M2C_UNK owner);

/* Return the group record (first slot, count) of the waypoint-list slot that
 * contains the given slot index (0..25).  The returned bytes are read as a
 * WaypointSlotGroup by the callers. */
u8 *GetWaypointSlotGroup(s32 slot);

/* First slot index of the waypoint-list group that contains `slot`. */
u8 GetWaypointGroupFirstSlot(s32 slot);

