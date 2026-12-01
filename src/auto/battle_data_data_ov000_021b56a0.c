#include "battle_rule_data.h"

/* Property mask pointed to by land-unit records at +0x58; exact rule semantics require further caller review.
 * Original YW2E address 0x021B56A0. */
s8 data_ov000_021b56a0[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
