/* Split from main_0207A3B0.c; original range 0x0207AB24–0x0207B2F0. */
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
void WriteUnitKindTileQuad(s32 tileBuf, s32 column, s32 row, M2C_UNK unitKind, u16 palette, u8 flag, u8 extraFlag);

/* Empty map-view hook run after the view's +0x04 callback: a no-op in this build. */
void MapView_NoOp(void);

/* Writes the screen-brighten overlay's 2x2 tile quad for map cell (x,y) into the
   engine's tile buffer.  The cell's position is taken relative to the view's
   top-left cell (wrapping every 16 cells); an impassable cell (negative grid
   value) is left blank, the rest get the bright tiles 0x124..0x127. */
void WriteMapTileQuad(s32 x, s32 y);

/* Spawn the map-order effect sprite as a child of `parent` (a layer index or a
 * parent sprite) and copy the order effect `parent` shows, so the new sprite
 * raises the same map cells. */
void SpawnMapOrderEffectSprite(void *parent);

/* Show (nonzero) or hide the map cursor sprite. */
void SetMapCursorVisible(s16 visible);

/* Delete every sprite object of the map cursor's class (the tile cursor the
 * player moves around the map). */
void DeleteMapCursorSprites(void);

/* Run the map-view controller's per-frame callback (its +0x2C slot) with the
 * frame counter; the default view uses it to advance its palette fade ramp. */
void MapView_UpdateFrame(s32 frame);

#pragma push
#pragma opt_propagation off
void func_0207a7a4(s32 arg0, s32 arg1);
#pragma pop
/* Finishes a property capture at cell (x, y): give the cell's terrain the current
 * player's owner bits while keeping its terrain kind, recolour the property tile
 * for that owner and refresh the map view. */
void CompletePropertyCapture(s32 x, s32 y) {
    M2C_UNK SetPropertyOwnerTile(s32, s32, u8);
    M2C_UNK RefreshMapView(void);
    M2C_UNK RebuildMapPropertyCells(void);
    M2C_UNK func_020d2470(void);
    extern void *gCurrentMap;
    s32 index;
    s32 value;
    u8 *terrain;
    void *map;

    map = M2C_FIELD(gCurrentMap, void **, 0);
    terrain = (u8 *)map + MAP_CELL_TERRAIN;
    index = x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS);
    value = M2C_FIELD(map, u16 *, MAP_CURRENT_OWNER) + (terrain[index] & MAP_TERRAIN_KIND_MASK);
    terrain[index] = value;
    SetPropertyOwnerTile(x, y, (u8)(value & MAP_TERRAIN_OWNER_MASK));
    RefreshMapView();
    RebuildMapPropertyCells();
    func_020d2470();
}

/* Recolour the property at (x, y) for a new owner: find which row of
 * gPropertyTileIds holds the cell's current tile and give the cell that row's
 * tile for owner, whose bits are the packed MAP_TERRAIN_OWNER_MASK ones.  Returns
 * the row's first index, 0 when the cell holds no property tile. */
s32 SetPropertyOwnerTile(s32 x, s32 y, u8 owner)
{
    extern u16 gPropertyTileIds[];
    extern void *gCurrentMap;
    s32 i = 0;
    s32 rowStart;
    void *map;
    u16 tile;
    if (gPropertyTileIds[0] != MAP_PROPERTY_TILE_NONE) {
        map = M2C_FIELD(gCurrentMap, void **, 0);
        tile = M2C_FIELD((u8 *)map + 2 * (x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS)), u16 *, MAP_CELL_TILE_ID);
        do {
            u16 candidate = gPropertyTileIds[i];
            if (candidate == tile)
                break;
            ++i;
        } while (gPropertyTileIds[i] != MAP_PROPERTY_TILE_NONE);
    }
    map = M2C_FIELD(gCurrentMap, void **, 0);
    rowStart = (i / MAP_PROPERTY_TILE_OWNERS) * MAP_PROPERTY_TILE_OWNERS;
    M2C_FIELD((u8 *)map + 2 * (x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS)), u16 *, MAP_CELL_TILE_ID) =
        gPropertyTileIds[rowStart + (owner >> MAP_PROPERTY_TILE_OWNER_SHIFT)];
    return (s16)rowStart;
}

/* Rewrite a property cell's tile for a new owner: when the cell shows a
   headquarters tile (the tile table's first row), the cell is given the tile of
   the rebuilt property kind for the owner colour held in `owner`'s bits 5..7.
   Returns the table row the cell's tile belonged to (0 for a headquarters). */
s32 RebuildPropertyTile(s32 x, s32 y, s32 owner) {
    extern u16 gPropertyTileIds[];
    extern void *gCurrentMap;
    s32 i = 0;
    s32 row;
    void *map;

    if (gPropertyTileIds[0] != 0xffff) {
        map = M2C_FIELD(gCurrentMap, void **, 0);
        do {
            if (gPropertyTileIds[i] == M2C_FIELD((u8 *)map + 2 * (x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS)), u16 *, MAP_CELL_TILE_ID)) break;
            i++;
        } while (gPropertyTileIds[i] != 0xffff);
    }
    row = (i / MAP_PROPERTY_TILE_OWNERS) * MAP_PROPERTY_TILE_OWNERS;
    if (row < MAP_PROPERTY_TILE_OWNERS) {   /* row 0: a headquarters tile */
        map = M2C_FIELD(gCurrentMap, void **, 0);
        M2C_FIELD((u8 *)map + 2 * (x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS)), u16 *, MAP_CELL_TILE_ID) =
            gPropertyTileIds[row + MAP_PROPERTY_TILE_REBUILT_ROW * MAP_PROPERTY_TILE_OWNERS + (owner >> MAP_PROPERTY_TILE_OWNER_SHIFT)];
    }
    return (s16)row;
}

/* Update each active entity (1..4) according to the state nibble packed in `value`. */
void func_0207ad30(s32 value) {
    s32 IsPlayerPresent(s32);
    s32 IsPlayerArmyVariantSet(s32);
    s32 IsPlayerCoPowerReady(s32);
    extern void *gCurrentMap;

    s32 state = (value >> 2) & 15;
    s32 i;
    void (*callback)(s32, s32);

    for (i = 1; i < 5; i++) {
        if (!IsPlayerPresent(i)) {
            continue;
        }
        if (IsPlayerArmyVariantSet(i) && state >= 0) {
            callback = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 4), void (**)(s32, s32), 0x24);
            if (callback) {
                callback(i, state);
            }
        } else if (IsPlayerCoPowerReady(i)) {
            switch (state) {
            case 15: {
                callback = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 4), void (**)(s32, s32), 0x24);
                if (callback) {
                    callback(i, 7);
                }
                break;
            }
            default: {
                callback = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 4), void (**)(s32, s32), 0x24);
                if (callback) {
                    callback(i, 0);
                }
                break;
            }
            }
        } else {
            callback = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 4), void (**)(s32, s32), 0x24);
            if (callback) {
                callback(i, 0);
            }
        }
    }
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Start the cursor-cell burst: allocate one particle per cell of the grid area
 * marked with bit 0x40 (the unit's reachable cells), skipping the cursor cell
 * itself, and seed each particle at the cursor cell with a velocity towards its
 * own cell. */
void InitCursorCellBurst(void *sprite)
{
    extern void *gCurrentMap;
    void *HeapAllocBlock(s32);
    BattleMapUnit *cursorUnit = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), BattleMapUnit **, MAP_CURSOR_UNIT);
    s32 cursorX = cursorUnit->x;
    s32 cursorY = cursorUnit->y;
    s16 (*particles)[4] = HeapAllocBlock(0x660);
    s32 x, y;
    s32 originX, originY;
    M2C_FIELD(sprite, void **, SPRITE_SCATTER_POINTS) = particles;
    y = 0;
    M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_COUNT) = y;
    M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_FRAME) = y;
    {
        u8 *map = M2C_FIELD(gCurrentMap, u8 **, 0);
        if (M2C_FIELD(map, u16 *, MAP_HEIGHT) <= y)
            return;
        originX = cursorX * 16;
        originY = cursorY * 16;
        do {
        s32 velocityY;
        x = 0;
        if (M2C_FIELD(map, u16 *, MAP_WIDTH) <= x)
            goto nextRow;
        velocityY = (y - cursorY) * 2;
        do {
            s8 cell = M2C_FIELD(map + y * 4, s8 **, MAP_GRID)[x];
            if (cell < 0 || (x == cursorX && y == cursorY) || !(cell & 0x40))
                goto nextCell;
            particles[M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_COUNT)][0] = (s16)originX;
            particles[M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_COUNT)][1] = (s16)originY;
            particles[M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_COUNT)][2] = (s16)((x - cursorX) * 2);
            particles[M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_COUNT)][3] = (s16)velocityY;
            M2C_FIELD(sprite, s16 *, SPRITE_SCATTER_COUNT)++;
        nextCell:
            ++x;
            map = M2C_FIELD(gCurrentMap, u8 **, 0);
        } while (x < M2C_FIELD(map, u16 *, MAP_WIDTH));
    nextRow:
        ++y;
        } while (y < M2C_FIELD(map, u16 *, MAP_HEIGHT));
    }
}
#pragma pop
/* Release the particle array the cursor-cell burst effect allocated (SPRITE_SCATTER_POINTS). */
void FreeCursorCellBurst(void *sprite) {
    M2C_UNK HeapFreeBlock(s32);
    HeapFreeBlock(M2C_FIELD(sprite, s32 *, SPRITE_SCATTER_POINTS));
}

/* One frame of the cursor-cell burst transition: move every motion point by its
 * velocity, and once eight frames have run tell SetMapCursorVisible the effect is
 * over and delete the effect's sprite. */
void UpdateCursorCellBurst(void *sprite){
s16 (*points)[4]=M2C_FIELD(sprite,void **,SPRITE_SCATTER_POINTS);s16 i;
if(M2C_FIELD(sprite,s16 *,SPRITE_SCATTER_FRAME)==SPRITE_SCATTER_FRAMES){SetMapCursorVisible(1);DeleteSpriteObject(sprite);return;}
M2C_FIELD(sprite,s16 *,SPRITE_SCATTER_FRAME)++;
if(M2C_FIELD(sprite,s16 *,SPRITE_SCATTER_COUNT)>SPRITE_SCATTER_MAX)return;
SetSpritePaletteBase();
for(i=0;i<M2C_FIELD(sprite,s16 *,SPRITE_SCATTER_COUNT);i++){
points[i][0]+=points[i][2];
points[i][1]+=points[i][3];
REG_GX_POLYGON_ATTR=GX_POLYGON_DEFAULT;
}
}

/* Spawn the map cursor's cell-burst effect, a sprite of gCursorCellBurstClass
 * owned by `owner`.  The map close (main_020D5430) spawns it on layer 7. */
void CreateCursorCellBurst(M2C_UNK owner) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gCursorCellBurstClass;
    CreateSpriteFromClass(&gCursorCellBurstClass, owner);
}

/* Remove the aiming cursor's overlay sprites: its cell-burst effect, then the
 * map cursor itself. */
void DeleteAimCursorSprites(void) {
 M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
 extern M2C_UNK gCursorCellBurstClass;
 DeleteSpriteObjectsOfClass(&gCursorCellBurstClass);
 DeleteMapCursorSprites();
}

/* Save the pan endpoints and build a speed ramp capped at eight view units per frame. */
void InitMapScrollAnimation(MapScrollAnim *pan) {
    s32 Abs(s32);
    extern void *gCurrentMap;
    extern u8 gMapScrollSpeedRamp[];

    u16 distanceLeft;
    u16 speed;

    pan->startX = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_X);
    pan->startY = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_Y);

    pan->deltaX = (s16)(pan->targetX - M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_X));
    pan->deltaY = (s16)(pan->targetY - M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_Y));

    if (Abs(pan->deltaX) > Abs(pan->deltaY)) {
        distanceLeft = (u16)Abs(pan->deltaX);
    } else {
        distanceLeft = (u16)Abs(pan->deltaY);
    }

    pan->remaining = 0;
    speed = 1;
    for (;;) {
        s32 nextDistance = (s32)distanceLeft - (s32)speed;
        if (nextDistance < 0) {
            break;
        }
        distanceLeft = (u16)nextDistance;
        gMapScrollSpeedRamp[pan->remaining] = (u8)speed;
        if (speed < 8) {
            speed = (u16)(speed + 1);
        }
        pan->remaining = (s16)(pan->remaining + 1);
    }
    gMapScrollSpeedRamp[pan->remaining] = (u8)distanceLeft;
    pan->accum = 0;
}

/* Advances the map-scroll pan one frame: adds the current speed step to the
 * travelled distance, interpolates the view along whichever axis has the larger
 * delta, stores the new view scroll, and when the countdown reaches zero snaps
 * to the target, frees the task and runs the view's scroll-done callback. */
void StepMapScrollAnimation(void *task) {
    extern u8 gMapScrollSpeedRamp[];
    s32 Abs(s32);
    s32 _s32_div_f(s32, s32);
    M2C_UNK DeleteSpriteObject(M2C_UNK);
    extern void *gCurrentMap;
    MapScrollAnim *pan = (MapScrollAnim *)task;

    void (*cb)(void);
    s32 fixedX;
    s32 fixedY;
    s32 accum;
    s32 signMajor;

    if (Abs(pan->deltaX) > Abs(pan->deltaY)) {
        pan->accum = (u16)(pan->accum + gMapScrollSpeedRamp[pan->remaining]);
        if (pan->deltaX > 0) {
            signMajor = 1;
        } else {
            signMajor = -(pan->deltaX < 0);
        }
        accum = (s32)pan->accum * signMajor;
        fixedX = (pan->startX + accum) << 16;
        fixedY = accum * _s32_div_f(pan->deltaY << 16, pan->deltaX) + (pan->startY << 16);
    } else {
        pan->accum = (u16)(pan->accum + gMapScrollSpeedRamp[pan->remaining]);
        if (pan->deltaY > 0) {
            signMajor = 1;
        } else {
            signMajor = -(pan->deltaY < 0);
        }
        accum = (s32)pan->accum * signMajor;
        fixedX = accum * _s32_div_f(pan->deltaX << 16, pan->deltaY) + (pan->startX << 16);
        fixedY = (pan->startY + accum) << 16;
    }

    M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_X) =
        fixedX / 65536;

    M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_Y) =
        fixedY / 65536;

    if (pan->remaining != 0) {
        pan->remaining = (u16)(pan->remaining - 1);
    } else {
        M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_X) = pan->targetX;
        M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), s16 *, MAP_VIEW_Y) = pan->targetY;
        DeleteSpriteObject(task);
        }
    cb = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 4), void (**)(void), MAPVIEW_SCROLL_DONE);
        if (cb != NULL) {
            cb();
        }
}

