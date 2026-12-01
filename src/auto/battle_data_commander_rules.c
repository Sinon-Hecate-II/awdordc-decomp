/* Retail commander rule table, two rows per commander.
 * Index = (commander ID - 1) * 2 + power-active flag.
 * Raw values preserved; IDs are not assumed to match UI ordering. */
#include "common.h"
#include "battle_map.h"

CommanderBonus gCommanderBonusTable[28] = {
    { /* Commander ID 1, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 20, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        2, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 1, power active */
        { {0, 0, 2, 0, 0, 0, 0}, 0, 20, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 2, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 20 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        3, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 2, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 20 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 3, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 20, 20 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        1, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 3, power active */
        { {0, 0, 0, 0, 0, 2, 0}, 0, 20, 20 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 4, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 10, 10 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        2, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 4, power active */
        { {0, 0, 2, 0, 0, 0, 2}, 0, 10, 10 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 5, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 40, 20 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        1, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 5, power active */
        { {0, 0, 2, 0, 0, 0, 0}, 0, 40, 20 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 6, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 20, 10 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        2, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 6, power active */
        { {0, 0, 0, 0, 0, 0, 2}, 0, 20, 10 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 7, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 10, 10 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        5, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 7, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 8, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 20, 30 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        2, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 8, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 20, 300 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 9, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 10, 40 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        3, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 9, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 10, 40 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 10, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        3, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 10, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 11, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 50, 50 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 11, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 50, 50 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 12, normal CO zone */
        { {0, 0, 0, 0, 5, 0, 0}, 0, 50, 50 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        3, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 12, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 13, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 13, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 14, normal CO zone */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
    { /* Commander ID 14, power active */
        { {0, 0, 0, 0, 0, 0, 0}, 0, 0, 0 }, /* luck, movement, capture, veterancy, terrain, range; halfword bonuses */
        0, {1, 1, 1, 1}, /* zone radius, unresolved bytes */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindEnabled */
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, /* kindSelectable */
        0 /* retained tail byte */
    },
};
