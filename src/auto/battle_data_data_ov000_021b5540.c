#include "battle_rule_data.h"

/* Always-excluded terrain kinds for IsTerrainExcludedForPlayer, independent of property ownership.
 * Original YW2E address 0x021B5540. */
s8 data_ov000_021b5540[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
