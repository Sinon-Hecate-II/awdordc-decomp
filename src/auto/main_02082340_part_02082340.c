/* Split from main_02082340.c; original range 0x02082340–0x02082A8C. */
#include "common.h"
#include "ds3dsprite.h"
#include "map_selection.h"
#include "gx.h"
typedef MapSelectionLists Lists020830;

/* Packed attributes of one 3D sprite layer, as passed to Configure3DSpriteLayer.
 * Field names are the bit offsets: f0 texture VRAM bank (4 bits), f4 palette
 * (5), f9 layer size class (2), f11 two tile-map type bits the layer copies,
 * then f13/f14 single flag bits; f15 is unused. */
typedef struct { u16 f0:4; u16 f4:5; u16 f9:2; u16 f11:2; u16 f13:1; u16 f14:1; u16 f15:1; } SpriteAttr;
/* Tile-map entry the 3D sprite engine keeps for every layer; names are the bit
 * offsets. f2 is the texture VRAM bank, f8 the palette index and f14 the size
 * class; f0/f6/f7/f13 are type and flag bits. */
typedef struct { u16 f0:2; u16 f2:4; u16 f6:1; u16 f7:1; u16 f8:5; u16 f13:1; u16 f14:2; } SpriteTile;
/* The engine's first entry has its own layout: f0 is the bank mode. */
typedef struct { u16 f0:3; u16 f3:13; } SpriteHead;

#pragma scheduling off
/* Configures one 3D sprite layer from its packed attribute word: texture VRAM
 * bank, palette, size class and tile-map flags, then uploads the layer's tile
 * buffer to the layer's VRAM window. */
void Configure3DSpriteLayer(s32 layer, SpriteAttr *attr) {
    void MI_CpuFill32(s32, s32, s32);
    void MI_CpuCopy32(s32, s32, s32);
    extern void **gCur3DSpriteEngine;
    extern void **g3DSpriteEngineMain;
    u8 onMain;
    u32 vramBase;
    s32 size;
    u32 src;

    if (gCur3DSpriteEngine == g3DSpriteEngineMain) onMain = 1; else onMain = 0;
    if (onMain == 1) vramBase = 0x06000000; else vramBase = 0x06200000;
    Set3DSpriteLayerBank(layer, (u8)attr->f0);
    Set3DSpriteLayerPalette(layer, (u8)attr->f4);
    Set3DSpriteLayerSize(layer, (u8)attr->f9);
    ((SpriteTile *)((u8 *)*gCur3DSpriteEngine + 6))[layer].f0 = attr->f11;
    ((SpriteTile *)((u8 *)*gCur3DSpriteEngine + 6))[layer].f7 = attr->f13;
    ((SpriteTile *)((u8 *)*gCur3DSpriteEngine + 6))[layer].f13 = attr->f14;
    MI_CpuFill32(0, M2C_FIELD(gCur3DSpriteEngine + layer, s32 *, 0xc), 0x40);
    Clear3DSpriteLayer(layer);
    size = Get3DSpriteLayerSize((u8)((SpriteHead *)*gCur3DSpriteEngine)->f0, layer);
    src = vramBase + ((u32)((volatile SpriteTile *)((u8 *)*gCur3DSpriteEngine + 6))[layer].f8 << 11);
    MI_CpuCopy32(M2C_FIELD(gCur3DSpriteEngine + layer, volatile s32 *, 0x20), src, size);
}
#pragma scheduling on
/* Reset the current 3D sprite engine's bank for its layers: clear the bank flags
 * and the four layer tile words, clear both 3-bit fields of the flags word at
 * bank+0x02 (DS3D_BANK_MODE_WORD), and rebuild both layer matrices from the
 * default transform. */
void Reset3DSpriteLayerRegisters(void) {
    void Build3DSpriteTransform(void *, void *);
    extern void **gCur3DSpriteEngine;
    extern u8 sSpriteTransformDefault[];
    u16 * volatile modeWord0;
    u16 * volatile modeWord1;

    ((u16 *)*gCur3DSpriteEngine)[0] = 0;
    ((u16 *)*gCur3DSpriteEngine)[3] = 0;
    ((u16 *)*gCur3DSpriteEngine)[4] = 0;
    ((u16 *)*gCur3DSpriteEngine)[5] = 0;
    ((u16 *)*gCur3DSpriteEngine)[6] = 0;

    modeWord0 = (u16 *)*gCur3DSpriteEngine + 1;
    *modeWord0 = *modeWord0 & ~7;

    modeWord1 = (u16 *)*gCur3DSpriteEngine + 1;
    *modeWord1 = *modeWord1 & ~0x38;

    Build3DSpriteTransform(sSpriteTransformDefault, (u8 *)*gCur3DSpriteEngine + 0x14);
    Build3DSpriteTransform(sSpriteTransformDefault, (u8 *)*gCur3DSpriteEngine + 0x24);
}

/* Reset the current 3D sprite engine's layer configuration: clear the five
   screen-mode bits and the four layer attribute words, clear the low bits of the
   bank mode word, and restore both layer transforms to the default. */
void Reset3DSpriteLayers(void){
void Build3DSpriteTransform(void *,void *);extern void **gCur3DSpriteEngine;extern u8 sSpriteTransformDefault[];
u16 *volatile mode0;u16 *volatile mode1;u16 *volatile mode2;u16 *volatile mode3;u16 *volatile mode4;u16 *volatile bankMode;u16 *volatile bankMode2;
mode0=*gCur3DSpriteEngine;*mode0=*mode0&~DS3D_BANK_MODE0;
mode1=*gCur3DSpriteEngine;*mode1=*mode1&~DS3D_BANK_MODE1;
mode2=*gCur3DSpriteEngine;*mode2=*mode2&~DS3D_BANK_MODE2;
mode3=*gCur3DSpriteEngine;*mode3=*mode3&~DS3D_BANK_MODE3;
mode4=*gCur3DSpriteEngine;*mode4=*mode4&~DS3D_BANK_MODE4;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,DS3D_BANK_LAYER_TILE0)=0;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,DS3D_BANK_LAYER_TILE1)=0;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,DS3D_BANK_LAYER_TILE2)=0;
M2C_FIELD(*gCur3DSpriteEngine,u16 *,DS3D_BANK_LAYER_TILE3)=0;
bankMode=(u16 *)*gCur3DSpriteEngine+1;*bankMode=*bankMode&~7;
bankMode2=(u16 *)*gCur3DSpriteEngine+1;*bankMode2=*bankMode2&~0x38;
Build3DSpriteTransform(sSpriteTransformDefault,(u8 *)*gCur3DSpriteEngine+0x14);
Build3DSpriteTransform(sSpriteTransformDefault,(u8 *)*gCur3DSpriteEngine+0x24);
}

/* Clear the quad corner offset of all four layers in the current 3D sprite
 * engine's bank, so each layer sits on the bank origin. */
void Reset3DSpriteCorners(void) {
    extern void **gCur3DSpriteEngine;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_X(0)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_Y(0)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_X(1)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_Y(1)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_X(2)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_Y(2)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_X(3)) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_CORNER_Y(3)) = 0;
}

/* Clear every mode, layer-select and split-row setting of the current 3D
 * sprite engine's bank, leaving it with no layers configured. */
void Reset3DSpriteBankState(void) {
    extern void **gCur3DSpriteEngine;
    u16 *volatile oamC0;
    u16 *volatile oam1;
    u16 *volatile oam2;
    u16 *volatile oam4;
    u16 *volatile oam8;
    u16 *volatile oam10;
    u16 *volatile oam20;
    u16 *volatile oam100;
    u16 *volatile oam200;
    u16 *volatile oam400;
    u16 *volatile oam800;
    u16 *volatile oam1000;
    u16 *volatile oam2000;

    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr = 0;
    oamC0 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oamC0 = *oamC0 & ~0xC0;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->rowsAbove = 0;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->rowsBelow = 0;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->filler_53 = 0;
    oam1 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam1 = *oam1 & ~0x1;
    oam2 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam2 = *oam2 & ~0x2;
    oam4 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam4 = *oam4 & ~0x4;
    oam8 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam8 = *oam8 & ~0x8;
    oam10 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam10 = *oam10 & ~0x10;
    oam20 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam20 = *oam20 & ~0x20;
    oam100 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam100 = *oam100 & ~0x100;
    oam200 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam200 = *oam200 & ~0x200;
    oam400 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam400 = *oam400 & ~0x400;
    oam800 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam800 = *oam800 & ~0x800;
    oam1000 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam1000 = *oam1000 & ~0x1000;
    oam2000 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam2000 = *oam2000 & ~0x2000;
}

/* Resets the current 3D sprite engine's sprite queues and status flags. */
void Reset3DSpriteEngineState(void) {
    extern void **gCur3DSpriteEngine;
    u16 *volatile a;
    u16 *volatile b;
    u16 *volatile c;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0xE) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x10) = 0;
    a = *gCur3DSpriteEngine;
    *a = *a & ~0x200;
    b = *gCur3DSpriteEngine;
    *b = *b & ~0x400;
    c = *gCur3DSpriteEngine;
    *c = *c & ~0x800;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x48) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x4A) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x49) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x4B) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x4C) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x4E) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x4D) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u8 *, 0x4F) = 0;
}

#pragma scheduling off
void Build3DSpriteTransform(void *arg0, void *arg1);
/* Restore both display banks, layers, windows and brightness to their defaults. */
void Reset3DSpriteDisplayState(void);

/* Release every VRAM bank grant the display purposes hold - main and sub
 * background, OBJ and their extended palettes, and the 3D texture areas - so the
 * banks go back to the allocator for the next display setup. */
void GX_ReleaseBankGrants(void);

/* Give every VRAM bank back to the allocator, then assign the banks the 3D
 * sprite engine lays out: texture in A, main BG in B, sub BG in C, sub OBJ in D,
 * OBJ in E, OBJ extended palette in F, BG extended palette in G, sub BG
 * extended palette in H and sub OBJ extended palette in I. */
void Set3DSpriteVramBanks(void);

/* Initialise both 3DS-sprite engines: select the main engine as the current one,
   give each engine its sprite bank, texture address, OAM/sprite buffers and
   offset fields, clear its OAM buffer and per-engine offsets, then install the
   two engines' sprite list pointers. */
void func_02082d08(void);

/* Copy `size` bytes of a buffer straight into the current 3D sprite engine's BG
 * extended palette: the main engine's when it is current, the sub engine's
 * otherwise, at the given palette slot and byte offset. */
void UploadBGExtPalette(s32 src, s32 paletteSlot, s32 offset, s32 size);

/* Whether map `mapId` can be played in the current session: with no link
 * session the link-only custom map slots are unavailable, and with one the map
 * must seat at least as many players as the session.  A campaign map slot must
 * hold a playable map record. */
s32 IsMapValidForSession(s32 mapId);

/* The map icon kind of a map-data category (a MapData_GetCategory slot): the
 * six built-in categories map to kinds 1 to 6, and the custom category to
 * MAP_KIND_CUSTOM, whose icon then depends on the map's player count. */
s32 MapDataCategoryToMapKind(u32 category);

/* Maps a map-list category (a slot of the map-selection list, MAP_LIST_*) to the
 * map-data category (MapData_GetCategory) its maps are drawn from: the first six
 * list slots are the six data categories in order, and every custom-map list slot
 * uses the custom category. */
s32 MapListCategoryToDataCategory(u32 listCategory);

/* Map-list icon kind of `mapId`: the kind of its map-data category, or for a
 * custom map the custom kind, plus its player count when its record is playable. */
u8 GetMapListIconKind(u16 mapId);

#pragma opt_common_subs off
/* Build the available map categories, or a single list of local custom-map slots. */
void BuildMapSelectionLists(u32 mode, MapSelectionLists *lists, s32 playerCount);
#pragma opt_common_subs reset
/* Fills one map-list category block with the ids the current session may pick:
 * every selectable map of the category's map-record type and the requested player
 * count, and outside the campaign range only the maps of this category's link
 * block.  Stores the category at +0x1fe and the number of ids at +0x1ff. */
void BuildMapSelectionCategory(void *categoryBlock,s32 listCategory,s32 playerCount);

/* Whether map `mapId` can be picked in the current session: it must belong to the
   requested map-data category, be valid for the session, have the requested number
   of players (when one is asked for), and outside a link session a category-2 map
   must also be flagged available in the map list. */
s32 IsMapSelectable(s32 mapId,s32 dataCategory,s32 playerCount);

