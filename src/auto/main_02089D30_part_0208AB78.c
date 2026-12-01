/* Split from main_02089D30.c; original range 0x0208AB78–0x0208ABC4. */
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
void AcquireWindowResources(void *arg0);
#pragma pop
/* Release what a text-layer panel claimed when it was shown: reset the 3D sprite
 * engine's screen window when the panel had one (state bit 10, the window mask),
 * drop its map-view and sprite-slot holds (state bit 12), then play the window's
 * close sound. */
void ReleaseWindowResources(void *window) {
    M2C_UNK Reset3DSpriteBankState();
    M2C_UNK Reset3DSpriteEngineState();
    M2C_UNK ResumeSpriteUpdate();
    M2C_UNK ReleaseMapViewHold();
    if (((u32) (M2C_FIELD(window, s32 *, TEXT_LAYER_PANEL_STATE) << 0x15) >> 0x1F) & 0xFF) {
        Reset3DSpriteEngineState();
        Reset3DSpriteBankState();
    }
    if (((u32) (M2C_FIELD(window, s32 *, TEXT_LAYER_PANEL_STATE) << 0x13) >> 0x1F) & 0xFF) {
        ReleaseMapViewHold();
        ResumeSpriteUpdate();
    }
    NotifyWindowClosed(window);
}

