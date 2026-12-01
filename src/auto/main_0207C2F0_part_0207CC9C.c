/* Split from main_0207C2F0.c; original range 0x0207CC9C–0x0207D130. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "hw_div.h"
typedef struct { s32 x,y,z; } Vec0207;
extern Vec0207 gMapViewUpVector;

typedef struct Unk0207Color { u32 words[4]; } Unk0207Color;
#define VIEW_PRESET_WIDTH  0x0C /* u8 at +0xC: view width in tiles */
#define VIEW_PRESET_HEIGHT 0x0D /* u8 at +0xD: view height in tiles */
Unk0207Color GetViewZoomPreset(s32);
typedef struct { u16 mode:3; u16 rest:13; } Mode0207;
extern Mode0207 gMapConfig;
extern Unk0207Color data_021017f4[4];
extern void **gCurrentMap;
s32 EaseInterpolate(s32, s32, s32, s32, s32);

/* Advance gRandomSeed one step of the game's pseudo-random generator and return
 * the new value, kept non-negative. */
s32 NextRandomValue(void);

/* Return a random integer in [min, max], bounds included: order the two bounds
 * first, then spread the generator's 31-bit value over the range's size. */
s32 RandomIntRange(s32 min, s32 max);

/* Return 1 when a NUL terminator occurs within the first `length` bytes of
 * `string`, 0 when the whole range is non-zero (a full, unterminated field). */
s32 StringHasTerminator(u8 *string, s32 length);

/* Run a queued memory-copy task: copy the task's byte count from its source to its
 * destination (byte by byte when the count is not a whole number of words, in
 * 32-bit words otherwise), then free the source block when the task owns it. */
void RunMemoryCopyTask(void *task);

/* Queue a memory copy: the task runner copies `size` bytes from `source` to
 * `dest` (32-bit words when the size is word-aligned, bytes otherwise) and frees
 * the source block afterwards when `freeSource` is set. */
void QueueMemoryCopy(s32 source, s32 dest, s32 size, s32 freeSource);

/* Run a queued texture-bank copy: upload the task's source block into the 3D
 * texture area at the task's byte offset, then free the source block when the
 * task owns it. */
void TextureBankCopyTask(void *task);

/* Queue a copy of `size` bytes from `source` into the texture-bank region at byte
 * `offset`; the source block is freed afterwards when `freeSource` is set. */
void QueueTextureBankCopy(s32 source, s32 offset, s32 size, s32 freeSource);

void CopyMainOBJExtPaletteWordsTask(void *task);

/* Fill a range of the main-engine OBJ extended palette with one halfword: release
 * the palette's bank grant, look up the VRAM base for the banks it gave back, fill
 * the task's destination halfwords from the task's source, then re-grant the bank
 * and free the source when the task owns it.  The range is a byte count and a
 * byte offset; the fill writes halfwords. */
void FillMainOBJExtPaletteHalfwordsTask(void *task);

/* Queue a main OBJ extended palette upload, using a halfword fill for unaligned ranges. */
void QueueMainOBJExtPaletteCopy(s32 source, s32 paletteOffset, s32 byteCount, s32 freeSource);

/* Run a queued BG extended-palette upload: copy the task's palette to the BG
 * extended-palette area of the main engine, or of the sub engine when that is
 * the screen being drawn, then free the source block if the task owns it. */
void UploadBGExtPaletteTask(void *task);

/* Queue an upload of `byteCount` bytes from `source` into the BG extended
 * palette at `offset`, `slot` (0x2000 bytes each) further into it; free the
 * source block after the upload when `freeSource` is set. */
void QueueBGExtPaletteUpload(s32 source, s32 slot, s32 offset, s32 byteCount, u8 freeSource);

/* Run a queued OBJ extended-palette upload: copy the task's palette to the OBJ
 * extended-palette area of the main engine, or of the sub engine when that is
 * the screen being drawn, then free the source block if the task owns it. */
void UploadOBJExtPaletteTask(void *task);

/* Queue an upload of `byteCount` bytes from `source` into the OBJ extended
 * palette at `offset`, `slot` (0x2000 bytes each) further into it; free the
 * source block after the upload when `freeSource` is set. */
void QueueOBJExtPaletteUpload(s32 source, s32 slot, s32 offset, s32 byteCount, u8 freeSource);

/* Decompress the graphics block `block` into `dest`: its header's type nibble
 * selects the compression type and the handler table holds a VRAM and a main-RAM
 * variant of each type (the RAM one an entry further).  A type without a handler
 * is uncompressed and copied word for word. */
void LoadGraphicsBlock(void *block, u32 dest);

/* Decompressed byte count held in the header word of a DS compressed block
 * (the bits above COMP_BLOCK_TYPE_MASK). */
u32 GetDecompressedSize(u32 *block);

/* Set up the chunked decompressor for a compressed block: record its type and
 * whether the output lies outside main RAM (VRAM is written 16 bits at a time),
 * initialise that type's decoder state and return the decompressed size. */
u32 InitDecompress(DecompressState *state, u32 *header, u32 dest);

/* Run one chunk of a compressed block through the decoder its type byte selects:
 * LZ77, Huffman or RLE, with the byte or 16-bit output variant the decoder's
 * flags byte asks for.  Returns the output bytes still to produce. */
s32 DecompressChunk(void *decoder, u32 src, u32 size);

/* Signed 32-bit quotient from the ARM9's hardware divider. */
s32 Divide(s32 numerator, s32 denominator);

/* Signed 32-bit remainder from the ARM9's hardware divider. */
s32 Modulo(s32 numerator, s32 denominator);

/* Hardware 32-bit divide: start the ARM9 divider with the numerator and
   denominator, then read the quotient and the remainder. */
void DivMod(s32 numerator, s32 denominator, s32 *quotient, s32 *remainder);

/* Unsigned 32-bit division on the ARM9 divider: the numerator is written as a
 * zero-extended 64-bit value (division mode 2), so both operands are treated as
 * unsigned, and the quotient is returned. */
s32 UnsignedDivide(s32 numerator, s32 denominator);

/* Integer square root in the ARM9's square-root hardware: write the operand,
 * wait for the busy bit to clear, then read the result. */
s32 HardwareSquareRoot(s32 value);

/* Eased interpolation from `from` to `to` after `elapsed` of `duration` frames:
 * mode picks the curve, one of the EASE_* easing modes. */
s32 EaseInterpolate(s32 mode,s32 from,s32 to,s32 elapsed,s32 duration);

/* `base` raised to the non-negative integer power `exponent`; a negative
 * exponent yields 0. */
s32 IntPow(s32 base, s32 exponent);

/* Number of decimal digits needed to write the non-negative integer `value`. */
s32 GetDigitCount(s32 value);

/* Put the default map camera (gDefaultMapCamera) back in its starting state: the
 * standard eye, ground-plane and up vectors with the eye at the origin. */
void InitDefaultMapCamera(void);

#pragma opt_if-conversion off
Unk0207Color GetViewZoomPreset(s32 index);
#pragma opt_if-conversion reset
M2C_UNK InitMapViewCameraVectors(M2C_UNK *view, M2C_UNK eyeX, M2C_UNK eyeY, M2C_UNK eyeZ) {
    struct Unk3 { s32 a; s32 b; s32 c; };
    extern struct Unk3 data_020ebdc4;
    extern struct Unk3 data_020ebdd0;
    struct Unk3 zero = { 0, 0, 0 };

    /* Seed the camera's eye, ground-plane and up vectors, then save its initial eye point. */
    *(struct Unk3 *)((u8 *)view + 0xF0) = data_020ebdc4;
    *(struct Unk3 *)((u8 *)view + 0xFC) = zero;
    *(struct Unk3 *)((u8 *)view + 0x108) = data_020ebdd0;
    M2C_FIELD(view, s32 *, 0x10) = eyeX;
    M2C_FIELD(view, s32 *, 0x14) = eyeY;
    M2C_FIELD(view, s32 *, 0x18) = eyeZ;
}

/* Rebuilds the map view's camera transform from its eye position: stores the eye
 * point, its ground projection and the up axis into the view object, builds the
 * view matrix from them and inverts it into the view's inverse matrix. */
void BuildMapViewTransform(void *view) {
    void G3X_SetCamera(void *, void *, void *, s32, void *);
    void MTX_Copy33(void *, void *);
    M2C_UNK MTX_Inverse33(void *, s32);
    Vec0207 eye = {0, 0, 0};
    Vec0207 ground = {0, 0, 0};
    Vec0207 up = gMapViewUpVector;
    s32 matrix[9];

    eye.x = M2C_FIELD(view, s32 *, 0x10);
    eye.y = M2C_FIELD(view, s32 *, 0x14);
    eye.z = M2C_FIELD(view, s32 *, 0x18);
    ground.x = M2C_FIELD(view, s32 *, 0x10);
    ground.y = M2C_FIELD(view, s32 *, 0x14);
    ground.z = 0;
    *(Vec0207 *)((u8 *)view + 0xf0) = eye;
    *(Vec0207 *)((u8 *)view + 0xfc) = ground;
    *(Vec0207 *)((u8 *)view + 0x108) = up;
    G3X_SetCamera(&eye, &up, &ground, 1, (u8 *)view + 0x1c);
    MTX_Copy33((u8 *)view + 0x1c, matrix);
    MTX_Inverse33(matrix, (s32)view + 0x4c);
}

/* Compose the map view's view and projection matrices: expand the view's affine
 * 3x4 eye matrix to 4x4, multiply it by `projection` into view+MAP_VIEW_PROJECTION,
 * then store the inverse of that matrix's 3x3 part at view+MAP_VIEW_MATRIX, which
 * the view uses to unproject screen points back into map space. */
void BuildMapViewScreenTransform(void *view, M2C_UNK projection) {
    M2C_UNK MTX_Inverse33(void *, s32);
    M2C_UNK Matrix3x4To4x4(s32, void *);
    M2C_UNK MTX_Copy33From44(s32, void *);
    M2C_UNK MTX_Mult4x4(void *, M2C_UNK, s32);
    s32 eyeMatrix[16];
    s32 projection33[9];

    Matrix3x4To4x4((s32)view + 0x1C, eyeMatrix);
    MTX_Mult4x4(eyeMatrix, projection, (s32)view + MAP_VIEW_PROJECTION);
    MTX_Copy33From44((s32)view + MAP_VIEW_PROJECTION, projection33);
    MTX_Inverse33(projection33, (s32)view + MAP_VIEW_MATRIX);
}

/* Reset the map view's camera: put its eye and origin vectors back to the
 * defaults at the map's corner, then apply the player's zoom option and rebuild
 * the zoom-dependent view colours. */
void ResetMapViewCamera(void *view) {
    M2C_UNK UpdateViewForZoom(M2C_UNK);
    M2C_UNK ApplyViewZoomOption(M2C_UNK);
    InitMapViewCameraVectors(view, 0, 0, 0);
    ApplyViewZoomOption(view);
    UpdateViewForZoom(view);
}

/* Veneer: dispatch slot that updates the map view's eye position for `view`,
 * forwarded to UpdateMapViewEye. */
void UpdateMapViewEyeVeneer(void *view) {
    M2C_UNK UpdateMapViewEye();
    UpdateMapViewEye(view);
}

/* Recompute the map view's eye position (view+0x10/+0x14/+0x18): the view's
 * zoom-scaled offset plus the map scroll in view units, half a cell in. */
M2C_UNK UpdateMapViewEye(void *view) {
 extern void **gCurrentMap;
 M2C_FIELD(view,s32 *,0x10) = M2C_FIELD(view,s32 *,0) + ((M2C_FIELD(*gCurrentMap,s16 *,MAP_VIEW_X) * (s16)MAP_VIEW_EYE_CELL) >> 4) + MAP_VIEW_EYE_HALF_CELL;
 M2C_FIELD(view,s32 *,0x14) = M2C_FIELD(view,s32 *,4) + ((M2C_FIELD(*gCurrentMap,s16 *,MAP_VIEW_Y) * (s16)MAP_VIEW_EYE_CELL) >> 4) + MAP_VIEW_EYE_HALF_CELL;
 M2C_FIELD(view,s32 *,0x18) = M2C_FIELD(view,s32 *,8);
}

/* Set the map view's zoom fraction `zoom` (0 = zoomed in, 0x80 = zoomed out):
 * store it, update the zoom-dependent view position and colours, then save it
 * into the game options. */
void SetViewZoom(void *view, s16 zoom) {
    void SetViewZoomField(void *, s16);
    M2C_UNK UpdateViewForZoom(M2C_UNK);
    void SaveViewZoomOption(void *);

    SetViewZoomField(view, zoom);
    UpdateViewForZoom((M2C_UNK)view);
    SaveViewZoomOption(view);
}

/* The map view's tile height at zoom fraction zoom (0 = zoomed in, 0x80 = zoomed
 * out): the height bytes of the two zoom presets eased between. */
void GetViewHeightForZoom(s32 zoom) {
    Unk0207Color zoomedIn = GetViewZoomPreset(0);
    Unk0207Color zoomedOut = GetViewZoomPreset(1);
    EaseInterpolate(EASE_LINEAR, ((u8 *)&zoomedIn)[VIEW_PRESET_HEIGHT], ((u8 *)&zoomedOut)[VIEW_PRESET_HEIGHT], zoom, 0x80);
}

/* The map view's tile width at zoom fraction zoom (0 = zoomed in, 0x80 = zoomed
   out): the width bytes of the two zoom presets eased between. */
s32 GetViewWidthForZoom(s32 zoom) {
    Unk0207Color zoomedIn = GetViewZoomPreset(0);
    Unk0207Color zoomedOut = GetViewZoomPreset(1);
    return EaseInterpolate(EASE_LINEAR, ((u8 *)&zoomedIn)[VIEW_PRESET_WIDTH], ((u8 *)&zoomedOut)[VIEW_PRESET_WIDTH], zoom, 0x80);
}

/* Store the map view's zoom fraction (0 = zoomed in, 128 = zoomed out) in the
 * view block's zoom field. */
void SetViewZoomField(void *view, s16 zoom) {
    M2C_FIELD(view, s16 *, MAP_VIEW_ZOOM_VALUE) = zoom;
}

/* Return the map view's zoom fraction (0 = zoomed in, 128 = zoomed out) from the
 * view block's zoom field. */
s16 GetViewZoom(void *view) {
    return M2C_FIELD(view, s16 *, MAP_VIEW_ZOOM_VALUE);
}

/* Interpolate the two preset colors (indices 0 and 1) by t/128 and store the result in p. */
M2C_UNK UpdateViewForZoom(M2C_UNK arg) {
    void *p = (void *)arg;
    Unk0207Color colorA = GetViewZoomPreset(0);
    Unk0207Color colorB = GetViewZoomPreset(1);
    s32 t = GetViewZoom(p);

    M2C_FIELD(p, s32 *, 0) = EaseInterpolate(0, colorA.words[0], colorB.words[0], t, 128);
    M2C_FIELD(p, s32 *, 4) = EaseInterpolate(0, colorA.words[1], colorB.words[1], t, 128);
    M2C_FIELD(p, s32 *, 8) = EaseInterpolate(0, colorA.words[2], colorB.words[2], t, 128);
    M2C_FIELD(p, u8 *, 12) = EaseInterpolate(0, ((u8 *)&colorA)[12], ((u8 *)&colorB)[12], t, 128);
    M2C_FIELD(p, u8 *, 13) = EaseInterpolate(0, ((u8 *)&colorA)[13], ((u8 *)&colorB)[13], t, 128);
}

/* Return the width in map cells of the currently visible map view. */
u8 GetMapViewWidth(void) {
    return M2C_FIELD(*gCurrentMap, u8 *, MAP_VIEW_WIDTH_CELLS);
}

/* Return the height of the visible map view, in map cells. */
u8 GetMapViewHeight(void) {
 return M2C_FIELD(*gCurrentMap, u8 *, MAP_VIEW_HEIGHT_CELLS);
}

/* Submit a sprite frame's 3D geometry: draw each quad of the frame's attribute
 * list with the given texture, palette, scale, rotation and centring flag. */
void DrawSprite3DGeometry(const u16 *attr, const s32 *position, u32 texture, u32 palette,
                          s32 scale, s32 angle, u8 centered) {
    void DrawSpriteFrameQuads(const u16 *, const s32 *, u32, u32, s32, s32, s32, s32, s32, s32, s32);
    DrawSpriteFrameQuads(attr, position, texture, palette, scale, angle, centered, 0, 0, 0, 0);
}

