#include "battle_rule_data.h"

/* Nonzero for property-like terrain kinds 15 through 24; this includes the missile silo.
 * Original YW2E address 0x021B54C0. */
s8 gTerrainIsProperty[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,
};
