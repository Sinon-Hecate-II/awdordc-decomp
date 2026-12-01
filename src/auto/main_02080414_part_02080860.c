/* Split from main_02080414.c; original range 0x02080860–0x02080B38. */
#include "common.h"
#include "ds3dsprite.h"
#include "fs.h"

/* Screen-flash callback: ease the screen brightness from normal (0) to white
 * (16) over the flash's fade-in frames, then continue the sprite's animation
 * once the last frame is reached. */
void StepScreenFlashFadeIn(void *sprite);

/* Screen-flash callback: hold the white screen for the flash's hold frames,
 * then continue the sprite's animation once the last frame is reached. */
void StepScreenFlashHold(void *sprite);

/* Screen-flash callback: ease the screen brightness back from white (16) to
 * normal (0) over the flash's fade-out frames, then continue the sprite's
 * animation once the last frame is reached. */
void StepScreenFlashFadeOut(void *sprite);

/* Moves the 3D sprite engine(s) selected by target to (x, y) scaled by scale
 * percent: 0 moves both engines, 1 the current one, 2 the main one, 3 the sub
 * one, and 4 moves both engines' second offset pair instead. */
void Set3DSpriteOffset(s16 target, u16 scale, s32 x, s32 y);

/* Stop a screen-offset track: move the engine offsets it drives back to zero. */
void Clear3DSpriteOffset(DS3DSpriteOffsetTrack *track);

/* Zero the engine offsets a screen-offset track drives and rewind it: its path
 * starts again at the first point with no points shown yet. */
void Reset3DSpriteOffsetTrack(DS3DSpriteOffsetTrack *track);

/* Update callback of a screen-offset track sprite: move the tracked engine
 * offsets to the sprite's current path point and advance the point.  After the
 * last point the path starts over; once the track has shown its `steps` points
 * the object goes back to its regular animation. */
void Step3DSpriteOffsetPath(DS3DSpriteOffsetTrack *track);

/* Start a screen-offset effect: move both engines' second offset pair along
 * the screen-shake path `pathIndex` for `steps` points at full (100%) size,
 * using the sprite cloned from `source` (0 = the class's default mode). */
void CreateScreenOffsetEffect(s32 pathIndex, s32 steps, s32 source);

/* Create a screen-offset track sprite: a 3D sprite object of
 * g3DSpriteOffsetTrackClass (cloned from `source`, or the class's default mode
 * 6 when `source` is 0) that moves the engine offset pair `target` along path
 * `pathIndex`, scaled by `scale` percent, for `steps` points.  Returns the
 * object. */
M2C_UNK Create3DSpriteOffsetTrack(s32 target, s32 pathIndex, s32 steps, s32 scale, s32 source);

/* Free every screen-offset track sprite: all objects of
 * g3DSpriteOffsetTrackClass (see Create3DSpriteOffsetTrack). */
void Delete3DSpriteOffsetTracks(void);

#pragma opt_common_subs off
void DrawTilemapBlock(u8 *a,u16 *b,s32 c,s32 d);
#pragma opt_common_subs on
/* Fill a width x height rectangle of the 32-tile-wide `tilemap` with
 * consecutive tile numbers, starting from the low 10 bits of `startTile` and
 * taking the palette from `palette`. */
void FillTileRect(u16 *tilemap, s32 width, s32 height, u32 startTile, u16 palette) {
    s32 x, y;
    u16 tile = (startTile & 0x3ff) | ((palette & 15) << 12);
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            tilemap[y * 32 + x] = tile++;
}

/* Replace the palette bank of every tile in a width x height rectangle of the
 * 32-tile-wide tilemap, keeping each tile's number and flip flags. */
void SetTileRectPalette(u16 *tilemap, s32 width, s32 height, u32 palette) {
    s32 x, y;
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            tilemap[y * TILEMAP_ROW_TILES + x] =
                (tilemap[y * TILEMAP_ROW_TILES + x] & TILEMAP_ENTRY_INDEX_MASK) |
                ((palette & TILEMAP_PALETTE_MASK) << TILEMAP_PALETTE_SHIFT);
}

/* Add (palette & 15) to the palette index of every tile in a width x height
 * rectangle of the 32-tile-wide `tilemap`, wrapping the 4-bit index. */
void AddTileRectPalette(u16 *tilemap, s32 width, s32 height, u32 palette) {
    s32 x, y; u16 tile; u32 baseTile;
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++) {
            tile = tilemap[y * 32 + x];
            baseTile = tile & 0xfff;
            tile ^= baseTile;
            tile += (palette & 15) << 12;
            tilemap[y * 32 + x] = baseTile | tile;
        }
}

/* Clear a width x height rectangle of tilemap words starting at tilemap,
 * walking the map's TILEMAP_ROW_TILES-tile rows. */
void ClearTileRect(u16 *tilemap, s32 width, s32 height) {
    s32 x, y;
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            tilemap[y * TILEMAP_ROW_TILES + x] = 0;
}

/* Copy a width x height rectangle of tiles from one 32-tile-wide `tilemap`
 * to another, keeping every tile's number and flip flags. */
void CopyTileRect(u16 *dest, s32 width, s32 height, u16 *src) {
    s32 x, y;
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            dest[y * TILEMAP_ROW_TILES + x] = src[y * TILEMAP_ROW_TILES + x];
}

#pragma opt_strength_reduction off
/* Fill a totalCols x totalRows tile rectangle of the 32-wide `tilemap` with
 * consecutive tile numbers, laid out column by column in chunkCols x chunkRows
 * chunks; tile numbers start at the low 10 bits of `startTile` and take the
 * palette from `palette`. */
void FillChunkedTileRect(u16 *tilemap, s32 totalCols, s32 totalRows, s32 chunkCols, u16 chunkRows, u16 startTile, u16 palette) {
    u16 *base;
    s32 y, x, row, stack;
    u16 cur = (u16)((startTile & 0x3ff) | ((palette & 0xf) << 12));
    y = 0;
    for (;y < totalRows;) {
        stack = 0;
        if (totalCols > 0) {
            do {
                row = 0;
                if ((s32)chunkRows > 0) {
                    do {
                        base = tilemap + stack;
                        x = 0;
                        if (chunkCols > 0) {
                            do {
                                base[(y+row)*32+x] = cur++;
                                x++;
                            } while (x < chunkCols);
                        }
                        row++;
                    } while (row < chunkRows);
                }
                stack += chunkCols;
            } while (stack < totalCols);
        }
        y += chunkRows;
    }
}
#pragma opt_strength_reduction reset
void func_02080b38(u16 *p,u32 w,s32 h);

/* Mount the card archive if needed, then move its FAT/FNT index tables into a
 * heap block: ask for the aligned size, allocate it, load the tables there. */
void LoadCardArchiveIndexToHeap(void);

/* Return the size in bytes of the file at `path`, or 0 when it cannot be
 * opened.  A temporary filesystem request is opened and closed around the size. */
s32 GetFileSize(void *path);

/* Reads the whole file at `path` into memory at `dest` in 0x2800-byte chunks and
 * returns its size. Halts the system and returns 0 if the file cannot be opened
 * or a read comes back short. */
int LoadFileToAddress(void *path, void *dest);

/* Read the compressed file at `path` in 0x2000-byte chunks and decompress it to the
 * address `dest` (which selects RAM or VRAM).  Returns the decompressed size, or 0
 * after halting the system if a read fails. */
s32 LoadDecompressedFileTo(void *path, s32 dest);

/* Reads the whole file at `path` into a newly allocated buffer of exactly the
 * file's size, in 0x2800-byte chunks, and returns it. A nonzero `persistent`
 * takes the buffer from the permanent asset heap instead of the temporary one.
 * Returns 0 after halting the system if the file cannot be opened or a read
 * fails. */
void *LoadFileToBuffer(void *path, int persistent);

/* Loads the compressed file at `path`, decompresses it into a freshly allocated
   buffer and returns that buffer, writing the decompressed size through outSize.
   A nonzero `persistent` takes the buffers from the permanent asset heap instead
   of the temporary block heap. */
s32 LoadDecompressedFileBuffer(s32 path,s32 persistent,s32 outSize);

/* Load and decompress the file at `path`, returning the decompressed block;
 * `persistent` selects the heap allocator (see LoadDecompressedFileBuffer).  The
 * decompressed size is not needed here, so no out parameter is passed. */
s32 LoadDecompressedFile(s32 path, s32 persistent);

/* Open the file at `path`, seek to `offset` and read `size` bytes into `dest`.
 * Halts the system and returns 0 if the file cannot be opened, the seek fails or
 * the read comes back short; returns 1 on success. */
int ReadFileSection(int path, int dest, int offset, int size);

/* Read the file at `path` into a freshly allocated `size`-byte buffer from the
 * game heap.  Returns the buffer, or NULL after freeing it when the file cannot
 * be read. */
s32 LoadFileToNewBuffer(M2C_UNK path, M2C_UNK size);

/* Load the file `path` into the current 3D sprite engine's OBJ palette shadow at
 * byte `offset`, then mark the palette dirty so it is uploaded on the next
 * flush. Returns 0 when the file could not be read. */
s32 LoadFileToSpriteBuffer(M2C_UNK path, s32 offset, M2C_UNK size);

/* Loads a file into the BG extended palette of the current 3D sprite engine:
 * the main engine's palette at the given 8 KB slot when the main engine is
 * current, the sub engine's palette otherwise. */
s32 LoadFileToBGExtPltt(M2C_UNK path, s32 paletteSlot, s32 offset, s32 size);

/* Load the file at `path` and queue an upload of its `size` bytes into the BG
 * extended palette at byte `offset`, `paletteSlot` (0x2000 bytes each) further
 * into it; the file buffer is freed after the upload.  Returns 1, or 0 when the
 * file could not be read. */
s32 QueueFileToBGExtPltt(M2C_UNK path, M2C_UNK paletteSlot, M2C_UNK offset, M2C_UNK size);

/* Loads a file into the OBJ (sprite) extended palette of the current 3D sprite
 * engine: the main engine's palette at the given 8 KB slot when the main engine
 * is current, the sub engine's palette otherwise. */
s32 LoadFileToOBJExtPltt(M2C_UNK path, s32 paletteSlot, s32 offset, s32 size);

/* Load `size` bytes at `fileOffset` of the file at `path` into the current 3D
 * sprite engine's OBJ palette shadow at byte `destOffset`, then mark the palette
 * dirty so it is uploaded on the next flush.  Returns 0 when the file could not be
 * read. */
s32 LoadFileSectionToSpriteBuffer(M2C_UNK path, s32 destOffset, M2C_UNK fileOffset, M2C_UNK size);

/* Load the decompressed file at `path` and upload its bytes into the texture
 * bank at byte `destOffset`, then release the buffer.  Returns the number of
 * bytes loaded. */
s32 LoadFileToTextureBank(M2C_UNK path, M2C_UNK destOffset);

/* Decompress the file at `path` into a buffer and queue a copy of it into the
 * texture bank at byte `destOffset`; the queued copy frees the buffer once it has
 * been uploaded.  Returns the number of bytes loaded. */
s32 QueueFileToTextureBank(M2C_UNK path, M2C_UNK destOffset);

