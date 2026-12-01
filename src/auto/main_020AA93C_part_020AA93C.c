/* Split from main_020AA93C.c; original range 0x020AA93C–0x020AAB24. */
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
void InitUnitSprite(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
/* Update a menu sprite: while the sprite is visible, pass the frame's touch
 * state on to the sprite-cell list it draws its cells from, then bring the
 * sprite's displayed frame in step with its base frame and press timer. */
void MenuSpriteUpdate(void *sprite);

/* Updates the sprite entry for a unit: updates an existing slot when one is present, otherwise allocates a new one. */
void RefreshUnitSpriteCell(void *unit);

/* Width of a unit sprite: its unit kind's sprite record width, or the object's
 * own tile x when the record gives no width. */
u32 GetUnitSpriteWidth(void *unit);

/* Height of a unit sprite: its unit kind's sprite record height, or the object's
 * own tile y when the record gives no height. */
u32 GetUnitSpriteHeight(void *unit);

/* Graphics/frame data pointer of a unit sprite's unit-kind record (UnitSpriteDef
 * +0x04), picked from the low seven bits of the object's kind byte. */
s32 GetUnitSpriteGfx(void *unit);

/* Flags word (UnitSpriteDef +0x08) of the sprite record for a unit sprite's
 * unit kind, picked from the low seven bits of the object's kind byte (+0x58).
 * Its bit 4 makes the sprite read the other screen's key state. */
s32 GetUnitSpriteFlags(void *unit);

#pragma opt_common_subs off
/* Keeps a unit sprite's displayed frame in step with its base frame: while the
 * sprite's cell is the one the touch last hit (or the list's current cell), it
 * shows the pressed frame, base + 1; otherwise it falls back to the base frame
 * once the press timer has run out.  Ticks the timer down. */
void UpdateUnitSpriteFrame(void *sprite);
/* Shared quad template for a scene's 3D sprite: four 64x32 256-color quads
 * laid out in a 256x32 strip (tiles 0, 32, 64 and 96). */
SpriteQuadTemplate *GetSceneSpriteQuadTemplate(void);

/* Per-frame update of the unit sprite on a list task: validates the sprite
 * state, advances the idle frame on its timer and plays the press animation when
 * the sprite's button is held. */
void UpdateUnitSpriteAnimation(void *task);

/* Give a unit sprite a fresh button task: replace the task it already has with a
 * new one that watches the given key mask, so the sprite plays its press
 * animation while those keys are held. */
void CreateUnitSpriteButtonTask(void *sprite, u16 buttons);

/* Key mask that presses a unit sprite, from its button task; 0 when it has none. */
u16 GetSpriteButtonMask(void *sprite);

/* Delete the button task attached to a unit sprite. */
void DeleteUnitSpriteButtonTask(void *sprite);

/* Unit sprite vtable method: advance this sprite's fade and slide animations,
 * then draw it (forwards to UpdateAndDraw3DSpriteActor). */
M2C_UNK UpdateAndDrawUnitSprite(void *sprite, s32 fadeArg);

/* Create a unit sprite on `layer`: allocate it from the unit sprite class, run the
 * 3D sprite actor init, install the unit sprite's vtable and clear its cell list.
 * Returns NULL when the sprite pool is full. */
void *CreateUnitSprite(s32 layer);

/* Delete every unit sprite: remove the sprite engine's objects of the unit
 * sprite class.  The original reaches the deleter through a register. */
void DeleteUnitSprites(void);

/* Whether this unit sprite shows its pressed frame: its touch-hit cell is cell 1,
 * in which case the shared pressed flag is raised. */
void MarkUnitSpritePressed(void *unitSprite);

/* Whether any unit sprite is currently pressed: clear the shared pressed flag,
 * run the per-sprite check over every unit sprite, and return the flag. */
u32 IsAnyUnitSpritePressed(void);

/* Hold the unit sprites' animation: one more holder of the shared hold counter,
 * which their per-frame update waits on. */
void AcquireUnitSpriteHold(void);

/* Release one holder of the unit sprites' shared animation hold counter. */
void ReleaseUnitSpriteHold(void);

/* Whether the unit sprites are held: the shared hold counter is nonzero, which
 * pauses their per-frame animation updates. */
u8 IsUnitSpriteHeld(void);

/* Step the three tweens an animated menu object runs: while the first tween's
 * value still matches its cached copy, put the third tween on the ease-out curve,
 * then advance all three. */
void StepSpriteTweenGroup(void *object);

#pragma opt_propagation off
/* Last item index the list window can show from its current cursor: one page of
 * rows past the cursor, capped by the list's highest scroll position. */
s16 GetScrollLimit(void *list);
#pragma opt_propagation reset
/* Move the scrolling list's cursor to `item` and start its window slide: record
 * the item, turn its row index into a pixel offset (row height x row), park the
 * window's x offset at 0 and aim its y slide at the negated offset, then restart
 * the vertical scroll tween from there.  With `snap` set the tween's start and
 * end are both the target offset. */
void ScrollListTo(void *list,s16 item,s32 snap);

#pragma opt_common_subs off
void func_020ab3b0(void *p,s32 value,s32 flag);
#pragma opt_common_subs reset
