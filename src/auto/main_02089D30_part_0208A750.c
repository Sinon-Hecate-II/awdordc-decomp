/* Split from main_02089D30.c; original range 0x0208A750–0x0208AB78. */
#include "common.h"
#include "sound.h"
static inline void SetPanelRefresh(void *p) { s32 value=M2C_FIELD(p,s32*,0x58); if(((u32)(value<<18)>>31)&255) M2C_FIELD(p,s32*,0x58)=(value&~0x1fc00000)|0x1000000; }
static inline u32 PanelWidth(void *p) { return (u32)(M2C_FIELD(p,s32 *,0x40)<<23)>>23; }
static inline u32 PanelHeight(void *p) { return (u32)(M2C_FIELD(p,s32 *,0x40)<<14)>>23; }

#pragma opt_common_subs off
#pragma opt_strength_reduction off
void func_02089d30(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Text-layer window-open notification: play the window's open sound (unless one
 * just played), and, when the panel is a plain one inside an active link session,
 * queue the link-session sound on sound slot 0 and flag the panel so the close
 * step (NotifyWindowClosed) stops that slot again.  Returns the panel kind when set. */
u32 NotifyWindowOpened(void *window);

/* Text-layer window-close notification: when the panel queued its link-session
 * sound (TEXT_LAYER_PANEL_LINK_SOUND), stop sound slot 0 and play the window
 * close sound unless one just played.  Returns the sound/session result. */
u32 NotifyWindowClosed(void *window);

#pragma push
#pragma scheduling off
void AcquireWindowResources(void *arg0) {
    s32 GetScreenFlag(u32);
    s32 IsScreenFadeActive();
    M2C_UNK PauseSpriteUpdate();
    M2C_UNK AcquireMapViewHold();
    extern s32 gCur3DSpriteEngine;
    u16 * volatile sp60;
    u16 * volatile sp5C;
    u16 * volatile sp58;
    u16 * volatile sp54;
    u16 * volatile sp50;
    u16 * volatile sp4C;
    u16 * volatile sp48;
    u16 * volatile sp44;
    u16 * volatile sp40;
    u16 * volatile sp3C;
    u16 * volatile sp38;
    u16 * volatile sp34;
    u16 * volatile sp30;
    u16 * volatile sp2C;
    u16 * volatile sp28;
    u16 * volatile sp24;
    u16 * volatile sp20;
    u16 * volatile sp1C;
    u16 * volatile sp18;
    u16 * volatile sp14;
    u16 * volatile sp10;
    u16 * volatile spC;
    u16 * volatile sp8;
    u16 * volatile sp4;
    u16 * volatile sp0;
    s32 temp_r0_3;u32 bit;
    u16 *temp_r0;
    u16 *temp_r0_2;
    u16 *temp_r1;
    u16 *temp_r1_10;
    u16 *temp_r1_11;
    u16 *temp_r1_12;
    u16 *temp_r1_13;
    u16 *temp_r1_14;
    u16 *temp_r1_15;
    u16 *temp_r1_16;
    u16 *temp_r1_17;
    u16 *temp_r1_18;
    u16 *temp_r1_19;
    u16 *temp_r1_20;
    u16 *temp_r1_21;
    u16 *temp_r1_22;
    u16 *temp_r1_23;
    u16 *temp_r1_2;
    u16 *temp_r1_3;
    u16 *temp_r1_4;
    u16 *temp_r1_5;
    u16 *temp_r1_6;
    u16 *temp_r1_7;
    u16 *temp_r1_8;
    u16 *temp_r1_9;

    if ((IsScreenFadeActive() != 0) || (GetScreenFlag((u32) (M2C_FIELD(arg0, u8 *, 0x48) << 0x1C) >> 0x1D) == 1)) {
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) (M2C_FIELD(arg0, s32 *, 0x58) & ~0x400);
    }
    if (((u32) (M2C_FIELD(arg0, s32 *, 0x58) << 0x13) >> 0x1F) & 0xFF) {
        AcquireMapViewHold();
        PauseSpriteUpdate();
    }
    if (((u32) (M2C_FIELD(arg0, s32 *, 0x58) << 0x15) >> 0x1F) & 0xFF) {
        Reset3DSpriteEngineState();
        temp_r1 = *(u16 **)gCur3DSpriteEngine;
        sp60 = (u16 *)((u8 *)temp_r1 + 0xE);
        *sp60 = (s16) (*sp60 & ~0x20);
        temp_r1_2 = *(u16 **)gCur3DSpriteEngine;
        sp5C = (u16 *)((u8 *)temp_r1_2 + 0x10);
        *sp5C = (s16) (*sp5C | 0x20);
        temp_r1_3 = *(u16 **)gCur3DSpriteEngine;
        sp58 = temp_r1_3;
        *sp58 = *sp58 | 0x200;
        temp_r1_4 = *(u16 **)gCur3DSpriteEngine;
        sp54 = temp_r1_4;
        *sp54 = *sp54 & ~0x400;
        temp_r1_5 = *(u16 **)gCur3DSpriteEngine;
        sp50 = temp_r1_5;
        *sp50 = *sp50 & ~0x800;
        temp_r1_6 = *(u16 **)gCur3DSpriteEngine;
        sp4C = (u16 *)((u8 *)temp_r1_6 + 0xE);
        *sp4C = (s16) ((*sp4C & ~1) | 1);
        temp_r1_7 = *(u16 **)gCur3DSpriteEngine;
        sp48 = (u16 *)((u8 *)temp_r1_7 + 0xE);
        *sp48 = (s16) (*sp48 | 2);
        temp_r1_8 = *(u16 **)gCur3DSpriteEngine;
        sp44 = (u16 *)((u8 *)temp_r1_8 + 0xE);
        *sp44 = (s16) (*sp44 | 4);
        temp_r1_9 = *(u16 **)gCur3DSpriteEngine;
        sp40 = (u16 *)((u8 *)temp_r1_9 + 0xE);
        *sp40 = (s16) (*sp40 | 8);
        temp_r1_10 = *(u16 **)gCur3DSpriteEngine;
        sp3C = (u16 *)((u8 *)temp_r1_10 + 0xE);
        *sp3C = (s16) (*sp3C | 0x10);
        temp_r1_11 = *(u16 **)gCur3DSpriteEngine;
        sp38 = (u16 *)((u8 *)temp_r1_11 + 0x10);
        *sp38 = (s16) ((*sp38 & ~1) | 1);
        temp_r1_12 = *(u16 **)gCur3DSpriteEngine;
        sp34 = (u16 *)((u8 *)temp_r1_12 + 0x10);
        *sp34 = (s16) (*sp34 | 2);
        temp_r1_13 = *(u16 **)gCur3DSpriteEngine;
        sp30 = (u16 *)((u8 *)temp_r1_13 + 0x10);
        *sp30 = (s16) (*sp30 | 4);
        temp_r1_14 = *(u16 **)gCur3DSpriteEngine;
        sp2C = (u16 *)((u8 *)temp_r1_14 + 0x10);
        *sp2C = (s16) (*sp2C | 8);
        temp_r0 = *(u16 **)gCur3DSpriteEngine;
        sp28 = (u16 *)((u8 *)temp_r0 + 0x10);
        *sp28 = (s16) (*sp28 | 0x10);
        Reset3DSpriteBankState();
        temp_r1_15 = *(u16 **)gCur3DSpriteEngine;
        sp24 = (u16 *)((u8 *)temp_r1_15 + 0x12);
        *sp24 = (s16) ((*sp24 & ~1) | 1);
        temp_r1_16 = *(u16 **)gCur3DSpriteEngine;
        sp20 = (u16 *)((u8 *)temp_r1_16 + 0x12);
        *sp20 = (s16) (*sp20 | 2);
        temp_r1_17 = *(u16 **)gCur3DSpriteEngine;
        sp1C = (u16 *)((u8 *)temp_r1_17 + 0x12);
        *sp1C = (s16) (*sp1C | 4);
        temp_r1_18 = *(u16 **)gCur3DSpriteEngine;
        sp18 = (u16 *)((u8 *)temp_r1_18 + 0x12);
        *sp18 = (s16) (*sp18 | 8);
        temp_r1_19 = *(u16 **)gCur3DSpriteEngine;
        sp14 = (u16 *)((u8 *)temp_r1_19 + 0x12);
        *sp14 = (s16) (*sp14 | 0x10);
        temp_r1_20 = *(u16 **)gCur3DSpriteEngine;
        sp10 = (u16 *)((u8 *)temp_r1_20 + 0x12);
        *sp10 = (s16) (*sp10 & ~0x100);
        temp_r1_21 = *(u16 **)gCur3DSpriteEngine;
        spC = (u16 *)((u8 *)temp_r1_21 + 0x12);
        *spC = (s16) (*spC & ~0x200);
        temp_r1_22 = *(u16 **)gCur3DSpriteEngine;
        sp8 = (u16 *)((u8 *)temp_r1_22 + 0x12);
        *sp8 = (s16) (*sp8 & ~0x400);
        temp_r1_23 = *(u16 **)gCur3DSpriteEngine;
        sp4 = (u16 *)((u8 *)temp_r1_23 + 0x12);
        *sp4 = (s16) (*sp4 & ~0x800);
        temp_r0_2 = *(u16 **)gCur3DSpriteEngine;
        sp0 = (u16 *)((u8 *)temp_r0_2 + 0x12);
        *sp0 = (s16) (*sp0 & ~0x1000);
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x58);
    bit=(u32)(temp_r0_3<<18)>>31;
    if(bit&255) {
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) ((temp_r0_3 & ~0x1FC00000) | 0x01000000);
    }
}
#pragma pop
/* Release what a text-layer panel claimed when it was shown: reset the 3D sprite
 * engine's screen window when the panel had one (state bit 10, the window mask),
 * drop its map-view and sprite-slot holds (state bit 12), then play the window's
 * close sound. */
void ReleaseWindowResources(void *window);

