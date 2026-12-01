/* Split from ov003_021EA57C.c; original range 0x021EAEB0–0x021EAED0. */
#include "common.h"
#include "waypoint_panel.h"
static inline void SetMenuSpritePosition(void *p,s16 x,s16 y){M2C_FIELD(p,s16 *,0x34)=x;M2C_FIELD(p,s16 *,0x36)=y;}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_ov003_021ea57c(void *arg0);
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Whether the waypoint panel is on a two-player map (flag bit 0): those maps
 * use the reduced player layout and close the panel differently. */
u8 IsWaypointPanelTwoPlayerMap(void *panel) {
    u8 twoPlayer;

    if (((u32) (M2C_FIELD(panel, u8 *, WAYPOINT_PANEL_FLAGS) << 0x1F) >> 0x1F) == 1) {
        twoPlayer = 1;
    } else {
        twoPlayer = 0;
    }
    return twoPlayer;
}
