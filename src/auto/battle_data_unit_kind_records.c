#include "battle_rule_data.h"

/* 27 unit-kind records in retail ID order, including the zero sentinel.
 * Positional initializers retain CodeWarrior compatibility; field groups
 * are labelled in each row. Unknown values are not reinterpreted. */
UnitKindRecord gUnitKindStats[BATTLE_UNIT_KIND_COUNT] = {
    { /* kind 0: empty kind */
        0xC0000000u, 0, 0, /* name, cost, unknown06 */
        0, 0, { 0, 0 }, /* movement, ammo, unknown0A */
        0, 0, 0, 0, /* min/max attack range, fuel, infinite ammo */
        0, 0, 2, 4, 0, { 0, 0 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, NULL, NULL, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 0, 0, 0, 0, { 0, 0 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 1: Infantry */
        0xC0000001u, 150, 0, /* name, cost, unknown06 */
        3, 0, { 2, 2 }, /* movement, ammo, unknown0A */
        1, 1, 99, 1, /* min/max attack range, fuel, infinite ammo */
        0, 0, 0, 1, 1, { 0, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 55, 45, 45, 12, 10, 3, 5, 5, 1, 10, 20, 20, 14, 0, 0, 0, 0, 8, 30, 0, 0, 0, 0, 0, 0, 30, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 1, 1, 1, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 1, 0, { 0, 1 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 2: Mech */
        0xC0000002u, 250, 0, /* name, cost, unknown06 */
        2, 3, { 2, 2 }, /* movement, ammo, unknown0A */
        1, 1, 70, 1, /* min/max attack range, fuel, infinite ammo */
        0, 0, 1, 1, 1, { 48, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 85, 80, 55, 55, 25, 15, 70, 85, 85, 75, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 55, 0, 0, 15, 10, 10 }, /* primary damage */
            { 0, 65, 55, 55, 18, 15, 5, 8, 5, 1, 15, 35, 35, 20, 0, 0, 0, 0, 12, 35, 0, 0, 0, 0, 0, 0, 35, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 1, 1, 1, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 1, 1, { 2, 3 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 3: Bike */
        0xC0000003u, 250, 0, /* name, cost, unknown06 */
        5, 0, { 2, 2 }, /* movement, ammo, unknown0A */
        1, 1, 70, 1, /* min/max attack range, fuel, infinite ammo */
        0, 2, 4, 2, 1, { 16, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 65, 55, 55, 18, 15, 5, 8, 5, 1, 15, 35, 35, 20, 0, 0, 0, 0, 12, 35, 0, 0, 0, 0, 0, 0, 35, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 1, 2, { 4, 5 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 4: name resolved by localized text ID */
        0xC0000007u, 400, 0, /* name, cost, unknown06 */
        8, 0, { 5, 5 }, /* movement, ammo, unknown0A */
        1, 1, 80, 1, /* min/max attack range, fuel, infinite ammo */
        1, 1, 3, 2, 4, { 16, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 75, 65, 65, 35, 30, 8, 8, 5, 1, 45, 55, 55, 45, 0, 0, 0, 0, 18, 35, 0, 0, 0, 0, 0, 0, 25, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 3, { 6, 6 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 5: Flare */
        0xC0000008u, 500, 0, /* name, cost, unknown06 */
        5, 3, { 2, 5 }, /* movement, ammo, unknown0A */
        1, 1, 60, 1, /* min/max attack range, fuel, infinite ammo */
        1, 2, 2, 4, 4, { 16, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 80, 70, 70, 60, 50, 45, 10, 5, 1, 45, 55, 55, 45, 0, 0, 0, 0, 18, 35, 0, 0, 0, 0, 0, 0, 25, 0, 0, 5, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 4, { 7, 7 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 6: name resolved by localized text ID */
        0xC000000Du, 700, 0, /* name, cost, unknown06 */
        6, 6, { 3, 5 }, /* movement, ammo, unknown0A */
        1, 1, 60, 0, /* min/max attack range, fuel, infinite ammo */
        1, 2, 2, 4, 4, { 19, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 105, 105, 105, 60, 50, 45, 15, 10, 5, 50, 55, 55, 50, 70, 70, 75, 75, 105, 120, 0, 0, 0, 0, 0, 0, 25, 0, 0, 10, 5, 5 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 5, { 8, 8 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 7: Tank */
        0xC0000006u, 700, 0, /* name, cost, unknown06 */
        6, 6, { 3, 5 }, /* movement, ammo, unknown0A */
        1, 1, 70, 1, /* min/max attack range, fuel, infinite ammo */
        1, 2, 2, 4, 4, { 48, 32 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 45, 35, 35, 85, 80, 75, 55, 35, 20, 70, 85, 85, 75, 0, 0, 0, 0, 0, 0, 8, 8, 9, 9, 18, 55, 30, 0, 0, 20, 15, 15 }, /* primary damage */
            { 0, 75, 70, 70, 40, 35, 8, 8, 5, 1, 45, 55, 55, 45, 0, 0, 0, 0, 18, 40, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 6, { 9, 9 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 8: name resolved by localized text ID */
        0xC0000005u, 1200, 0, /* name, cost, unknown06 */
        5, 5, { 2, 7 }, /* movement, ammo, unknown0A */
        1, 1, 50, 1, /* min/max attack range, fuel, infinite ammo */
        1, 2, 2, 4, 4, { 112, 64 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 50, 40, 40, 95, 90, 90, 70, 55, 35, 85, 90, 90, 90, 0, 0, 0, 0, 0, 0, 10, 10, 12, 12, 22, 55, 35, 0, 0, 35, 30, 30 }, /* primary damage */
            { 0, 90, 80, 80, 40, 35, 8, 8, 5, 1, 45, 60, 60, 45, 0, 0, 0, 0, 24, 40, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 7, { 10, 10 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 9: name resolved by localized text ID */
        0xC0000004u, 1600, 0, /* name, cost, unknown06 */
        4, 5, { 2, 8 }, /* movement, ammo, unknown0A */
        1, 1, 50, 1, /* min/max attack range, fuel, infinite ammo */
        1, 2, 2, 4, 4, { 112, 64 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 55, 45, 45, 105, 105, 105, 85, 75, 55, 105, 105, 105, 105, 0, 0, 0, 0, 0, 0, 12, 12, 14, 14, 28, 65, 40, 0, 0, 55, 45, 45 }, /* primary damage */
            { 0, 105, 95, 95, 45, 40, 10, 10, 10, 1, 45, 65, 65, 45, 0, 0, 0, 0, 35, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 8, { 11, 11 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 10: name resolved by localized text ID */
        0xC000000Au, 600, 0, /* name, cost, unknown06 */
        5, 6, { 3, 5 }, /* movement, ammo, unknown0A */
        2, 3, 50, 0, /* min/max attack range, fuel, infinite ammo */
        2, 2, 2, 4, 3, { 116, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 90, 85, 85, 80, 75, 65, 60, 45, 35, 75, 80, 80, 70, 0, 0, 0, 0, 0, 0, 45, 45, 55, 55, 65, 100, 55, 0, 0, 45, 35, 35 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 9, { 12, 12 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 11: name resolved by localized text ID */
        0xC000000Cu, 1500, 0, /* name, cost, unknown06 */
        5, 5, { 3, 7 }, /* movement, ammo, unknown0A */
        3, 5, 50, 0, /* min/max attack range, fuel, infinite ammo */
        2, 1, 3, 2, 3, { 116, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 95, 90, 90, 90, 85, 75, 70, 55, 45, 80, 85, 85, 80, 0, 0, 0, 0, 0, 0, 55, 55, 65, 65, 75, 105, 65, 0, 0, 55, 45, 45 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 10, { 13, 13 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 12: name resolved by localized text ID */
        0xC000000Eu, 1200, 0, /* name, cost, unknown06 */
        5, 5, { 5, 7 }, /* movement, ammo, unknown0A */
        3, 6, 50, 0, /* min/max attack range, fuel, infinite ammo */
        2, 1, 3, 2, 3, { 3, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 100, 100, 100, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 11, { 14, 14 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 13: Rig */
        0xC0000009u, 500, 0, /* name, cost, unknown06 */
        6, 1, { 1, 4 }, /* movement, ammo, unknown0A */
        0, 0, 99, 0, /* min/max attack range, fuel, infinite ammo */
        1, 1, 2, 4, 2, { 0, 16 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        1, 1, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        1, 1, 0, 1, 12, { 15, 15 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 14: name resolved by localized text ID */
        0xC000000Fu, 2000, 0, /* name, cost, unknown06 */
        9, 6, { 5, 9 }, /* movement, ammo, unknown0A */
        1, 1, 99, 0, /* min/max attack range, fuel, infinite ammo */
        3, 3, 5, 16, 4, { 3, 1 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 55, 65, 80, 65, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5680, data_ov000_021b5660, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 1 }, /* cargo, load class, load mask */
        0, 1, 18, 0, 13, { 16, 16 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 15: name resolved by localized text ID */
        0xC0000010u, 2000, 0, /* name, cost, unknown06 */
        7, 6, { 3, 9 }, /* movement, ammo, unknown0A */
        1, 1, 99, 0, /* min/max attack range, fuel, infinite ammo */
        3, 3, 5, 16, 4, { 116, 1 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 115, 110, 110, 105, 105, 85, 105, 95, 75, 105, 105, 95, 105, 0, 0, 0, 0, 0, 0, 85, 85, 95, 50, 95, 120, 80, 0, 0, 90, 75, 75 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5680, data_ov000_021b5660, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 1 }, /* cargo, load class, load mask */
        0, 1, 18, 0, 14, { 17, 17 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 16: name resolved by localized text ID */
        0xC0000019u, 1300, 0, /* name, cost, unknown06 */
        8, 9, { 4, 10 }, /* movement, ammo, unknown0A */
        1, 1, 99, 0, /* min/max attack range, fuel, infinite ammo */
        3, 3, 5, 16, 4, { 19, 1 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 55, 45, 45, 18, 15, 5, 8, 5, 1, 15, 20, 20, 15, 40, 45, 55, 45, 75, 90, 0, 0, 0, 0, 0, 0, 5, 0, 0, 1, 1, 1 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5680, data_ov000_021b5660, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 1 }, /* cargo, load class, load mask */
        0, 1, 18, 0, 15, { 18, 18 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 17: name resolved by localized text ID */
        0xC0000017u, 1500, 0, /* name, cost, unknown06 */
        7, 3, { 4, 10 }, /* movement, ammo, unknown0A */
        1, 1, 40, 0, /* min/max attack range, fuel, infinite ammo */
        3, 2, 5, 16, 4, { 119, 1 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 90, 85, 85, 80, 80, 45, 75, 65, 55, 70, 80, 70, 75, 45, 55, 65, 55, 85, 95, 45, 65, 55, 40, 85, 105, 50, 0, 0, 55, 45, 45 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5680, data_ov000_021b5660, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 1 }, /* cargo, load class, load mask */
        0, 1, 18, 0, 16, { 19, 19 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 18: name resolved by localized text ID */
        0xC0000011u, 900, 0, /* name, cost, unknown06 */
        6, 6, { 2, 6 }, /* movement, ammo, unknown0A */
        1, 1, 99, 1, /* min/max attack range, fuel, infinite ammo */
        4, 3, 5, 16, 4, { 118, 2 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 45, 35, 35, 75, 75, 10, 70, 45, 35, 65, 75, 55, 70, 0, 0, 0, 0, 0, 0, 25, 25, 25, 5, 25, 85, 20, 0, 0, 20, 15, 15 }, /* primary damage */
            { 0, 75, 65, 65, 30, 30, 1, 8, 8, 1, 25, 35, 25, 20, 0, 0, 0, 0, 65, 85, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1 }  /* secondary damage */
        },
        0, data_ov000_021b5640, data_ov000_021b5620, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 1, 1 }, /* cargo, load class, load mask */
        0, 1, 18, 0, 17, { 20, 20 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 19: transport */
        0xC0000012u, 500, 0, /* name, cost, unknown06 */
        6, 0, { 1, 5 }, /* movement, ammo, unknown0A */
        0, 0, 99, 0, /* min/max attack range, fuel, infinite ammo */
        4, 3, 5, 16, 2, { 0, 2 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5640, data_ov000_021b5620, /* unknown57, property mask, fuel table */
        1, 2, { 0, 0, 0, 0, 0, 1, 1 }, /* cargo, load class, load mask */
        0, 1, 18, 1, 18, { 21, 21 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 20: name resolved by localized text ID */
        0xC0000013u, 2500, 0, /* name, cost, unknown06 */
        5, 6, { 3, 11 }, /* movement, ammo, unknown0A */
        3, 5, 99, 0, /* min/max attack range, fuel, infinite ammo */
        5, 4, 6, 32, 3, { 116, 4 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 75, 70, 70, 70, 70, 65, 65, 50, 40, 70, 75, 75, 65, 0, 0, 0, 0, 0, 0, 45, 50, 65, 65, 75, 95, 55, 0, 0, 55, 45, 45 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5600, data_ov000_021b55e0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 19, 0, 19, { 22, 22 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 21: Carrier */
        0xC000001Au, 2800, 0, /* name, cost, unknown06 */
        5, 4, { 4, 11 }, /* movement, ammo, unknown0A */
        1, 1, 99, 1, /* min/max attack range, fuel, infinite ammo */
        5, 4, 6, 32, 6, { 3, 4 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 35, 35, 40, 40, 45, 55, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5600, data_ov000_021b55e0, /* unknown57, property mask, fuel table */
        2, 6, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 19, 0, 20, { 23, 23 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 22: Submarine */
        0xC0000016u, 2000, 0, /* name, cost, unknown06 */
        6, 6, { 5, 9 }, /* movement, ammo, unknown0A */
        1, 1, 70, 0, /* min/max attack range, fuel, infinite ammo */
        5, 4, 6, 32, 4, { 12, 8 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 110, 55, 20, 85, 120, 0, 55, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5600, data_ov000_021b55e0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 19, 0, 21, { 25, 25 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 23: name resolved by localized text ID */
        0xC0000014u, 1600, 0, /* name, cost, unknown06 */
        6, 9, { 5, 8 }, /* movement, ammo, unknown0A */
        1, 1, 99, 1, /* min/max attack range, fuel, infinite ammo */
        5, 4, 6, 32, 4, { 11, 4 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 38, 38, 95, 28, 40, 85, 0, 95, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 105, 105, 105, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5600, data_ov000_021b55e0, /* unknown57, property mask, fuel table */
        2, 5, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 19, 0, 22, { 26, 26 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 24: name resolved by localized text ID */
        0xC0000015u, 1000, 0, /* name, cost, unknown06 */
        6, 0, { 1, 6 }, /* movement, ammo, unknown0A */
        0, 0, 99, 0, /* min/max attack range, fuel, infinite ammo */
        5, 4, 7, 32, 5, { 0, 4 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5600, data_ov000_021b55e0, /* unknown57, property mask, fuel table */
        2, 4, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 19, 0, 23, { 27, 27 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 25: name resolved by localized text ID */
        0xC0000018u, 600, 0, /* name, cost, unknown06 */
        7, 1, { 2, 5 }, /* movement, ammo, unknown0A */
        1, 1, 99, 0, /* min/max attack range, fuel, infinite ammo */
        5, 4, 7, 32, 5, { 4, 4 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 40, 40, 40, 55, 75, 0, 0, 0, 0, 0, 0 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b5600, data_ov000_021b55e0, /* unknown57, property mask, fuel table */
        1, 3, { 0, 0, 0, 0, 0, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 19, 0, 24, { 28, 28 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
    { /* kind 26: name resolved by localized text ID */
        0xC000000Bu, 1100, 0, /* name, cost, unknown06 */
        4, 6, { 2, 0 }, /* movement, ammo, unknown0A */
        1, 3, 50, 0, /* min/max attack range, fuel, infinite ammo */
        2, 2, 4, 2, 3, { 114, 64 }, /* class, unknown11, movement type, flags, AI role, unknown15 */
        {
            { 0, 75, 65, 65, 75, 75, 75, 75, 65, 55, 65, 70, 70, 65, 0, 0, 0, 0, 45, 55, 0, 0, 0, 0, 0, 0, 55, 0, 0, 55, 45, 45 }, /* primary damage */
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }  /* secondary damage */
        },
        0, data_ov000_021b56a0, data_ov000_021df5c0, /* unknown57, property mask, fuel table */
        0, 0, { 0, 0, 0, 0, 1, 0, 0 }, /* cargo, load class, load mask */
        0, 1, 0, 0, 25, { 29, 29 } /* supply flags, unknown6B, fixup, status tile, sprites */
    },
};
