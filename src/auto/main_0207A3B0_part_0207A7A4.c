/* Split from main_0207A3B0.c; original range 0x0207A7A4–0x0207AB24. */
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
void func_0207a7a4(s32 arg0, s32 arg1) {
    extern void *gCurrentMap;
    extern void *gTouchState;
    extern void *gKeyState;
    extern u8 data_02144cdc;
    extern u8 data_02100bac;

    M2C_UNK GetMapViewWidth(void);
    M2C_UNK GetMapViewHeight(void);

    s32 r5 = GetMapViewWidth();
    s32 r0v = GetMapViewHeight();
    void *r9 = gCurrentMap;
    void *r8p = gTouchState;
    s32 r12f = 0;
    u32 lr = 0;
    s32 r6f = 0;
    s32 r7f = 0;
    s32 r2v = M2C_FIELD(r8p, u16 *, 0);
    s32 r3v = M2C_FIELD(r8p, u16 *, 2);
    void *base9 = M2C_FIELD(r9, void **, 0);
    void *p5200 = (u8 *)base9 + 0x5200;
    s16 valC2 = M2C_FIELD(p5200, s16 *, 0xc2);
    s32 stack0 = valC2;
    s16 valC4 = M2C_FIELD(p5200, s16 *, 0xc4);

    if (arg0 != 0) {
        u8 b;
        void *base, *q, *base2, *q2, *base3, *q3, *base4, *q4;
        u8 st, st2, st3, st4;
        b = M2C_FIELD(r8p, u8 *, 0x12);
        if (b != 0) {
            data_02144cdc = 1;
        } else {
            void *g = gKeyState;
            u8 t = data_02100bac;
            u16 h = M2C_FIELD(g, u16 *, 0x6);
            if (h & t) {
                data_02144cdc = 0;
            }
        }
        if (data_02144cdc != 0) {
            u8 v = M2C_FIELD(r8p, u8 *, 0x12);
            if (v != 0) {
                if ((s32)r2v < 0xc) r12f = 1;
                if ((s32)r3v < 0xc) r6f = 1;
                if ((s32)r2v >= 0xf4) lr = 1;
                if ((s32)r3v >= 0xb4) r7f = 1;
            }
        } else {
            void *base5 = M2C_FIELD(r9, void **, 0);
            void *q5 = (u8 *)base5 + 0x5100;
            r2v = M2C_FIELD(q5, s16 *, 0x4a);
            r3v = M2C_FIELD(q5, s16 *, 0x48);
            r2v = valC4 - (r2v >> 4);
            r3v = stack0 - (r3v >> 4);
            if (r3v < 1) r12f = 1;
            if (r2v < 1) r6f = 1;
            if (r3v > r5 - 2) lr = 1;
            if (r2v > r0v - 2) r7f = 1;
        }
        base = M2C_FIELD(r9, void **, 0);
        q = (u8 *)base + 0x5000;
        st = M2C_FIELD(q, u8 *, 0x154);
        if ((st & 0x3) == 0) {
            if (r12f) { st |= 0x2; M2C_FIELD(q, u8 *, 0x154) = st; }
            if (lr) {
                base2 = gCurrentMap;
                base2 = M2C_FIELD(base2, void **, 0);
                q2 = (u8 *)base2 + 0x5000;
                st2 = M2C_FIELD(q2, u8 *, 0x154);
                st2 |= 0x1;
                M2C_FIELD(q2, u8 *, 0x154) = st2;
            }
        }
        base3 = gCurrentMap;
        base3 = M2C_FIELD(base3, void **, 0);
        q3 = (u8 *)base3 + 0x5000;
        st3 = M2C_FIELD(q3, u8 *, 0x154);
        if ((st3 & 0xc) == 0) {
            if (r6f) { st3 |= 0x4; M2C_FIELD(q3, u8 *, 0x154) = st3; }
            if (r7f) {
                base4 = gCurrentMap;
                base4 = M2C_FIELD(base4, void **, 0);
                q4 = (u8 *)base4 + 0x5000;
                st4 = M2C_FIELD(q4, u8 *, 0x154);
                st4 |= 0x8;
                M2C_FIELD(q4, u8 *, 0x154) = st4;
            }
        }
    }

    {
        void *h, *base, *q, *b, *qp, *h2, *base2, *qp2, *q2;
        u8 st, st2;
        u16 a;
        s16 bb, bb2;
        s32 t;
        h = gCurrentMap;
        base = M2C_FIELD(h, void **, 0);
        q = (u8 *)base + 0x5000;
        st = M2C_FIELD(q, u8 *, 0x154);
        if (st & 0x1) {
            b = base;
            qp = (u8 *)b + 0x5100;
            a = M2C_FIELD(qp, u16 *, 0x44);
            bb = M2C_FIELD(qp, s16 *, 0x48);
            t = a - (bb >> 4);
            if (t <= r5) {
                st ^= 0x1;
                M2C_FIELD(q, u8 *, 0x154) = st;
            } else {
                M2C_FIELD(qp, s16 *, 0x48) = (s16)(bb + arg1);
                h2 = gCurrentMap;
                base2 = M2C_FIELD(h2, void **, 0);
                qp2 = (u8 *)base2 + 0x5100;
                bb2 = M2C_FIELD(qp2, s16 *, 0x48);
                if ((bb2 & 0xf) == 0) {
                    q2 = (u8 *)base2 + 0x5000;
                    st2 = M2C_FIELD(q2, u8 *, 0x154);
                    st2 ^= 0x1;
                    M2C_FIELD(q2, u8 *, 0x154) = st2;
                }
            }
        }
    }

    {
        void *h, *base, *q, *b, *qp, *h2, *base2, *qp2, *q2;
        u8 st, st2;
        s16 bb, bb2;
        h = gCurrentMap;
        base = M2C_FIELD(h, void **, 0);
        q = (u8 *)base + 0x5000;
        st = M2C_FIELD(q, u8 *, 0x154);
        if (st & 0x2) {
            b = base;
            qp = (u8 *)b + 0x5100;
            bb = M2C_FIELD(qp, s16 *, 0x48);
            if (bb <= 0) {
                st ^= 0x2;
                M2C_FIELD(q, u8 *, 0x154) = st;
            } else {
                M2C_FIELD(qp, s16 *, 0x48) = (s16)(bb - arg1);
                h2 = gCurrentMap;
                base2 = M2C_FIELD(h2, void **, 0);
                qp2 = (u8 *)base2 + 0x5100;
                bb2 = M2C_FIELD(qp2, s16 *, 0x48);
                if ((bb2 & 0xf) == 0) {
                    q2 = (u8 *)base2 + 0x5000;
                    st2 = M2C_FIELD(q2, u8 *, 0x154);
                    st2 ^= 0x2;
                    M2C_FIELD(q2, u8 *, 0x154) = st2;
                }
            }
        }
    }

    {
        void *h, *base, *q, *b, *qp, *h2, *base2, *qp2, *q2;
        u8 st, st2;
        s16 bb, bb2;
        h = gCurrentMap;
        base = M2C_FIELD(h, void **, 0);
        q = (u8 *)base + 0x5000;
        st = M2C_FIELD(q, u8 *, 0x154);
        if (st & 0x4) {
            b = base;
            qp = (u8 *)b + 0x5100;
            bb = M2C_FIELD(qp, s16 *, 0x4a);
            if (bb <= 0) {
                st ^= 0x4;
                M2C_FIELD(q, u8 *, 0x154) = st;
            } else {
                M2C_FIELD(qp, s16 *, 0x4a) = (s16)(bb - arg1);
                h2 = gCurrentMap;
                base2 = M2C_FIELD(h2, void **, 0);
                qp2 = (u8 *)base2 + 0x5100;
                bb2 = M2C_FIELD(qp2, s16 *, 0x4a);
                if ((bb2 & 0xf) == 0) {
                    q2 = (u8 *)base2 + 0x5000;
                    st2 = M2C_FIELD(q2, u8 *, 0x154);
                    st2 ^= 0x4;
                    M2C_FIELD(q2, u8 *, 0x154) = st2;
                }
            }
        }
    }

    {
        void *h, *base, *q, *b, *qp, *h2, *base2, *qp2, *q2;
        u8 st, st2;
        u16 a;
        s16 bb, bb2;
        s32 t;
        h = gCurrentMap;
        base = M2C_FIELD(h, void **, 0);
        q = (u8 *)base + 0x5000;
        st = M2C_FIELD(q, u8 *, 0x154);
        if (st & 0x8) {
            b = base;
            qp = (u8 *)b + 0x5100;
            a = M2C_FIELD(qp, u16 *, 0x46);
            bb = M2C_FIELD(qp, s16 *, 0x4a);
            t = a - (bb >> 4);
            if (t <= r0v) {
                st ^= 0x8;
                M2C_FIELD(q, u8 *, 0x154) = st;
            } else {
                M2C_FIELD(qp, s16 *, 0x4a) = (s16)(bb + arg1);
                h2 = gCurrentMap;
                base2 = M2C_FIELD(h2, void **, 0);
                qp2 = (u8 *)base2 + 0x5100;
                bb2 = M2C_FIELD(qp2, s16 *, 0x4a);
                if ((bb2 & 0xf) == 0) {
                    q2 = (u8 *)base2 + 0x5000;
                    st2 = M2C_FIELD(q2, u8 *, 0x154);
                    st2 ^= 0x8;
                    M2C_FIELD(q2, u8 *, 0x154) = st2;
                }
            }
        }
    }

    {
        void *h, *base, *q;
        void *fp;
        void (*cb)(void);
        h = gCurrentMap;
        q = (u8 *)h + 0x4;
        fp = M2C_FIELD(q, void **, 0);
        cb = (void (*)(void))M2C_FIELD(fp, void (**)(void), 0x1c);
        if (cb != 0) {
            cb();
        }
    }
}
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

