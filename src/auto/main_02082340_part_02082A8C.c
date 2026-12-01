/* Split from main_02082340.c; original range 0x02082A8C–0x02082B78. */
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
void Configure3DSpriteLayer(s32 layer, SpriteAttr *attr);
#pragma scheduling on
/* Reset the current 3D sprite engine's bank for its layers: clear the bank flags
 * and the four layer tile words, clear both 3-bit fields of the flags word at
 * bank+0x02 (DS3D_BANK_MODE_WORD), and rebuild both layer matrices from the
 * default transform. */
void Reset3DSpriteLayerRegisters(void);

/* Reset the current 3D sprite engine's layer configuration: clear the five
   screen-mode bits and the four layer attribute words, clear the low bits of the
   bank mode word, and restore both layer transforms to the default. */
void Reset3DSpriteLayers(void);

/* Clear the quad corner offset of all four layers in the current 3D sprite
 * engine's bank, so each layer sits on the bank origin. */
void Reset3DSpriteCorners(void);

/* Clear every mode, layer-select and split-row setting of the current 3D
 * sprite engine's bank, leaving it with no layers configured. */
void Reset3DSpriteBankState(void);

/* Resets the current 3D sprite engine's sprite queues and status flags. */
void Reset3DSpriteEngineState(void);

#pragma scheduling off
void Build3DSpriteTransform(void *arg0, void *arg1) {
s32 Divide(s32,s16);
extern s16 gSinCosTable[];
void *out=arg1; void *in=arg0;
s32 x,y,dx,dy,index,sine,cosine,a,b;
index=((s32)(u16)(M2C_FIELD(in,u16 *,0x10)<<8)>>4)*2;
cosine=gSinCosTable[index+1]<<8;
x=M2C_FIELD(in,s32 *,0); y=M2C_FIELD(in,s32 *,4);
dx=x-M2C_FIELD(in,s16 *,8);dy=y-M2C_FIELD(in,s16 *,10);
M2C_FIELD(out,s16 *,0)=Divide(cosine,M2C_FIELD(in,s16 *,12))>>4;
sine=gSinCosTable[index]<<8;
M2C_FIELD(out,s16 *,2)=Divide(sine,M2C_FIELD(in,s16 *,12))>>4;
M2C_FIELD(out,s16 *,4)=(-Divide(sine,M2C_FIELD(in,s16 *,14)))>>4;
M2C_FIELD(out,s16 *,6)=Divide(cosine,M2C_FIELD(in,s16 *,14))>>4;
b=dy-y;a=dx-x;
M2C_FIELD(out,s32 *,8)=M2C_FIELD(out,s16 *,0)*a+M2C_FIELD(out,s16 *,2)*b+(x<<8);
M2C_FIELD(out,s32 *,12)=M2C_FIELD(out,s16 *,4)*a+M2C_FIELD(out,s16 *,6)*b+(y<<8);
}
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

