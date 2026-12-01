#include "battle_rule_data.h"

/* Transport-drop terrain mask: CanDropCarriedUnit tests it when the carrier has movement type 7. Legacy name retained; not a production-site mask.
 * Original YW2E address 0x021B54A0. */
s8 gUnitProductionTerrain[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
