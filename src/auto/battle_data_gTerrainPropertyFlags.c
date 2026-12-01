#include "battle_rule_data.h"

/* Property eligibility mask used by capture and AI property-count logic (distinct from gTerrainIsProperty).
 * Original YW2E address 0x021B56C0. */
s8 gTerrainPropertyFlags[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};
