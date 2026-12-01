#include "battle_rule_data.h"

/* Nonzero for terrain kinds counted when awarding property income.
 * Original YW2E address 0x021B5520. */
s8 gPropertyIncomeKinds[BATTLE_TERRAIN_COUNT] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};
