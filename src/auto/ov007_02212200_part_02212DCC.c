/* Split from ov007_02212200.c; original range 0x02212DCC–0x02213150. */
#include "common.h"

#pragma opt_strength_reduction off
void func_ov007_02212200(M2C_UNK arg0);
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

M2C_UNK func_ov007_02212dcc(void) {
    M2C_UNK GetMapEditorMode(void);
    M2C_UNK GetMapEditorTool(void);
    extern M2C_UNK gMapEditorButtonSprites[];
    typedef struct { unsigned char value:4; } LowBits8;

    M2C_UNK r = GetMapEditorMode();

    if (r != 0) {
        if (r != 1) {
            return r;
        }

        {
            void *p = (void *)gMapEditorButtonSprites[3];
            u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
        }
        {
            void *p = (void *)gMapEditorButtonSprites[4];
            u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
        }
        {
            void *p = (void *)gMapEditorButtonSprites[5];
            u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
        }
        {
            void *p = (void *)gMapEditorButtonSprites[6];
            u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
        }

        switch (GetMapEditorTool()) {
        case 0: {
            void *p = (void *)gMapEditorButtonSprites[3];
            u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
            u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
            return;
        }
        case 1: {
            void *p = (void *)gMapEditorButtonSprites[4];
            u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
            u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
            return;
        }
        case 2: {
            void *p = (void *)gMapEditorButtonSprites[5];
            u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
            u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
            return;
        }
        case 3: {
            void *p = (void *)gMapEditorButtonSprites[6];
            u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
            u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
            u32 f = *(u32 *)((u8 *)p + 0x40);
            f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
            *(u32 *)((u8 *)p + 0x40) = f;
            return;
        }
        default:
            return;
        }
    }

    {
        void *p = (void *)gMapEditorButtonSprites[8];
        u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
    }
    {
        void *p = (void *)gMapEditorButtonSprites[9];
        u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
    }
    {
        void *p = (void *)gMapEditorButtonSprites[10];
        u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
    }
    {
        void *p = (void *)gMapEditorButtonSprites[11];
        u16 b = (u16)(((unsigned int)M2C_FIELD(p, LowBits8 *, 0x59).value << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
    }

    switch (GetMapEditorTool()) {
    case 0: {
        void *p = (void *)gMapEditorButtonSprites[8];
        u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
        u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
        return;
    }
    case 1: {
        void *p = (void *)gMapEditorButtonSprites[9];
        u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
        u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
        return;
    }
    case 2: {
        void *p = (void *)gMapEditorButtonSprites[10];
        u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
        u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
        return;
    }
    case 3: {
        void *p = (void *)gMapEditorButtonSprites[11];
        u8 b8 = M2C_FIELD(p, LowBits8 *, 0x59).value;
        u16 b = (u16)(((unsigned int)(b8 + 1) << 16) >> 16);
        u32 f = *(u32 *)((u8 *)p + 0x40);
        f = (f & ~0x3fc0000U) | (((u32)b << 24) >> 6);
        *(u32 *)((u8 *)p + 0x40) = f;
        return;
    }
    default:
        return;
    }

    return;
}

