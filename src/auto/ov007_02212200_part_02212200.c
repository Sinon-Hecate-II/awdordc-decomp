/* Split from ov007_02212200.c; original range 0x02212200–0x02212CBC. */
#include "common.h"

#pragma opt_strength_reduction off
void func_ov007_02212200(M2C_UNK arg0) {
    M2C_UNK SpriteCellListSetCellRect(void *, M2C_UNK, s16, s16, s32, s32);
    void Hide3DSprite(void *);
    M2C_UNK Set3DSpriteSlideTargetAndStart(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK LoadSpriteResource(M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK InitUnitSprite(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK RefreshUnitSpriteCell(s32);
    u32 GetUnitSpriteWidth(void *);
    u32 GetUnitSpriteHeight(void *);
    M2C_UNK CreateUnitSpriteButtonTask(void *, M2C_UNK);
    void *CreateUnitSprite(M2C_UNK);
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK gMapEditorButtonSprites[];
    void *savedEngine = gCur3DSpriteEngine;
    M2C_UNK *sprites;
    s32 i;

    gCur3DSpriteEngine = g3DSpriteEngineMain;
    LoadSpriteResource(0, 2, 0x47, M2C_FIELD(g3DSpriteEngineMain, u8 **, 0x30) + 0x260);

    gMapEditorButtonSprites[0] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[0], 19, 0x150, 3, 0);
    {
        s16 y, x;
        void *sprite = (void *)gMapEditorButtonSprites[0];
        Set3DSpriteSlideTargetAndStart(sprite, 224, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            u32 width, height;
            y = M2C_FIELD(sprite, s16 *, 0x52);
            x = M2C_FIELD(sprite, s16 *, 0x50);
            width = GetUnitSpriteWidth(sprite);
            height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[0], 8);

    gMapEditorButtonSprites[1] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[1], 6, 0x160, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[1];
        Set3DSpriteSlideTargetAndStart(sprite, 192, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[1], 256);

    gMapEditorButtonSprites[2] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[2], 20, 0x170, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[2];
        Set3DSpriteSlideTargetAndStart(sprite, 160, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[2], 4);

    gMapEditorButtonSprites[3] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[3], 53, 0x180, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[3];
        Set3DSpriteSlideTargetAndStart(sprite, 0, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[3], 1);
    M2C_FIELD((void *)gMapEditorButtonSprites[3], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[4] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[4], 54, 0x190, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[4];
        Set3DSpriteSlideTargetAndStart(sprite, 32, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[4], 2);
    M2C_FIELD((void *)gMapEditorButtonSprites[4], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[5] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[5], 55, 0x1a0, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[5];
        Set3DSpriteSlideTargetAndStart(sprite, 64, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[5], 1024);
    M2C_FIELD((void *)gMapEditorButtonSprites[5], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[6] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[6], 56, 0x1b0, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[6];
        Set3DSpriteSlideTargetAndStart(sprite, 96, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[6], 2048);
    M2C_FIELD((void *)gMapEditorButtonSprites[6], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[7] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[7], 57, 0x1c0, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[7];
        Set3DSpriteSlideTargetAndStart(sprite, 128, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[7], 512);

    gMapEditorButtonSprites[8] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[8], 58, 0x1d0, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[8];
        Set3DSpriteSlideTargetAndStart(sprite, 0, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[8], 1);
    M2C_FIELD((void *)gMapEditorButtonSprites[8], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[9] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[9], 59, 0x1e0, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[9];
        Set3DSpriteSlideTargetAndStart(sprite, 32, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[9], 2);
    M2C_FIELD((void *)gMapEditorButtonSprites[9], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[10] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[10], 60, 0x1f0, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[10];
        Set3DSpriteSlideTargetAndStart(sprite, 64, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[10], 1024);
    M2C_FIELD((void *)gMapEditorButtonSprites[10], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[11] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[11], 61, 0x200, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[11];
        Set3DSpriteSlideTargetAndStart(sprite, 96, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[11], 2048);
    M2C_FIELD((void *)gMapEditorButtonSprites[11], s8 *, 0x5a) = -1;

    gMapEditorButtonSprites[12] = (M2C_UNK)CreateUnitSprite(arg0);
    InitUnitSprite((void *)gMapEditorButtonSprites[12], 62, 0x210, 3, 0);
    {
        void *sprite = (void *)gMapEditorButtonSprites[12];
        Set3DSpriteSlideTargetAndStart(sprite, 128, 0x9e, 0x100, 0x9e);
        if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0)) {
            s16 y = M2C_FIELD(sprite, s16 *, 0x52);
            s16 x = M2C_FIELD(sprite, s16 *, 0x50);
            u32 width = GetUnitSpriteWidth(sprite);
            u32 height = GetUnitSpriteHeight(sprite);
            SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        }
    }
    CreateUnitSpriteButtonTask((void *)gMapEditorButtonSprites[12], 512);

    sprites = gMapEditorButtonSprites;
    i = 0;
    do {
        Hide3DSprite((void *)sprites[i]);
        RefreshUnitSpriteCell(sprites[i]);
    } while (++i < 13);
    gCur3DSpriteEngine = savedEngine;
}
#pragma opt_strength_reduction on
/* Class-script action thunk: delete the map editor's unit sprites. */
void DeleteUnitSpritesEntry(void);

void func_ov007_02212cc8(M2C_UNK arg0);

/* Spawn the map editor's palette button screen, whose class builds and animates
 * the button sprites. */
void MapEditor_SpawnButtonScreen(void);

/* Free the map editor's palette button screen: delete every sprite object of
 * its class (the button sprites MapEditor_SpawnButtonScreen created). */
void MapEditor_DeleteButtonScreen(void);

M2C_UNK func_ov007_02212dcc(void);

