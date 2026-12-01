#include "battle_rule_data.h"

/* Special movement search: nonzero terrain entries have cost 1, others are blocked.
 * Original YW2E address 0x021B54E0. */
s8 gSpecialMoveTerrain[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
};
