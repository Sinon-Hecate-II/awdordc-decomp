/* Split from ov003_021FD850.c; original range 0x021FDC1C–0x021FE780. */
#include "common.h"
#include "ov003_scene.h"
#include "battle_map.h"

void func_ov003_021fd850(M2C_UNK arg0);

/* Build the ov003 map-list menu scene in menu kind 3: create the scene object,
 * install its vtables and flag/menu-kind bytes from the current map, then attach
 * its paged map list, its two number labels and its 8-byte scratch block. */
void Ov003_CreateMapList3Scene(void *owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *MemAlloc(s32);
    M2C_UNK SpriteTween_Start(void *, M2C_UNK);
    M2C_UNK SetTextSpriteValue(void *, M2C_UNK);
    M2C_UNK SetOv003SceneClass(M2C_UNK *);
    extern M2C_UNK gOv003MapListMenuClass;
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK gOv003ObjectVTable;
    extern M2C_UNK gOv003ObjectIfaceVTable;
    extern M2C_UNK gOv003MapListVTable;
    extern M2C_UNK gMapPickSelectionIfaceVTable;
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gTextLabelSlotState;
    extern void **gCurrentMap;

    Ov003MapListMenuScene *scene;
    void *child;
    u8 i;
    s32 mapId;

    SetOv003SceneClass(&gOv003MapListMenuClass);
    scene = (Ov003MapListMenuScene *) CreateSpriteFromClass(&gOv003MapListMenuClass, owner);
    if (scene != NULL) {
        scene->vtable = &gSceneBaseVTable;
        scene->iface = &gSceneBaseIfaceVTable;
        scene->vtable = &gOv003ObjectVTable;
        scene->iface = &gOv003ObjectIfaceVTable;
        scene->state38 = 0;
        scene->visible.low = 0xA;
        scene->flags3A.low = 0;
        scene->flags3A.high = 1;
        scene->flags3B.kind = 0;
        scene->flags3B.first = 0;
        scene->flags3B.second = 0;
        scene->flags3B.third = 0;
        mapId = M2C_FIELD(*gCurrentMap, u16 *, MAP_ID);
        scene->mapId = mapId;
        scene->flags3E.flags.first = 2;
        scene->flags3E.flags.second = 7;
        scene->flags3E.flags.third = 0;
        scene->flags3E.flags.fourth = 0;

        scene->mapList = NULL;
        scene->labelSlots = &gTextLabelSlotState;
        scene->unk4C = 0;
        scene->labelA = NULL;
        scene->labelB = NULL;
        scene->unk58 = 0;
        scene->unk5C = 0;
        scene->unk60 = 0;
        scene->unk64 = 0;
        scene->unk68 = 0;
        scene->unk70 = 0;

        child = MemAlloc(0x187C);
        if (child) {
            Ov003MapList *list = child;

            list->vtable = &gOv003MapListVTable;
            list->iface = &gMapPickSelectionIfaceVTable;
            for (i = 0; i < 5; i++) {
                list->pending[i] = MAP_PICK_NONE;
                list->current[i] = list->pending[i];
            }
            list->tween.mode = SPRITE_TWEEN_SINE;
            list->tween.done = 0;
            list->tween.current = 0;
            list->tween.start = 0;
            list->tween.step = 1;
            list->tween.base = 0;
            list->tween.amplitude = 1;
            list->tween.duration = 1;
            list->tween.from = 0;
            list->tween.to = 0;
            list->tween.current = list->tween.start;
            SpriteTween_Start(&list->tween, 0x69);
            list->tween.start = 0xC000;
            list->tween.base = 8;
            list->tween.amplitude = 8;
        }
        scene->mapList = child;

        child = MemAlloc(0x2C);
        if (child) {
            SceneViewLabel *label = child;

            label->vtable = &gHeapObjectVTable;
            label->kind = 0;
            label->textId = 0;
            label->unk14 = 8;
            label->unk15 = 8;
            label->unk16 = 1;
            label->unk17 = 8;
            label->unk18 = 8;
            label->flags.first = 0;
            label->flags.second = 0;
            label->flags.third = 2;
            label->unk21 = 0;
            label->unk24 = 0;
            label->unk28 = (u8) (label->unk28 & ~0xE0);
            label->unk29 = 0;
        }
        scene->labelA = child;
        scene->labelA->unk16 = 2;
        scene->labelA->unk14 = 8;
        scene->labelA->unk17 = 8;
        SetTextSpriteValue(scene->labelA, 0);
        scene->labelA->flags.third = 2;
        scene->labelA->unk28 = (u8) ((scene->labelA->unk28 & ~0xE0) | 0x20);

        child = MemAlloc(0x2C);
        if (child) {
            SceneViewLabel *label = child;

            label->vtable = &gHeapObjectVTable;
            label->kind = 0;
            label->textId = 0;
            label->unk14 = 8;
            label->unk15 = 8;
            label->unk16 = 1;
            label->unk17 = 8;
            label->unk18 = 8;
            label->flags.first = 0;
            label->flags.second = 0;
            label->flags.third = 2;
            label->unk21 = 0;
            label->unk24 = 0;
            label->unk28 = (u8) (label->unk28 & ~0xE0);
            label->unk29 = 0;
        }
        scene->labelB = child;
        scene->labelB->unk16 = 2;
        scene->labelB->unk14 = 8;
        scene->labelB->unk17 = 8;
        SetTextSpriteValue(scene->labelB, 0);
        scene->labelB->flags.third = 2;
        scene->labelB->unk28 = (u8) (scene->labelB->unk28 & ~0xE0);
        scene->labelB->textId = 0x270;
        scene->labelB->unk21 = 9;

        child = MemAlloc(8);
        if (child) {
            ((s32 *) child)[0] = 0;
            ((s32 *) child)[1] = 0;
        }
        scene->unk6C = child;
        scene->flags3E.byte |= 0x80;
    }
    scene->flags3B.kind = 3;
}

/* Build the ov003 map-list menu scene in menu kind 4 (a paged map-list mode):
 * create the scene object, install its vtables and flag bytes from the current
 * map, then attach its paged map list, its two number labels and its 8-byte
 * scratch block. */
void Ov003_CreateMapList4Scene(void *owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *MemAlloc(s32);
    M2C_UNK SpriteTween_Start(void *, M2C_UNK);
    M2C_UNK SetTextSpriteValue(void *, M2C_UNK);
    M2C_UNK SetOv003SceneClass(M2C_UNK *);
    extern M2C_UNK gOv003MapListMenuClass;
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK gOv003ObjectVTable;
    extern M2C_UNK gOv003ObjectIfaceVTable;
    extern M2C_UNK gOv003MapListVTable;
    extern M2C_UNK gMapPickSelectionIfaceVTable;
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gTextLabelSlotState;
    extern void **gCurrentMap;

    Ov003MapListMenuScene *scene;
    void *child;
    u8 i;
    s32 mapId;

    SetOv003SceneClass(&gOv003MapListMenuClass);
    scene = (Ov003MapListMenuScene *) CreateSpriteFromClass(&gOv003MapListMenuClass, owner);
    if (scene != NULL) {
        scene->vtable = &gSceneBaseVTable;
        scene->iface = &gSceneBaseIfaceVTable;
        scene->vtable = &gOv003ObjectVTable;
        scene->iface = &gOv003ObjectIfaceVTable;
        scene->state38 = 0;
        scene->visible.low = 0xA;
        scene->flags3A.low = 0;
        scene->flags3A.high = 1;
        scene->flags3B.kind = 0;
        scene->flags3B.first = 0;
        scene->flags3B.second = 0;
        scene->flags3B.third = 0;
        mapId = M2C_FIELD(*gCurrentMap, u16 *, MAP_ID);
        scene->mapId = mapId;
        scene->flags3E.flags.first = 2;
        scene->flags3E.flags.second = 7;
        scene->flags3E.flags.third = 0;
        scene->flags3E.flags.fourth = 0;

        scene->mapList = NULL;
        scene->labelSlots = &gTextLabelSlotState;
        scene->unk4C = 0;
        scene->labelA = NULL;
        scene->labelB = NULL;
        scene->unk58 = 0;
        scene->unk5C = 0;
        scene->unk60 = 0;
        scene->unk64 = 0;
        scene->unk68 = 0;
        scene->unk70 = 0;

        child = MemAlloc(0x187C);
        if (child) {
            Ov003MapList *list = child;

            list->vtable = &gOv003MapListVTable;
            list->iface = &gMapPickSelectionIfaceVTable;
            for (i = 0; i < 5; i++) {
                list->pending[i] = MAP_PICK_NONE;
                list->current[i] = list->pending[i];
            }
            list->tween.mode = SPRITE_TWEEN_SINE;
            list->tween.done = 0;
            list->tween.current = 0;
            list->tween.start = 0;
            list->tween.step = 1;
            list->tween.base = 0;
            list->tween.amplitude = 1;
            list->tween.duration = 1;
            list->tween.from = 0;
            list->tween.to = 0;
            list->tween.current = list->tween.start;
            SpriteTween_Start(&list->tween, 0x69);
            list->tween.start = 0xC000;
            list->tween.base = 8;
            list->tween.amplitude = 8;
        }
        scene->mapList = child;

        child = MemAlloc(0x2C);
        if (child) {
            SceneViewLabel *label = child;

            label->vtable = &gHeapObjectVTable;
            label->kind = 0;
            label->textId = 0;
            label->unk14 = 8;
            label->unk15 = 8;
            label->unk16 = 1;
            label->unk17 = 8;
            label->unk18 = 8;
            label->flags.first = 0;
            label->flags.second = 0;
            label->flags.third = 2;
            label->unk21 = 0;
            label->unk24 = 0;
            label->unk28 = (u8) (label->unk28 & ~0xE0);
            label->unk29 = 0;
        }
        scene->labelA = child;
        scene->labelA->unk16 = 2;
        scene->labelA->unk14 = 8;
        scene->labelA->unk17 = 8;
        SetTextSpriteValue(scene->labelA, 0);
        scene->labelA->flags.third = 2;
        scene->labelA->unk28 = (u8) ((scene->labelA->unk28 & ~0xE0) | 0x20);

        child = MemAlloc(0x2C);
        if (child) {
            SceneViewLabel *label = child;

            label->vtable = &gHeapObjectVTable;
            label->kind = 0;
            label->textId = 0;
            label->unk14 = 8;
            label->unk15 = 8;
            label->unk16 = 1;
            label->unk17 = 8;
            label->unk18 = 8;
            label->flags.first = 0;
            label->flags.second = 0;
            label->flags.third = 2;
            label->unk21 = 0;
            label->unk24 = 0;
            label->unk28 = (u8) (label->unk28 & ~0xE0);
            label->unk29 = 0;
        }
        scene->labelB = child;
        scene->labelB->unk16 = 2;
        scene->labelB->unk14 = 8;
        scene->labelB->unk17 = 8;
        SetTextSpriteValue(scene->labelB, 0);
        scene->labelB->flags.third = 2;
        scene->labelB->unk28 = (u8) (scene->labelB->unk28 & ~0xE0);
        scene->labelB->textId = 0x270;
        scene->labelB->unk21 = 9;

        child = MemAlloc(8);
        if (child) {
            ((s32 *) child)[0] = 0;
            ((s32 *) child)[1] = 0;
        }
        scene->unk6C = child;
        scene->flags3E.byte |= 0x80;
    }
    scene->flags3B.kind = 4;
}

/* Build the ov003 campaign map-list scene (menu kind 6): create the scene
 * object, install its vtables and flag/menu-kind bytes from the current map,
 * then attach its paged map list, its two number labels and its 8-byte scratch
 * block. */
void Ov003_CreateCampaignMapListScene(void *owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *MemAlloc(s32);
    M2C_UNK SpriteTween_Start(void *, M2C_UNK);
    M2C_UNK SetTextSpriteValue(void *, M2C_UNK);
    M2C_UNK SetOv003SceneClass(M2C_UNK *);
    extern M2C_UNK gOv003MapListMenuClass;
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK gOv003ObjectVTable;
    extern M2C_UNK gOv003ObjectIfaceVTable;
    extern M2C_UNK gOv003MapListVTable;
    extern M2C_UNK gMapPickSelectionIfaceVTable;
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gTextLabelSlotState;
    extern void **gCurrentMap;

    Ov003MapListMenuScene *scene;
    void *child;
    u8 i;
    s32 mapId;

    SetOv003SceneClass(&gOv003MapListMenuClass);
    scene = (Ov003MapListMenuScene *) CreateSpriteFromClass(&gOv003MapListMenuClass, owner);
    if (scene != NULL) {
        scene->vtable = &gSceneBaseVTable;
        scene->iface = &gSceneBaseIfaceVTable;
        scene->vtable = &gOv003ObjectVTable;
        scene->iface = &gOv003ObjectIfaceVTable;
        scene->state38 = 0;
        scene->visible.low = 0xA;
        scene->flags3A.low = 0;
        scene->flags3A.high = 1;
        scene->flags3B.kind = 0;
        scene->flags3B.first = 0;
        scene->flags3B.second = 0;
        scene->flags3B.third = 0;
        mapId = M2C_FIELD(*gCurrentMap, u16 *, MAP_ID);
        scene->mapId = mapId;
        scene->flags3E.flags.first = 2;
        scene->flags3E.flags.second = 7;
        scene->flags3E.flags.third = 0;
        scene->flags3E.flags.fourth = 0;

        scene->mapList = NULL;
        scene->labelSlots = &gTextLabelSlotState;
        scene->unk4C = 0;
        scene->labelA = NULL;
        scene->labelB = NULL;
        scene->unk58 = 0;
        scene->unk5C = 0;
        scene->unk60 = 0;
        scene->unk64 = 0;
        scene->unk68 = 0;
        scene->unk70 = 0;

        child = MemAlloc(0x187C);
        if (child) {
            Ov003MapList *list = child;

            list->vtable = &gOv003MapListVTable;
            list->iface = &gMapPickSelectionIfaceVTable;
            for (i = 0; i < 5; i++) {
                list->pending[i] = MAP_PICK_NONE;
                list->current[i] = list->pending[i];
            }
            list->tween.mode = SPRITE_TWEEN_SINE;
            list->tween.done = 0;
            list->tween.current = 0;
            list->tween.start = 0;
            list->tween.step = 1;
            list->tween.base = 0;
            list->tween.amplitude = 1;
            list->tween.duration = 1;
            list->tween.from = 0;
            list->tween.to = 0;
            list->tween.current = list->tween.start;
            SpriteTween_Start(&list->tween, 0x69);
            list->tween.start = 0xC000;
            list->tween.base = 8;
            list->tween.amplitude = 8;
        }
        scene->mapList = child;

        child = MemAlloc(0x2C);
        if (child) {
            SceneViewLabel *label = child;

            label->vtable = &gHeapObjectVTable;
            label->kind = 0;
            label->textId = 0;
            label->unk14 = 8;
            label->unk15 = 8;
            label->unk16 = 1;
            label->unk17 = 8;
            label->unk18 = 8;
            label->flags.first = 0;
            label->flags.second = 0;
            label->flags.third = 2;
            label->unk21 = 0;
            label->unk24 = 0;
            label->unk28 = (u8) (label->unk28 & ~0xE0);
            label->unk29 = 0;
        }
        scene->labelA = child;
        scene->labelA->unk16 = 2;
        scene->labelA->unk14 = 8;
        scene->labelA->unk17 = 8;
        SetTextSpriteValue(scene->labelA, 0);
        scene->labelA->flags.third = 2;
        scene->labelA->unk28 = (u8) ((scene->labelA->unk28 & ~0xE0) | 0x20);

        child = MemAlloc(0x2C);
        if (child) {
            SceneViewLabel *label = child;

            label->vtable = &gHeapObjectVTable;
            label->kind = 0;
            label->textId = 0;
            label->unk14 = 8;
            label->unk15 = 8;
            label->unk16 = 1;
            label->unk17 = 8;
            label->unk18 = 8;
            label->flags.first = 0;
            label->flags.second = 0;
            label->flags.third = 2;
            label->unk21 = 0;
            label->unk24 = 0;
            label->unk28 = (u8) (label->unk28 & ~0xE0);
            label->unk29 = 0;
        }
        scene->labelB = child;
        scene->labelB->unk16 = 2;
        scene->labelB->unk14 = 8;
        scene->labelB->unk17 = 8;
        SetTextSpriteValue(scene->labelB, 0);
        scene->labelB->flags.third = 2;
        scene->labelB->unk28 = (u8) (scene->labelB->unk28 & ~0xE0);
        scene->labelB->textId = 0x270;
        scene->labelB->unk21 = 9;

        child = MemAlloc(8);
        if (child) {
            ((s32 *) child)[0] = 0;
            ((s32 *) child)[1] = 0;
        }
        scene->unk6C = child;
        scene->flags3E.byte |= 0x80;
    }
    scene->flags3B.kind = MENU_KIND_CAMPAIGN;
}

