/* Split from main_02076698.c; original range 0x02076698–0x02076980. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 values[128]; } ColorTable;
extern const ColorTable data_020eb2e0, data_020eb360, data_020eb3e0, data_020eb460;

/* Build the CRC-8 lookup table (one entry per input byte, bits fed in from the
 * most significant) that Crc8Update indexes. */
void BuildCrc8Table(u8 *table, u32 polynomial) {
    u32 crc;
    u32 tableIndex;
    u32 bitIndex;

    for (tableIndex = 0; tableIndex < 256; tableIndex++) {
        crc = tableIndex;
        for (bitIndex = 0; bitIndex < 8; bitIndex++) {
            if (crc & 128) crc = (crc << 1) ^ polynomial;
            else crc <<= 1;
        }
        table[tableIndex] = crc;
    }
}

/* Fold `size` bytes at `data` through the CRC-8 lookup table and store the
 * updated checksum back in *state. */
s32 Crc8Update(s32 table, u8 *state, s32 data, s32 size) {
    u32 crc = *state;
    u32 i;
    u8 *bytes = (u8 *)data;

    for (i = 0; i < (u32)size; i++) {
        crc = ((u8 *)table)[(u8)(crc ^ *bytes++)];
    }
    *state = crc;
}

/* Build the reflected CRC-16 lookup table used for save and map-record checksums. */
void BuildCrc16Table(u16 *table, u32 polynomial) {
    u32 crc;
    u32 bitIndex;
    u32 tableIndex;

    for (tableIndex = 0; tableIndex < 256; tableIndex++) {
        crc = tableIndex;
        for (bitIndex = 0; bitIndex < 8; bitIndex++) {
            if (crc & 1)
                crc = (crc >> 1) ^ polynomial;
            else
                crc >>= 1;
        }
        table[tableIndex] = crc;
    }
}

/* Fold `size` bytes at `data` through the reflected CRC-16 lookup table and
 * store the updated checksum back in *state. */
s32 Crc16Update(s32 table, u16 *state, s32 data, s32 size) {
    u32 crc = *state;
    u32 i;
    u8 *bytes = (u8 *)data;

    for (i = 0; i < (u32)size; i++) {
        crc = M2C_FIELD(table, u16 *, ((crc ^ *bytes++) << 24) >> 23) ^ (crc >> 8);
    }
    *state = crc;
}

/* Build the reflected CRC-32 lookup table (one entry per input byte) that
 * Crc32Update indexes with CRC32_POLYNOMIAL. */
void BuildCrc32Table(u32 *table, u32 polynomial) {
    u32 crc;
    u32 tableIndex;
    u32 bitIndex;
    u32 zero;

    tableIndex = 0;
    zero = 0;
    do {
        crc = tableIndex;
        bitIndex = zero;
        do {
            if (crc & 1) crc = polynomial ^ (crc >> 1);
            else crc >>= 1;
            bitIndex++;
        } while (bitIndex < 8);
        table[tableIndex] = crc;
        tableIndex++;
    } while (tableIndex < 256);
}

/* Fold `size` bytes at `data` through the reflected CRC-32 lookup table and
 * store the updated checksum back in *state. */
s32 Crc32Update(s32 table, s32 *state, s32 data, s32 size) {
    u32 crc = *state;
    u32 i;
    u8 *bytes = (u8 *)data;

    for (i = 0; i < (u32)size; i++) {
        crc = ((u32 *)table)[(u8)(crc ^ *bytes++)] ^ (crc >> 8);
    }
    *state = crc;
}

/* CRC-8 of `size` bytes at `data` through the lookup `table`, computed from a
 * zero initial checksum. */
u8 Crc8Block(s32 table, s32 data, s32 size) {
    s32 Crc8Update(s32, u8 *, s32, s32);
    u8 checksum;

    checksum = 0;
    Crc8Update(table, &checksum, data, size);
    return checksum;
}

/* Reflected CRC-16 of `size` bytes at `data` through the lookup `table`,
 * computed from a zero initial checksum. */
u16 Crc16Block(s32 table, s32 data, s32 size) {
    s32 Crc16Update(s32, u16 *, s32, s32);
    u16 checksum;

    checksum = 0;
    Crc16Update(table, &checksum, data, size);
    return checksum;
}

/* CRC-32 of `size` bytes at `data` through `table`, preset to all ones and
 * complemented at the end, as the ZIP/PNG CRC-32. */
s32 Crc32Block(s32 table, s32 data, s32 size) {
    s32 Crc32Update(s32, s32 *, s32, s32);
    s32 crc;

    crc = -1;
    Crc32Update(table, &crc, data, size);
    return ~crc;
}

/* Clears the map view's render caches: the per-cell corner colour codes, the
 * cell display, shade and move-range buffers, and the two cell corner-variant
 * buffers. */
void ClearMapRenderBuffers(void) {
    M2C_UNK MI_CpuFill32(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK gMapMoveRangeFlags;
    extern M2C_UNK gMapCellShades;
    extern M2C_UNK gMapCellCodes;
    extern M2C_UNK gMapCellCornerColors;
    extern M2C_UNK gMapCellCornerA;
    extern M2C_UNK gMapCellCornerB;
    MI_CpuFill32(0, &gMapCellCornerColors, 0x834);
    MI_CpuFill32(0, &gMapCellCodes, 0x900);
    MI_CpuFill32(0, &gMapCellShades, 0x900);
    MI_CpuFill32(0, &gMapMoveRangeFlags, 0x900);
    MI_CpuFill32(0, &gMapCellCornerA, 0x1200);
    MI_CpuFill32(0, &gMapCellCornerB, 0x1200);
}

#pragma opt_propagation off
/* Reserve the corner colours of the 2x2 cell block whose top-left cell is (x,y)
 * for a map effect (a beam or an impact): write the reserved corner code there
 * so the terrain overlay pass leaves those corners alone. */
void PinMapCellCorners(s32 x,s32 y) {
 extern void *gCurrentMap;
 extern M2C_UNK gMapCellCornerColors;
 u8 *dimensions;
 s32 column0,column1;
 s32 code;
 if(x<0 || y<0) return;
 dimensions=(u8 *)M2C_FIELD(gCurrentMap,void **,0)+0x5120;
 if(x>=M2C_FIELD(dimensions,u16 *,0x24) || y>=M2C_FIELD(dimensions,u16 *,0x26)) return;
 code=MAP_CORNER_COLOR_RESERVED;
 column0=(s32)&gMapCellCornerColors+x*MAP_CORNER_COLOR_STRIDE;
 column1=(s32)&gMapCellCornerColors+(x+1)*MAP_CORNER_COLOR_STRIDE;
 M2C_FIELD(y+0,u8 *,column0)=code;
 M2C_FIELD(y+0,u8 *,column1)=code;
 M2C_FIELD(y+1,u8 *,column0)=code;
 M2C_FIELD(y+1,u8 *,column1)=code;
}
#pragma opt_strength_reduction off
#pragma opt_propagation off
extern void *gCurrentMap;

static inline s32 OverlayTerrainIs(s32 x, s32 y, s32 terrain)
{
    u8 *map;
    u8 *dimensions;
    s32 index;

    if (x >= 0 && y >= 0) {
        map = M2C_FIELD(gCurrentMap, u8 **, 0);
        dimensions = map + 0x5120;
        if (x < M2C_FIELD(dimensions, u16 *, 0x24) &&
            y < M2C_FIELD(dimensions, u16 *, 0x26)) {
            index = x + M2C_FIELD(map + y * 2, u16 *, 0x3758);
            if (M2C_FIELD(map + index, u8 *, 0x1420) == terrain)
                return 1;
        }
    }
    return 0;
}

static inline s32 OverlayTerrainDiffers(s32 x, s32 y, s32 terrain)
{
    u8 *map;
    u8 *dimensions;
    s32 index;

    if (x >= 0 && y >= 0) {
        map = M2C_FIELD(gCurrentMap, u8 **, 0);
        dimensions = map + 0x5120;
        if (x < M2C_FIELD(dimensions, u16 *, 0x24) &&
            y < M2C_FIELD(dimensions, u16 *, 0x26)) {
            index = x + M2C_FIELD(map + y * 2, u16 *, 0x3758);
            if (M2C_FIELD(map + index, u8 *, 0x1420) != terrain)
                return 1;
        }
    }
    return 0;
}

static inline s32 OverlayTopDiffers(u8 *map, s32 x, s32 y, s32 width, s32 height, s32 row, s32 terrain)
{
    if (x >= 0 && y >= 0 && x < width && y < height) {
        if (M2C_FIELD(map + (x + row), u8 *, 0x1420) != terrain)
            return 1;
    }
    return 0;
}

#pragma opt_lifetimes off
#pragma opt_common_subs off
void func_02076980(s32 x0, s32 y, s32 x1, s32 y1);
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
/* Start the map view's cell-raise animation: set the raise timer to 1 unless it
 * is already running. */
void StartMapViewRaiseTimer(void);

/* Stop the map view's cell-raise animation by clearing its raise timer. */
void ResetMapViewRaiseTimer(void);

/* Advance the map view's cell-raise animation by one frame, capping the timer at 8. */
void AdvanceMapViewRaiseTimer(void);

/* True while the map view shows a map order's effect highlight: the view has the
 * highlight enabled and the cells' raise timer has started. */
s32 IsOrderEffectHighlightActive(void);

void func_0207750c(void);

