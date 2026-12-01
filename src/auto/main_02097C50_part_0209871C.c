/* Split from main_02097C50.c; original range 0x0209871C–0x02098BD4. */
#include "common.h"
#include "ds3dsprite.h"

/* Offset scene panel `panelIndex` by a vertical cursor motion: motion variant 2
 * moves the panel's y offset to (offsetX, offsetY). */
void SetScenePanelCursorVertical(u32 panelIndex, M2C_UNK offsetX, M2C_UNK offsetY);

/* Move the scene panel's cursor horizontally: find the panel with the given id
 * and, when it exists, give it the horizontal motion variant and the x/y offset. */
void SetScenePanelCursorHorizontal(u32 panelId, M2C_UNK x, M2C_UNK y);

/* Hide the cursor of the scene panel with the given id: a panel with the hidden
 * motion variant is drawn without its bobbing cursor (UpdateScenePanel's motion
 * switch has no case for it). */
void HideMenuCursor(u32 cursorPanel);

/* Returns the tile row (5 or 6) at which the given character's face graphics
 * start in the 32-tile-wide face tile buffer. */
s32 GetFaceTileRow(u32 character);

/* Maps a unit index (0..32) to one of the four sound ids 0x10026..0x10029 used
   as that unit's voice/effect group. */
s32 func_02097e84(u32 unitIndex);

/* Returns the file path (as s32) of the character face texture for the given unit index, or 0 if that unit has no face. Indices map to /face/<name> strings: 0 null, 1 edo, 2 brown, 3 rin, 4 cat, 5 atory, 6 trak, 7 carlyle, 8 dita, 9 jig, 10 agat, 11 eriza, 12 mengel, 13 cole, 14 loot, 15 cat_nazo, 16 morit, 17 geral, 18 belie, 19 mayor, 20-24 sol_1..sol_5, 25-27 boy_1..boy_3, 28-30 man_1..man_3, 31-32 girl_1/girl_2, 33 system, 34 nazo. */
s32 GetFaceTexturePath(u32 unit);

/* Name of the face layout graphics file to load for a face layout type, or 0
 * for an unknown type.  The types are, in order: info.cg (0), select.cg (1),
 * btl_n.cg (2), btl_s.cg (3), btl_a.cg (4), talk_n.cg (5), talk_s.cg (6),
 * talk_a.cg (7), body_n.cg (8), body_s.cg (9), body_a.cg (10) and break.cg (11). */
s32 GetFaceLayoutFile(s32 layout);

/* Returns a filename string from one of the face/skin filename tables based on a transformed index and type. */
s32 GetFacePaletteFile(s32 index, s32 type);

/* Returns the pixel width of a face layout's texture (0 for an unknown
 * layout); the layout types are FACE_LAYOUT_*. */
s32 GetFaceLayoutWidth(s32 layout);

/* Returns the pixel height of a face layout's texture (0 for an unknown
 * layout); the layout types are FACE_LAYOUT_*. */
s32 GetFaceLayoutHeight(s32 layout);

/* Size in bytes of the graphics for face layout `layout` (0 for an unknown
 * layout): its texture's width times its height, plus one extra row of width for
 * the select layout (FACE_LAYOUT_SELECT). */
s32 GetFaceLayoutSize(s32 layout);

/* Load the graphics file for a face in the given layout into `dst`: look up the
 * character's face directory and the layout's file, and when the character has a
 * face, load that file decompressed into the destination. */
void LoadFaceTexture(s32 faceId, s32 layout, s32 dst);

#pragma opt_strength_reduction off
void CopyFaceTiles(s32 src,s32 dst,u32 w,u32 h,u8 half);
/* Loads a character's compressed face graphics and copies the tiles into the
 * destination buffer as 2x2 blocks (plain face) or 1x4 blocks (the other layout
 * types).  Returns the loaded size in bytes, or 0 when the character has no face. */
s32 LoadFaceGraphics(s32 character, s32 type, s32 dst) {
    s32 GetFaceTexturePath();
    s32 GetFaceLayoutSize(s32);
    void LoadDecompressedFileTo(s32, s32);
    M2C_UNK SetFileDirectory(s32);
    void CopyFaceTiles(s32, s32, u32, u32, u8);
    s32 HeapAllocBlock(void);
    M2C_UNK HeapFreeBlock(s32);

    s32 size, faceDir, faceFile, buf, i0, off0, n0, off1, n1, i1;

    faceDir = GetFaceTexturePath();
    faceFile = GetFaceLayoutFile(type);
    size = 0;
    if (faceDir) {
        size = GetFaceLayoutSize(type);
        buf = HeapAllocBlock();
        SetFileDirectory(faceDir);
        LoadDecompressedFileTo(faceFile, buf);
        switch (type) {
        case 0:
            i0 = 0;
            n0 = size >> 8;
            if (n0 > 0) {
                off0 = 0;
                do {
                    CopyFaceTiles(buf + (off0 << 6), dst + (off0 << 6), 2, 2, 0);
                    i0++;
                    off0 += 4;
                } while (i0 < n0);
            }
            break;
        case 2:
        case 3:
        case 4:
            i1 = 0;
            n1 = size >> 8;
            if (n1 > 0) {
                off1 = 0;
                do {
                    CopyFaceTiles(buf + (off1 << 6), dst + (off1 << 6), 1, 4, 0);
                    i1++;
                    off1 += 4;
                } while (i1 < n1);
            }
            break;
        }
        HeapFreeBlock(buf);
    }
    return size;
}
/* Fills a tile-map rectangle for the given layout index, optionally mirroring it. */
void FillFaceTileMap(u32 layout, s32 col, s32 row, s32 vramBase, u16 startTile, u16 palette, u8 mirror) {
    s32 widthPx;
    M2C_UNK func_02080b38(s32, u16, u16);
    s32 heightPx;
    M2C_UNK FillChunkedTileRect(s32, u16, u16, u16, s32, s32, s32);
    unsigned int offset;
    s32 tileWidth;
    register s32 tileHeight;
    s32 cols;
    s32 rows;

    widthPx = GetFaceLayoutWidth(layout);
    tileWidth = (s32) (widthPx + ((u32) (widthPx >> 2) >> 0x1D)) >> 3;
    heightPx = GetFaceLayoutHeight(layout);
    tileHeight = (s32) (heightPx + ((u32) (heightPx >> 2) >> 0x1D)) >> 3;
    cols = tileWidth;
    rows = tileHeight;
    switch (layout) {
    default:
        break;
    case 1:
        cols = 1;
        rows = 4;
        break;
    case 0:
    case 5:
    case 6:
    case 7:
        cols = 2;
        rows = 2;
        break;
    case 2:
    case 3:
    case 4:
        cols = 1;
        rows = 4;
        break;
    case 8:
    case 9:
    case 10:
        cols = 4;
        rows = 8;
        break;
    case 11:
        cols = 8;
        rows = 8;
        break;
    }
    offset = vramBase + (col * 2) + (row << 6);
    FillChunkedTileRect(offset, (u16) tileWidth, (u16) tileHeight, (u16) cols, (s32) (u16) rows, (s32) startTile, (s32) palette);
    if (!mirror) {
        return;
    }
    func_02080b38(offset, (u16) tileWidth, (u16) tileHeight);
}

/* Applies the selected face palette effects in place to `palette`: `effects` holds
 * FACE_EFFECT_* bits (dim levels, sepia, grayscale) and `length` is the palette's
 * size in bytes. */
void ApplyPaletteEffects(u16 *palette, u32 effects, s32 length) {
    void BlendPalette(u16 *, s32, s32, s32, s32);
    void ApplySepiaToPalette(u16 *, s32);
    void ApplyGrayscaleToPalette(u16 *, s32);
    if (effects & FACE_EFFECT_DIM) {
        BlendPalette(palette, 0, 0xA, 6, length);
    }
    if (effects & FACE_EFFECT_DIM_HALF) {
        BlendPalette(palette, 0, 8, 8, length);
    }
    if (effects & FACE_EFFECT_DIM_MOST) {
        BlendPalette(palette, 0, 4, 0xC, length);
    }
    if (effects & FACE_EFFECT_BLACK) {
        BlendPalette(palette, 0, 0, 0x10, length);
    }
    if (effects & FACE_EFFECT_SEPIA) {
        ApplySepiaToPalette(palette, length);
    }
    if (!(effects & FACE_EFFECT_GRAY)) {
        return;
    }
    ApplyGrayscaleToPalette(palette, length);
}

/* Loads a character's face palette file for the given layout, applies the
 * FACE_EFFECT_* tints, and queues the 512-byte palette for upload into an
 * extended palette slot at `paletteOffset` pages within it. */
void LoadFacePalette(s32 faceId,s32 layout,s32 paletteSlot,s32 paletteOffset,u8 effects){
s32 GetFaceTexturePath();s32 GetFacePaletteFile(s32,s32);M2C_UNK SetFileDirectory(s32);s32 LoadFileToNewBuffer(s32,s32);void QueueBGExtPaletteUpload(s32,s32,u16,s32,s32);
s32 faceDir,palette;u16 offset;
faceDir=GetFaceTexturePath(faceId);
palette=GetFacePaletteFile(faceId,layout);
offset=paletteOffset<<9;
if(!faceDir)return;
SetFileDirectory(faceDir);
palette=LoadFileToNewBuffer(palette,512);
ApplyPaletteEffects(palette,effects,512);
QueueBGExtPaletteUpload(palette,paletteSlot,offset,512,1);}

/* Loads a character's face palette file for the given layout, applies the
 * FACE_EFFECT_* tints, and queues the 512-byte palette for upload into OBJ
 * extended palette page `palettePage`. */
void LoadFacePaletteAt(s32 faceId, s32 layout, s32 palettePage, s32 effects) {
    s32 GetFaceTexturePath();
    s32 GetFacePaletteFile(s32, s32);
    M2C_UNK SetFileDirectory(s32);
    s32 LoadFileToNewBuffer(s32, s32);
    void QueueOBJExtPaletteUpload(s32, s32, u16, s32, s32);
    s32 faceDir, palette;
    u16 offset;

    faceDir = GetFaceTexturePath();
    palette = GetFacePaletteFile(faceId, layout);
    offset = palettePage << 9;
    if (!faceDir) return;
    SetFileDirectory(faceDir);
    palette = LoadFileToNewBuffer(palette, 512);
    ApplyPaletteEffects(palette, effects, 512);
    QueueOBJExtPaletteUpload(palette, 0, offset, 512, 1);
}

/* Load a character's face palette file for the given layout straight into the
 * destination address. */
void LoadFacePaletteToAddress(s32 faceId, s32 layout, s32 dst) {
    M2C_UNK SetFileDirectory(s32);
    M2C_UNK LoadFileToAddress(s32, M2C_UNK);
    s32 GetFaceTexturePath();
    s32 GetFacePaletteFile(s32, s32);
    s32 faceDir;
    s32 palette;

    faceDir = GetFaceTexturePath();
    palette = GetFacePaletteFile(faceId, layout);
    if (faceDir == 0) {
        return;
    }
    SetFileDirectory(faceDir);
    LoadFileToAddress(palette, dst);
}

/* Load a character's face texture into the current 3D sprite engine's texture
 * area at byte offset `textureOffset`, and queue its palette for upload into OBJ
 * extended palette page `palettePage` with no tints. */
void LoadFaceTextureAndPaletteAt(s32 faceId, s32 layout, s32 textureOffset, s32 palettePage) {
    void LoadFaceTexture(s32, s32, s32);
    void LoadFacePaletteAt(s32, s32, s32, s32);
    extern void *gCur3DSpriteEngine;

    LoadFaceTexture(faceId, layout, M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_TEXTURE) + textureOffset);
    LoadFacePaletteAt(faceId, layout, palettePage, 0);
}

