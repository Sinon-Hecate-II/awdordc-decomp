/* Split from main_02082340.c; original range 0x02082B78–0x02083320. */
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
void Build3DSpriteTransform(void *arg0, void *arg1);
/* Restore both display banks, layers, windows and brightness to their defaults. */
void Reset3DSpriteDisplayState(void) {
    extern void *g3DSpriteBankMain;
    extern void *g3DSpriteBankSub;
    extern void **gCur3DSpriteEngine;
    extern void **g3DSpriteEngineSub;
    extern void **g3DSpriteEngineMain;
    u16 *volatile objMapping;
    u16 *volatile objBoundary;
    void **savedEngine;
    s32 engineIndex;

    ((DS3DSpriteBank *)g3DSpriteBankMain)->displayMode = DS3D_DISPLAY_GRAPHICS;
    ((DS3DSpriteBank *)g3DSpriteBankSub)->displayMode = DS3D_DISPLAY_GRAPHICS;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) = (M2C_FIELD(g3DSpriteBankMain, u16 *, 4) & ~1) | 1;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) &= ~2;
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) &= ~4;
    objMapping = *gCur3DSpriteEngine;
    *objMapping = *objMapping & ~DS3D_BANK_OBJ_1D;
    objBoundary = *gCur3DSpriteEngine;
    *objBoundary = *objBoundary & ~DS3D_BANK_OBJ_BOUNDARY_MASK;
    savedEngine = gCur3DSpriteEngine;
    for (engineIndex = 0; engineIndex < 2; engineIndex++) {
        gCur3DSpriteEngine = engineIndex == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        Reset3DSpriteLayerRegisters();
        Reset3DSpriteCorners();
        Reset3DSpriteBankState();
        Reset3DSpriteEngineState();
        ((DS3DSpriteBank *)*gCur3DSpriteEngine)->brightness = 0;
    }
    gCur3DSpriteEngine = savedEngine;
}

/* Release every VRAM bank grant the display purposes hold - main and sub
 * background, OBJ and their extended palettes, and the 3D texture areas - so the
 * banks go back to the allocator for the next display setup. */
void GX_ReleaseBankGrants(void) {
    M2C_UNK GX_ReleaseBankGrantForBG();
    M2C_UNK GX_ReleaseBankGrantForOBJ();
    M2C_UNK GX_ReleaseBankGrantForBGExtPalette();
    M2C_UNK GX_ReleaseBankGrantForObjExtPalette();
    M2C_UNK GX_ReleaseBankGrantForTex();
    M2C_UNK GX_ReleaseBankGrantForOBJExtPltt();
    M2C_UNK GX_ReleaseBankGrantForSubBG();
    M2C_UNK GX_ReleaseBankGrantForSubOBJ();
    M2C_UNK GX_ReleaseBankGrantForBGExtPlttSub();
    M2C_UNK GX_ReleaseBankGrantForOBJExtPlttSub();
    GX_ReleaseBankGrantForBG();
    GX_ReleaseBankGrantForOBJ();
    GX_ReleaseBankGrantForBGExtPalette();
    GX_ReleaseBankGrantForObjExtPalette();
    GX_ReleaseBankGrantForTex();
    GX_ReleaseBankGrantForOBJExtPltt();
    GX_ReleaseBankGrantForSubBG();
    GX_ReleaseBankGrantForSubOBJ();
    GX_ReleaseBankGrantForBGExtPlttSub();
    GX_ReleaseBankGrantForOBJExtPlttSub();
}

/* Give every VRAM bank back to the allocator, then assign the banks the 3D
 * sprite engine lays out: texture in A, main BG in B, sub BG in C, sub OBJ in D,
 * OBJ in E, OBJ extended palette in F, BG extended palette in G, sub BG
 * extended palette in H and sub OBJ extended palette in I. */
void Set3DSpriteVramBanks(void) {
    M2C_UNK GX_SetBankForBG(M2C_UNK);
    M2C_UNK GX_SetBankForOBJ(M2C_UNK);
    M2C_UNK GX_SetBankForBGExtPalette(M2C_UNK);
    M2C_UNK GX_SetBankForTex(M2C_UNK);
    M2C_UNK GX_SetBankForOBJExtPltt(M2C_UNK);
    M2C_UNK GX_SetBankForSubBG(M2C_UNK);
    M2C_UNK GX_SetBankForSubOBJ(M2C_UNK);
    M2C_UNK GX_SetBankForBGExtPlttSub(M2C_UNK);
    M2C_UNK GX_SetBankForOBJExtPlttSub(M2C_UNK);
    GX_ReleaseBankGrants();
    GX_SetBankForTex(VRAM_BANK_A);
    GX_SetBankForBG(VRAM_BANK_B);
    GX_SetBankForSubBG(VRAM_BANK_C);
    GX_SetBankForSubOBJ(VRAM_BANK_D);
    GX_SetBankForOBJ(VRAM_BANK_E);
    GX_SetBankForOBJExtPltt(VRAM_BANK_F);
    GX_SetBankForBGExtPalette(VRAM_BANK_G);
    GX_SetBankForBGExtPlttSub(VRAM_BANK_H);
    GX_SetBankForOBJExtPlttSub(VRAM_BANK_I);
}

/* Initialise both 3DS-sprite engines: select the main engine as the current one,
   give each engine its sprite bank, texture address, OAM/sprite buffers and
   offset fields, clear its OAM buffer and per-engine offsets, then install the
   two engines' sprite list pointers. */
void func_02082d08(void) {
    void MI_CpuFill32(s32, s32, s32);
    extern void **gCur3DSpriteEngine;
    extern void **g3DSpriteEngineMain;
    extern void *g3DSpriteBankMain;
    extern void *g3DSpriteBankSub;
    extern void **g3DSpriteEngineSub;
    extern u8 gMainSpriteOamBuffer[];
    extern u8 data_0214e8dc[];
    extern u8 data_0214e0dc[];
    extern u8 data_0214d2dc[];
    extern u8 gSubSpriteOamBuffer[];
    extern u8 data_0214e4dc[];
    extern u8 data_0214dcdc[];
    extern u8 data_0214c8dc[];
    extern u8 data_0214c2d4[];
    extern u8 data_0214c5d8[];
    extern u8 data_0214c20c[];
    extern u8 data_0214c270[];

    gCur3DSpriteEngine = g3DSpriteEngineMain;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->bank = g3DSpriteBankMain;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->textureAddr = 0x06400000;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->oamBuffer = (void *)gMainSpriteOamBuffer;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->oamEntries = (u16 *)data_0214e8dc;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->spriteSrc = (u16 *)data_0214e0dc;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->sprites = (void *)data_0214d2dc;
    MI_CpuFill32(0, (s32)((DS3DSpriteEngine *)g3DSpriteEngineMain)->oamBuffer, 0x400);
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->offsetX = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->offsetY = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->filler_40 = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->filler_42 = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->filler_44 = 0;

    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->bank = g3DSpriteBankSub;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->textureAddr = 0x06600000;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->oamBuffer = (void *)gSubSpriteOamBuffer;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->oamEntries = (u16 *)data_0214e4dc;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->spriteSrc = (u16 *)data_0214dcdc;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->sprites = (void *)data_0214c8dc;
    MI_CpuFill32(0, (s32)((DS3DSpriteEngine *)g3DSpriteEngineSub)->oamBuffer, 0x400);
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->offsetX = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->offsetY = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->filler_40 = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->filler_42 = 0;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->filler_44 = 0;

    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->filler_50 = (void *)data_0214c2d4;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->filler_50 = (void *)data_0214c5d8;
    ((DS3DSpriteEngine *)g3DSpriteEngineMain)->filler_54 = (void *)data_0214c20c;
    ((DS3DSpriteEngine *)g3DSpriteEngineSub)->filler_54 = (void *)data_0214c270;
}

/* Copy `size` bytes of a buffer straight into the current 3D sprite engine's BG
 * extended palette: the main engine's when it is current, the sub engine's
 * otherwise, at the given palette slot and byte offset. */
void UploadBGExtPalette(s32 src, s32 paletteSlot, s32 offset, s32 size) {
    extern void **gCur3DSpriteEngine;
    extern void **g3DSpriteEngineMain;
    void DC_FlushRange(s32, s32);
    void GX_BeginLoadBGExtPltt(void);
    void GX_LoadBGExtPltt(s32, s32, s32);
    void GX_EndLoadBGExtPltt(void);
    void GX_BeginLoadBGExtPlttSub(void);
    void GX_LoadBGExtPlttSub(s32, s32, s32);
    void GX_EndLoadBGExtPlttSub(void);
    s32 isMainEngine;
    DC_FlushRange(src, size);
    if (gCur3DSpriteEngine == g3DSpriteEngineMain) isMainEngine = 1; else isMainEngine = 0;
    if (isMainEngine & 255) {
        GX_BeginLoadBGExtPltt();
        GX_LoadBGExtPltt(src, offset + (paletteSlot << 13), size);
        GX_EndLoadBGExtPltt();
    } else {
        GX_BeginLoadBGExtPlttSub();
        GX_LoadBGExtPlttSub(src, offset + (paletteSlot << 13), size);
        GX_EndLoadBGExtPlttSub();
    }
}

/* Whether map `mapId` can be played in the current session: with no link
 * session the link-only custom map slots are unavailable, and with one the map
 * must seat at least as many players as the session.  A campaign map slot must
 * hold a playable map record. */
s32 IsMapValidForSession(s32 mapId) {
    s32 IsLinkSessionActive();
    s32 GetSessionPlayerCount();
    s32 IsCampaignMapRecordPlayable(s32);
    s32 GetMapPlayerCount(u16);
    s32 players;

    if (IsLinkSessionActive() == 0) {
        if ((mapId >= MAP_CUSTOM_FIRST) && (mapId < MAP_CUSTOM_LINK_END) && (mapId >= MAP_CUSTOM_LOCAL_END)) {
            return 0;
        }
        goto campaign_check;
    }
    players = GetMapPlayerCount((u16) mapId);
    if (players < GetSessionPlayerCount()) {
        return 0;
    }
campaign_check:
    if ((mapId >= MAP_CUSTOM_FIRST) && (mapId < MAP_CUSTOM_LINK_END) && (IsCampaignMapRecordPlayable(mapId) == 0)) {
        return 0;
    }
    return 1;
}

/* The map icon kind of a map-data category (a MapData_GetCategory slot): the
 * six built-in categories map to kinds 1 to 6, and the custom category to
 * MAP_KIND_CUSTOM, whose icon then depends on the map's player count. */
s32 MapDataCategoryToMapKind(u32 category) {
    switch (category) {
    case 0: return 1;
    case 2: return 3;
    case 1: return 2;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return MAP_KIND_CUSTOM;
    default: return 0;
    }
}

/* Maps a map-list category (a slot of the map-selection list, MAP_LIST_*) to the
 * map-data category (MapData_GetCategory) its maps are drawn from: the first six
 * list slots are the six data categories in order, and every custom-map list slot
 * uses the custom category. */
s32 MapListCategoryToDataCategory(u32 listCategory) {
    switch (listCategory) {
    case 2: return 1;
    case 4: return 3;
    case 1: return 0;
    case 5: return 4;
    case 6: return 5;
    case 3: return 2;
    case MAP_LIST_CUSTOM:
    case MAP_LIST_LINK_CUSTOM_FIRST:
    case 9:
    case 10:
    case 11:
        return MAP_DATA_CATEGORY_CUSTOM;
    default: return 0;
    }
}

/* Map-list icon kind of `mapId`: the kind of its map-data category, or for a
 * custom map the custom kind, plus its player count when its record is playable. */
u8 GetMapListIconKind(u16 mapId){
s32 MapData_GetCategory(void);s32 IsCampaignMapRecordPlayable(s32);s32 GetMapPlayerCount(u16);
u8 kind=MapDataCategoryToMapKind(MapData_GetCategory());
if(kind!=MAP_KIND_CUSTOM)return kind;
if(!IsCampaignMapRecordPlayable(mapId))return MAP_KIND_CUSTOM;
return GetMapPlayerCount(mapId)+MAP_KIND_CUSTOM;
}

#pragma opt_common_subs off
/* Build the available map categories, or a single list of local custom-map slots. */
void BuildMapSelectionLists(u32 mode, MapSelectionLists *lists, s32 playerCount) {
    s32 IsLinkSessionActive(void);
    void BuildMapSelectionCategory(void *, s32, s32);
    s32 category;
    u8 mapCount = 0;

    lists->count = 0;
    switch (mode) {
    case 0:
    case 8:
        for (category = 2; category < MAP_LIST_CATEGORY_END; category++) {
            if (!IsLinkSessionActive()) {
                if (category < MAP_LIST_LINK_CUSTOM_FIRST || category > 11) goto process;
                goto next;
            } else if (category == MAP_LIST_CUSTOM) goto next;
        process:
            if (mode == 8 && category == MAP_LIST_CUSTOM) continue;
            BuildMapSelectionCategory((void *)lists + (lists->count << 9), (u8)category, playerCount);
            if (M2C_FIELD((void *)lists + (lists->count << 9), u8 *, MAP_LIST_COUNT_OFFSET)) lists->count++;
        next:;
        }
        break;
    case 6:
    case 7:
    case 9:
        lists->count = 1;
        for (category = MAP_CUSTOM_FIRST; category < MAP_CUSTOM_LOCAL_END; category++) {
            M2C_FIELD(lists, u16 *, mapCount * 2) = category;
            mapCount++;
        }
        M2C_FIELD(lists, u8 *, MAP_LIST_COUNT_OFFSET) = mapCount;
        M2C_FIELD(lists, u8 *, MAP_LIST_CATEGORY_OFFSET) = MAP_LIST_CUSTOM;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}
#pragma opt_common_subs reset
/* Fills one map-list category block with the ids the current session may pick:
 * every selectable map of the category's map-record type and the requested player
 * count, and outside the campaign range only the maps of this category's link
 * block.  Stores the category at +0x1fe and the number of ids at +0x1ff. */
void BuildMapSelectionCategory(void *categoryBlock,s32 listCategory,s32 playerCount){
s32 IsLinkSessionActive(void);s32 IsMapInLinkCategory(s32,s32);
s32 count=0; s32 mapId; s32 limit; u8 mapCategory;
M2C_FIELD(categoryBlock,u8 *,MAP_LIST_CATEGORY_OFFSET)=listCategory;
mapCategory=MapListCategoryToDataCategory(listCategory);
if(IsLinkSessionActive())limit=MAP_CUSTOM_LINK_END;else limit=MAP_CUSTOM_LOCAL_END;
mapId=0;while(mapId<limit){if(IsMapSelectable(mapId,mapCategory,playerCount)){if(mapId<MAP_CUSTOM_FIRST || mapId>=MAP_CUSTOM_LINK_END || IsMapInLinkCategory(mapId,listCategory)){((u16 *)categoryBlock)[count]=mapId;count++;}}mapId++;}
M2C_FIELD(categoryBlock,u8 *,MAP_LIST_COUNT_OFFSET)=count;
}

/* Whether map `mapId` can be picked in the current session: it must belong to the
   requested map-data category, be valid for the session, have the requested number
   of players (when one is asked for), and outside a link session a category-2 map
   must also be flagged available in the map list. */
s32 IsMapSelectable(s32 mapId,s32 dataCategory,s32 playerCount){
s32 MapData_GetCategory(void);s32 IsLinkSessionActive(void);s32 IsMapListFlagSet(s32);s32 GetMapPlayerCount(u16);
if(dataCategory!=MapData_GetCategory())return 0;
if(!IsMapValidForSession(mapId))return 0;
if(playerCount && playerCount!=GetMapPlayerCount((u16)mapId))return 0;
if(!IsLinkSessionActive() && dataCategory==2){if(!IsMapListFlagSet(mapId))return 0;}
return 1;
}

