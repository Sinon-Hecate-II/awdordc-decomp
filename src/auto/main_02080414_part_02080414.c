/* Split from main_02080414.c; original range 0x02080414–0x020807E4. */
#include "common.h"
#include "ds3dsprite.h"
#include "fs.h"

/* Screen-flash callback: ease the screen brightness from normal (0) to white
 * (16) over the flash's fade-in frames, then continue the sprite's animation
 * once the last frame is reached. */
void StepScreenFlashFadeIn(void *sprite) {
 M2C_UNK Sprite_ResumeAnimation(void *); s8 EaseInterpolate(s32,s32,s32,s32,s32);
 extern void *gCur3DSpriteEngine;
 if(M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_IN_FRAMES)==0) {Sprite_ResumeAnimation(sprite);return;}
 M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_IN_ELAPSED)++;
 DS3D_BANK(gCur3DSpriteEngine)->brightness=EaseInterpolate(0,0,16,M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_IN_ELAPSED),M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_IN_FRAMES));
 if(M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_IN_ELAPSED)!=M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_IN_FRAMES)) return;
 Sprite_ResumeAnimation(sprite);
}

/* Screen-flash callback: hold the white screen for the flash's hold frames,
 * then continue the sprite's animation once the last frame is reached. */
void StepScreenFlashHold(void *sprite) {
 M2C_UNK Sprite_ResumeAnimation(void *);
 s32 elapsed;
 if(M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_HOLD_FRAMES)==0) {Sprite_ResumeAnimation(sprite);return;}
 elapsed=M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_HOLD_ELAPSED)+1;
 M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_HOLD_ELAPSED)=elapsed;
 if(elapsed!=M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_HOLD_FRAMES)) return;
 Sprite_ResumeAnimation(sprite);
}

/* Screen-flash callback: ease the screen brightness back from white (16) to
 * normal (0) over the flash's fade-out frames, then continue the sprite's
 * animation once the last frame is reached. */
void StepScreenFlashFadeOut(void *sprite) {
 M2C_UNK Sprite_ResumeAnimation(void *); s8 EaseInterpolate(s32,s32,s32,s32,s32);
 extern void *gCur3DSpriteEngine;
 if(M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_OUT_FRAMES)==0) {Sprite_ResumeAnimation(sprite);return;}
 M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_OUT_ELAPSED)++;
 DS3D_BANK(gCur3DSpriteEngine)->brightness=EaseInterpolate(0,16,0,M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_OUT_ELAPSED),M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_OUT_FRAMES));
 if(M2C_FIELD(sprite,s32 *,DS3D_SPRITE_FLASH_OUT_ELAPSED)!=M2C_FIELD(sprite,s16 *,DS3D_SPRITE_FLASH_OUT_FRAMES)) return;
 Sprite_ResumeAnimation(sprite);
}

/* Moves the 3D sprite engine(s) selected by target to (x, y) scaled by scale
 * percent: 0 moves both engines, 1 the current one, 2 the main one, 3 the sub
 * one, and 4 moves both engines' second offset pair instead. */
void Set3DSpriteOffset(s16 target, u16 scale, s32 x, s32 y) {
    s32 Divide(s32, s32);
    extern void *g3DSpriteEngineSub, *g3DSpriteEngineMain, *gCur3DSpriteEngine;
    s32 scaledX = Divide(x * scale, 100);
    s32 scaledY = Divide(y * scale, 100);
    switch (target) {
    case 0:
        M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET_X) = scaledX;
        M2C_FIELD(g3DSpriteEngineMain, s16 *, DS3D_OFFSET_X) = M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET_X);
        M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET_Y) = scaledY;
        M2C_FIELD(g3DSpriteEngineMain, s16 *, DS3D_OFFSET_Y) = M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET_Y);
        break;
    case 1:
        M2C_FIELD(gCur3DSpriteEngine, s16 *, DS3D_OFFSET_X) = scaledX;
        M2C_FIELD(gCur3DSpriteEngine, s16 *, DS3D_OFFSET_Y) = scaledY;
        break;
    case 2:
        M2C_FIELD(g3DSpriteEngineMain, s16 *, DS3D_OFFSET_X) = scaledX;
        M2C_FIELD(g3DSpriteEngineMain, s16 *, DS3D_OFFSET_Y) = scaledY;
        break;
    case 3:
        M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET_X) = scaledX;
        M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET_Y) = scaledY;
        break;
    case 4:
        M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET2_X) = scaledX;
        M2C_FIELD(g3DSpriteEngineMain, s16 *, DS3D_OFFSET2_X) = M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET2_X);
        M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET2_Y) = scaledY;
        M2C_FIELD(g3DSpriteEngineMain, s16 *, DS3D_OFFSET2_Y) = M2C_FIELD(g3DSpriteEngineSub, s16 *, DS3D_OFFSET2_Y);
        break;
    }
}

/* Stop a screen-offset track: move the engine offsets it drives back to zero. */
void Clear3DSpriteOffset(DS3DSpriteOffsetTrack *track) {
    void Set3DSpriteOffset(s16, u16, M2C_UNK, M2C_UNK);
    Set3DSpriteOffset(track->target, track->scale, 0, 0);
}

/* Zero the engine offsets a screen-offset track drives and rewind it: its path
 * starts again at the first point with no points shown yet. */
void Reset3DSpriteOffsetTrack(DS3DSpriteOffsetTrack *track) {
    Set3DSpriteOffset(track->target, track->scale, 0, 0);
    track->index = 0;
    track->elapsed = 0;
}

/* Update callback of a screen-offset track sprite: move the tracked engine
 * offsets to the sprite's current path point and advance the point.  After the
 * last point the path starts over; once the track has shown its `steps` points
 * the object goes back to its regular animation. */
void Step3DSpriteOffsetPath(DS3DSpriteOffsetTrack *track) {
 M2C_UNK Sprite_ResumeAnimation(void *);
 s16 (*point)[2]=track->path;
 if(point[track->index][0]==0x7fff) {
 track->index=0;
 if(track->steps==-1){Sprite_ResumeAnimation(track);return;}
 }
 Set3DSpriteOffset(track->target,track->scale,point[track->index][0],point[track->index][1]);
 track->index++;
 track->elapsed++;
 if(track->elapsed!=track->steps)return;
 Sprite_ResumeAnimation(track);
}

/* Start a screen-offset effect: move both engines' second offset pair along
 * the screen-shake path `pathIndex` for `steps` points at full (100%) size,
 * using the sprite cloned from `source` (0 = the class's default mode). */
void CreateScreenOffsetEffect(s32 pathIndex, s32 steps, s32 source) {
    M2C_UNK Create3DSpriteOffsetTrack(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    Create3DSpriteOffsetTrack(4, pathIndex, steps, 0x64, source);
}

/* Create a screen-offset track sprite: a 3D sprite object of
 * g3DSpriteOffsetTrackClass (cloned from `source`, or the class's default mode
 * 6 when `source` is 0) that moves the engine offset pair `target` along path
 * `pathIndex`, scaled by `scale` percent, for `steps` points.  Returns the
 * object. */
M2C_UNK Create3DSpriteOffsetTrack(s32 target, s32 pathIndex, s32 steps, s32 scale, s32 source) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *CreateSpriteObject(M2C_UNK *, s32);
    extern M2C_UNK g3DSpriteOffsetTrackClass;
    extern void *g3DSpriteOffsetTrackPaths[];
    void *object;
    DS3DSpriteOffsetTrack *track;

    if (source) object = CreateSpriteObject(&g3DSpriteOffsetTrackClass, source);
    else object = CreateSpriteFromClass(&g3DSpriteOffsetTrackClass, 6);
    track = (DS3DSpriteOffsetTrack *)object;
    track->path = g3DSpriteOffsetTrackPaths[pathIndex];
    track->steps = steps;
    track->target = target;
    track->scale = scale;
    return (M2C_UNK)object;
}

/* Free every screen-offset track sprite: all objects of
 * g3DSpriteOffsetTrackClass (see Create3DSpriteOffsetTrack). */
void Delete3DSpriteOffsetTracks(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK g3DSpriteOffsetTrackClass;
    DeleteSpriteObjectsOfClass(&g3DSpriteOffsetTrackClass);
}

#pragma opt_common_subs off
void DrawTilemapBlock(u8 *a,u16 *b,s32 c,s32 d);
#pragma opt_common_subs on
/* Fill a width x height rectangle of the 32-tile-wide `tilemap` with
 * consecutive tile numbers, starting from the low 10 bits of `startTile` and
 * taking the palette from `palette`. */
void FillTileRect(u16 *tilemap, s32 width, s32 height, u32 startTile, u16 palette);

/* Replace the palette bank of every tile in a width x height rectangle of the
 * 32-tile-wide tilemap, keeping each tile's number and flip flags. */
void SetTileRectPalette(u16 *tilemap, s32 width, s32 height, u32 palette);

/* Add (palette & 15) to the palette index of every tile in a width x height
 * rectangle of the 32-tile-wide `tilemap`, wrapping the 4-bit index. */
void AddTileRectPalette(u16 *tilemap, s32 width, s32 height, u32 palette);

/* Clear a width x height rectangle of tilemap words starting at tilemap,
 * walking the map's TILEMAP_ROW_TILES-tile rows. */
void ClearTileRect(u16 *tilemap, s32 width, s32 height);

/* Copy a width x height rectangle of tiles from one 32-tile-wide `tilemap`
 * to another, keeping every tile's number and flip flags. */
void CopyTileRect(u16 *dest, s32 width, s32 height, u16 *src);

#pragma opt_strength_reduction off
/* Fill a totalCols x totalRows tile rectangle of the 32-wide `tilemap` with
 * consecutive tile numbers, laid out column by column in chunkCols x chunkRows
 * chunks; tile numbers start at the low 10 bits of `startTile` and take the
 * palette from `palette`. */
void FillChunkedTileRect(u16 *tilemap, s32 totalCols, s32 totalRows, s32 chunkCols, u16 chunkRows, u16 startTile, u16 palette);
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

