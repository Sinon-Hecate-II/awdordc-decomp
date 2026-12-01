/* Split from ov007_02216C94.c; original range 0x02216E08–0x02217110. */
#include "common.h"
#include "battle_map.h"
#include "ov007_map_editor.h"

typedef struct MapPoint { s16 x, y; } MapPoint;
typedef struct MapScan { u8 pad0[0xa10]; u16 cells[0x16a4]; u16 rows[0xcf6]; u16 width, height; } MapScan;

/* Pick two well-separated interior locations for the two sides (first and second headquarters/spawn points). */
void func_ov007_02216c94(M2C_UNK *first, M2C_UNK *second);

M2C_UNK func_ov007_02216e08(M2C_UNK *arg0, M2C_UNK *arg1, M2C_UNK *out_a, M2C_UNK *out_b, M2C_UNK *out_c) {
    s32 Map_RandomScaledValue(s32, s32);
    s32 PickRandomTileNear(s32 *, s32 *, s32, void *, s32);
    s32 func_ov007_02215f6c(s32 *, s32 *, s32, s16 *, s16 *, s32);
    M2C_UNK Map_SetCellTile(s32, s32, s32);

    s32 x, y;
    s32 saved;
    s32 count;
    s32 mode;

    ((s16 *)out_c)[0] = (s16)0xff;
    ((s16 *)out_b)[0] = (s16)0xff;
    ((s16 *)out_a)[0] = (s16)0xff;
    count = 0;
    for (mode = 0; mode < 5; mode++) {
        switch (mode) {
            case 0: count = Map_RandomScaledValue(0, 5); break;
            case 1: count = Map_RandomScaledValue(3, 5); break;
            case 2: count = Map_RandomScaledValue(3, 7); break;
            case 3: count = Map_RandomScaledValue(0, 5); break;
            case 4: count = Map_RandomScaledValue(0, 3); break;
        }
        saved = 0;
        if (count <= 0) continue;
        do {
            switch (mode) {
            case 0:
                if (!PickRandomTileNear(&x, &y, 1, arg0, 10)) goto done_inner;
                Map_SetCellTile(x, y, 0x1c7);
                if (!PickRandomTileNear(&x, &y, 1, arg1, 10)) goto done_inner;
                Map_SetCellTile(x, y, 0x1cc);
                break;
            case 1:
                if (!PickRandomTileNear(&x, &y, 1, arg0, 8)) goto done_inner;
                Map_SetCellTile(x, y, 0x1c2);
                ((s16 *)out_a)[0] = (s16)x; ((s16 *)out_a)[1] = (s16)y;
                if (!PickRandomTileNear(&x, &y, 1, arg1, 8)) goto done_inner;
                Map_SetCellTile(x, y, 0x1c2);
                ((s16 *)out_b)[0] = (s16)x; ((s16 *)out_b)[1] = (s16)y;
                break;
            case 2:
                if (!func_ov007_02215f6c(&x, &y, 1, (s16 *)arg0, (s16 *)arg1, 10)) goto done_inner;
                Map_SetCellTile(x, y, 0x1c2);
                ((s16 *)out_c)[0] = (s16)x; ((s16 *)out_c)[1] = (s16)y;
                break;
            case 3:
                if (!func_ov007_02215f6c(&x, &y, 1, (s16 *)arg0, (s16 *)arg1, 5)) goto done_inner;
                Map_SetCellTile(x, y, 0x1b9);
                ((s16 *)out_c)[0] = (s16)x; ((s16 *)out_c)[1] = (s16)y;
                break;
            case 4:
                if (!func_ov007_02215f6c(&x, &y, 1, (s16 *)arg0, (s16 *)arg1, 5)) goto done_inner;
                Map_SetCellTile(x, y, 0x1d9);
                break;
            }
            saved++;
        } while (saved < count);
        done_inner:
        ;
    }
}

/* Generates the map's paths: one between the two main base points and, when the
 * three branch points are set, one from each of the first two to the junction.
 * Finally every cell the paths cross that is neither a property nor a straight
 * corridor is turned into plain ground. */
void Map_GeneratePaths(M2C_UNK *baseA, M2C_UNK *baseB, M2C_UNK *branchA, M2C_UNK *branchB, M2C_UNK *junction);

/* Pick a random open (type-3) ground cell in the band between two map
 * points: the search rectangle starts near `a` and extends toward `b`,
 * clamped to the map. Returns 1 and writes the cell to `out` if one is
 * found; when several qualify, one is chosen at random. */
s32 Map_PickRandomGroundCellBetween(void *arg0, void *arg1, s16 *out);

/* Places one port for each side on a random open ground cell between the two
 * bases: side 1's port is picked from its base toward side 2, and vice versa. */
M2C_UNK Map_PlaceSidePorts(M2C_UNK *baseA, M2C_UNK *baseB);

/* Scatter rocks over the map: replace 20..40 random plain cells (tile id 1) with
 * MAP_TILE_ROCK, stopping early when no plain cell is left to pick. */
M2C_UNK Map_ScatterRocks(void);

/* Random-map generator pass: scatter 5..20 copies of terrain tile 385 (a
 * single-cell detail tile, terrain kind 6) over random plain cells.  The other
 * passes of func_ov007_02217a5c scatter MAP_TILE_ROCK and the wasteland debris. */
M2C_UNK Map_ScatterDetailTiles(void);

/* Scatter rough ground over plain tiles, stopping early if the search fails. */
void Map_ScatterRoughGround(void);

/* On every passable type-3 cell, randomly place tile 34 with a chance based on how many of its neighbors are open; then in a second pass place tile 34 on type-3 cells with exactly two open neighbors. */
void func_ov007_02217774(void);

/* Scatter reefs over suitable sea cells until the map-scaled count is reached. */
void Map_ScatterReefs(void);

/* Random-map generator pass: scatter 5..10 single-cell wasteland decorations
 * (tile id 39) over random wasteland (tile 3) cells, stopping early when no
 * suitable cell is left to pick. */
M2C_UNK func_ov007_0221796c(void);

/* Scatter 8..15 single-cell decorations over the map's wasteland areas:
 * replace a random wasteland cell (tile id 3) with tile id 7 each time. */
M2C_UNK Map_ScatterWastelandDebris(void);

/* Fill every tile of the current map with type 1, then populate enemies, items and other map content. */
void func_ov007_02217a5c(void);

/* The map editor's palette entry table for `page` (MAP_EDITOR_PAGE_TERRAIN or
 * MAP_EDITOR_PAGE_UNIT): MAP_EDITOR_PALETTE_ENTRY_SIZE-byte entry records that
 * start with the kind and end with a negative kind. */
s8 *MapEditor_GetPaletteEntries(s32 page);

/* Index of `kind` in the map editor's palette entries for `page`
 * (MAP_EDITOR_PAGE_TERRAIN or MAP_EDITOR_PAGE_UNIT), or -1 when the page has no
 * entry for it.  Entries are MAP_EDITOR_PALETTE_ENTRY_SIZE bytes and their first
 * byte is the kind; a negative kind ends the list. */
s32 MapEditor_FindPaletteEntryIndex(s32 page, s32 kind);

/* The kind byte of the map editor palette entry at `index` on `page`
 * (MAP_EDITOR_PAGE_TERRAIN or MAP_EDITOR_PAGE_UNIT). */
s32 MapEditor_GetPaletteKind(s32 page, s32 index);

/* The palette row the icon of palette entry `index` on `page` is drawn with:
 * the entry is painted in the owner's army colour when its record says so (the
 * terrain page's entries are), giving `owner`'s colour slot; otherwise row 0. */
u8 MapEditor_GetPaletteOwner(s32 page, s32 index, s32 owner);

/* Map editor palette lookup: the owner/colour index the palette panel uses for
 * owner byte `owner` (index into gMapEditorOwnerByColor), or -1 when it has no
 * colour slot. */
s32 MapEditor_GetOwnerColorIndex(s32 owner);

/* Number of owner/colour slots the palette panel's current page shows: five on
 * the terrain page (four army colours plus neutral) and four on the unit page. */
s32 MapEditor_GetPageOwnerColorCount(void *editor);
