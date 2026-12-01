#include "battle_rule_data.h"

/* Nonzero for base, airport and port; used by AI production-site search.
 * Original YW2E address 0x021B5580. */
s8 gProductionSiteTerrain[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
