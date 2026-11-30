/* 29 functions from 0x020AA93C to 0x020AB884 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_grid.h"
#include "unit_sprite.h"
#include "list_widget.h"
#include "ds3dsprite.h"

/* Tile id of the sprite cell a cell list points at, -1 when it points at none. */
static inline u32 GetSpriteCellTile(void *cells) {
    u32 cell;
    cell = M2C_FIELD(cells, u32 *, SPRITE_CELL_LIST_CURRENT);
    return (cell != 0) ? M2C_FIELD((void *) cell, u16 *, SPRITE_CELL_TILE) : 0xFFFFFFFF;
}

static inline void *allocAAB(void) {
void *MemAlloc(s32); s32 HeapAllocBlock(s32); s32 MI_CpuFill8(s32,s32,s32);
    void *temp_r0;
    s32 temp_r0_2;
    temp_r0 = MemAlloc(0x24);
    if (temp_r0 != NULL) {
        M2C_FIELD(temp_r0, s16 *, 0x10) = 1;
        M2C_FIELD(temp_r0, s8 *, 0x12) = 0;
        M2C_FIELD(temp_r0, s32 *, 0) = 0;
        M2C_FIELD(temp_r0, s32 *, 4) = 0;
        M2C_FIELD(temp_r0, s8 *, 8) = -1;
        M2C_FIELD(temp_r0, s8 *, 9) = -1;
        M2C_FIELD(temp_r0, s8 *, 0xA) = -1;
        M2C_FIELD(temp_r0, s8 *, 0xB) = -1;
        M2C_FIELD(temp_r0, u8 *, 0xD) = 0xFF;
        M2C_FIELD(temp_r0, s8 *, 0xC) = -1;
        M2C_FIELD(temp_r0, s8 *, 0xE) = 0;
        M2C_FIELD(temp_r0, u8 *, 0xF) = 0xFF;
        temp_r0_2 = HeapAllocBlock(0xC);
        M2C_FIELD(temp_r0, s32 *, 0x14) = temp_r0_2;
        MI_CpuFill8(temp_r0_2, 0, 0xC);
    }
    return temp_r0;
}
extern const u8 data_020f49f8[];
extern const u8 data_020f4aa0[];
extern const u8 data_020f4a94[];
extern const u8 data_020f4a04[];
extern const u8 data_020f4a1c[];
extern const u8 data_020f4a28[];
extern const u8 data_020f4a70[];
extern const u8 data_020f4a34[];
extern const u8 data_020f4a40[];
extern const u8 data_020f4a58[];
extern const u8 data_020f4a4c[];
extern const u8 data_020f4a64[];
extern const u8 data_020f4a88[];
extern const u8 data_020f4a7c[];
extern const u8 data_020f4aac[];
extern void *data_027e01d8;
extern void *gCur3DSpriteEngine;
typedef struct { u32 x:9; u32 y:9; u32 rest:14; } UnkAAFields;
typedef struct { u8 kind:7; u8 hidden:1; u8 style:4; u8 a:1; u8 b:1; u8 c:1; u8 d:1; } FlagsAAB;

#pragma opt_dead_stores off
/* Return the UnitSpriteDef record for a unit kind.  Kinds that share a sprite
 * size and graphics set share one record; an unknown kind has no record. */
void *GetUnitSpriteDef(u32 unitKind) {
    switch(unitKind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
        return (void *)data_020f49f8;
    case 53:
    case 54:
    case 55:
    case 56:
    case 58:
    case 59:
    case 60:
    case 61:
        return (void *)data_020f4aa0;
    case 19:
    case 20:
    case 57:
    case 62:
        return (void *)data_020f4a94;
    case 14:
    case 15:
    case 35:
    case 36:
    case 37:
    case 38:
        return (void *)data_020f4a04;
    case 21:
    case 22:
    case 23:
    case 24:
        return (void *)data_020f4a1c;
    case 28:
        return (void *)data_020f4a28;
    case 29:
        return (void *)data_020f4a70;
    case 16:
    case 17:
    case 32:
    case 33:
    case 34:
        return (void *)data_020f4a34;
    case 39:
    case 40:
    case 41:
        return (void *)data_020f4a40;
    case 30:
    case 31:
    case 42:
        return (void *)data_020f4a58;
    case 43:
    case 44:
    case 45:
    case 46:
        return (void *)data_020f4a4c;
    case 18:
    case 26:
    case 27:
    case 70:
        return (void *)data_020f4a64;
    case 12:
    case 13:
        return (void *)data_020f4a88;
    case 8:
    case 9:
    case 10:
    case 11:
        return (void *)data_020f4a7c;
    case 71:
        return (void *)data_020f4aac;
    default:return 0;
    }
}

#pragma opt_common_subs reset
void InitUnitSprite(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, M2C_UNK);
    void *MemAlloc(M2C_UNK);
    M2C_UNK Set3DSpriteSlideLength(void *, M2C_UNK);
    M2C_UNK Set3DSpriteSlideBackLength(void *, M2C_UNK);
    M2C_UNK LoadSpriteResource(M2C_UNK, M2C_UNK, u32, s32);
    void func_020aad18(void *);
    s32 GetUnitSpriteGfx(void *);
    s32 HeapAllocBlock(M2C_UNK);
    extern void *gCur3DSpriteEngine;
    void *temp_r0;
    s32 temp_r0_2;

    M2C_FIELD(arg0, s8 *, 0x5A) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) ((M2C_FIELD(arg0, u8 *, 0x58) & ~0x7F) | (arg1 & 0x7F));
    M2C_FIELD(arg0, u8 *, 0x59) = (u8) ((M2C_FIELD(arg0, u8 *, 0x59) & ~0xF) | (arg3 & 0xF));
    M2C_FIELD(arg0, u16 *, 0x5C) = arg2;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, u16 *, 0x68) = 0xFF00;
    M2C_FIELD(arg0, u16 *, 0x6A) = 0xFF00;
    M2C_FIELD(arg0, u16 *, 0x6C) = 0xFF00;
    M2C_FIELD(arg0, u16 *, 0x6E) = 0xFF00;
    M2C_FIELD(arg0, FlagsAAB *, 0x58).d = 1;
    M2C_FIELD(arg0, FlagsAAB *, 0x58).c = 0;
    M2C_FIELD(arg0, FlagsAAB *, 0x58).b = 0;
    M2C_FIELD(arg0, FlagsAAB *, 0x58).hidden = 0;
    M2C_FIELD(arg0, FlagsAAB *, 0x58).a = 0;
    { void *engine = *(void *volatile *)&gCur3DSpriteEngine;
      u32 kind = M2C_FIELD(arg0, volatile u8 *, 0x58) << 0x19;
      u32 index = M2C_FIELD(arg0, u16 *, 0x5C);
      s32 resource = M2C_FIELD(engine, volatile s32 *, 0x1C) + (index << 5);
      LoadSpriteResource(0, 0, kind >> 0x19, resource); }
    if (arg4 != 0) {
        s32 resource;
        u32 kind;
        void *engine;
        u8 style;
        style = M2C_FIELD(arg0, volatile FlagsAAB *, 0x58).style;
        engine = *(void *volatile *)&gCur3DSpriteEngine;
        kind = M2C_FIELD(arg0, u8 *, 0x58) << 0x19;
        resource = M2C_FIELD(engine, volatile s32 *, 0x30) + ((style + 16) << 5);
        LoadSpriteResource(0, 2, kind >> 0x19, resource);
    }
    M2C_FIELD(arg0, s32 *, 0x44) = GetUnitSpriteGfx(arg0);
    M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (arg2 & ~0xF8000000);
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) ((M2C_FIELD(arg0, s32 *, 0x40) & ~0x03FC0000) | ((u32) (((u32) (M2C_FIELD(arg0, u8 *, 0x59) << 0x1C) >> 0x1C) << 0x18) >> 6));
    M2C_FIELD(arg0, s16 *, 0x3C) = 0;
    Set3DSpriteSlideLength(arg0, 0xA);
    Set3DSpriteSlideBackLength(arg0, 6);
    temp_r0 = MemAlloc(0x24);
    if (temp_r0 != NULL) {
        s32 unset = -1;
        u32 full = 0xFF;
        M2C_FIELD(temp_r0, s16 *, 0x10) = 1;
        M2C_FIELD(temp_r0, s8 *, 0x12) = 0;
        M2C_FIELD(temp_r0, s32 *, 0) = 0;
        M2C_FIELD(temp_r0, s32 *, 4) = 0;
        M2C_FIELD(temp_r0, s8 *, 8) = unset;
        M2C_FIELD(temp_r0, s8 *, 9) = unset;
        M2C_FIELD(temp_r0, s8 *, 0xA) = unset;
        M2C_FIELD(temp_r0, s8 *, 0xB) = unset;
        M2C_FIELD(temp_r0, u8 *, 0xD) = full;
        M2C_FIELD(temp_r0, s8 *, 0xC) = unset;
        M2C_FIELD(temp_r0, s8 *, 0xE) = 0;
        M2C_FIELD(temp_r0, u8 *, 0xF) = full;
        temp_r0_2 = HeapAllocBlock(0xC);
        M2C_FIELD(temp_r0, s32 *, 0x14) = temp_r0_2;
        MI_CpuFill8(temp_r0_2, 0, 0xC);
    }
    M2C_FIELD(arg0, void **, 0x64) = temp_r0;
    func_020aad18(arg0);
}
/* Update a menu sprite: while the sprite is visible, pass the frame's touch
 * state on to the sprite-cell list it draws its cells from, then bring the
 * sprite's displayed frame in step with its base frame and press timer. */
void MenuSpriteUpdate(void *sprite) {
    void SpriteCellListUpdateTouch(void *);
    u8 Is3DSpriteVisible(void *);
    void UpdateUnitSpriteFrame(void *);
    if (Is3DSpriteVisible(sprite) != 0) {
        SpriteCellListUpdateTouch(M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER));
    }
    UpdateUnitSpriteFrame(sprite);
}

/* Updates the sprite entry for a unit: updates an existing slot when one is present, otherwise allocates a new one. */
void func_020aad18(void *unit) {
    void AddSpriteCell(void *, s16, s16, u16, u16, s32, u16);
    void SpriteCellListSetCellRect(void *, s32, s32, s32, u16, u16);
    u32 GetUnitSpriteWidth(void *);
    u32 GetUnitSpriteHeight(void *);
    s32 GetUnitSpriteFlags(void *);
    u8 entry_count;
    s16 y;
    s16 x;
    u32 width;
    u32 height;
    u32 extra;
    u32 cond;

    entry_count = M2C_FIELD(M2C_FIELD(unit, void **, 0x64), u8 *, 0x12);
    cond = (entry_count != 0) ? 1 : 0;
    if (cond & 0xff) {
        cond = (entry_count != 0) ? 1 : 0;
        if (!(cond & 0xff)) {
            return;
        }
        y = M2C_FIELD(unit, s16 *, 0x52);
        x = M2C_FIELD(unit, s16 *, 0x50);
        width = GetUnitSpriteWidth(unit);
        height = GetUnitSpriteHeight(unit);
        SpriteCellListSetCellRect(M2C_FIELD(unit, void **, 0x64), 1, x, y, (u16)width, (u16)height);
        return;
    }
    y = M2C_FIELD(unit, s16 *, 0x52);
    x = M2C_FIELD(unit, s16 *, 0x50);
    width = GetUnitSpriteWidth(unit);
    height = GetUnitSpriteHeight(unit);
    extra = GetUnitSpriteFlags(unit);
    AddSpriteCell(M2C_FIELD(unit, void **, 0x64), x, y, width, height, 1, (u16)extra);
}

/* Width of a unit sprite: its unit kind's sprite record width, or the object's
 * own tile x when the record gives no width. */
u32 GetUnitSpriteWidth(void *unit) {
    void *GetUnitSpriteDef(u32);
    u32 kind;
    void *def;
    u32 width;

    kind = (u32)(M2C_FIELD(unit, u8 *, 0x58) << 25) >> 25;
    def = GetUnitSpriteDef(kind);
    width = M2C_FIELD(def, u8 *, 0);
    if (width == 0) {
        return M2C_FIELD(unit, UnkAAFields *, 0x40).x;
    }
    return width;
}

/* Height of a unit sprite: its unit kind's sprite record height, or the object's
 * own tile y when the record gives no height. */
u32 GetUnitSpriteHeight(void *unit) {
 void *GetUnitSpriteDef(u32);
 u32 kind; void *def; u32 height;
 kind=(u32)(M2C_FIELD(unit,u8 *,0x58)<<25)>>25;
 def=GetUnitSpriteDef(kind);height=M2C_FIELD(def,u8 *,1);
 if(height==0){return M2C_FIELD(unit,UnkAAFields *,0x40).y;} return height;
}

/* Graphics/frame data pointer of a unit sprite's unit-kind record (UnitSpriteDef
 * +0x04), picked from the low seven bits of the object's kind byte. */
s32 GetUnitSpriteGfx(void *unit) {
    void *GetUnitSpriteDef(u32);
    return M2C_FIELD(GetUnitSpriteDef((u32)(M2C_FIELD(unit, u8 *, 0x58) << 0x19) >> 0x19), s32 *, 4);
}

/* Flags word (UnitSpriteDef +0x08) of the sprite record for a unit sprite's
 * unit kind, picked from the low seven bits of the object's kind byte (+0x58).
 * Its bit 4 makes the sprite read the other screen's key state. */
s32 GetUnitSpriteFlags(void *unit) {
    void *GetUnitSpriteDef(u32);
    return M2C_FIELD(GetUnitSpriteDef((u32)(M2C_FIELD(unit, u8 *, 0x58) << 0x19) >> 0x19), s32 *, 8);
}

#pragma opt_common_subs off
/* Keeps a unit sprite's displayed frame in step with its base frame: while the
 * sprite's cell is the one the touch last hit (or the list's current cell), it
 * shows the pressed frame, base + 1; otherwise it falls back to the base frame
 * once the press timer has run out.  Ticks the timer down. */
void UpdateUnitSpriteFrame(void *sprite) {
    u32 baseFrame;
    s8 timer;
    s32 mismatch;
    void *cells;

    timer = M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER);
    if (timer < 0) {
        return;
    }
    baseFrame = M2C_FIELD(sprite, SpriteBaseBits *, MENU_SPRITE_BASE).base;
    if (baseFrame + 2 != (u16) ((M2C_FIELD(sprite, u32 *, MENU_SPRITE_FRAME) << 6) >> 24)) mismatch = 1; else mismatch = 0;
    if (mismatch & 255) {
        cells = M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER);
        if (M2C_FIELD(cells, s8 *, SPRITE_CELL_LIST_HIT_ID) == 1 || GetSpriteCellTile(cells) == 1) {
            M2C_FIELD(sprite, SpriteFrameBits *, MENU_SPRITE_FRAME).frame = (u16) (baseFrame + 1);
        } else if (timer == 0) {
            M2C_FIELD(sprite, SpriteFrameBits *, MENU_SPRITE_FRAME).frame = (u16) baseFrame;
        }
    }
    timer = M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER);
    if (timer > 0) {
        M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) = (s8) (timer - 1);
    }
}
/* Shared quad template for a scene's 3D sprite: four 64x32 256-color quads
 * laid out in a 256x32 strip (tiles 0, 32, 64 and 96). */
SpriteQuadTemplate *GetSceneSpriteQuadTemplate(void) {
    extern SpriteQuadTemplate sSceneSpriteQuadTemplate;
    return &sSceneSpriteQuadTemplate;
}

/* Per-frame update of the unit sprite on a list task: validates the sprite
 * state, advances the idle frame on its timer and plays the press animation when
 * the sprite's button is held. */
void UpdateUnitSpriteAnimation(void *task) {
    s32 IsLayerParent(void *);s32 Is3DSpriteAnimating(void *);s32 Is3DSpriteHidden(void *);
    s32 IsScreenFadeActive(void);u8 IsUnitSpriteHeld(void);
    void MenuSpriteUpdate(void *);void UpdateUnitSpriteFrame(void *);
    u16 GetSpriteButtonMask(void *);void InjectKeyPress(u16);
    void *GetUnitSpriteDef(u32);
    extern volatile u16 *gKeyState;
    void *sprite=M2C_FIELD(task,void **,0x34);
    void *owner;
    u32 cond,frame,bits;
    u16 keys;
    if(IsLayerParent(M2C_FIELD(sprite,void **,0x18))==0) {
        cond=M2C_FIELD(M2C_FIELD(sprite,void **,0x18),u8 *,0x31)!=0?1:0;
        if(cond&255)goto fail;
    }
    if(Is3DSpriteAnimating(sprite)!=0)goto fail;
    if(Is3DSpriteHidden(sprite)!=0)goto fail;
    if(IsScreenFadeActive()!=0)goto fail;
    cond=M2C_FIELD(M2C_FIELD(sprite,void **,MENU_SPRITE_OWNER),u8 *,0x12)!=0?1:0;
    if(!(cond&255))goto fail;
    if(IsUnitSpriteHeld()!=0)goto fail;
    MenuSpriteUpdate(sprite);
    owner=M2C_FIELD(sprite,void **,MENU_SPRITE_OWNER);
    cond=1;
    if(M2C_FIELD(owner,s8 *,11)!=1 &&
        (!((u32)(M2C_FIELD(sprite,u8 *,MENU_SPRITE_BASE)<<27)>>31) || M2C_FIELD(owner,s8 *,12)!=1))cond=0;
    if(cond&255) {
        if(M2C_FIELD(sprite,s8 *,MENU_SPRITE_TIMER)>=0){
            frame=(u16)(((u32)(M2C_FIELD(sprite,u8 *,MENU_SPRITE_BASE)<<28)>>28)+1);
            bits=M2C_FIELD(sprite,u32 *,MENU_SPRITE_FRAME);
            M2C_FIELD(sprite,u32 *,MENU_SPRITE_FRAME)=(bits&~0x03fc0000)|((frame<<24)>>6);
            M2C_FIELD(sprite,s8 *,MENU_SPRITE_TIMER)=12;
        }
        if(GetSpriteButtonMask(sprite)!=0)InjectKeyPress(GetSpriteButtonMask(sprite));
        return;
    }
    if(GetSpriteButtonMask(sprite)==0)return;
    keys=gKeyState[0];
    if(M2C_FIELD(GetUnitSpriteDef((u32)(M2C_FIELD(sprite,u8 *,0x58)<<25)>>25),u32 *,8)&16)
        keys=gKeyState[1];
    if(!(keys&GetSpriteButtonMask(sprite)))return;
    if(M2C_FIELD(sprite,s8 *,MENU_SPRITE_TIMER)<0)return;
    frame=(u16)(((u32)(M2C_FIELD(sprite,u8 *,MENU_SPRITE_BASE)<<28)>>28)+1);
    bits=M2C_FIELD(sprite,u32 *,MENU_SPRITE_FRAME);
    M2C_FIELD(sprite,u32 *,MENU_SPRITE_FRAME)=(bits&~0x03fc0000)|((frame<<24)>>6);
    M2C_FIELD(sprite,s8 *,MENU_SPRITE_TIMER)=12;
    return;
fail:
    UpdateUnitSpriteFrame(sprite);
}

/* Give a unit sprite a fresh button task: replace the task it already has with a
 * new one that watches the given key mask, so the sprite plays its press
 * animation while those keys are held. */
void CreateUnitSpriteButtonTask(void *sprite, u16 buttons) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gUnitSpriteButtonTaskClass;
    extern M2C_UNK gUnitSpriteButtonTaskVtbl;
    void *task;

    DeleteSpriteObject(M2C_FIELD(sprite, void **, UNIT_SPRITE_BUTTON_TASK));
    task = CreateSpriteFromClass(&gUnitSpriteButtonTaskClass, 4);
    if (task != NULL) {
        M2C_FIELD(task, M2C_UNK **, 0) = &gUnitSpriteButtonTaskVtbl;
    }
    M2C_FIELD(task, void **, UNIT_SPRITE_TASK_SPRITE) = sprite;
    M2C_FIELD(task, u16 *, UNIT_SPRITE_TASK_BUTTONS) = buttons;
    M2C_FIELD(sprite, void **, UNIT_SPRITE_BUTTON_TASK) = task;
}

/* Key mask that presses a unit sprite, from its button task; 0 when it has none. */
u16 GetSpriteButtonMask(void *sprite) {
    void *task;

    task = M2C_FIELD(sprite, void **, UNIT_SPRITE_BUTTON_TASK);
    if (task != NULL) {
        return M2C_FIELD(task, u16 *, UNIT_SPRITE_TASK_BUTTONS);
    }
    return 0U;
}

/* Delete the button task attached to a unit sprite. */
void DeleteUnitSpriteButtonTask(void *sprite) {
    M2C_UNK DeleteSpriteObject(s32);
    M2C_UNK (*deleteTask)(s32) = (M2C_UNK (*)(s32))DeleteSpriteObject;
    M2C_UNK task = M2C_FIELD(sprite, s32 *, UNIT_SPRITE_BUTTON_TASK);
    deleteTask(task);
}

/* Unit sprite vtable method: advance this sprite's fade and slide animations,
 * then draw it (forwards to UpdateAndDraw3DSpriteActor). */
M2C_UNK UpdateAndDrawUnitSprite(void *sprite, s32 fadeArg) {
    M2C_UNK UpdateAndDraw3DSpriteActor();
    return UpdateAndDraw3DSpriteActor(sprite, fadeArg);
}

/* Create a unit sprite on `layer`: allocate it from the unit sprite class, run the
 * 3D sprite actor init, install the unit sprite's vtable and clear its cell list.
 * Returns NULL when the sprite pool is full. */
void *CreateUnitSprite(s32 layer) {
    extern M2C_UNK gUnitSpriteClass, gUnitSpriteVtbl;
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void Init3DSpriteActor(void *);
    void *sprite = CreateSpriteFromClass(&gUnitSpriteClass, layer);
    if (sprite != NULL) {
        Init3DSpriteActor(sprite);
        M2C_FIELD(sprite, M2C_UNK **, 0) = &gUnitSpriteVtbl;
        M2C_FIELD(sprite, s32 *, UNIT_SPRITE_CELLS) = 0;
    }
    return sprite;
}

/* Delete every unit sprite: remove the sprite engine's objects of the unit
 * sprite class.  The original reaches the deleter through a register. */
void DeleteUnitSprites(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gUnitSpriteClass;
    M2C_UNK (*deleteClass)(M2C_UNK *) = (M2C_UNK (*)(M2C_UNK *))DeleteSpriteObjectsOfClass;
    M2C_UNK *spriteClass = &gUnitSpriteClass;
    deleteClass(spriteClass);
}

/* Whether this unit sprite shows its pressed frame: its touch-hit cell is cell 1,
 * in which case the shared pressed flag is raised. */
void MarkUnitSpritePressed(void *unitSprite) {
    extern u8 gUnitSpriteInput;
    register unsigned pressed = M2C_FIELD(M2C_FIELD(unitSprite, void **, UNIT_SPRITE_CELLS), s8 *, SPRITE_CELL_LIST_HIT_ID) == 1;
    if ((u8)pressed) *(&gUnitSpriteInput + UNIT_SPRITE_PRESSED) = 1;
}

/* Whether any unit sprite is currently pressed: clear the shared pressed flag,
 * run the per-sprite check over every unit sprite, and return the flag. */
u32 IsAnyUnitSpritePressed(void) {
    extern u8 gUnitSpriteInput;
    extern M2C_UNK gUnitSpriteClass;
    void ApplyToSpriteClass(M2C_UNK *, void (*)(void *));

    *(volatile u8 *)(&gUnitSpriteInput + UNIT_SPRITE_PRESSED) = 0;
    ApplyToSpriteClass(&gUnitSpriteClass, MarkUnitSpritePressed);
    return *(volatile u8 *)(&gUnitSpriteInput + UNIT_SPRITE_PRESSED);
}

/* Hold the unit sprites' animation: one more holder of the shared hold counter,
 * which their per-frame update waits on. */
void AcquireUnitSpriteHold(void) {
    extern u8 gUnitSpriteInput;
    *(&gUnitSpriteInput + UNIT_SPRITE_HOLD_COUNT) += 1;
}

/* Release one holder of the unit sprites' shared animation hold counter. */
void ReleaseUnitSpriteHold(void) {
    extern u8 gUnitSpriteInput;
    *(&gUnitSpriteInput + UNIT_SPRITE_HOLD_COUNT) -= 1;
}

/* Whether the unit sprites are held: the shared hold counter is nonzero, which
 * pauses their per-frame animation updates. */
u8 IsUnitSpriteHeld(void) {
    extern u8 gUnitSpriteInput;
    return *(&gUnitSpriteInput + UNIT_SPRITE_HOLD_COUNT) != 0;
}

/* Step the three tweens an animated menu object runs: while the first tween's
 * value still matches its cached copy, put the third tween on the ease-out curve,
 * then advance all three. */
void StepSpriteTweenGroup(void *object) {
    M2C_UNK UpdateSpriteAnimation(void *);
    s32 GetSpriteAnimValue(void *);
    s16 cachedValue;
    s32 changed;

    cachedValue = M2C_FIELD(object, s16 *, SPRITE_TWEEN_CACHED);
    if (cachedValue != GetSpriteAnimValue(object + SPRITE_TWEEN_FIRST)) {
        changed = 1;
    } else {
        changed = 0;
    }
    if (!(changed & 0xFF)) {
        M2C_FIELD(object, s8 *, SPRITE_TWEEN_THIRD) = SPRITE_TWEEN_EASE_OUT;
    }
    UpdateSpriteAnimation(object + SPRITE_TWEEN_FIRST);
    UpdateSpriteAnimation(object + SPRITE_TWEEN_SECOND);
    UpdateSpriteAnimation(object + SPRITE_TWEEN_THIRD);
}

#pragma opt_propagation off
/* Last item index the list window can show from its current cursor: one page of
 * rows past the cursor, capped by the list's highest scroll position. */
s16 GetScrollLimit(void *list) {
    s16 cursor = M2C_FIELD(list, s16 *, LIST_WIDGET_CURSOR);
    s16 visibleRows = M2C_FIELD(list, s16 *, LIST_WIDGET_VISIBLE_ROWS);
    s16 itemsPerRow = M2C_FIELD(list, s16 *, LIST_WIDGET_ITEMS_PER_ROW);
    s32 maxScroll = M2C_FIELD(list, s32 *, LIST_WIDGET_SCROLL_MAX);
    s16 lastItem = cursor + (s16)(visibleRows * itemsPerRow) - 1;
    if (maxScroll < lastItem) lastItem = maxScroll;
    return lastItem;
}
#pragma opt_propagation reset
/* Move the scrolling list's cursor to `item` and start its window slide: record
 * the item, turn its row index into a pixel offset (row height x row), park the
 * window's x offset at 0 and aim its y slide at the negated offset, then restart
 * the vertical scroll tween from there.  With `snap` set the tween's start and
 * end are both the target offset. */
void ScrollListTo(void *list,s16 item,s32 snap){
 s32 Divide(s16,s16);s32 GetSpriteAnimValue(void *);
 s32 offset;s16 from,savedFrames,v;
 M2C_FIELD(list,s16 *,LIST_WIDGET_CURSOR)=item;
 offset=M2C_FIELD(list,u8 *,LIST_WIDGET_ROW_HEIGHT)*(s16)Divide(M2C_FIELD(list,s16 *,LIST_WIDGET_CURSOR),M2C_FIELD(list,s16 *,LIST_WIDGET_ITEMS_PER_ROW));
 M2C_FIELD(list,s16 *,LIST_WIDGET_OFFSET_X)=0;M2C_FIELD(list,s16 *,LIST_WIDGET_SLIDE_TARGET_Y)=-offset;
 from=M2C_FIELD(list,s16 *,LIST_WIDGET_SLIDE_TARGET_Y);savedFrames=M2C_FIELD(list,s16 *,LIST_WIDGET_SCROLL_FRAMES);
 M2C_FIELD(list,s16 *,LIST_WIDGET_SCROLL_FROM)=GetSpriteAnimValue((u8 *)list+LIST_WIDGET_SCROLL_TWEEN);
 M2C_FIELD(list,s16 *,LIST_WIDGET_SCROLL_TO)=from;M2C_FIELD(list,s16 *,LIST_WIDGET_SCROLL_FRAMES)=savedFrames;
 M2C_FIELD(list,u16 *,LIST_WIDGET_SCROLL_CURRENT)=M2C_FIELD(list,u16 *,LIST_WIDGET_SCROLL_START);
 if(snap==1){v=M2C_FIELD(list,s16 *,LIST_WIDGET_SLIDE_TARGET_Y);M2C_FIELD(list,s16 *,LIST_WIDGET_SCROLL_TO)=v;M2C_FIELD(list,s16 *,LIST_WIDGET_SCROLL_FROM)=v;}
}

#pragma opt_common_subs off
void func_020ab3b0(void *p,s32 value,s32 flag){
s32 Divide(s16,s16);s32 Modulo(s16,s16);void UpdateListScroll(void *);
s32 limit,v,y; s16 a,b;
*(volatile s32 *)((s8 *)p+0x14)=value;
if(*(u8 *)((s8 *)p+0x24)){
limit=*(volatile s32 *)((s8 *)p+0x18); v=*(volatile s32 *)((s8 *)p+0x14);
while(v>limit){v=*(volatile s32 *)((s8 *)p+0x1c); value=*(volatile s32 *)((s8 *)p+0x14); v=value-(limit-v+1); *(volatile s32 *)((s8 *)p+0x14)=v;limit=*(volatile s32 *)((s8 *)p+0x18);}
limit=*(volatile s32 *)((s8 *)p+0x1c);
while(v<limit){v=*(volatile s32 *)((s8 *)p+0x18);value=*(volatile s32 *)((s8 *)p+0x14);v=value+(v-limit+1);*(volatile s32 *)((s8 *)p+0x14)=v;limit=*(volatile s32 *)((s8 *)p+0x1c);}
}else{limit=*(volatile s32 *)((s8 *)p+0x18);v=*(volatile s32 *)((s8 *)p+0x14);if(v<=limit){limit=*(volatile s32 *)((s8 *)p+0x1c);if(v>=limit)limit=v;}*(volatile s32 *)((s8 *)p+0x14)=limit;}
y=*(volatile u8 *)((s8 *)p+0xa)*(s16)Divide((s16)*(volatile s32 *)((s8 *)p+0x14),*(s16 *)((s8 *)p+8));
*(volatile s16 *)((s8 *)p+0x2c)=*(volatile u8 *)((s8 *)p+0xb)*(s16)Modulo((s16)*(volatile s32 *)((s8 *)p+0x14),*(s16 *)((s8 *)p+8));
*(volatile s16 *)((s8 *)p+0x2e)=y;UpdateListScroll(p);if(flag!=1)return;
a=*(s16 *)((s8 *)p+0x2c);*(s16 *)((s8 *)p+0x52)=a;*(s16 *)((s8 *)p+0x50)=a;
b=*(s16 *)((s8 *)p+0x2e);*(s16 *)((s8 *)p+0x64)=b;*(s16 *)((s8 *)p+0x62)=b;}
#pragma opt_common_subs reset
