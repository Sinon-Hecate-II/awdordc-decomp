#include "battle_rule_data.h"

/* Per-terrain turn fuel cost table used by naval-unit records (+0x5C).
 * Original YW2E address 0x021B55E0. */
s8 data_ov000_021b55e0[BATTLE_TERRAIN_COUNT] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};
