/* Split from ov003_022056BC.c; original range 0x022056BC–0x02205CE8. */
#include "common.h"
#include "ov003_menu.h"
#include "ov003_scene.h"
#include "battle_map.h"

extern void **gCurrentMap;

typedef union ObjFlags3A {
    u8 raw;
    struct {
        u8 lo : 6;
        u8 mid : 1;
        u8 hi : 1;
    } b;
} ObjFlags3A;

typedef union ObjFlags20 {
    u8 raw;
    struct {
        u8 b0 : 1;
        u8 b1 : 4;
        u8 b2 : 3;
    } b;
} ObjFlags20;

#pragma opt_strength_reduction off
void func_ov003_022056bc(M2C_UNK arg0) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    M2C_UNK ConstructArray(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK **MemAlloc(M2C_UNK);
    M2C_UNK Link_SendPacket(M2C_UNK **, M2C_UNK);
    M2C_UNK ReadActivePlayerRecord(M2C_UNK, M2C_UNK **, M2C_UNK);
    M2C_UNK Link_FlushSend();
    M2C_UNK SetOv003SceneClass(M2C_UNK *);
    s32 IsSessionHostAlt();
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK data_ov003_02210544;
    extern M2C_UNK gSceneDisplayGroupVTable;
    extern M2C_UNK data_ov003_02210764;
    extern M2C_UNK data_ov003_022108b4;
    extern M2C_UNK data_ov003_022108e0;
    extern M2C_UNK InitOv003OptionValue;
    extern M2C_UNK Ov003OptionValue_Destructor;
    void *temp_r0;
    M2C_UNK **temp_r2;
    M2C_UNK **temp_r0_2;
    M2C_UNK **temp_r0_3;
    M2C_UNK **temp_r0_4;
    M2C_UNK **temp_r0_5;
    M2C_UNK **temp_r0_6;
    M2C_UNK **temp_r0_7;
    s32 var_r3;
    u8 var_r1;
    u8 var_r2;
    u8 var_r3_2;

    SetOv003SceneClass(&data_ov003_02210544);
    temp_r0 = CreateSpriteFromClass(&data_ov003_02210544, arg0);
    if (temp_r0 == NULL) {
        return;
    }
    M2C_FIELD(temp_r0, M2C_UNK **, 0) = &gSceneBaseVTable;
    M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &gSceneBaseIfaceVTable;
    M2C_FIELD(temp_r0, M2C_UNK **, 0) = &data_ov003_022108b4;
    M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &data_ov003_022108e0;
    M2C_FIELD(temp_r0, s8 *, 0x38) = 0;
    M2C_FIELD(temp_r0, s8 *, 0x39) = 0;
    M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.lo = 0;
    M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.mid = 0;
    M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.hi = 0;
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x3C) = NULL;
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x40) = NULL;
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x44) = NULL;
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x48) = NULL;
    M2C_FIELD(temp_r0, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x50) = NULL;
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x54) = NULL;
    M2C_FIELD(temp_r0, s32 *, 0x58) = 0;
    temp_r0_2 = MemAlloc(0x12);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
    }
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x3C) = temp_r0_2;
    temp_r0_3 = MemAlloc(0x12);
    if (temp_r0_3 != NULL) {
        M2C_FIELD(temp_r0_3, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_3, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_3, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_3, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_3, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_3, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_3, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_3, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_3, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_3, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_3, u16 *, 2) = (u16) M2C_FIELD(temp_r0_3, u16 *, 4);
    }
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x48) = temp_r0_3;
    temp_r0_4 = MemAlloc(0x48);
    if (temp_r0_4 != NULL) {
        var_r1 = 0;
        M2C_FIELD(temp_r0_4, M2C_UNK **, 0) = NULL;
        M2C_FIELD(temp_r0_4, s32 *, 4) = 0;
        do {
            temp_r2 = &temp_r0_4[var_r1];
            M2C_FIELD(temp_r2, s32 *, 8) = 0;
            M2C_FIELD(temp_r2, s32 *, 0x28) = 0;
            var_r1 += 1;
        } while ((u32) var_r1 < 8U);
    }
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x40) = temp_r0_4;
    temp_r0_5 = MemAlloc(0x34);
    if (temp_r0_5 != NULL) {
        var_r3 = 0;
        *temp_r0_5 = &gSceneDisplayGroupVTable;
        do {
            M2C_FIELD(temp_r0_5 + var_r3, s32 *, 0x14) = 0;
            M2C_FIELD(temp_r0_5 + var_r3, s32 *, 0x24) = 0;
            var_r3 += 1;
        } while (var_r3 < 4);
    }
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x50) = temp_r0_5;
    temp_r0_6 = MemAlloc(0x134);
    if (temp_r0_6 != NULL) {
        M2C_FIELD(temp_r0_6, M2C_UNK **, 0) = &data_ov003_02210764;
        M2C_FIELD(temp_r0_6, s8 *, 4) = -1;
        M2C_FIELD(temp_r0_6, s8 *, 5) = -1;
        M2C_FIELD(temp_r0_6, s8 *, 6) = 0;
        ConstructArray((M2C_UNK **) ((u8 *) temp_r0_6 + 8), 8, 0x18, &InitOv003OptionValue, &Ov003OptionValue_Destructor);
        var_r2 = 0;
        M2C_FIELD(temp_r0_6, s32 *, 0x10C) = 0;
        do {
            M2C_FIELD(temp_r0_6 + var_r2, s32 *, 0xC8) = 0;
            var_r2 += 1;
        } while ((u32) var_r2 < 8U);
        var_r3_2 = 0;
        do {
            M2C_FIELD(temp_r0_6 + var_r3_2, s32 *, 0xE8) = 0;
            var_r3_2 += 1;
        } while ((u32) var_r3_2 < 9U);
        if (IsSessionHostAlt() != 0) {
            ReadActivePlayerRecord(0, (M2C_UNK **) ((u8 *) temp_r0_6 + 0x110), 0x24);
            M2C_FIELD(temp_r0_6, s32 *, 0x110) = 0;
            Link_SendPacket((M2C_UNK **) ((u8 *) temp_r0_6 + 0x110), 0x24);
            Link_FlushSend();
        }
    }
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x44) = temp_r0_6;
    temp_r0_7 = MemAlloc(0x2C);
    if (temp_r0_7 != NULL) {
        M2C_FIELD(temp_r0_7, M2C_UNK **, 0) = &gHeapObjectVTable;
        M2C_FIELD(temp_r0_7, s8 *, 4) = 0;
        M2C_FIELD(temp_r0_7, s16 *, 0x12) = 0;
        M2C_FIELD(temp_r0_7, s8 *, 0x14) = 8;
        M2C_FIELD(temp_r0_7, s8 *, 0x15) = 8;
        M2C_FIELD(temp_r0_7, s8 *, 0x16) = 1;
        M2C_FIELD(temp_r0_7, s8 *, 0x17) = 8;
        M2C_FIELD(temp_r0_7, s8 *, 0x18) = 8;
        M2C_FIELD(temp_r0_7, ObjFlags20 *, 0x20).b.b0 = 0;
        M2C_FIELD(temp_r0_7, ObjFlags20 *, 0x20).b.b1 = 0;
        M2C_FIELD(temp_r0_7, ObjFlags20 *, 0x20).b.b2 = 2;
        M2C_FIELD(temp_r0_7, s8 *, 0x21) = 0;
        M2C_FIELD(temp_r0_7, s32 *, 0x24) = 0;
        M2C_FIELD(temp_r0_7, u8 *, 0x28) = (u8) (M2C_FIELD(temp_r0_7, u8 *, 0x28) & ~0xE0);
        M2C_FIELD(temp_r0_7, s8 *, 0x29) = 0;
    }
    M2C_FIELD(temp_r0, M2C_UNK ***, 0x54) = temp_r0_7;
}
#pragma opt_strength_reduction off
void func_ov003_022059d0(M2C_UNK arg0) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    M2C_UNK ConstructArray(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK **MemAlloc(M2C_UNK);
    M2C_UNK Link_SendPacket(M2C_UNK **, M2C_UNK);
    M2C_UNK ReadActivePlayerRecord(M2C_UNK, M2C_UNK **, M2C_UNK);
    M2C_UNK Link_FlushSend();
    s32 IsSessionHostAlt();
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gHeapObjectVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK data_ov003_02210544;
    extern M2C_UNK gSceneDisplayGroupVTable;
    extern M2C_UNK data_ov003_02210764;
    extern M2C_UNK data_ov003_022108b4;
    extern M2C_UNK data_ov003_022108e0;
    extern M2C_UNK InitOv003OptionValue;
    extern M2C_UNK Ov003OptionValue_Destructor;
    void *temp_r0;
    M2C_UNK **temp_r0_2;
    M2C_UNK **temp_r0_3;
    u8 var_r1;
    M2C_UNK **temp_r0_5;
    M2C_UNK **temp_r0_6;
    M2C_UNK **temp_r0_7;
    s32 var_r3;
    M2C_UNK **temp_r0_4;
    u8 var_r2;
    u8 var_r3_2;

    temp_r0 = CreateSpriteObject(&data_ov003_02210544, arg0);
    if (temp_r0 != NULL) {
        M2C_FIELD(temp_r0, M2C_UNK **, 0) = &gSceneBaseVTable;
        M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &gSceneBaseIfaceVTable;
        M2C_FIELD(temp_r0, M2C_UNK **, 0) = &data_ov003_022108b4;
        M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &data_ov003_022108e0;
        M2C_FIELD(temp_r0, s8 *, 0x38) = 0;
        M2C_FIELD(temp_r0, s8 *, 0x39) = 0;
        M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.lo = 0;
        M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.mid = 0;
        M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.hi = 0;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x3C) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x40) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x44) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x48) = NULL;
        M2C_FIELD(temp_r0, s32 *, 0x4C) = 0;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x50) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x54) = NULL;
        M2C_FIELD(temp_r0, s32 *, 0x58) = 0;
        temp_r0_2 = MemAlloc(0x12);
        if (temp_r0_2 != NULL) {
            M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
            M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
            M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
            M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
            M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
            M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
            M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
            M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
            M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
            M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x3C) = temp_r0_2;
        temp_r0_3 = MemAlloc(0x12);
        if (temp_r0_3 != NULL) {
            M2C_FIELD(temp_r0_3, s8 *, 0) = 4;
            M2C_FIELD(temp_r0_3, s8 *, 1) = 0;
            M2C_FIELD(temp_r0_3, u16 *, 2) = 0U;
            M2C_FIELD(temp_r0_3, u16 *, 4) = 0U;
            M2C_FIELD(temp_r0_3, s16 *, 6) = 1;
            M2C_FIELD(temp_r0_3, s16 *, 8) = 0;
            M2C_FIELD(temp_r0_3, s16 *, 0xA) = 1;
            M2C_FIELD(temp_r0_3, s16 *, 0xC) = 1;
            M2C_FIELD(temp_r0_3, s16 *, 0xE) = 0;
            M2C_FIELD(temp_r0_3, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r0_3, u16 *, 2) = (u16) M2C_FIELD(temp_r0_3, u16 *, 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x48) = temp_r0_3;
        temp_r0_4 = MemAlloc(0x48);
        if (temp_r0_4 != NULL) {
            var_r1 = 0;
            M2C_FIELD(temp_r0_4, M2C_UNK **, 0) = NULL;
            M2C_FIELD(temp_r0_4, s32 *, 4) = 0;
            do {
                M2C_FIELD(temp_r0_4 + var_r1, s32 *, 8) = 0;
                M2C_FIELD(temp_r0_4 + var_r1, s32 *, 0x28) = 0;
                var_r1 += 1;
            } while ((u32) var_r1 < 8U);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x40) = temp_r0_4;
        temp_r0_5 = MemAlloc(0x34);
        if (temp_r0_5 != NULL) {
            var_r3 = 0;
            *temp_r0_5 = &gSceneDisplayGroupVTable;
            do {
                M2C_FIELD(temp_r0_5 + var_r3, s32 *, 0x14) = 0;
                M2C_FIELD(temp_r0_5 + var_r3, s32 *, 0x24) = 0;
                var_r3 += 1;
            } while (var_r3 < 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x50) = temp_r0_5;
        temp_r0_6 = MemAlloc(0x134);
        if (temp_r0_6 != NULL) {
            M2C_FIELD(temp_r0_6, M2C_UNK **, 0) = &data_ov003_02210764;
            M2C_FIELD(temp_r0_6, s8 *, 4) = -1;
            M2C_FIELD(temp_r0_6, s8 *, 5) = -1;
            M2C_FIELD(temp_r0_6, s8 *, 6) = 0;
            ConstructArray((M2C_UNK **) ((u8 *) temp_r0_6 + 8), 8, 0x18, &InitOv003OptionValue, &Ov003OptionValue_Destructor);
            var_r2 = 0;
            M2C_FIELD(temp_r0_6, s32 *, 0x10C) = 0;
            do {
                M2C_FIELD(temp_r0_6 + var_r2, s32 *, 0xC8) = 0;
                var_r2 += 1;
            } while ((u32) var_r2 < 8U);
            var_r3_2 = 0;
            do {
                M2C_FIELD(temp_r0_6 + var_r3_2, s32 *, 0xE8) = 0;
                var_r3_2 += 1;
            } while ((u32) var_r3_2 < 9U);
            if (IsSessionHostAlt() != 0) {
                ReadActivePlayerRecord(0, (M2C_UNK **) ((u8 *) temp_r0_6 + 0x110), 0x24);
                M2C_FIELD(temp_r0_6, s32 *, 0x110) = 0;
                Link_SendPacket((M2C_UNK **) ((u8 *) temp_r0_6 + 0x110), 0x24);
                Link_FlushSend();
            }
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x44) = temp_r0_6;
        temp_r0_7 = MemAlloc(0x2C);
        if (temp_r0_7 != NULL) {
            M2C_FIELD(temp_r0_7, M2C_UNK **, 0) = &gHeapObjectVTable;
            M2C_FIELD(temp_r0_7, s8 *, 4) = 0;
            M2C_FIELD(temp_r0_7, s16 *, 0x12) = 0;
            M2C_FIELD(temp_r0_7, s8 *, 0x14) = 8;
            M2C_FIELD(temp_r0_7, s8 *, 0x15) = 8;
            M2C_FIELD(temp_r0_7, s8 *, 0x16) = 1;
            M2C_FIELD(temp_r0_7, s8 *, 0x17) = 8;
            M2C_FIELD(temp_r0_7, s8 *, 0x18) = 8;
            M2C_FIELD(temp_r0_7, ObjFlags20 *, 0x20).b.b0 = 0;
            M2C_FIELD(temp_r0_7, ObjFlags20 *, 0x20).b.b1 = 0;
            M2C_FIELD(temp_r0_7, ObjFlags20 *, 0x20).b.b2 = 2;
            M2C_FIELD(temp_r0_7, s8 *, 0x21) = 0;
            M2C_FIELD(temp_r0_7, s32 *, 0x24) = 0;
            M2C_FIELD(temp_r0_7, u8 *, 0x28) = (u8) (M2C_FIELD(temp_r0_7, u8 *, 0x28) & ~0xE0);
            M2C_FIELD(temp_r0_7, s8 *, 0x29) = 0;
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x54) = temp_r0_7;
    }
    M2C_FIELD(temp_r0, ObjFlags3A *, 0x3A).b.lo = 1;
}
/* Non-deleting destructor of a derived ov003 scene object (vtable slot 0):
 * restores both of its vtables, frees its cursor blocks (+0x3C/+0x48), its
 * sprite-handle block (+0x40: 2 + 8 + 8 handles) and its child objects
 * (+0x44/+0x50/+0x54), deletes the remaining sprites, marks the scene finished
 * and, for the wallpaper variant, deletes the wallpaper sprites.  The caller
 * still owns obj. */
void *ShutdownOv003SceneObject(void *obj);

/* Deleting destructor of the scene display's sprite group (the object at
 * SCENE_DISPLAY_GROUP, class gSceneDisplayGroupVTable): restore its class
 * vtable, delete its second and third runs of four sprites and free it.  The
 * first run is owned elsewhere. */
SceneDisplayGroup *DestroySceneDisplayGroup(SceneDisplayGroup *group);

/* Deleting destructor of the ov003 options object (vtable slot 1): restores the
 * base class's vtable, destroys the eight option rows through their own
 * destructors, deletes the nine sprites it owns, destroys the option-counter
 * array at +0x08 and frees the object. */
Ov003OptionsObject *DestroyOv003OptionsObject(Ov003OptionsObject *options);

#pragma opt_common_subs off
/* Deleting destructor of an ov003 scene object (vtable slot 1): restores both
 * of its vtables, frees its cursor structs (+0x3C/+0x48), its sprite-handle
 * blocks (+0x40: 2 + 8 + 8 sprites, +0x44/+0x50/+0x54: child objects), deletes
 * the remaining sprites, marks the scene finished and frees the object. */
void *DestroyOv003SceneObject(void *obj);
#pragma opt_common_subs reset
/* Non-deleting destructor of the scene display's sprite group (the object at
 * SCENE_DISPLAY_GROUP, class gSceneDisplayGroupVTable): restore its class vtable
 * and release its second and third runs of four sprites (the first run is owned
 * elsewhere); DestroySceneDisplayGroup frees the group afterwards. */
SceneDisplayGroup *SceneDisplayGroup_Destructor(SceneDisplayGroup *group);

/* Destructor of the ov003 options object (vtable slot 0): restore the class
 * vtable, run the destructor of each of the eight option rows, delete the nine
 * sprites the object owns and destroy the eight option counters. The object
 * itself stays allocated; the deleting destructor frees it. */
Ov003OptionsObject *Ov003OptionsObject_Destructor(Ov003OptionsObject *options);

/* Deleting destructor of the battle-settings "value flag" option row (slot 1 of
 * gMapValueFlagOptionVTable): free the 4-byte row and return it. */
s32 MapValueFlagOption_Delete(s32 row);

/* Turn the battle config's value flag on or off from option value `enabled`
 * (gMapConfig flags bit 8, the bit saved as MAP_SETTINGS_VALUE_FLAG).  The
 * options row itself is the unused first argument. */
void SetMapConfigValueFlag(M2C_UNK unused, s32 enabled);

/* Whether the battle config's value flag is on: bit 8 of the gMapConfig rule
 * flags (MAPCONFIG_VALUE_FLAG), the bit MapSettings saves as its value flag. */
s32 GetMapConfigValueFlag(void);

/* Whether the battle-settings "value flag" option wraps at its limits (slot 5 of
 * gMapValueFlagOptionVTable); the 0/1 toggle wraps. */
s32 MapValueFlagOption_GetWrap(void);

/* Step the battle-settings "value flag" option moves by, a 0/1 toggle: slot 4 of
 * gMapValueFlagOptionVTable. */
s32 MapValueFlagOption_GetStep(void);

/* Highest value of the battle-settings "value flag" option, a 0/1 toggle:
 * slot 3 of gMapValueFlagOptionVTable. */
s32 MapValueFlagOption_GetMaximum(void);

/* Lowest value of the battle-settings "value flag" option, a 0/1 toggle:
 * slot 2 of gMapValueFlagOptionVTable. */
s32 MapValueFlagOption_GetMinimum(void);

/* Non-deleting destructor of the battle-settings "value flag" option row (slot 0
 * of gMapValueFlagOptionVTable): its class has nothing to tear down.
 * MapValueFlagOption_Delete is its deleting twin. */
void MapValueFlagOption_Destroy(void);

/* Deleting destructor of the battle-settings "config flags" option row (slot 1 of
 * gMapConfigFlagsOptionVTable): free the 4-byte row and return it. */
s32 MapConfigFlagsOption_Delete(s32 row);

/* Set the map config's config flags from the low three bits of option value
 * `flags`: the four-choice setup setting that MapSettings saves in its rules
 * word (bits 28..30, MAP_SETTINGS_FLAGS).  The options row is the unused first
 * argument. */
void SetMapConfigFlags(M2C_UNK unused, s32 flags);

/* Read back the battle config's three flag bits (gMapConfig flags bits 3..5,
 * saved in MapSettings.rules bits 28..30): values 0..3 are meaningful and a
 * larger value reads as 0. */
s32 GetMapConfigFlags(void);

/* Whether the battle-settings "config flags" option wraps at its limits (slot 5
 * of gMapConfigFlagsOptionVTable); the four-choice setting wraps. */
s32 MapConfigFlagsOption_GetWrap(void);

/* Step the battle-settings "config flags" option changes by: 1 (slot 4 of
 * gMapConfigFlagsOptionVTable). */
s32 MapConfigFlagsOption_GetStep(void);

/* Highest value of the battle-settings "config flags" option (the four-choice
 * setup setting, values 0..3): slot 3 of gMapConfigFlagsOptionVTable. */
s32 MapConfigFlagsOption_GetMaximum(void);

/* Lowest value of the battle-settings "config flags" option (the four-choice
 * setup setting, values 0..3): slot 2 of gMapConfigFlagsOptionVTable. */
s32 MapConfigFlagsOption_GetMinimum(void);

/* Non-deleting destructor of the battle-settings "config flags" option row (slot 0
 * of gMapConfigFlagsOptionVTable): its class has nothing to tear down.
 * MapConfigFlagsOption_Delete is its deleting twin. */
void MapConfigFlagsOption_Destroy(void);

/* Deleting destructor of the battle-settings "income" option row (slot 1 of
 * gIncomeOptionVTable): free the 4-byte row and return it. */
s32 IncomeOption_Delete(s32 row);

/* Set the funds each income-paying property adds to its owner's income per turn
 * (the MAPCONFIG_INCOME value limit). */
void SetMapConfigIncome(M2C_UNK unused, s16 income);

/* The funds each income-paying property adds to its owner's income per turn
 * (the MAPCONFIG_INCOME value limit). */
u16 GetMapConfigIncome(void);

/* Whether the battle-settings "income" option wraps at its limits (slot 5 of
 * gIncomeOptionVTable); it does not, it clamps instead. */
s32 IncomeOption_GetWrap(void);

/* Step the battle-settings "income" option changes by: 500 funds (slot 4 of
 * gIncomeOptionVTable). */
s32 IncomeOption_GetStep(void);

/* Highest value of the battle-settings "income" option (the funds each
 * income-paying property adds per turn): slot 3 of gIncomeOptionVTable. */
s32 IncomeOption_GetMaximum(void);

/* Lowest value of the battle-settings "income" option (the funds each
 * income-paying property adds per turn): slot 2 of gIncomeOptionVTable. */
s32 IncomeOption_GetMinimum(void);

/* Non-deleting destructor of the battle-settings "income" option row (slot 0 of
 * gIncomeOptionVTable): its class has nothing to tear down.
 * IncomeOption_Delete is its deleting twin. */
void IncomeOption_Destroy(void);

/* Deleting destructor of the battle-settings "funds" option row (slot 1 of
 * gFundsOptionVTable): free the 4-byte row and return it. */
s32 FundsOption_Delete(s32 row);

/* Set the funds value limit (gMapConfig +MAPCONFIG_FUNDS) from the battle
 * settings "funds" option row; the row itself is the unused first argument. */
void SetMapConfigFunds(M2C_UNK unused, s32 funds);

/* Return the configured funds value stored in the map configuration record. */
s32 GetMapConfigFunds(void);

/* Whether the battle-settings "funds" option wraps at its limits (slot 5 of
 * gFundsOptionVTable); it does not, it clamps instead. */
s32 FundsOption_GetWrap(void);

/* Step the battle-settings "funds" option changes by: 1000 funds (slot 4 of
 * gFundsOptionVTable). */
s32 FundsOption_GetStep(void);

/* Highest value of the battle-settings "funds" option: slot 3 of
 * gFundsOptionVTable. */
s32 FundsOption_GetMaximum(void);

/* Lowest value of the battle-settings "funds" option: slot 2 of
 * gFundsOptionVTable. */
s32 FundsOption_GetMinimum(void);

/* Non-freeing destructor of the battle-settings "funds" option row (slot 0 of
 * gFundsOptionVTable): the row owns nothing beyond its own 4-byte allocation, so
 * this does nothing. FundsOption_Delete is its deleting twin. */
void FundsOption_Destroy(void);

/* Deleting destructor of the battle-settings "additional setting" option row
 * (slot 1 of gBattleSettingOptionVTable): free the 4-byte row and return it. */
s32 BattleSettingOption_Delete(s32 row);

/* Set the battle's additional setting (gMapConfig byte 3); the default setting
 * 4 is stored as 0, which the getter maps back to 4. */
void Ov003_SetBattleSetting(s32 self, s32 setting);

/* Return the battle's additional setting (gMapConfig byte 3); the stored default
 * 0 maps to setting 4. */
s32 Ov003_GetBattleSetting(void);

/* Whether the battle-settings "additional setting" option row wraps at its value
 * limits (slot 5 of gBattleSettingOptionVTable); it does not, it clamps instead. */
s32 BattleSettingOption_GetWrap(void);

/* Step the battle-settings "additional setting" option moves by: slot 4 of
 * gBattleSettingOptionVTable. */
s32 BattleSettingOption_GetStep(void);

/* Highest value of the battle's "additional setting" option row (99), slot 3 of
 * gBattleSettingOptionVTable. */
s32 BattleSettingOption_GetMaximum(void);

/* Lowest value of the battle's "additional setting" option row (slot 2 of
 * gBattleSettingOptionVTable): the default setting 4. */
s32 BattleSettingOption_GetMinimum(void);

/* Non-freeing destructor of the battle-settings "additional setting" option row
 * (slot 0 of gBattleSettingOptionVTable): the row owns nothing beyond its own
 * 4-byte allocation, so this does nothing. BattleSettingOption_Delete is its
 * deleting twin. */
void BattleSettingOption_Destroy(void);

/* Deleting destructor of the battle-settings tileset option row (slot 1 of
 * gMapTilesetOptionVTable): free the 4-byte row and return it. */
s32 MapTilesetOption_Delete(s32 row);

/* Store the battle-setting tileset choice on the current map; the menu's four
 * choices map onto the tileset banks in a different order (0, 3, 1, 2). */
void SetMapTilesetOption(s32 self, u8 option);

/* Inverse of SetMapTilesetOption: turn the map's stored tileset bank (MAP_TILESET)
 * back into the menu's four-choice index (bank 0->0, 3->1, 1->2, 2->3). */
s32 GetMapTilesetOption(void);

/* Whether the battle-settings tileset option wraps at its limits (it does):
 * slot 5 (+0x14) of gMapTilesetOptionVTable. */
s32 MapTilesetOption_GetWrap(void);

/* How many choices one step of the battle-settings tileset option moves (1):
 * slot 4 (+0x10) of gMapTilesetOptionVTable. */
s32 MapTilesetOption_GetStep(void);

/* Highest value of the battle-settings tileset option (3), slot 3 (+0x0C) of
 * gMapTilesetOptionVTable. */
s32 MapTilesetOption_GetMaximum(void);

/* Lowest value of the battle-settings tileset option (the four-choice tileset,
 * values 0..3): slot 2 of gMapTilesetOptionVTable. */
s32 MapTilesetOption_GetMinimum(void);

/* Non-freeing destructor of the battle-settings tileset option row (slot 0 of
 * gMapTilesetOptionVTable): the row owns nothing beyond its own 4-byte
 * allocation, so this does nothing. MapTilesetOption_Delete is its deleting
 * twin. */
void MapTilesetOption_Destroy(void);

/* Deleting destructor of the battle-settings weather option row (slot 1 of
 * gWeatherOptionVTable): free the 4-byte row and return it. */
s32 WeatherOption_Delete(s32 row);

/* Apply the weather menu option `weatherOption` to the current map: the random
 * option turns on the auto-change mode and starts clear, any other value sets
 * that weather directly.  The chosen weather also becomes the map's start and
 * reset weather. */
void ApplyWeatherOption(s32 arg0_unused, s32 weatherOption);

/* The battle-settings weather option: when the map's weather is fixed, the reset
 * weather it keeps going back to; when the weather changes at random, whatever the
 * menu object's own getter (its vtable slot 3) reports. */
u8 GetWeatherOption(void **self);

/* Highest value of the battle-settings weather option row (slot 3 of
 * gWeatherOptionVTable): the four weather choices 0..4. */
s32 WeatherOption_GetMaximum(void);

/* Whether the battle-settings weather option wraps at its limits (it does):
 * slot 5 (+0x14) of gWeatherOptionVTable. */
s32 WeatherOption_GetWrap(void);

/* Step the battle-settings weather option moves by: slot 4 (+0x10) of
 * gWeatherOptionVTable. */
s32 WeatherOption_GetStep(void);

/* Lowest value of the battle-settings weather option: slot 2 of
 * gWeatherOptionVTable. */
s32 WeatherOption_GetMinimum(void);

/* Non-deleting destructor of the battle-settings weather option row (slot 0 of
 * gWeatherOptionVTable): the row owns nothing, so it is intentionally empty. */
void WeatherOption_Destroy(void);

/* Deleting destructor of the battle-settings fog-of-war option row (slot 1 of
 * gMapFogOptionVTable): free the 4-byte row and return it. */
s32 MapFogOption_Delete(s32 row);

/* Store the battle-settings fog-of-war choice on the current map: a nonzero
 * `enabled` turns fog of war on (see IsMapFogEnabled). */
void SetMapFogEnabled(s32 self, u8 enabled);

/* Whether the current map has fog of war enabled (MAP_FOG). */
u8 IsMapFogEnabled(void);

/* Whether the battle-settings fog-of-war option wraps at its limits (it does):
 * slot 5 (+0x14) of gMapFogOptionVTable. */
s32 MapFogOption_GetWrap(void);

/* Step the battle-settings fog-of-war option moves by, a 0/1 toggle: slot 4
 * (+0x10) of gMapFogOptionVTable. */
s32 MapFogOption_GetStep(void);

/* Highest value of the battle-settings fog-of-war option, a 0/1 toggle:
 * slot 3 (+0x0C) of gMapFogOptionVTable. */
s32 MapFogOption_GetMaximum(void);

/* Lowest value of the battle-settings fog-of-war option, a 0/1 toggle:
 * slot 2 of gMapFogOptionVTable. */
s32 MapFogOption_GetMinimum(void);

/* Non-freeing destructor of the battle-settings fog option row (slot 0 of
 * gMapFogOptionVTable): the row owns nothing beyond its own 4-byte allocation,
 * so this does nothing. MapFogOption_Delete is its deleting twin. */
void MapFogOption_Destroy(void);

/* Return 1 when value lies within the inclusive range min..max, else 0; the
 * ov003 menu screens use it to test a row or entry index against its group's
 * bounds (2..4 for the menu's middle rows). */
u8 Ov003_IsValueInRange(s32 value, s32 min, s32 max);

