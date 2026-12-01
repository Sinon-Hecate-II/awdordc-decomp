#include "battle_rule_data.h"

/* Target category used by AI candidate selection; 0 sentinel, 1/2/3 class categories. The final extra entry is retained.
 * Original YW2E address 0x021B5BE0. */
u8 gUnitKindTargetClass[28] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2,
    2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 1, 0,
};
