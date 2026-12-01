/* Split from main_020C2E4C.c; original range 0x020C2E4C–0x020C33EC. */
#include "common.h"

#pragma push
#pragma opt_propagation off
/* Allocate and initialise a battle sprite effect object, leaving it inactive
 * (flag byte +0x36 stays 0) until the caller starts it: store its parameters,
 * build its heap sub-object, its two sprite blocks and its scratch buffer, and
 * derive the effect's size from the two value arguments. */
void CreateBattleEffectPending(s32 player, s32 terrainKind, s32 tileArmy, s32 unitArmy, u8 value0, u8 value1) {
    void *CreateSpriteFromClass(M2C_UNK *, s32);
    void *MemAlloc(u32);
    void *HeapAllocBlock(u32);
    extern M2C_UNK gBattleEffectPool;
    extern M2C_UNK gOccupationEffectVTable;
    extern M2C_UNK gHeapObjectVTable;
    typedef struct { u8 active:1; u8 mode:4; u8 type:3; } EffectFlags;
    void *effect;
    void *block;
    s32 extent;

    effect = CreateSpriteFromClass(&gBattleEffectPool, 7);
    if (effect != 0) {
        M2C_FIELD(effect, void **, 0) = &gOccupationEffectVTable;
        M2C_FIELD(effect, u8 *, 0x34) = 0;
        M2C_FIELD(effect, u8 *, 0x35) = 0;
        M2C_FIELD(effect, u8 *, 0x36) = 0;
        M2C_FIELD(effect, u8 *, 0x39) = value0;
        M2C_FIELD(effect, u32 *, 0x3c) = 0;
        M2C_FIELD(effect, u32 *, 0x40) = 0;
        M2C_FIELD(effect, u32 *, 0x44) = 0;
        M2C_FIELD(effect, u32 *, 0x48) = 0;
        M2C_FIELD(effect, u32 *, 0x4c) = 0;
        M2C_FIELD(effect, EffectFlags *, 0x50).active = 0;
        M2C_FIELD(effect, u8 *, 0x50) = (u8)(M2C_FIELD(effect, u8 *, 0x50) & ~2);
        M2C_FIELD(effect, u8 *, 0x50) = (u8)(M2C_FIELD(effect, u8 *, 0x50) & ~0xfc);
        block = MemAlloc(6);
        if (block != 0) {
            M2C_FIELD(block, u8 *, 0) = (u8)player;
            M2C_FIELD(block, u8 *, 1) = (u8)terrainKind;
            M2C_FIELD(block, u8 *, 2) = (u8)tileArmy;
            M2C_FIELD(block, u8 *, 3) = (u8)unitArmy;
            M2C_FIELD(block, u8 *, 4) = value0;
            M2C_FIELD(block, u8 *, 5) = value1;
        }
        M2C_FIELD(effect, void **, 0x40) = block;
        block = MemAlloc(0x2C);
        if (block != 0) {
            M2C_FIELD(block, M2C_UNK **, 0) = &gHeapObjectVTable;
            M2C_FIELD(block, u8 *, 4) = 0;
            M2C_FIELD(block, u16 *, 0x12) = 0;
            M2C_FIELD(block, u8 *, 0x14) = 8;
            M2C_FIELD(block, u8 *, 0x15) = 8;
            M2C_FIELD(block, u8 *, 0x16) = 1;
            M2C_FIELD(block, u8 *, 0x17) = 8;
            M2C_FIELD(block, u8 *, 0x18) = 8;
            M2C_FIELD(block, EffectFlags *, 0x20).active = 0;
            M2C_FIELD(block, EffectFlags *, 0x20).mode = 0;
            M2C_FIELD(block, EffectFlags *, 0x20).type = 2;
            M2C_FIELD(block, u8 *, 0x21) = 0;
            M2C_FIELD(block, u32 *, 0x24) = 0;
            M2C_FIELD(block, u8 *, 0x28) = (u8)(M2C_FIELD(block, u8 *, 0x28) & ~0xE0);
            M2C_FIELD(block, u8 *, 0x29) = 0;
        }
        M2C_FIELD(effect, void **, 0x3c) = block;
        extent = (s32)(unsigned char)value1 - (s32)(unsigned char)value0;
        if (extent < 3) {
            M2C_FIELD(effect, u8 *, 0x37) = 6;
        } else {
            extent = extent - 3;
            extent = extent + extent * 2;
            extent = extent + 6;
            M2C_FIELD(effect, u8 *, 0x37) = (u8)extent;
        }
        M2C_FIELD(effect, u8 *, 0x38) = (u8)(M2C_FIELD(effect, u8 *, 0x37) + 0x2D);
        block = MemAlloc(0x12);
        if (block != 0) {
            M2C_FIELD(block, u8 *, 0) = 4;
            M2C_FIELD(block, u8 *, 1) = 0;
            M2C_FIELD(block, u16 *, 2) = 0;
            M2C_FIELD(block, u16 *, 4) = 0;
            M2C_FIELD(block, s16 *, 6) = 1;
            M2C_FIELD(block, s16 *, 8) = 0;
            M2C_FIELD(block, s16 *, 0xA) = 1;
            M2C_FIELD(block, s16 *, 0xC) = 1;
            M2C_FIELD(block, s16 *, 0xE) = 0;
            M2C_FIELD(block, s16 *, 0x10) = 0;
            M2C_FIELD(block, u16 *, 2) = M2C_FIELD(block, u16 *, 4);
        }
        M2C_FIELD(effect, void **, 0x44) = block;
        block = MemAlloc(0x12);
        if (block != 0) {
            M2C_FIELD(block, u8 *, 0) = 4;
            M2C_FIELD(block, u8 *, 1) = 0;
            M2C_FIELD(block, u16 *, 2) = 0;
            M2C_FIELD(block, u16 *, 4) = 0;
            M2C_FIELD(block, s16 *, 6) = 1;
            M2C_FIELD(block, s16 *, 8) = 0;
            M2C_FIELD(block, s16 *, 0xA) = 1;
            M2C_FIELD(block, s16 *, 0xC) = 1;
            M2C_FIELD(block, s16 *, 0xE) = 0;
            M2C_FIELD(block, s16 *, 0x10) = 0;
            M2C_FIELD(block, u16 *, 2) = M2C_FIELD(block, u16 *, 4);
        }
        M2C_FIELD(effect, void **, 0x48) = block;
        block = HeapAllocBlock(0x100);
        M2C_FIELD(effect, void **, 0x4c) = block;
    }
    M2C_FIELD(effect, u8 *, 0x36) = 0;
}
#pragma pop
/* Nonzero while a battle sprite effect object exists (one object of the battle
 * effect pool's sprite class). */
u8 IsBattleEffectObjectActive(void) {
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gBattleEffectPool;
    u8 active;

    if (FindObjectByClass(&gBattleEffectPool) != 0) {
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

#pragma push
#pragma opt_propagation off
/* Allocate and initialise a battle sprite effect object: store its parameters,
 * build its heap sub-object, its two sprite blocks and its scratch buffer, and
 * derive the effect's size from the two value arguments. */
void CreateBattleEffect(s32 player, s32 terrainKind, s32 tileArmy, s32 unitArmy, u8 value0, u8 value1) {
    void *CreateSpriteFromClass(M2C_UNK *, s32);
    void *MemAlloc(u32);
    void *HeapAllocBlock(u32);
    extern M2C_UNK gBattleEffectPool;
    extern M2C_UNK gOccupationEffectVTable;
    extern M2C_UNK gHeapObjectVTable;
    typedef struct { u8 active:1; u8 mode:4; u8 type:3; } EffectFlags;
    void *effect;
    void *block;
    s32 extent;

    effect = CreateSpriteFromClass(&gBattleEffectPool, 7);
    if (effect != 0) {
        M2C_FIELD(effect, void **, 0) = &gOccupationEffectVTable;
        M2C_FIELD(effect, u8 *, 0x34) = 0;
        M2C_FIELD(effect, u8 *, 0x35) = 0;
        M2C_FIELD(effect, u8 *, 0x36) = 0;
        M2C_FIELD(effect, u8 *, 0x39) = value0;
        M2C_FIELD(effect, u32 *, 0x3c) = 0;
        M2C_FIELD(effect, u32 *, 0x40) = 0;
        M2C_FIELD(effect, u32 *, 0x44) = 0;
        M2C_FIELD(effect, u32 *, 0x48) = 0;
        M2C_FIELD(effect, u32 *, 0x4c) = 0;
        M2C_FIELD(effect, EffectFlags *, 0x50).active = 0;
        M2C_FIELD(effect, u8 *, 0x50) = (u8)(M2C_FIELD(effect, u8 *, 0x50) & ~2);
        M2C_FIELD(effect, u8 *, 0x50) = (u8)(M2C_FIELD(effect, u8 *, 0x50) & ~0xfc);
        block = MemAlloc(6);
        if (block != 0) {
            M2C_FIELD(block, u8 *, 0) = (u8)player;
            M2C_FIELD(block, u8 *, 1) = (u8)terrainKind;
            M2C_FIELD(block, u8 *, 2) = (u8)tileArmy;
            M2C_FIELD(block, u8 *, 3) = (u8)unitArmy;
            M2C_FIELD(block, u8 *, 4) = value0;
            M2C_FIELD(block, u8 *, 5) = value1;
        }
        M2C_FIELD(effect, void **, 0x40) = block;
        block = MemAlloc(0x2C);
        if (block != 0) {
            M2C_FIELD(block, M2C_UNK **, 0) = &gHeapObjectVTable;
            M2C_FIELD(block, u8 *, 4) = 0;
            M2C_FIELD(block, u16 *, 0x12) = 0;
            M2C_FIELD(block, u8 *, 0x14) = 8;
            M2C_FIELD(block, u8 *, 0x15) = 8;
            M2C_FIELD(block, u8 *, 0x16) = 1;
            M2C_FIELD(block, u8 *, 0x17) = 8;
            M2C_FIELD(block, u8 *, 0x18) = 8;
            M2C_FIELD(block, EffectFlags *, 0x20).active = 0;
            M2C_FIELD(block, EffectFlags *, 0x20).mode = 0;
            M2C_FIELD(block, EffectFlags *, 0x20).type = 2;
            M2C_FIELD(block, u8 *, 0x21) = 0;
            M2C_FIELD(block, u32 *, 0x24) = 0;
            M2C_FIELD(block, u8 *, 0x28) = (u8)(M2C_FIELD(block, u8 *, 0x28) & ~0xE0);
            M2C_FIELD(block, u8 *, 0x29) = 0;
        }
        M2C_FIELD(effect, void **, 0x3c) = block;
        extent = (s32)(unsigned char)value1 - (s32)(unsigned char)value0;
        if (extent < 3) {
            M2C_FIELD(effect, u8 *, 0x37) = 6;
        } else {
            extent = extent - 3;
            extent = extent + extent * 2;
            extent = extent + 6;
            M2C_FIELD(effect, u8 *, 0x37) = (u8)extent;
        }
        M2C_FIELD(effect, u8 *, 0x38) = (u8)(M2C_FIELD(effect, u8 *, 0x37) + 0x2D);
        block = MemAlloc(0x12);
        if (block != 0) {
            M2C_FIELD(block, u8 *, 0) = 4;
            M2C_FIELD(block, u8 *, 1) = 0;
            M2C_FIELD(block, u16 *, 2) = 0;
            M2C_FIELD(block, u16 *, 4) = 0;
            M2C_FIELD(block, s16 *, 6) = 1;
            M2C_FIELD(block, s16 *, 8) = 0;
            M2C_FIELD(block, s16 *, 0xA) = 1;
            M2C_FIELD(block, s16 *, 0xC) = 1;
            M2C_FIELD(block, s16 *, 0xE) = 0;
            M2C_FIELD(block, s16 *, 0x10) = 0;
            M2C_FIELD(block, u16 *, 2) = M2C_FIELD(block, u16 *, 4);
        }
        M2C_FIELD(effect, void **, 0x44) = block;
        block = MemAlloc(0x12);
        if (block != 0) {
            M2C_FIELD(block, u8 *, 0) = 4;
            M2C_FIELD(block, u8 *, 1) = 0;
            M2C_FIELD(block, u16 *, 2) = 0;
            M2C_FIELD(block, u16 *, 4) = 0;
            M2C_FIELD(block, s16 *, 6) = 1;
            M2C_FIELD(block, s16 *, 8) = 0;
            M2C_FIELD(block, s16 *, 0xA) = 1;
            M2C_FIELD(block, s16 *, 0xC) = 1;
            M2C_FIELD(block, s16 *, 0xE) = 0;
            M2C_FIELD(block, s16 *, 0x10) = 0;
            M2C_FIELD(block, u16 *, 2) = M2C_FIELD(block, u16 *, 4);
        }
        M2C_FIELD(effect, void **, 0x48) = block;
        block = HeapAllocBlock(0x100);
        M2C_FIELD(effect, void **, 0x4c) = block;
    }
    M2C_FIELD(effect, u8 *, 0x36) = 1;
}
#pragma pop
/* Play the property-capture jingle for `player` when a capture completes: a
 * (player, terrain) callback that only forwards the player to
 * PlayCaptureSoundForPlayer. */
void PlayCaptureSoundForPlayerThunk(s32 player, s32 terrain) {
    void PlayCaptureSoundForPlayer(s32);
    PlayCaptureSoundForPlayer(player);
}

/* Play the property-capture sound effect for a player: the human player gets a
 * different sound effect than the CPU. */
void PlayCaptureSoundForPlayer(s32 player) {
    s32 IsPlayerHuman(s32);
    M2C_UNK PlaySoundEffect(s32);
    if (IsPlayerHuman(player) != 0) {
        PlaySoundEffect(0xE1);
        return;
    }
    PlaySoundEffect(0xE3);
}

/* Destroy an occupation cut-in effect: reset its vtable, free the CO data, the
 * panel sprite (through its own destructor), the two sprite effects and the
 * palette, then free the effect itself. */
void *DeleteOccupationEffect(void *arg0) {
    M2C_UNK MemFree();
    M2C_UNK HeapFreeBlock();
    extern M2C_UNK gOccupationEffectVTable;
    OccupationEffect *effect = arg0;
    void *p;
    M2C_FIELD(effect, void **, 0) = &gOccupationEffectVTable;
    p = effect->co;
    if (p != NULL) MemFree(p);
    p = effect->sprite;
    if (p != NULL) {
        M2C_FIELD(M2C_FIELD(p, void **, 0), void (**)(void *), 4)(p);
    }
    p = effect->spriteA;
    if (p != NULL) MemFree(p);
    p = effect->spriteB;
    if (p != NULL) MemFree(p);
    p = effect->palette;
    if (p != NULL) HeapFreeBlock(p);
    MemFree(arg0);
    return arg0;
}

/* Deleting destructor of the bare heap object (gHeapObjectVTable slot 1): free
 * the object and return it.  The vtable's slot 0 holds the non-deleting twin,
 * which does nothing. */
s32 HeapObject_Delete(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Release an occupation cut-in effect's sub-objects (CO data, panel sprite,
 * two sprite effects and palette) and reset its vtable, without freeing the
 * effect object itself.  Returns the effect. */
void *DestroyOccupationEffect(void *arg0) {
    M2C_UNK MemFree();
    M2C_UNK HeapFreeBlock();
    extern M2C_UNK gOccupationEffectVTable;
    OccupationEffect *effect = arg0;
    void *p;
    M2C_FIELD(effect, void **, 0) = &gOccupationEffectVTable;
    p = effect->co;
    if (p != NULL) MemFree(p);
    p = effect->sprite;
    if (p != NULL) {
        M2C_FIELD(M2C_FIELD(p, void **, 0), void (**)(void *), 4)(p);
    }
    p = effect->spriteA;
    if (p != NULL) MemFree(p);
    p = effect->spriteB;
    if (p != NULL) MemFree(p);
    p = effect->palette;
    if (p != NULL) HeapFreeBlock(p);

    return arg0;
}

/* Non-deleting destructor: owns nothing, so it is intentionally empty. */
void HeapObject_Destroy(void) {

}

#pragma opt_instruction_scheduling off
void func_020c33ec(void);
#pragma opt_instruction_scheduling reset
