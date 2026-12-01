/* Battle influence map: impending map-order areas (0x02197990–0x02197A8C). */
#include "common.h"
#include "battle_map.h"

/* Mark impending order areas in the indirect-threat layer for the selected
 * AI unit. A neutral or opposing player's order, or an enabled order, is
 * considered when its signed countdown is exactly one. The queue ends at
 * the first record whose type is zero. Restore the order layer afterwards. */
void func_ov000_02197990(void) {
    extern void **gCurrentMap;
    extern s32 IsCurrentPlayerAiControlled(u32);
    extern s32 IsSameTeam(u16, u32);
    extern void SelectMapLayer(void *);
    extern void DrawOrderTargetArea(void *, s32, s32);
    MapOrder *order;
    u32 player;

    if (!IsCurrentPlayerAiControlled((u32)(*M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT) << 26) >> 26)) {
        return;
    }
    SelectMapLayer(*gCurrentMap + MAP_CELL_THREAT_INDIRECT);
    order = (MapOrder *)(*gCurrentMap + MAP_ORDERS);
    if (order->type != 0) {
        do {
            /* The original uses a signed byte load for the countdown. */
            if (M2C_FIELD(order, s8 *, MAP_ORDER_TIMER) == 1) {
                if (order->enabled || (player = order->player, player == 0) ||
                    !IsSameTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), player)) {
                    DrawOrderTargetArea(order, -1, 0);
                }
            }
            ++order;
        } while (order->type != 0);
    }
    SelectMapLayer(*gCurrentMap + MAP_CELL_ORDER);
}
