/* Ov001_AnimSpriteTask: independently compiled from the existing reviewed source draft. */
/* 28 functions from 0x02170830 to 0x021717FC (ov001), found by ds-decomp. */
#include "common.h"
#include "md5.h"
extern s32 gWhState[];
extern s32 gWhPacketInfo[];
extern u8 data_ov001_0219283c[];
typedef struct { u32 words[58]; } NetworkClearState;
typedef struct { u32 w[8]; } ClearBlk8;
typedef struct { u32 w[2]; } ClearBlk2;
extern u32 gOv001LinkMatchSetup[];
void func_ov001_0216f78c(void);
s32 func_ov001_0216e34c(s32);
s32 OS_IsThreadAvailable(void);
void TaskCreate(void *,void (*)(void),s32,s32,s32,s32);
void TaskWake(void *);
void func_ov001_021713a8(void);
extern void *gOv001IconRow;
extern const u8 gOv001IconRowCount[];
extern const u8 gOv001IconRowSlot[];
extern const u16 gOv001IconRowX[];
void Ov001_MoveSpriteLayout(void *, s32, s32, void *);

#pragma thumb on
/* Write `bytes` bytes of `words` into `dest` in big-endian order: the MD5
 * digest words (and the message length words) are stored most significant byte
 * first. */
void Ov001_StoreWordsBigEndian(u8 *dest,volatile u32 *words,u32 bytes);
#pragma thumb on
/* Load `bytes` bytes of `data` as little-endian words into `words` (the inverse
 * of Ov001_StoreWordsBigEndian). */
void Ov001_LoadWordsLittleEndian(u32 *words, u8 *data, u32 bytes);

#pragma thumb on
/* Copy `count` bytes from `src` to `dest` (the byte copy the room protocol's
 * packet builder uses). */
void Ov001_CopyBytes(u8 *dest, u8 *src, u32 count);
#pragma thumb off

#pragma thumb on
/* Fill `count` bytes at `dest` with the byte `value` (the room protocol's own
 * byte memset). */
void Ov001_MemSet(s8 *dest, s32 value, u32 count);

/* Compute the MD5 digest of `length` bytes at `data` into the 16-byte `digest`. */
void Ov001_MD5Digest(u8 *digest, s32 data, u32 length);

/* Current time in milliseconds since the console booted: the 64-bit system tick
 * counter scaled by the tick-to-millisecond divisor. */
s32 WhGetTime(void);

#pragma thumb on
s32 Ov001_FormatHexByte(s8 *a, s32 b);
/* Format the six bytes of `bytes` as a colon-separated hex MAC address
 * ("XX:XX:XX:XX:XX:XX") into `out`, NUL terminated; return its length. */
s32 Ov001_FormatMacAddress(s8 *out,s8 *bytes);

void *memset(void *,s32,u32);
#pragma optimize_for_size off
s32 func_ov001_021711e0(s32 a,s32 b,s32 c,s32 (*d)(s32),s32 e,s32 f);
#pragma optimize_for_size reset
void Ov001_AnimSpriteTask(void);
#pragma thumb off
void Ov001_CreateAnimSprite(s8 arg0);
#pragma merge_constants off
/* Free the animated option-icon sprite: stop its task, release its sprite, then free
 * the sprite's control block (the global word just before gOv001IconRow). */
void Ov001_FreeOptionSprites(void);
#pragma merge_constants reset
/* Per-frame task of the animated icon sprite: step the frame tick (wrapping at
 * 40), point the sprite's obj layout at the animation frame the tick selects,
 * then apply the attribute and palette bits of the sprite's kind. */
void Ov001_AnimSpriteTask(void) {
    s32 HardwareDivide(u8, M2C_UNK);
    u8 HardwareDivideRemainder(s32, M2C_UNK);
    M2C_UNK Ov001_LoadSpriteObjLayout(M2C_UNK, s32, s32 *);
    extern M2C_UNK gOv001AnimSpritePalette;
    extern void *gOv001AnimSprite;
    s32 frame;
    u8 palette;
    s32 *entry;
    s32 *obj;
    s32 *obj2;

    M2C_FIELD(gOv001AnimSprite, u8 *, 9) = HardwareDivideRemainder(M2C_FIELD(gOv001AnimSprite, u8 *, 9) + 1, (M2C_UNK)0x28);
    frame = HardwareDivide(M2C_FIELD(gOv001AnimSprite, u8 *, 9), 5);
    Ov001_LoadSpriteObjLayout(0, frame + 0x47, M2C_FIELD(gOv001AnimSprite, s32 **, 4));
    obj = M2C_FIELD(gOv001AnimSprite, s32 **, 4);
    M2C_FIELD(obj, u16 *, 4) = (u16) ((M2C_FIELD(obj, u16 *, 4) & ~0xC00) | 0x400);
    palette = ((u8 *)&gOv001AnimSpritePalette)[M2C_FIELD(gOv001AnimSprite, u8 *, 8)];
    obj2 = M2C_FIELD(gOv001AnimSprite, s32 **, 4);
    M2C_FIELD(obj2, s32 *, 0) &= ~0xC00;
    M2C_FIELD(obj2, u16 *, 4) = (u16) ((M2C_FIELD(obj2, u16 *, 4) & ~0xF000) | (palette << 0xC));
    entry = M2C_FIELD(gOv001AnimSprite, s32 **, 4);
    *entry = (*entry & 0xFE00FF00) | 0xE6008B;
}

/* Build the state for a render effect indexed by id: allocate the 28-byte
   control block, load its sprite list from gOv001IconRowLayout, and set up
   animation timer (120 units). */
void Ov001_CreateIconRow(s32 id);

/* Start the icon row's slide-out: mark the row active and point its intro task
 * at the dismiss step, which slides the row off and frees it. */
void Ov001_StartIconRowSlideOut(void);

#pragma thumb off

#pragma thumb off

/* Return the bar selected in the shared ov001 icon row (-1 none, -2 not ready). */
s8 Ov001_GetIconRowSelection(void);

/* Select bar `bar` of the icon row, but only if no bar has been selected yet. */
void Ov001_LatchIconRowSelection(s8 bar);

/* Select bar `selected` of the shared ov001 icon row (-1 none, -2 not ready),
 * replacing any selection already latched there. */
void Ov001_SetIconRowSelection(s8 selected);

/* Is the shared icon row idle?  True while no row exists yet, or until the row
 * has slid in and become active (it takes no input before then). */
s32 Ov001_IsIconRowIdle(void);

#pragma thumb off
/* Unlock the shared icon row's touch input. */
void Ov001_UnlockIconRow(void);

/* Lock the shared icon row's touch input. */
void Ov001_LockIconRow(void);

/* Places the icon row's sprites at height `y` (the row's y coordinate, passed on
 * as the layout helper's pointer-sized y): the wide backdrop bar at `y` and each
 * bar of the current page at the X its slot table gives, 4 pixels below the
 * backdrop. */
void Ov001_IconRow_Layout(void *y);

