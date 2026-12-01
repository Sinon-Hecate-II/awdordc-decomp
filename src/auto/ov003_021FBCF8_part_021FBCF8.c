/* Split from ov003_021FBCF8.c; original range 0x021FBCF8–0x021FBD48. */
#include "common.h"
#include "panel.h"
#include "sound.h"
#include "list_widget.h"
typedef struct PanelFlagByte { unsigned char low:3; unsigned char mode:3; unsigned char pending:1; unsigned char high:1; } PanelFlagByte;
static inline void PanelDispatch(void *p, int slot) { ((void (**)(void *))*(void **)p)[slot](p); }

static inline u8 PanelModeIs(void *p, u32 mode) {
    return ((u32)(M2C_FIELD(p,u8 *,0x3b)<<28)>>28)==mode;
}

static inline s32 PanelCategory(u32 kind) {
    switch(kind) {
    case 28: return 7;
    case 6: return 1;
    case 22: case 23: return 3;
    case 12: return 5;
    case 5: case 7: return 0;
    case 24: return 2;
    case 8: return 6;
    case 14: return 9;
    case 15: return 10;
    case 16: return 11;
    case 17: return 12;
    default: return 4;
    }
}

/* Map-list scroll input: scroll the panel's list widget by `delta` and, when the
 * list's first-visible index actually moves, refresh the map preview and play the
 * scroll sound. */
void Ov003_ScrollMapList(void *panel, s32 delta, s32 force) {
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK ListWidgetScrollBy(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Ov003_RefreshMapPreview(void *, M2C_UNK);
    s16 oldScroll;
    void *list;

    list = M2C_FIELD(panel, void **, 0x4C);
    oldScroll = (s16) M2C_FIELD(list, s32 *, LIST_WIDGET_SCROLL);
    ListWidgetScrollBy(list, delta, force, 1);
    if (oldScroll == (s16) M2C_FIELD(M2C_FIELD(panel, void **, 0x4C), s32 *, LIST_WIDGET_SCROLL)) {
        return;
    }
    Ov003_RefreshMapPreview(panel, 0);
    PlaySoundEffect(0x10019);
}

void func_ov003_021fbd48(void *arg0, s32 arg1);
#pragma opt_strength_reduction off
void func_ov003_021fc26c(void *arg0);
#pragma opt_strength_reduction reset
/* Host-side link step of the map-select confirm: take the pending 0x24-byte link
 * packet, mark it confirmed in its first word and send it back to the peers. */
void Ov003_AcknowledgeMapSelection(void *unused);

/* Back action of the ov003 map-select panel: flash the back button, hide the
 * panel and return to the scene, play the cancel sound unless this is a link
 * map screen (modes 6-8, or mode 4 in an online session) with an active link,
 * then clear the map-confirm flag. */
void Ov003_LeaveMapPanel(void *panelObj);

/* Close the ov003 map-select panel: hide its sliding panel body, put the scene
 * back into state 2, clear the panel's mode and resume its sprite animation. */
void Ov003_CloseMapPanel(void *panelObj);

#pragma scheduling off
void SetMenuPanelState(void *panel, u32 state);
void func_ov003_021fca84(void *arg0);
#pragma opt_instruction_scheduling reset
