#include "battle_rule_data.h"

/* Number of defense stars indexed by terrain kind (low five bits of a map tile).
 * Original YW2E address 0x021B5560. */
s8 gTerrainDefenseStars[BATTLE_TERRAIN_COUNT] = {
    0, 1, 0, 3, 4, 2, 1, 0, 0, 0, 2, 1, 2, 0, 0, 4,
    2, 3, 3, 3, 1, 1, 3, 3, 2, 2, 0, 0, 0, 0, 0, 0,
};
