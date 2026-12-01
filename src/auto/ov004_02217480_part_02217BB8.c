/* Split from ov004_02217480.c; original range 0x02217BB8–0x02217F5C. */
#include "common.h"
extern u32 gMapProgressRecords[];
typedef struct Flags175 { u32 low:3; u32 middle:23; u32 previous:3; u32 current:3; } Flags175;
extern u8 data_ov004_0223c678[], data_ov004_0223c63c[];
static inline void *Entry175(void *base, s32 i) { if(i<0)return 0; if(i>=64)return 0; return (u8 *)base+i*32; }
static inline u8 Flag175(void *p,u32 mask) { return (M2C_FIELD(p,u8 *,4)&mask)?1:0; }
static inline u8 Available175(void *p) { return Flag175(p,4)?0:1; }
static inline void *Child175(void *p) { void *q; s32 i; for(i=0;i<4;i++){q=M2C_FIELD((u8 *)p+i*4,void **,16);if(q && Available175(q))return q;}return 0; }
static inline void *Selected175(void *base) { void *q;u8 *cursor=base;s32 i;for(i=0;i<64;i++,cursor+=32){if(i<0)q=0;else if(i>=64)q=0;else q=cursor;if(Flag175(q,2))return q;}return 0; }

/* Start the map-progress reveal on the first map-grid entry whose progress
 * record has an unacknowledged rating change (its previous rank differs from its
 * current one): reset the phase and timer, remember that entry in the view and
 * aim at its position.  When no map changed, hand over to GotoSpriteAnimationLabel. */
void BeginMapRankReveal(void *state);

#pragma opt_strength_reduction off
void func_ov004_02217514(void *state);
#pragma opt_strength_reduction reset
void func_ov004_02217bb8(void *state) {
    s32 Divide(s32, M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    s32 scale;
    s32 scale2;
    s32 savedScale;

    M2C_FIELD(state, s8 *, 0x36) = 0;
    savedScale = M2C_FIELD(state, s32 *, 0x40);
    M2C_FIELD(state, s16 *, 0x54) = (s16) M2C_FIELD(state, s16 *, 0x50);
    M2C_FIELD(state, s16 *, 0x56) = (s16) M2C_FIELD(state, s16 *, 0x52);
    if (M2C_FIELD(state, s32 *, 0x40) == 0x1000) {
        M2C_FIELD(state, s8 *, 0x3A) = 1;
        M2C_FIELD(state, s32 *, 0x40) = 0x800;
        PlaySoundEffect(0x1001F);
    } else {
        M2C_FIELD(state, s8 *, 0x3A) = -1;
        M2C_FIELD(state, s32 *, 0x40) = 0x1000;
        M2C_FIELD(state, s16 *, 0x44) = (s16) M2C_FIELD(state, s16 *, 0x48);
        M2C_FIELD(state, s16 *, 0x46) = (s16) M2C_FIELD(state, s16 *, 0x4A);
        PlaySoundEffect(0x1001E);
    }
    scale = M2C_FIELD(state, s32 *, 0x40);
    if ((scale != 0x800) && (scale != 0x1000)) {

    } else {
        if ((s32) M2C_FIELD(state, s16 *, 0x50) < (s32) (0x60 - Divide(M2C_FIELD(state, s16 *, 0x44) * scale, 0x1000))) {
            M2C_FIELD(state, s16 *, 0x50) = (s16) (0x60 - Divide(M2C_FIELD(state, s16 *, 0x44) * M2C_FIELD(state, s32 *, 0x40), 0x1000));
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x52) < (s32) (0x39 - Divide(M2C_FIELD(state, s16 *, 0x46) * M2C_FIELD(state, s32 *, 0x40), 0x1000))) {
            M2C_FIELD(state, s16 *, 0x52) = (s16) (0x39 - Divide(M2C_FIELD(state, s16 *, 0x46) * M2C_FIELD(state, s32 *, 0x40), 0x1000));
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x50) > (s32) (0xA0 - Divide(M2C_FIELD(state, s16 *, 0x44) * M2C_FIELD(state, s32 *, 0x40), 0x1000))) {
            M2C_FIELD(state, s16 *, 0x50) = (s16) (0xA0 - Divide(M2C_FIELD(state, s16 *, 0x44) * M2C_FIELD(state, s32 *, 0x40), 0x1000));
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x52) > (s32) (0x5F - Divide(M2C_FIELD(state, s16 *, 0x46) * M2C_FIELD(state, s32 *, 0x40), 0x1000))) {
            M2C_FIELD(state, s16 *, 0x52) = (s16) (0x5F - Divide(M2C_FIELD(state, s16 *, 0x46) * M2C_FIELD(state, s32 *, 0x40), 0x1000));
        }
    }
    scale2 = M2C_FIELD(state, s32 *, 0x40);
    if ((scale2 != 0x800) && (scale2 != 0x1000)) {

    } else {
        if ((s32) M2C_FIELD(state, s16 *, 0x44) < 0) {
            M2C_FIELD(state, s16 *, 0x44) = 0;
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x46) < 0) {
            M2C_FIELD(state, s16 *, 0x46) = 0;
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x44) > 0x200) {
            M2C_FIELD(state, s16 *, 0x44) = 0x200;
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x46) > 0x130) {
            M2C_FIELD(state, s16 *, 0x46) = 0x130;
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x50) < (s32) (0x100 - Divide(M2C_FIELD(state, s32 *, 0x40) << 9, 0x1000))) {
            M2C_FIELD(state, s16 *, 0x50) = (s16) (0x100 - Divide(M2C_FIELD(state, s32 *, 0x40) << 9, 0x1000));
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x52) < (s32) (0xC0 - Divide(M2C_FIELD(state, s32 *, 0x40) * 0x158, 0x1000))) {
            M2C_FIELD(state, s16 *, 0x52) = (s16) (0xC0 - Divide(M2C_FIELD(state, s32 *, 0x40) * 0x158, 0x1000));
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x50) > 0) {
            M2C_FIELD(state, s16 *, 0x50) = 0;
        }
        if ((s32) M2C_FIELD(state, s16 *, 0x52) > 0) {
            M2C_FIELD(state, s16 *, 0x52) = 0;
        }
    }
    M2C_FIELD(state, s16 *, 0x58) = (s16) M2C_FIELD(state, s16 *, 0x50);
    M2C_FIELD(state, s16 *, 0x5A) = (s16) M2C_FIELD(state, s16 *, 0x52);
    M2C_FIELD(state, s16 *, 0x50) = (s16) M2C_FIELD(state, s16 *, 0x54);
    M2C_FIELD(state, s16 *, 0x52) = (s16) M2C_FIELD(state, s16 *, 0x56);
    M2C_FIELD(state, s32 *, 0x40) = savedScale;
}

/* Advances the zoom/pan interpolation one step and finalizes the transition. */
void func_ov004_02217e50(void *state) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    u8 EaseInterpolate(M2C_UNK, s16, s16, u8, s32);
    u8 step;

    M2C_FIELD(state, u8 *, 0x36) = (u8) (M2C_FIELD(state, u8 *, 0x36) + 1);
    step = EaseInterpolate(4, 0, 0x3E8, M2C_FIELD(state, u8 *, 0x36), 0x10);
    if ((s32) M2C_FIELD(state, s8 *, 0x3A) > 0) {
        M2C_FIELD(state, s32 *, 0x40) = (s32) EaseInterpolate(0, 0x1000, 0x800, step, 0x3E8);
    }
    if ((s32) M2C_FIELD(state, s8 *, 0x3A) < 0) {
        M2C_FIELD(state, s32 *, 0x40) = (s32) EaseInterpolate(0, 0x800, 0x1000, step, 0x3E8);
    }
    M2C_FIELD(state, s16 *, 0x50) = (s16) EaseInterpolate(0, M2C_FIELD(state, s16 *, 0x54), M2C_FIELD(state, s16 *, 0x58), step, 0x3E8);
    M2C_FIELD(state, s16 *, 0x52) = (s16) EaseInterpolate(0, M2C_FIELD(state, s16 *, 0x56), M2C_FIELD(state, s16 *, 0x5A), step, 0x3E8);
    if ((s32) M2C_FIELD(state, u8 *, 0x36) < 0x10) {
        return;
    }
    Sprite_ResumeAnimation(state);
}

/* Leave the map view: destroy the map menu, delete the unit sprites, and remove
 * the two frame callbacks that drive the map view's 3D rendering. */
void EndMapView(void) {
    M2C_UNK DeleteFrameCallbackTask(M2C_UNK *);
    M2C_UNK DeleteUnitSprites();
    M2C_UNK Ov003_DestroyMapMenu();
    extern M2C_UNK InitMapView3DRendering;
    extern M2C_UNK Ov004_Swap3DBuffers;
    Ov003_DestroyMapMenu();
    DeleteUnitSprites();
    DeleteFrameCallbackTask(&InitMapView3DRendering);
    DeleteFrameCallbackTask(&Ov004_Swap3DBuffers);
}
