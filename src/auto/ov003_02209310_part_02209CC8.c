/* Split from ov003_02209310.c; original range 0x02209CC8–0x02209D0C. */
#include "common.h"
#include "ov003_menu.h"
#pragma opt_common_subs off
#pragma opt_peephole off
void func_ov003_02209310(void *arg0);
#pragma opt_peephole reset
#pragma opt_common_subs reset
/* Whether a scroll bar is being dragged: its dragging flag or its thumb's grabbed flag. */
s32 ScrollBar_IsGrabbed(void *bar) {
    return M2C_FIELD(M2C_FIELD(bar, void **, SCROLLBAR_THUMB), u8 *, SCROLLTHUMB_GRABBED) | M2C_FIELD(bar, u8 *, SCROLLBAR_DRAGGING);
}

/* Per-frame update of the ov003 unit-list menu: run the action a mode change
 * queued, and unless one is still pending handle the menu's input and its
 * post-input check. */
u32 Ov003_UpdateMenu(void *menu) {
    M2C_UNK Ov003_HandleMenuInput(void *);
    u32 func_ov003_0220c10c(void *);
    M2C_UNK RunPendingMenuAction();
    u32 temp_r0;

    RunPendingMenuAction();
    temp_r0 = (u32) (M2C_FIELD(menu, u8 *, MENU_FLAGS) << 0x1B) >> 0x1F;
    if (temp_r0 != 0) {
        return temp_r0;
    }
    Ov003_HandleMenuInput(menu);
    return func_ov003_0220c10c(menu);
}

