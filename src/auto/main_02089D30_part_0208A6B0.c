/* Split from main_02089D30.c; original range 0x0208A6B0–0x0208A750. */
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
u32 NotifyWindowOpened(void *window) {
    u32 IsLinkSessionActive(void);
    u32 PlaySoundEffect(M2C_UNK);
    u32 Sound_WasPlayedWithin(M2C_UNK);
    M2C_UNK PlaySlotPendingSound(M2C_UNK, M2C_UNK, s32);
    u32 flags;
    u32 sessionActive;
    u32 panelKind;

    if (Sound_WasPlayedWithin(4) == 0) {
        PlaySoundEffect(SOUND_WINDOW_OPEN);
    }
    panelKind = (u32) (M2C_FIELD(window, s32 *, TEXT_LAYER_PANEL_STATE) << 0x1D) >> 0x1D;
    if (panelKind != 0) {
        return panelKind;
    }
    sessionActive = IsLinkSessionActive();
    if (sessionActive == 0) {
        return sessionActive;
    }
    PlaySlotPendingSound(0, -1, SOUND_WINDOW_LINK);
    flags = M2C_FIELD(window, u32 *, TEXT_LAYER_PANEL_STATE) | TEXT_LAYER_PANEL_LINK_SOUND;
    M2C_FIELD(window, u32 *, TEXT_LAYER_PANEL_STATE) = flags;
    return flags;
}

/* Text-layer window-close notification: when the panel queued its link-session
 * sound (TEXT_LAYER_PANEL_LINK_SOUND), stop sound slot 0 and play the window
 * close sound unless one just played.  Returns the sound/session result. */
u32 NotifyWindowClosed(void *window) {
    u32 PlaySoundEffect(M2C_UNK);
    u32 Sound_WasPlayedWithin(M2C_UNK);
    M2C_UNK StopSlotSound(M2C_UNK, M2C_UNK);
    u32 result;
    u32 linkSound;

    linkSound = (u32) (M2C_FIELD(window, s32 *, TEXT_LAYER_PANEL_STATE) << 0x11) >> 0x1F;
    if (linkSound == 0) {
        return linkSound;
    }
    StopSlotSound(0, 0);
    result = Sound_WasPlayedWithin(4);
    if (result != 0) {
        return result;
    }
    return PlaySoundEffect(SOUND_WINDOW_CLOSE);
}

#pragma push
#pragma scheduling off
void AcquireWindowResources(void *arg0);
#pragma pop
/* Release what a text-layer panel claimed when it was shown: reset the 3D sprite
 * engine's screen window when the panel had one (state bit 10, the window mask),
 * drop its map-view and sprite-slot holds (state bit 12), then play the window's
 * close sound. */
void ReleaseWindowResources(void *window);

