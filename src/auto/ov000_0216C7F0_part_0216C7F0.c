/* Split from ov000_0216C7F0.c; original range 0x0216C7F0–0x0216CA8C. */
#include "common.h"
#include "ov000_ui.h"
#include "battle_map.h"
#include "ds3dsprite.h"

/* Deleting destructor of the army info window: restore its base vtable, destroy
 * the stat panel through its own vtable, free each of the seven icon animations
 * (its frame table first) and then the window itself. */
void *DeleteArmyInfoWindow(MapInfoWindow *window){
extern M2C_UNK gArmyInfoWindowVTable;
void MemFree(void *);
MapInfoIcon *icon;
window->vtable=&gArmyInfoWindowVTable;
icon=window->panel;
if(icon)(*(UiNodeVTable **)icon)->destroyFree(icon);
icon=window->icons[0];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[1];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[2];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[3];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[4];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[5];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[6];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
MemFree(window);
return window;
}

/* Non-deleting destructor of the army info window: restores the base vtable,
 * destroys the stat panel through its own vtable and frees each of the seven
 * icon animations (its frame table first), leaving the window itself allocated. */
void *ArmyInfoWindow_Destruct(MapInfoWindow *window){
extern M2C_UNK gArmyInfoWindowVTable;
void MemFree(void *);
MapInfoIcon *icon;
window->vtable=&gArmyInfoWindowVTable;
icon=window->panel;
if(icon)(*(UiNodeVTable **)icon)->destroyFree(icon);
icon=window->icons[0];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[1];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[2];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[3];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[4];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[5];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
icon=window->icons[6];if(icon){if(icon->frames)MemFree(icon->frames);MemFree(icon);}
return window;
}

/* Terrain kind (the low five bits of the cell's terrain byte) of the map cell at
 * (x, y). */
s32 GetCellTerrainKind(s32 x, s32 y) {
    extern s32 *gCurrentMap;
    s32 map;

    map = *gCurrentMap;
    return M2C_FIELD((map + (x + M2C_FIELD((map + (y * 2)), u16 *, MAP_ROW_OFFSETS))), u8 *, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
}

/* Maps the cell at (x,y) to the detailed terrain id the info window shows: certain
   tilesets turn impact/plain tiles into their own ids (32..41), otherwise the raw
   terrain kind is returned. */
s32 GetCellTerrainId(s32 x,s32 y);

/* Maps a detailed terrain id back to the map's terrain kind: the ids 32..41 that
 * GetCellTerrainId hands out for tilesets drawing their own graphics of a tile
 * collapse onto the kind they stand for, and every other id is a terrain kind
 * already and is returned unchanged. */
s32 GetTerrainKindFromInfoId(s32 terrainId);

/* The army that owns the property standing on the cell at (x, y): look the cell's
 * terrain byte up through the map's row offsets and ask which army owns it. */
s32 GetCellPropertyArmy(s32 x, s32 y);

/* The terrain defense stars of the cell at (x, y): the terrain kind's star count plus
 * the current player's defense bonus, in tenths of a star, divided into whole stars
 * and clamped to 0..4. */
s32 GetCellTerrainDefense(s32 x, s32 y);

/* Return the unit kind from the low six bits of its packed kind/owner byte. */
u32 GetUnitKind(u8 *unit);

/* Number of ten-HP segments a unit's health bar shows: none at 0 HP, otherwise
 * one per started group of ten (100 HP draws ten segments). */
s32 GetUnitHealthBarCount(void *unit);

/* Fuel of a battle-map unit: the seven low bits of its fuel byte
 * (MAP_UNIT_FUEL); a byte-identical copy of main's GetUnitFuel. */
u32 Ov000_GetUnitFuel(void *unit);

/* Ammo of a battle-map unit: the four bits above its health in the packed
 * health/ammo/capture word (MAP_UNIT_AMMO). */
u32 GetUnitAmmo(void *unit);

/* Base address of the status-panel tiles for unit `kind`: the start of the name
 * graphics file (block set 1) plus the kind's UNIT_KIND_STATS_STATUS_TILE block
 * index times 0x100 bytes.  The caller copies 256 bytes of panel from here. */
s32 GetUnitStatusTileBase(s32 kind);

/* Base of the 0x80-byte unit icon tile block for the current unit variant in the
 * unit icon tile table gUnitIconTiles. */
void *GetUnitIconTiles(void);

/* The 16-colour (32-byte) palette army `armyId` uses to tint its units; army ids
 * are 1-based, so id 1 is the first entry of the palette table. */
void *GetArmyPalette(s32 armyId);

/* Address of the terrain tile graphics for terrain `terrainId` in the loaded name
 * graphics file (block set 0): the terrain's three-byte index record gives, at +1,
 * the 0x200-byte tile block to add. The caller copies 512 bytes from here. */
s32 GetTerrainTileBase(s32 terrainId);

/* Address of the 256-byte terrain tile data block for terrain `terrainId`: the
 * terrain's three-byte index record gives the block index into the loaded terrain
 * tile data buffer.  The caller copies 256 bytes from here. */
void *GetTerrainTileData(s32 terrainId);

/* Address of the 32-byte palette for terrain `terrainId`'s `variant` (0 or 1) in
 * the loaded palette buffer: the terrain's three-byte record gives the palette
 * block, and each block holds the terrain's two palettes. The caller copies 32
 * bytes from here. */
void *GetTerrainPalette(s32 terrainId,s32 variant);

/* Return the 0x80-byte face-icon tile graphic for an army state: states 1..5 use
 * the first five blocks, state 0 (no army) the sixth, anything else has none. */
void *GetArmyStateTiles(u32 armyState);

/* Return the army icon palette for an army id: ids 1..4 use the first four
 * 16-colour palettes, id 0 (no army) the last one, anything else has none. */
void *GetArmyIconPalette(u32 armyId);

/* Point the resource loader back at the army info archive directory
 * ("/info/syogun_info") after loading a CO face or name file from elsewhere. */
void SetArmyInfoFileDirectory(void);

/* Reloads the selected army's CO face on the bottom screen: clears its VRAM
 * area, loads the face texture and palette into the alternate face page, fills
 * the 2x2 face tile map, positions the sprite bank and marks the layer dirty.
 * The battle UI's file directory is restored before the engine pointer is put
 * back. */
void ArmyInfo_DrawFaceMain(void);

/* Draw the selected CO portrait on the sub screen, or clear its panel when absent. */
void ArmyInfo_DrawFaceSub(void);

/* Load the selected CO's name graphic from shogun_name.narc into the sub screen
 * engine's texture VRAM, or clear that range while the CO has no name file. */
void ArmyInfo_RefreshNameGraphic(void);

/* Load the selected player's army-state icon graphic (from its record's army
 * state byte) and that army's palette into the sub screen's texture VRAM, so the
 * army info window shows the player's state icon. */
void ArmyInfo_RefreshStateIcon(void);

/* Draw the selected player's army state label into the sub screen texture. */
void ArmyInfo_RefreshStateLabel(void);

