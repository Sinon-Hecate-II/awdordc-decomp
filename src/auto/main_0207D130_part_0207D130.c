/* Split from main_0207D130.c; original range 0x0207D130–0x0207D5C0. */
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
                  s32 tileScale, s32 tileOffset) {
    register s32 count = *attr++;
    register volatile u32 *gx = (volatile u32 *)0x04000440;
    s32 palNum, flips, posX, posY, posZ, drawX, drawY, heightCode, cosine, sine;
    posX = position[0];
    posY = position[1];
    posZ = position[2];
    gx[0] = 3;
    gx[1] = 0;
    gx[0] = 2;
    if (count > 0) {
        cosine = gSinCosTable[(angle >> 4) * 2 + 1];
        sine = gSinCosTable[(angle >> 4) * 2];
        while (count > 0) {
            u16 a0, a1, a2;
            s32 width, height, x, y, tile;
            s32 widthCode;
            DS3DSpriteEngine *engine;
            gx[1] = 0;
            a0 = attr[0];
            a1 = attr[1];
            a2 = attr[2];
            width = data_02101834[a0 >> 14][a1 >> 14][0];
            height = data_02101834[a0 >> 14][a1 >> 14][1];
            palNum = (a2 & 0xf000) >> 12;
            x = a1 & 0x1ff;
            y = a0 & 0xff;
            tile = a2 & 0x3ff;
            flips = a1 & 0x3000;
            if (tileScale) {
                s32 tileX, tileY;
                u32 tileIndex;
                gx[0] = 3;
                gx[5] = 0;
                tileIndex = tileOffset + tile;
                tileX = (tileIndex & 0x1f) << 7;
                tileY = (s32)(tileIndex & 0x3e0) >> 2;
                tileX <<= 12;
                tileY <<= 16;
                gx[12] = ((s64)tileX * tileScale + GX_FX_HALF) >> 12;
                gx[12] = ((s64)tileY * tileScale + GX_FX_HALF) >> 12;
                gx[12] = 0;
                gx[11] = tileScale;
                gx[11] = tileScale;
                gx[11] = 0;
                gx[0] = 2;
            }
            --count;
            if (x & 0x100) x |= -0x200;
            if (y & 0x80) y |= -0x100;
            if (centered) {
                s32 centerX = x + (width >> 1);
                s32 centerY = y + height;
                engine = DS3D_ENGINE(gCur3DSpriteEngine);
                drawX = engine->offsetX + centerX;
                drawY = engine->offsetY + centerY;
            } else {
                engine = DS3D_ENGINE(gCur3DSpriteEngine);
                drawX = x + engine->offsetX;
                drawY = y + engine->offsetY;
            }
            gx[12] = posX;
            gx[12] = posY;
            gx[12] = posZ;
            GX_MatrixRotateZ(sine, cosine);
            gx[11] = scale;
            gx[11] = scale;
            gx[11] = GX_FX_ONE;
            gx[12] = drawX;
            gx[12] = drawY;
            gx[12] = count;
            heightCode = GetGxTextureSizeCode2(texHeight ? texHeight : height);
            widthCode = GetGxTextureSizeCode(texWidth ? texWidth : width);
            gx[26] = ((texture + (tile << 5)) >> 3) | 0x4c000000 |
                                    (widthCode << 20) | (heightCode << 23) | 0x20000000;
            gx[27] = (palette + (palNum << 5)) >> 4;
            if (centered) func_0207d49c(width, height, flips);
            else DrawTexturedQuad(width, height, flips);
            gx[2] = 1;
            attr += 3;
        }
    }
    REG_GX_MTX_MODE = 3;
    REG_GX_MTX_POP = 1;
    REG_GX_MTX_MODE = 2;
}

void func_0207d49c(s32 a,s32 b,s32 flags){
s32 left=0x800,half=a>>1,ax=a<<12,by=b<<12; s32 right=ax+0x800,top=0x800,bottom=by+0x800;
s16 vright,vy,vleft,y1,x1,y2,x2;
vy=(s16)-b;vleft=(s16)-half;vright=(s16)half;
if(flags&0x1000){left=right-0x1000;right=-top;}
if(flags&0x2000){top=bottom-0x1000;bottom=-0x800;}
y1=(s16)(top>>8);x1=(s16)(left>>8);
y2=(s16)(bottom>>8);x2=(s16)(right>>8);
*(volatile u32 *)0x4000500=1;
*(volatile u32 *)0x4000488=(u32)(u16)x1|((u32)(u16)y1<<16);
*(volatile u32 *)0x400048c=(u32)(u16)vleft|((u32)(u16)vy<<16);
*(volatile u32 *)0x400048c=0;
*(volatile u32 *)0x4000488=(u32)(u16)x1|((u32)(u16)y2<<16);
*(volatile u32 *)0x400048c=(u16)vleft;
*(volatile u32 *)0x400048c=0;
*(volatile u32 *)0x4000488=(u32)(u16)x2|((u32)(u16)y2<<16);
*(volatile u32 *)0x400048c=(u16)vright;
*(volatile u32 *)0x400048c=0;
*(volatile u32 *)0x4000488=(u32)(u16)x2|((u32)(u16)y1<<16);
*(volatile u32 *)0x400048c=(u32)(u16)vright|((u32)(u16)vy<<16);
*(volatile u32 *)0x400048c=0;
*(volatile u32 *)0x4000504=0;
}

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
