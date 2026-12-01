/* Split from main_0207D130.c; original range 0x0207D95C–0x0207DE50. */
#include "common.h"
#include "battle_map.h"
#include "gx.h"
#include "ds3dsprite.h"
typedef struct { s16 coords[24]; } TerrainCoords48;
typedef struct { s16 coords[12]; } TerrainCoords24;
extern void **gCurrentMap;
extern u8 gTerrainTileset;
extern const s16 gNeighborOffsets8[24];
extern const s16 gTerrainNeighborOffsets[24];
extern const u16 gTerrainEndTileTable[16];
extern const u16 gTerrainVariantTable[256];
extern const u8 gTerrainClassFlags[];

extern const u8 data_020ec6bc[], data_020ecabc[], data_020ecebc[], data_020ed2bc[], data_020ed6bc[], data_020edabc[], data_020ec2bc[];
/* Main OBJ extended-palette direct write: [0] is the VRAM base of the released
 * palette banks and [1] the bank grant the last write used. */
extern u32 gObjExtPlttWriteState[2];
extern const u16 gVramBankBaseTable[8];

extern s16 gSinCosTable[2048];
extern s16 data_02101834[4][4][2];
extern void *gCur3DSpriteEngine;
void GX_MatrixRotateZ(s32, s32);
void func_0207d49c(s32, s32, s32);
void DrawTexturedQuad(s32, s32, s32);
s32 GetGxTextureSizeCode(s32);
s32 GetGxTextureSizeCode2(s32);
void DrawSpriteFrameQuads(const u16 *attr, const s32 *position, u32 texture, u32 palette,
                  s32 scale, s32 angle, s32 centered, s32 texWidth, s32 texHeight,
                  s32 tileScale, s32 tileOffset);

void func_0207d49c(s32 a,s32 b,s32 flags);

/* Draws a textured quad of width x height at the screen origin (half a pixel
 * inset), writing the GX FIFO directly; the flip flags mirror its texture
 * coordinates on the S or T axis. */
void DrawTexturedQuad(s32 width,s32 height,s32 flags);

/* Map a texture's side length in pixels (8..1024) to the size code that the GX
 * TEXIMAGE_PARAM width and height fields store for it; any other length is
 * reported as the 8-pixel code. */
s32 GetGxTextureSizeCode(s32 pixels);

/* Maps a texture's side length in pixels (GX_TEX_SIZE_*) to the code the GX
 * TEXIMAGE_PARAM size field stores (GX_TEX_CODE_*).  Identical to
 * GetGxTextureSizeCode: the game had a copy of this helper in more than one
 * source file. */
s32 GetGxTextureSizeCode2(s32 size);

/* Transform the 3D point `position` by the 4x4 fixed-point matrix `matrix`,
   then perspective-divide the result by its w component into `projected`. */
void ProjectPoint(s32 *position,s32 *matrix,s32 *projected);

/* Set the 3D viewport from `viewport` (x1, y1, x2, y2 in screen pixels),
 * packing the four values into REG_GX_VIEWPORT; a NULL viewport selects the
 * full-screen default. */
void SetGxViewport(GxViewport *viewport) {
    extern GxViewport gDefaultViewport;
    GxViewport *vp;

    vp = viewport;
    if (vp == NULL) {
        vp = &gDefaultViewport;
    }
    REG_GX_VIEWPORT = vp->x1 | (vp->y1 << 8) | (vp->x2 << 16) | (vp->y2 << 24);
}

/* Build the map view's orthographic projection matrix: load the fixed Q12
 * projection into `matrix` and the GX projection stack, then fold in the
 * view's zoom (a Q12 scale on each axis) and its scroll offset (a Q12
 * x/y/z translation). */
void BuildMapViewProjection(s32 *matrix, s32 *zoom, s32 *offset) {
    void MTX_TransApply44(s32 *, s32 *, s32, s32, s32);
    void MatrixScale44(s32 *, s32 *, s32, s32, s32);
    void GX_SetOrthoProjection(s32, s32, s32, s32, s32, s32, s32, s32, s32 *);

    REG_GX_MTX_MODE = 0;
    REG_GX_MTX_IDENTITY = 0;
    GX_SetOrthoProjection(-0x1200, 0x1200, -0x1800, 0x1800, 0, 0x2000, 0x1000, 1, matrix);
    MTX_TransApply44(matrix, matrix, offset[0], offset[1], offset[2]);
    MatrixScale44(matrix, matrix, zoom[0], zoom[1], zoom[2]);
    REG_GX_MTX_STORE = 0;
}

/* Upload `size` bytes from `src` into the main-engine texture region at byte
 * `offset`, between a texture-load begin/end pair. */
void UploadTextureBank(void *src, u32 offset, u32 size) {
    void GX_BeginLoadTex(void);
    void LoadTextureBankBlock(void *, u32, u32);
    void GX_EndLoadTex(void);

    GX_BeginLoadTex();
    LoadTextureBankBlock(src, offset, size);
    GX_EndLoadTex();
}

/* Upload `size` bytes from `src` into the main OBJ extended palette at byte
 * `offset`: unaligned ranges are written halfword by halfword, aligned ones with
 * the palette's word copy. */
void CopyMainOBJExtPalette(s32 src, s32 offset, s32 size) {
    M2C_UNK GX_BeginLoadTexPltt();
    M2C_UNK GX_LoadTexPltt(s32, s32, s32);
    M2C_UNK GX_EndLoadTexPltt();
    M2C_UNK CopyMainOBJExtPaletteHalfword(s32, s32);
    s32 remaining;
    s32 vramOffset;
    s32 source;

    source = src;
    vramOffset = offset;
    remaining = size;
    if ((source & 2) || (vramOffset & 2) || (remaining & 2)) {
        if (remaining == 0) {
            return;
        }
        do {
            CopyMainOBJExtPaletteHalfword(source, vramOffset);
            source += 2;
            vramOffset += 2;
            remaining -= 2;
        } while (remaining != 0);
        return;
    }
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(source, vramOffset, remaining);
    GX_EndLoadTexPltt();
}

/* Copy one halfword from `src` into the main-engine OBJ extended palette at byte
 * `offset`: release the palette's bank grant, get the VRAM base of the banks it
 * gave back, write the halfword and re-grant the bank.  Used for the halfword
 * writes that GX_LoadTexPltt cannot do. */
M2C_UNK CopyMainOBJExtPaletteHalfword(s32 src, s32 offset) {
    s32 GX_ReleaseBankForOBJExtPltt(void);
    void GX_SetBankForOBJExtPltt(s32);
    s32 banks = GX_ReleaseBankForOBJExtPltt();
    u32 base = (u32) gVramBankBaseTable[banks >> 4] << 12;
    gObjExtPlttWriteState[1] = banks;
    gObjExtPlttWriteState[0] = base;
    *(u16 *) (base + (offset & ~1)) = *(u16 *) src;
    GX_SetBankForOBJExtPltt(banks);
}

/* Point the terrain tile lookup at the table for the current map's tileset kind
 * (the unique tilesets of kinds 4..9, the normal one otherwise) and record the
 * kind as the loaded tileset. */
void SetTerrainTileset(u8 tileset) { switch(M2C_FIELD(*gCurrentMap,u8 *,MAP_TILESET)) {
case 4: M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020ec6bc;break;
case 5: M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020ecabc;break;
case 6: M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020ecebc;break;
case 7: M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020ed2bc;break;
case 8: M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020ed6bc;break;
case 9: M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020edabc;break;
default:M2C_FIELD(&gTerrainTileset,const u8 **,4)=data_020ec2bc;break;
} gTerrainTileset=tileset; }

/* The terrain tileset kind loaded for the current map (TERRAIN_TILESET_KIND). */
u8 GetTerrainTileset(void) {
    extern u8 gTerrainTileset;
    return M2C_FIELD(&gTerrainTileset, u8 *, TERRAIN_TILESET_KIND);
}

#pragma push
#pragma opt_strength_reduction off
/* 8-neighbour connected-terrain autotile: collects which of the eight surrounding
 * tiles carry the 0x20000 connection class flag into an 8-bit mask, then checks
 * for a lone cardinal connection whose neighbour carries the 0x80000 end-cap
 * class flag and returns that end-cap tile, else the tile for the whole mask. */
u16 GetTerrainConnectionVariant(s32 x, s32 y) {
    TerrainCoords48 neighbors8;
    TerrainCoords24 neighbors4;
    s32 j;
    u8 endMask, mask = 0;

    neighbors8 = *(const TerrainCoords48 *)gNeighborOffsets8;
    {
        void **maps = gCurrentMap;
        const u16 *tileAttr = ((const u16 **)&gTerrainTileset)[1];
        {
            s32 i;
            s16 *p = neighbors8.coords;
            for (i = 0; i < 8; i++, p += 3) {
                s32 nx = x + p[0];
                s32 ny = y + p[1];
                if (nx >= 0 && ny >= 0 && nx < M2C_FIELD(*maps, u16 *, MAP_WIDTH) && ny < M2C_FIELD(*maps, u16 *, MAP_HEIGHT)) {
                    u16 off = M2C_FIELD((u8 *)*maps + ny * 2, u16 *, MAP_ROW_OFFSETS);
                    u16 tile = M2C_FIELD((u8 *)*maps + (nx + off) * 2, u16 *, MAP_CELL_TILE_ID);
                    if ((((const u32 (*)[2])gTerrainClassFlags)[tileAttr[tile]][0] & 0x20000) == 0) {
                        mask |= 1 << i;
                        mask &= 0xff;
                    }
                }
            }
        }
        if (mask != 0) {
            s32 sub = mask & 0x5a;
            switch (sub) {
            case 2:
                if (!(mask & 0xe0)) goto do_second;
                goto skip_second;
            case 8:
                if (!(mask & 0x94)) goto do_second;
                goto skip_second;
            case 16:
                if (!(mask & 0x29)) goto do_second;
                goto skip_second;
            case 64:
                if (mask & 0x07) goto skip_second;
                break;
            default:
                goto skip_second;
            }
do_second:
            {
                endMask = 0;
                neighbors4 = *(const TerrainCoords24 *)gTerrainNeighborOffsets;
                {
                    s16 *p = neighbors4.coords;
                    for (j = 0; j < 4; j++, p += 3) {
                        s32 nx = x + p[0];
                        s32 ny = y + p[1];
                        if (nx >= 0 && ny >= 0 && nx < M2C_FIELD(*maps, u16 *, MAP_WIDTH) && ny < M2C_FIELD(*maps, u16 *, MAP_HEIGHT)) {
                            u16 off = M2C_FIELD((u8 *)*maps + ny * 2, u16 *, MAP_ROW_OFFSETS);
                            u16 tile = M2C_FIELD((u8 *)*maps + (nx + off) * 2, u16 *, MAP_CELL_TILE_ID);
                            if ((((const u32 (*)[2])gTerrainClassFlags)[tileAttr[tile]][0] & 0x80000) != 0) {
                                endMask |= 1 << j;
                                endMask &= 0xff;
                            }
                        }
                    }
                    {
                        u16 val = gTerrainEndTileTable[endMask];
                        if (val != 0) {
                            return val;
                        }
                    }
                }
            }
        }
skip_second:
        return gTerrainVariantTable[mask];
    }
}
#pragma pop
