/* Split from main_0207A3B0.c; original range 0x0207A61C–0x0207A7A4. */
#include "common.h"
#include "battle_map.h"
#include "gx.h"
#include "sprite.h"
#include "gx.h"

#pragma push
#pragma opt_propagation off
void func_0207a3b0(u16 *a,s32 b,u16 c,u8 d,u8 e,s32 f,u16 g,u8 h,u8 i,u8 j,u8 k);
#pragma pop
/* Write the 2x2 icon tile quad of unit kind `unitKind` into the map tile buffer
 * `tileBuf` for the cell at column `column`, row `row`, in palette `palette`
 * (256 selects the base palette).  `flag` and `extraFlag` are unit display flags. */
void WriteUnitKindTileQuad(s32 tileBuf, s32 column, s32 row, M2C_UNK unitKind, u16 palette, u8 flag, u8 extraFlag) {

    func_0207a3b0(tileBuf + (column * 2) + (row << 6), unitKind, palette, flag, (s32) extraFlag, 0, 0, 0, 0, 0, 0);
}

/* Empty map-view hook run after the view's +0x04 callback: a no-op in this build. */
void MapView_NoOp(void) {

}

/* Writes the screen-brighten overlay's 2x2 tile quad for map cell (x,y) into the
   engine's tile buffer.  The cell's position is taken relative to the view's
   top-left cell (wrapping every 16 cells); an impassable cell (negative grid
   value) is left blank, the rest get the bright tiles 0x124..0x127. */
void WriteMapTileQuad(s32 x, s32 y) {
 extern void *gCurrentMap;
 extern void *gCur3DSpriteEngine;
 void *cell;
 void *map;
 map = M2C_FIELD(gCurrentMap,void **,0);
 cell = (u8 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0x20) + (((u32)((x - M2C_FIELD(map,u16 *,MAP_VIEW_CELL_X)) << 28) >> 27) * 2) + (((u32)((y - M2C_FIELD(map,u16 *,MAP_VIEW_CELL_Y)) << 28) >> 22) * 2);
 if (M2C_FIELD(M2C_FIELD((u8 *)map + y*4,s8 **,MAP_GRID),s8 *,x) < 0) {
 M2C_FIELD(cell,u16 *,0)=0;
 M2C_FIELD(cell,u16 *,2)=0;
 M2C_FIELD(cell,u16 *,0x40)=0;
 M2C_FIELD(cell,u16 *,0x42)=0;
 return;
 }
 M2C_FIELD(cell,u16 *,0)=0x124;
 M2C_FIELD(cell,u16 *,2)=0x125;
 M2C_FIELD(cell,u16 *,0x40)=0x126;
 M2C_FIELD(cell,u16 *,0x42)=0x127;
}

/* Spawn the map-order effect sprite as a child of `parent` (a layer index or a
 * parent sprite) and copy the order effect `parent` shows, so the new sprite
 * raises the same map cells. */
void SpawnMapOrderEffectSprite(void *parent) {
    extern void *gCurrentMap;
    s32 script;

    script = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, MAP_VIEW_PTR), s32 *, MAPVIEW_ORDER_EFFECT_SCRIPT);
    if (script == 0) {
        return;
    }
    M2C_FIELD(CreateSpriteFromClass(script, parent), s16 *, MAPORDER_EFFECT_SPRITE_KIND) = (s16) M2C_FIELD(parent, s16 *, MAPORDER_EFFECT_SPRITE_KIND);
}

/* Show (nonzero) or hide the map cursor sprite. */
void SetMapCursorVisible(s16 visible) {
    extern M2C_UNK gMapCursorClass;
    M2C_FIELD(CreateSpriteFromClass(&gMapCursorClass, 7), s16 *, 0x6C) = visible;
}

/* Delete every sprite object of the map cursor's class (the tile cursor the
 * player moves around the map). */
void DeleteMapCursorSprites(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gMapCursorClass;

    DeleteSpriteObjectsOfClass(&gMapCursorClass);
}

/* Run the map-view controller's per-frame callback (its +0x2C slot) with the
 * frame counter; the default view uses it to advance its palette fade ramp. */
void MapView_UpdateFrame(s32 frame) {
    extern void *gCurrentMap;
    void (*callback)(s32);
    callback = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, MAP_VIEW_PTR), void (**)(s32), MAPVIEW_FRAME_TICK);
    if (callback == NULL) return;
    callback(frame);
}

#pragma push
#pragma opt_propagation off
void func_0207a7a4(s32 arg0, s32 arg1);
#pragma pop
/* Finishes a property capture at cell (x, y): give the cell's terrain the current
 * player's owner bits while keeping its terrain kind, recolour the property tile
 * for that owner and refresh the map view. */
void CompletePropertyCapture(s32 x, s32 y);

/* Recolour the property at (x, y) for a new owner: find which row of
 * gPropertyTileIds holds the cell's current tile and give the cell that row's
 * tile for owner, whose bits are the packed MAP_TERRAIN_OWNER_MASK ones.  Returns
 * the row's first index, 0 when the cell holds no property tile. */
s32 SetPropertyOwnerTile(s32 x, s32 y, u8 owner);

/* Rewrite a property cell's tile for a new owner: when the cell shows a
   headquarters tile (the tile table's first row), the cell is given the tile of
   the rebuilt property kind for the owner colour held in `owner`'s bits 5..7.
   Returns the table row the cell's tile belonged to (0 for a headquarters). */
s32 RebuildPropertyTile(s32 x, s32 y, s32 owner);

/* Update each active entity (1..4) according to the state nibble packed in `value`. */
void func_0207ad30(s32 value);

#pragma push
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Start the cursor-cell burst: allocate one particle per cell of the grid area
 * marked with bit 0x40 (the unit's reachable cells), skipping the cursor cell
 * itself, and seed each particle at the cursor cell with a velocity towards its
 * own cell. */
void InitCursorCellBurst(void *sprite);
#pragma pop
/* Release the particle array the cursor-cell burst effect allocated (SPRITE_SCATTER_POINTS). */
void FreeCursorCellBurst(void *sprite);

/* One frame of the cursor-cell burst transition: move every motion point by its
 * velocity, and once eight frames have run tell SetMapCursorVisible the effect is
 * over and delete the effect's sprite. */
void UpdateCursorCellBurst(void *sprite);

/* Spawn the map cursor's cell-burst effect, a sprite of gCursorCellBurstClass
 * owned by `owner`.  The map close (main_020D5430) spawns it on layer 7. */
void CreateCursorCellBurst(M2C_UNK owner);

/* Remove the aiming cursor's overlay sprites: its cell-burst effect, then the
 * map cursor itself. */
void DeleteAimCursorSprites(void);

/* Save the pan endpoints and build a speed ramp capped at eight view units per frame. */
void InitMapScrollAnimation(MapScrollAnim *pan);

/* Advances the map-scroll pan one frame: adds the current speed step to the
 * travelled distance, interpolates the view along whichever axis has the larger
 * delta, stores the new view scroll, and when the countdown reaches zero snaps
 * to the target, frees the task and runs the view's scroll-done callback. */
void StepMapScrollAnimation(void *task);

