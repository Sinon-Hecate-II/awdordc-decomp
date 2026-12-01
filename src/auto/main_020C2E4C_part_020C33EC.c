/* Split from main_020C2E4C.c; original range 0x020C33EC–0x020C3D34. */
#include "common.h"

#pragma push
#pragma opt_propagation off
/* Allocate and initialise a battle sprite effect object, leaving it inactive
 * (flag byte +0x36 stays 0) until the caller starts it: store its parameters,
 * build its heap sub-object, its two sprite blocks and its scratch buffer, and
 * derive the effect's size from the two value arguments. */
void CreateBattleEffectPending(s32 player, s32 terrainKind, s32 tileArmy, s32 unitArmy, u8 value0, u8 value1);
#pragma pop
/* Nonzero while a battle sprite effect object exists (one object of the battle
 * effect pool's sprite class). */
u8 IsBattleEffectObjectActive(void);

#pragma push
#pragma opt_propagation off
/* Allocate and initialise a battle sprite effect object: store its parameters,
 * build its heap sub-object, its two sprite blocks and its scratch buffer, and
 * derive the effect's size from the two value arguments. */
void CreateBattleEffect(s32 player, s32 terrainKind, s32 tileArmy, s32 unitArmy, u8 value0, u8 value1);
#pragma pop
/* Play the property-capture jingle for `player` when a capture completes: a
 * (player, terrain) callback that only forwards the player to
 * PlayCaptureSoundForPlayer. */
void PlayCaptureSoundForPlayerThunk(s32 player, s32 terrain);

/* Play the property-capture sound effect for a player: the human player gets a
 * different sound effect than the CPU. */
void PlayCaptureSoundForPlayer(s32 player);

/* Destroy an occupation cut-in effect: reset its vtable, free the CO data, the
 * panel sprite (through its own destructor), the two sprite effects and the
 * palette, then free the effect itself. */
void *DeleteOccupationEffect(void *arg0);

/* Deleting destructor of the bare heap object (gHeapObjectVTable slot 1): free
 * the object and return it.  The vtable's slot 0 holds the non-deleting twin,
 * which does nothing. */
s32 HeapObject_Delete(s32 object);

/* Release an occupation cut-in effect's sub-objects (CO data, panel sprite,
 * two sprite effects and palette) and reset its vtable, without freeing the
 * effect object itself.  Returns the effect. */
void *DestroyOccupationEffect(void *arg0);

/* Non-deleting destructor: owns nothing, so it is intentionally empty. */
void HeapObject_Destroy(void);

#pragma opt_instruction_scheduling off
/* Update the break cut-in sprite/tilemap display using gBreakCutIn and the current display engine; the linked assembly is still the authoritative implementation.
 * Unlinked C draft: canonical global addresses confirmed by original relocations;
 * exact instruction generation is still under review. */
void func_020c33ec(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK AddSprite(u16, u8, u16, M2C_UNK *, s32);
    s32 _fadd(s32, s32);
    s16 _ffix(s32);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK FillFaceTileMap(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32, s32);
    extern M2C_UNK gSpriteDesc64x8;
    extern void *gBreakCutIn;
    extern void *g3DSpriteEngineSub;
    extern void *gCur3DSpriteEngine;
    u16 *volatile sp7C;
    u16 *volatile sp78;
    u16 *volatile sp74;
    u16 *volatile sp70;
    u16 *volatile sp6C;
    u16 *volatile sp68;
    u16 *volatile sp64;
    u16 *volatile sp60;
    u16 *volatile sp5C;
    u16 *volatile sp58;
    u16 *volatile sp54;
    u16 *volatile sp50;
    u16 *volatile sp4C;
    u16 *volatile sp48;
    u16 *volatile sp44;
    u16 *volatile sp40;
    u16 *volatile sp3C;
    u16 *volatile sp38;
    u16 *volatile sp34;
    u16 *volatile sp30;
    u16 *volatile sp2C;
    u16 *volatile sp28;
    u16 *volatile sp24;
    u16 *volatile sp20;
    u16 *volatile sp1C;
    u16 *volatile sp18;
    s32 sp14;
    void *sp10;
    s32 spC;
    s16 temp_r0_11;
    s16 temp_r0_12;
    s16 temp_r0_13;
    s16 temp_r4_12;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_15;
    s32 temp_r0_16;
    s32 temp_r0_2;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r4_7;
    s32 var_r0;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r9;
    s32 var_r9_2;
    u16 *temp_r0_14;
    u16 *temp_r0_3;
    u16 *temp_r0_4;
    u16 *temp_r0_5;
    u16 *temp_r0_6;
    u16 *temp_r0_7;
    u16 *temp_r1;
    u16 *temp_r1_2;
    u16 *temp_r1_3;
    u16 *temp_r1_4;
    u16 *temp_r2;
    u16 *temp_r3;
    u16 *temp_r3_2;
    u16 *temp_r3_3;
    u16 *temp_r3_4;
    u16 *temp_r4_10;
    u16 *temp_r4_11;
    u16 *temp_r4_2;
    u16 *temp_r4_3;
    u16 *temp_r4_4;
    u16 *temp_r4_5;
    u16 *temp_r4_9;
    u16 *temp_r6;
    u16 *temp_r6_2;
    u16 *temp_r6_3;
    u16 *temp_r6_4;
    void *temp_r4;
    void *temp_r4_6;
    void *temp_r4_8;

    sp10 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    temp_r0 = M2C_FIELD(gBreakCutIn, s32 *, 0);
    if (temp_r0 < 0x37) {
        if (temp_r0 == 0) {
            Clear3DSpriteLayer(3);
            FillFaceTileMap(8, 0xC, 0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C), 1, 0, 0);
            M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 8);
            temp_r6 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp7C = temp_r6;
            *sp7C = *sp7C | 0x10;
            temp_r6_2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp78 = temp_r6_2;
            *sp78 = *sp78 | 0x20;
            temp_r6_3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp74 = temp_r6_3;
            *sp74 = *sp74 & ~0x40;
            temp_r6_4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp70 = temp_r6_4;
            *sp70 = *sp70 | 0x80;
            temp_r1 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp6C = temp_r1;
            *sp6C = *sp6C | 0x100;
            M2C_FIELD(gBreakCutIn, s32 *, 0x10) = 0xC3200000;
            M2C_FIELD(gBreakCutIn, s16 *, 0x1C) = -0x104;
            M2C_FIELD(gBreakCutIn, s16 *, 0x20) = 0x104;
            M2C_FIELD(gBreakCutIn, s16 *, 0x24) = 0x10;
        }
        temp_r4 = gBreakCutIn;

        if ((s32) M2C_FIELD(temp_r4, s32 *, 0) < 0x19) {
            var_r0 = _fadd(M2C_FIELD(temp_r4, s32 *, 0x10), 0x40C00000);
        } else {
            var_r0 = _fadd(M2C_FIELD(temp_r4, s32 *, 0x10), 0x3E99999A);
        }
        M2C_FIELD(temp_r4, s32 *, 0x10) = var_r0;
        temp_r4_2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp68 = (u16 *)((u8 *)temp_r4_2 + 0x10);
        *sp68 = (s16) ((*sp68 & ~1) | 1);
        temp_r4_3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp64 = (u16 *)((u8 *)temp_r4_3 + 0x10);
        *sp64 = (s16) (*sp64 | 2);
        temp_r4_4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp60 = (u16 *)((u8 *)temp_r4_4 + 0x10);
        *sp60 = (s16) (*sp60 | 4);
        temp_r4_5 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp5C = (u16 *)((u8 *)temp_r4_5 + 0x10);
        *sp5C = (s16) (*sp5C | 8);
        temp_r1_2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp58 = (u16 *)((u8 *)temp_r1_2 + 0x10);
        *sp58 = (s16) (*sp58 | 0x10);
        M2C_FIELD(gBreakCutIn, s16 *, 0x16) = 0;
        M2C_FIELD(gBreakCutIn, s16 *, 0x1A) = 0xC0;
    } else if (temp_r0 < 0x41) {
        if (temp_r0 == 0x37) {
            Clear3DSpriteLayer(3);
            FillFaceTileMap(0xB, 0, 8, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x2C), 0x1E1, 1, 0);
            M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 8);
            temp_r3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp54 = temp_r3;
            *sp54 = *sp54 | 0x10;
            temp_r3_2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp50 = temp_r3_2;
            *sp50 = *sp50 | 0x20;
            temp_r3_3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp4C = temp_r3_3;
            *sp4C = *sp4C | 0x40;
            temp_r3_4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp48 = temp_r3_4;
            *sp48 = *sp48 | 0x80;
            temp_r1_3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
            sp44 = temp_r1_3;
            *sp44 = *sp44 | 0x100;
            M2C_FIELD(gBreakCutIn, s32 *, 0x10) = 0xC3160000;
        }
        M2C_FIELD(gBreakCutIn, s16 *, 0x24) = (s16) (M2C_FIELD(gBreakCutIn, s16 *, 0x24) - 1);
        if ((s32) M2C_FIELD(gBreakCutIn, s16 *, 0x24) < 8) {
            M2C_FIELD(gBreakCutIn, s16 *, 0x24) = 8;
        }
        temp_r4_6 = gBreakCutIn;
        M2C_FIELD(temp_r4_6, s32 *, 0x10) = _fadd(M2C_FIELD(temp_r4_6, s32 *, 0x10), 0x41000000);
        temp_r0_3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp40 = (u16 *)((u8 *)temp_r0_3 + 0x10);
        *sp40 = (s16) ((*sp40 & ~1) | 1);
        temp_r0_4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp3C = (u16 *)((u8 *)temp_r0_4 + 0x10);
        *sp3C = (s16) (*sp3C | 2);
        temp_r0_5 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp38 = (u16 *)((u8 *)temp_r0_5 + 0x10);
        *sp38 = (s16) (*sp38 & ~4);
        temp_r0_6 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp34 = (u16 *)((u8 *)temp_r0_6 + 0x10);
        *sp34 = (s16) (*sp34 & ~8);
        temp_r0_7 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp30 = (u16 *)((u8 *)temp_r0_7 + 0x10);
        *sp30 = (s16) (*sp30 | 0x10);
        temp_r0_8 = M2C_FIELD(gBreakCutIn, s32 *, 0) - 0x37;
        temp_r4_7 = (temp_r0_8 << 5) / 10;
        M2C_FIELD(gBreakCutIn, s16 *, 0x16) = (s16) (0x60 - temp_r4_7);
        M2C_FIELD(gBreakCutIn, s16 *, 0x1A) = (s16) (temp_r4_7 + 0x60);
    } else {
        if (temp_r0 == 0x4E) {
            PlaySoundEffect(0x116);
        }
        if (M2C_FIELD(gBreakCutIn, s32 *, 0) == 0x5E) {
            PlaySoundEffect(0x117);
        }
        temp_r0_9 = M2C_FIELD(gBreakCutIn, s32 *, 0);
        if ((temp_r0_9 >= 0x4E) && (temp_r0_9 < 0x58)) {
            M2C_FIELD(gBreakCutIn, s16 *, 0x1C) = (s16) (M2C_FIELD(gBreakCutIn, s16 *, 0x1C) + 0x1A);
        }
        temp_r0_10 = M2C_FIELD(gBreakCutIn, s32 *, 0);
        if ((temp_r0_10 >= 0x55) && (temp_r0_10 < 0x5F)) {
            M2C_FIELD(gBreakCutIn, s16 *, 0x20) = (s16) (M2C_FIELD(gBreakCutIn, s16 *, 0x20) - 0x1A);
        }
        temp_r4_8 = gBreakCutIn;
        M2C_FIELD(temp_r4_8, s32 *, 0x10) = _fadd(M2C_FIELD(temp_r4_8, s32 *, 0x10), 0x3E19999A);
        temp_r2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp2C = (u16 *)((u8 *)temp_r2 + 0x10);
        *sp2C = (*sp2C & ~1) | 1;
        temp_r4_9 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp28 = (u16 *)((u8 *)temp_r4_9 + 0x10);
        *sp28 = (s16) (*sp28 | 2);
        temp_r4_10 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp24 = (u16 *)((u8 *)temp_r4_10 + 0x10);
        *sp24 = (s16) (*sp24 & ~4);
        temp_r4_11 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp20 = (u16 *)((u8 *)temp_r4_11 + 0x10);
        *sp20 = (s16) (*sp20 & ~8);
        temp_r1_4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
        sp1C = (u16 *)((u8 *)temp_r1_4 + 0x10);
        *sp1C = (s16) (*sp1C | 0x10);
        M2C_FIELD(gBreakCutIn, s16 *, 0x16) = 0x40;
        M2C_FIELD(gBreakCutIn, s16 *, 0x1A) = 0x80;
    }
    M2C_FIELD(gBreakCutIn, s16 *, 0xA) = (s16) (M2C_FIELD(gBreakCutIn, s16 *, 0xA) - 0xC);
    temp_r0_11 = M2C_FIELD(gBreakCutIn, s16 *, 0xA);
    if ((s32) temp_r0_11 < 0) {
        M2C_FIELD(gBreakCutIn, s16 *, 0xA) = (s16) (temp_r0_11 + 0x100);
    }
    M2C_FIELD(gBreakCutIn, s16 *, 0xC) = (s16) (M2C_FIELD(gBreakCutIn, s16 *, 0xC) - 7);
    temp_r0_12 = M2C_FIELD(gBreakCutIn, s16 *, 0xC);
    if ((s32) temp_r0_12 < 0) {
        M2C_FIELD(gBreakCutIn, s16 *, 0xC) = (s16) (temp_r0_12 + 0x100);
    }
    M2C_FIELD(gBreakCutIn, s16 *, 0x14) = 0;
    M2C_FIELD(gBreakCutIn, s16 *, 0x18) = 0xFF;
    { s16 a,b,c,d; void *p=gBreakCutIn;
d=M2C_FIELD(p,s16 *,0x1A); c=M2C_FIELD(p,s16 *,0x18); b=M2C_FIELD(p,s16 *,0x16); a=M2C_FIELD(p,s16 *,0x14);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x48) = a;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x4A) = b;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x49) = c;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s8 *, 0x4B) = d;
    }
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x38) = (s16) M2C_FIELD(gBreakCutIn, s16 *, 0xA);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x40) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3A) = (s16) M2C_FIELD(gBreakCutIn, s16 *, 0xC);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x42) = 0;
    temp_r0_13 = _ffix(M2C_FIELD(gBreakCutIn, s32 *, 0x10));
    sp14 = 0;
    var_r7 = sp14;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x3E) = temp_r0_13;
    var_r8 = var_r7;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), s16 *, 0x46) = (s16) var_r7;
    temp_r0_14 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    temp_r4_12 = M2C_FIELD(gBreakCutIn, s16 *, 0x24);
    sp18 = (u16 *)((u8 *)temp_r0_14 + 0x12);
    *sp18 = (s16) ((*sp18 & ~0xC0) | 0x40);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), u8 *, 0x51) = (u8) temp_r4_12;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, u16 **, 0), u8 *, 0x52) = (u8) temp_r4_12;
    do {
        var_r6 = 0;
        var_r9 = 0x40;
        var_r10 = 0;
loop_30:
        AddSprite((u16) ((M2C_FIELD(gBreakCutIn, s16 *, 0x1C) + var_r8) & 0x1FF), (u8) (M2C_FIELD(gBreakCutIn, s16 *, 0x1E) + var_r10), (u16) ((0x3FF & ((s32) (var_r9 + var_r7) >> ((u32) (*M2C_FIELD(gCur3DSpriteEngine, u16 **, 0) << 0x11) >> 0x1E))) | 0x6000), &gSpriteDesc64x8, 0);
        var_r6 += 1;
        var_r9 += 0x20;
        var_r10 += 8;
        if (var_r6 < 4) {
            goto loop_30;
        }
        var_r7 += 8;
        temp_r0_15 = sp14 + 1;
        sp14 = temp_r0_15;
        var_r8 += 0x40;
    } while (temp_r0_15 < 4);
    var_r6_2 = 0;
    spC = 0;
    var_r7_2 = 0;
    do {
        var_r10_2 = 0;
        var_r8_2 = 0xC0;
        var_r9_2 = 0;
loop_34:
        AddSprite((u16) ((M2C_FIELD(gBreakCutIn, s16 *, 0x20) + var_r7_2) & 0x1FF), (u8) (M2C_FIELD(gBreakCutIn, s16 *, 0x22) + var_r9_2), (u16) ((0x3FF & ((s32) (var_r8_2 + var_r6_2) >> ((u32) (*M2C_FIELD(gCur3DSpriteEngine, u16 **, 0) << 0x11) >> 0x1E))) | 0x6000), &gSpriteDesc64x8, 0);
        var_r10_2 += 1;
        var_r8_2 += 0x20;
        var_r9_2 += 8;
        if (var_r10_2 < 6) {
            goto loop_34;
        }
        var_r6_2 += 8;
        temp_r0_16 = spC + 1;
        spC = temp_r0_16;
        var_r7_2 += 0x40;
    } while (temp_r0_16 < 4);
    gCur3DSpriteEngine = sp10;
}
#pragma opt_instruction_scheduling reset
