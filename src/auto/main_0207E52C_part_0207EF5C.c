/* Split from main_0207E52C.c; original range 0x0207EF5C–0x0207F460. */
#include "common.h"
#include "battle_map.h"
typedef struct { s32 values[4]; } TerrainVariants7E52;
typedef struct { s16 x,y,z; } TerrainOffset7E52;
typedef struct { TerrainOffset7E52 values[4]; } TerrainNeighbors7E52;

#pragma opt_lifetimes off
#pragma opt_instruction_scheduling off
s32 func_0207e52c(s32 x,s32 y);
#pragma opt_instruction_scheduling reset
#pragma opt_lifetimes reset
/* Returns the autotile variant a map cell's terrain class draws with: class 0x34
 * always reports variant 5, otherwise the class's flags pick the single-tile,
 * connected or edge variant family (0 when the class uses none of them). */
s32 GetTerrainClassVariant(s32 x, s32 y, s32 terrainClass) {
    s32 GetTerrainConnectionVariant(s32, s32);
    s32 GetTerrainEdgeVariant(s32, s32);
    s32 GetTerrainVariant1(s32, s32);
    extern M2C_UNK gTerrainClassFlags;
    u16 flags;
    flags = (u16)M2C_FIELD(&gTerrainClassFlags, u32 *, terrainClass * 8);
    if (terrainClass == 0x34) return 5;
    if (flags & TERRAIN_CLASS_VARIANT1) return GetTerrainVariant1(x, y);
    if (flags & TERRAIN_CLASS_CONNECTED) return GetTerrainConnectionVariant(x, y);
    if (!(flags & TERRAIN_CLASS_EDGE)) return 0;
    return GetTerrainEdgeVariant(x, y);
}

/* Maps a tileset tile id to the packed terrain value kept per map cell: the
 * terrain type is in the low five bits, variant/owner bits above it. */
s32 GetTerrainValueForTile(s32 tileId) {
    switch(tileId) {
    case 0x1: return 0x1;
    case 0x3: return 0x8;
    case 0x6: return 0x2;
    case 0x2: return 0x5;
    case 0x7: return 0xb;
    case 0x27: return 0xa;
    case 0x20: return 0x4;
    case 0x21: return 0x3;
    case 0x22: return 0x9;
    case 0x23: return 0x7;
    case 0x24: return 0xd;
    case 0x25: return 0xe;
    case 0x168: return 0xc;
    case 0x142: return 0x1b;
    case 0x162: return 0x1c;
    case 0x146: return 0x3b;
    case 0x166: return 0x3c;
    case 0x181: return 0x6;
    case 0x1a1: return 0x1a;
    case 0x180: return 0x18;
    case 0x1c0: return 0xf;
    case 0x1c5: return 0x2f;
    case 0x1ca: return 0x4f;
    case 0x1cf: return 0x6f;
    case 0x1d4: return 0x8f;
    case 0x1c1: return 0x11;
    case 0x1c6: return 0x31;
    case 0x1cb: return 0x51;
    case 0x1d0: return 0x71;
    case 0x1d5: return 0x91;
    case 0x1c2: return 0x10;
    case 0x1c7: return 0x30;
    case 0x1cc: return 0x50;
    case 0x1d1: return 0x70;
    case 0x1d6: return 0x90;
    case 0x1c3: return 0x12;
    case 0x1c8: return 0x32;
    case 0x1cd: return 0x52;
    case 0x1d2: return 0x72;
    case 0x1d7: return 0x92;
    case 0x1c4: return 0x13;
    case 0x1c9: return 0x33;
    case 0x1ce: return 0x53;
    case 0x1d3: return 0x73;
    case 0x1d8: return 0x93;
    case 0x1b9: return 0x16;
    case 0x1ba: return 0x36;
    case 0x1bb: return 0x56;
    case 0x1bc: return 0x76;
    case 0x1bd: return 0x96;
    case 0x1d9: return 0x17;
    case 0x1da: return 0x37;
    case 0x1db: return 0x57;
    case 0x1dc: return 0x77;
    case 0x1dd: return 0x97;
    case 0x179: return 0x14;
    case 0x17a: return 0x34;
    case 0x17b: return 0x54;
    case 0x17c: return 0x74;
    case 0x17d: return 0x94;
    case 0x199: return 0x15;
    case 0x19a: return 0x35;
    case 0x19b: return 0x55;
    case 0x19c: return 0x75;
    case 0x19d: return 0x95;
    default: return 1;
    }
}

