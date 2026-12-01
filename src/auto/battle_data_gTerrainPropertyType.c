#include "battle_rule_data.h"

/* Production category: 0 not a production site, 1 land/base, 2 air/airport, 3 naval/port.
 * Original YW2E address 0x021B55A0. */
s8 gTerrainPropertyType[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
