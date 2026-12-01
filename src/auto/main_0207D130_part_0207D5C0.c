/* Split from main_0207D130.c; original range 0x0207D5C0–0x0207D820. */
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
void DrawTexturedQuad(s32 width,s32 height,s32 flags){
s32 posX=width<<12,posY=height<<12; s32 left=GX_FX_HALF,top=GX_FX_HALF,right=posX+GX_FX_HALF,bottom=posY+GX_FX_HALF;
s16 texU,texV,y1,x1,y2,x2;
if(flags&GX_TEXCOORD_FLIP_S){left=right-GX_FX_ONE;right=-top;}
if(flags&GX_TEXCOORD_FLIP_T){top=bottom-GX_FX_ONE;bottom=-GX_FX_HALF;}
texU=(s16)width;texV=(s16)height;y1=(s16)(top>>8);x1=(s16)(left>>8);
y2=(s16)(bottom>>8);x2=(s16)(right>>8);
REG_GX_BEGIN_VTXS=GX_PRIM_QUADS;
REG_GX_TEX_COORD=(u32)(u16)x1|((u32)(u16)y1<<16);
REG_GX_VTX_16=0;
REG_GX_VTX_16=0;
REG_GX_TEX_COORD=(u32)(u16)x1|((u32)(u16)y2<<16);
REG_GX_VTX_16=(u32)(u16)texV<<16;
REG_GX_VTX_16=0;
REG_GX_TEX_COORD=(u32)(u16)x2|((u32)(u16)y2<<16);
REG_GX_VTX_16=(u32)(u16)texU|((u32)(u16)texV<<16);
REG_GX_VTX_16=0;
REG_GX_TEX_COORD=(u32)(u16)x2|((u32)(u16)y1<<16);
REG_GX_VTX_16=(u16)texU;
REG_GX_VTX_16=0;
REG_GX_END_VTXS=0;
}

/* Map a texture's side length in pixels (8..1024) to the size code that the GX
 * TEXIMAGE_PARAM width and height fields store for it; any other length is
 * reported as the 8-pixel code. */
s32 GetGxTextureSizeCode(s32 pixels) {
    switch (pixels) {
    case GX_TEX_SIZE_8:
        return GX_TEX_CODE_8;
    case GX_TEX_SIZE_16:
        return GX_TEX_CODE_16;
    case GX_TEX_SIZE_32:
        return GX_TEX_CODE_32;
    case GX_TEX_SIZE_64:
        return GX_TEX_CODE_64;
    case GX_TEX_SIZE_128:
        return GX_TEX_CODE_128;
    case GX_TEX_SIZE_256:
        return GX_TEX_CODE_256;
    case GX_TEX_SIZE_512:
        return GX_TEX_CODE_512;
    case GX_TEX_SIZE_1024:
        return GX_TEX_CODE_1024;
    default:
        return GX_TEX_CODE_8;
    }
}

/* Maps a texture's side length in pixels (GX_TEX_SIZE_*) to the code the GX
 * TEXIMAGE_PARAM size field stores (GX_TEX_CODE_*).  Identical to
 * GetGxTextureSizeCode: the game had a copy of this helper in more than one
 * source file. */
s32 GetGxTextureSizeCode2(s32 size) {
    switch (size) {                                 /* irregular */
    case GX_TEX_SIZE_8:
        return GX_TEX_CODE_8;
    case GX_TEX_SIZE_16:
        return GX_TEX_CODE_16;
    case GX_TEX_SIZE_32:
        return GX_TEX_CODE_32;
    case GX_TEX_SIZE_64:
        return GX_TEX_CODE_64;
    case GX_TEX_SIZE_128:
        return GX_TEX_CODE_128;
    case GX_TEX_SIZE_256:
        return GX_TEX_CODE_256;
    case GX_TEX_SIZE_512:
        return GX_TEX_CODE_512;
    case GX_TEX_SIZE_1024:
        return GX_TEX_CODE_1024;
    default:
        return GX_TEX_CODE_8;
    }
}

/* Transform the 3D point `position` by the 4x4 fixed-point matrix `matrix`,
   then perspective-divide the result by its w component into `projected`. */
void ProjectPoint(s32 *position,s32 *matrix,s32 *projected);

/* Set the 3D viewport from `viewport` (x1, y1, x2, y2 in screen pixels),
 * packing the four values into REG_GX_VIEWPORT; a NULL viewport selects the
 * full-screen default. */
void SetGxViewport(GxViewport *viewport);

/* Build the map view's orthographic projection matrix: load the fixed Q12
 * projection into `matrix` and the GX projection stack, then fold in the
 * view's zoom (a Q12 scale on each axis) and its scroll offset (a Q12
 * x/y/z translation). */
void BuildMapViewProjection(s32 *matrix, s32 *zoom, s32 *offset);

/* Upload `size` bytes from `src` into the main-engine texture region at byte
 * `offset`, between a texture-load begin/end pair. */
void UploadTextureBank(void *src, u32 offset, u32 size);

/* Upload `size` bytes from `src` into the main OBJ extended palette at byte
 * `offset`: unaligned ranges are written halfword by halfword, aligned ones with
 * the palette's word copy. */
void CopyMainOBJExtPalette(s32 src, s32 offset, s32 size);

/* Copy one halfword from `src` into the main-engine OBJ extended palette at byte
 * `offset`: release the palette's bank grant, get the VRAM base of the banks it
 * gave back, write the halfword and re-grant the bank.  Used for the halfword
 * writes that GX_LoadTexPltt cannot do. */
M2C_UNK CopyMainOBJExtPaletteHalfword(s32 src, s32 offset);

/* Point the terrain tile lookup at the table for the current map's tileset kind
 * (the unique tilesets of kinds 4..9, the normal one otherwise) and record the
 * kind as the loaded tileset. */
void SetTerrainTileset(u8 tileset);

/* The terrain tileset kind loaded for the current map (TERRAIN_TILESET_KIND). */
u8 GetTerrainTileset(void);

#pragma push
#pragma opt_strength_reduction off
/* 8-neighbour connected-terrain autotile: collects which of the eight surrounding
 * tiles carry the 0x20000 connection class flag into an 8-bit mask, then checks
 * for a lone cardinal connection whose neighbour carries the 0x80000 end-cap
 * class flag and returns that end-cap tile, else the tile for the whole mask. */
u16 GetTerrainConnectionVariant(s32 x, s32 y);
#pragma pop
