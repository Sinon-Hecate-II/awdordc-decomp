/* Independently matched ITCM routine at 0x01ff90e4; other functions are declarations only. */
/* 17 functions from 0x01FF8F90 to 0x01FF9ED0 (itcm), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"
#include "gx.h"
static inline void SetSubWindow9690(volatile u16 *h, volatile u16 *v, s32 left, s32 right, s32 top, s32 bottom) { *h=((left<<8)&0xff00)|top; *v=((right<<8)&0xff00)|bottom; }
static inline void SetSubScroll9690(volatile u32 *reg, s32 x, s32 y) { s32 mask=0x1ff; *reg=(x&mask)|((mask<<16)&(y<<16)); }

#pragma push
#pragma opt_strength_reduction off
s32 func_01ff8f90(s32 arg0, s32 arg1, u16 *arg2);
#pragma pop
/* Appends a SpriteQuadTemplate's attribute words to the current 3D-sprite
 * engine's OAM source list: x + xOffset (mod 0x200) into attr0's tile column,
 * y + yOffset (mod 0x100) into attr1, and tile + the template's tile number
 * (scaled by the bank's tile-size bits) into attr2. Gives up once the engine
 * has 128 sprites. */
void DS3D_AddSpriteQuad(s32 x, s32 y, u32 tile, u16 *template_)
{
    extern u16 **gCur3DSpriteEngine;
    u16 *oam;
    s32 count;
    s32 tileLow, tileHigh, mask = 0x3ff, xmask;
    s32 a, b, c, shift;
    u16 *src;
    void *engine;
    u8 index;

    count = *template_++;
    engine = gCur3DSpriteEngine;
    src = M2C_FIELD(engine, u16 * volatile *, 0x38);
    index = M2C_FIELD(engine, volatile u8 *, 0x4a);
    oam = src + index * 4;
    if (!count) {
        return;
    }
    tileHigh = tile & 0xfc00;
    tileLow = tile & mask;
    xmask = mask - 0x200;
    do {
        if (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x4a) >= 128) {
            return;
        }
        a = template_[0];
        oam[0] = ((a | y) & 0xff00) + ((M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x3e) + (a + y)) & 255);
        b = template_[1];
        oam[1] = ((b | x) & 0xfe00) + ((M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x3c) + (b + x)) & xmask);
        c = template_[2];
        template_ += 3;
        shift = (u32)(*(u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) << 17) >> 30;
        oam[2] = (c & 0xfc00) + ((tileLow + (((c & mask) >> shift) & mask)) & mask) + tileHigh;
        oam += 4;
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x4a)++;
    } while (--count);
}

#pragma push
#pragma opt_strength_reduction off
void Apply3DSpriteBankMain(void);
#pragma push
#pragma opt_strength_reduction off
M2C_UNK Apply3DSpriteBankSub(void);
#pragma pop
/* Apply the main 3D-sprite bank's interrupt enables: bit 0 drives the VBlank
 * interrupt, bit 1 the HBlank interrupt, and bit 2 the display's VCount-match
 * interrupt. */
void Apply3DSpriteBankIrqConfig(void);

/* Push the 3D-sprite banks to the hardware: apply the main bank's interrupt
 * enables, then the main and sub bank registers, then the current engine's
 * blend and display state.  Called after a screen switches banks. */
void Apply3DSpriteBanks(void);

/* Whether a 3D-sprite bank of this mode draws `layer` as one whole cell grid
 * (rather than a split layer): mode 0 on any layer, modes 1 and 3 up to layer 2,
 * modes 2, 4 and 5 up to layer 1. */
u8 Is3DSpriteWholeLayer(u8 bankMode,u32 layer);

/* True when `layer` of the 3D sprite bank in layout `bankMode` is a split layer:
 * in mode 1 layer 3 is split, in mode 2 layers 1 and 2, in mode 4 layer 2.  The
 * other layers, and every layer of the other modes, are whole layers. */
u8 Is3DSpriteSplitLayer(s32 bankMode,s32 layer);

/* Byte size of the tile buffer of sprite layer `layer` in the current engine,
 * looked up from the layer's 2-bit size class (bits 14..15 of its packed
 * SpriteTile word in the bank): the whole cell grid for a layer that is a full
 * panel in this bank mode, one half of it for a split layer, and both halves
 * when the mode gives the layer neither role. */
s32 Get3DSpriteLayerSize(u8 bankMode, s32 layer);

/* Wipe the tile buffer of sprite layer `layer` in the current 3D-sprite engine:
 * the byte count is the layer's size for the bank's tile-size class, the
 * destination its buffer in the engine's layer table. */
void Clear3DSpriteLayer(u8 layer);

/* Wipe the tile buffer of layer `layer` of the main 3D-sprite engine.  The byte
 * count is Get3DSpriteLayerSize for the bank's tile-size class; the destination
 * is the layer's buffer pointer in the main engine's layer table at +0x20. */
void Clear3DSpriteLayerMain(u8 layer);

/* Wipe the tile buffer of layer `layer` of the sub 3D-sprite engine.  The byte
 * count is Get3DSpriteLayerSize for the bank's tile-size class; the destination
 * is the layer's buffer pointer in the sub engine's layer table at +0x20. */
void Clear3DSpriteLayerSub(u8 layer);

#pragma opt_propagation off
/* Wipe layer `layer`'s decompressed texture block in VRAM: fill the current
 * 3D-sprite engine's DS3D_ENGINE_LAYER_VRAM slot of that layer with zero
 * (0x40 bytes). */
void Clear3DSpriteLayerVram(u8 layer);
#pragma opt_propagation reset
/* Clear every 3D-sprite layer of the current engine: wipe layer `layer`'s VRAM
 * region and its tile buffer, then mark it dirty (bit `layer` of the engine's
 * dirty mask at +0x46) so the engine uploads it again. */
void ClearAll3DSpriteLayers(void);

