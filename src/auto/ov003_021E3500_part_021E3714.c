/* Split from ov003_021E3500.c; original range 0x021E3714–0x021E3960. */
#include "common.h"
#include "ov003_scene.h"

typedef struct { u32 low:8; u32 middle:6; u32 high:6; u32 rest:12; } PreviewItemFields;
typedef struct { u32 enabled:1; u32 rest:31; } PreviewItemStatus;

typedef struct PreviewBits { u8 low:2; u8 bank:2; u8 high:4; } PreviewBits;

typedef struct MenuBits3ff8 { u8 bank:2; u8 other:6; } MenuBits3ff8;
typedef struct EngineBits3ff8 { u16 low:13; u16 shift:2; u16 high:1; } EngineBits3ff8;

void func_ov003_021e3500(void *arg0);

/* Leave the link map-select screen without starting a battle: keep map
 * confirming enabled, hide the view's sprite if it is on screen, reset the
 * scene phase and the view state, then show the view's sprites again. */
void Ov003SceneView_CancelMapSelect(Ov003SceneView *view);

/* Tail-call thunk: resume the animation of the sprite already in r0
 * (Sprite_ResumeAnimation). */
void Sprite_ResumeAnimationEntry(void *sprite);

#pragma push
#pragma opt_common_subs off
void func_ov003_021e3714(void *arg0) {
    u8 Ov003_IsValueInRange4(s32, s32, s32);
    s32 Modulo(s32, s32);
    void *GetSaveRecordBuffer(void);
    void MI_CpuCopy32(void *, void *, u32);
    void ResetBattleMap(void);
    void PreloadMapTileset(s32);
    void LoadBattleMap(s32);
    void ClearTileRect(u16 *, s32, s32);
    void DrawTextLine(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, u16, u16);
    void Clear3DSpriteLayer(void);
    void DrawMapPreviewLayer(s32, M2C_UNK, s32, s32);
    s32 CountMapProperties(void *);

    extern void **gCurrentMap;
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineSub;

    s32 value;
    s32 id;
    u8 index;
    s32 offset;
    void *src;
    void *dest;
    u16 **savedEngine;
    u8 *eng;
    void *ptr;
    u8 b0;
    u16 arg5;
    u8 b1;
    s32 mul;
    u8 bb;
    u8 cond;
    void *p5c;

    id = *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 0x06);
    

    if (Ov003_IsValueInRange4(id, 0, 4)) {
        value = *(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x5C) + (id & 0xff) * 2 + 0x08);
    } else if (Ov003_IsValueInRange4(id, 5, 9)) {
        value = (u16)(id + 0x10E);
    }
    index = (u8)Modulo(*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 6), 5);
    if (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 6) >= 5) {
        src=GetSaveRecordBuffer();
        offset=index * 0x6f8;
        MI_CpuCopy32((u8 *)M2C_FIELD(arg0,void **,0x6c) + offset, src, 0x6f8);
    } else {
        src=GetSaveRecordBuffer();
        offset=index * 0x6f8;
        MI_CpuCopy32((u8 *)M2C_FIELD(arg0,void **,0x68) + offset, src, 0x6f8);
    }

    ResetBattleMap();
    PreloadMapTileset(value);
    LoadBattleMap(value);

    *(u16 *)((u8 *)arg0 + 0x62) = (u16)(*(u16 *)((u8 *)*gCurrentMap + 0x5144) << 2);
    *(u16 *)((u8 *)arg0 + 0x64) = (u16)(*(u16 *)((u8 *)*gCurrentMap + 0x5146) << 2);

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;

    ptr = (u8 *)(*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x48) + 6) >= 5 ? M2C_FIELD(arg0,void **,0x6c) : M2C_FIELD(arg0,void **,0x68)) + offset + 6;
    ClearTileRect(M2C_FIELD(gCur3DSpriteEngine,u16 **,0x2c), 9, 2);

    b0 = *(u8 *)((u8 *)arg0 + 0x60);
    arg5 = (u16)((((u32)(b0 << 28) >> 30) << 4) + 1);

    DrawTextLine(0, 0, 3, ptr, 0x9000, arg5);

    eng = (u8 *)gCur3DSpriteEngine;
    *(eng + 0x46) |= 0x08;
    ((void (*)(s32))Clear3DSpriteLayer)(0);
    eng=(u8 *)gCur3DSpriteEngine;

    b1 = *(u8 *)((u8 *)arg0 + 0x60);
    mul = (((u32)(b1 << 28) >> 30) * 0x142) + 1;
    DrawMapPreviewLayer(M2C_FIELD(eng,s32 *,0x0c), M2C_FIELD(eng,s32 *,0x20), mul, 5);

    ((PreviewBits *)((u8 *)arg0+0x60))->bank = (u8)(!((PreviewBits *)((u8 *)arg0+0x60))->bank);

    eng = (u8 *)gCur3DSpriteEngine;
    *(eng + 0x46) |= 0x01;

    gCur3DSpriteEngine = savedEngine;

    p5c = *(void **)((u8 *)arg0 + 0x5C);
    CountMapProperties((u8 *)p5c + 0x1C);
}
#pragma pop
/* Draws the map-preview panel's unit-category grid: eight cells in a
 * three-column layout, each showing a category icon and, when that category has
 * units on the map, how many.  `originX`/`originY` slide the panel into place. */
void Ov003_DrawPreviewUnitCategoryGrid(void *panel, s16 originX, s16 originY);

#pragma opt_common_subs off
#pragma opt_propagation on
#pragma opt_strength_reduction on
void func_ov003_021e3aec(void *arg0, s32 arg1);

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
void func_ov003_021e3ff8(void *arg0,s32 arg1,s32 arg2);
#pragma pop
