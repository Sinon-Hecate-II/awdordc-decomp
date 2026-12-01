#!/usr/bin/env python3
"""Host layout/value smoke test for the C battle data; no ROM or DS emulator required.
The land fuel-table BSS is supplied only as a test stand-in. This does not test
its runtime initialization or prove native gameplay parity.
"""
import argparse, subprocess, tempfile
from pathlib import Path
ROOT=Path(__file__).resolve().parent.parent
C=r'''
#include "battle_rule_data.h"
#include "battle_map.h"
#include <assert.h>
s8 data_ov000_021df5c0[32]; /* test-only storage for the DS BSS symbol */
int main(void) {
    const UnitKindRecord *infantry = &gUnitKindStats[1];
    assert(infantry->buildCost == 150 && infantry->moveRange == 3);
    assert(infantry->maxFuel == 99 && infantry->minAttackRange == 1);
    assert(infantry->maxAttackRange == 1 && infantry->infiniteAmmo == 1);
    assert(infantry->damagePercent[1][1] == 55);
    assert(infantry->terrainFuelCost == data_ov000_021df5c0);
    assert(gUnitKindStats[0].propertyMask == NULL);
    assert(gUnitKindStats[22].terrainFuelCost == data_ov000_021b55e0);
    assert(gTerrainDefenseStars[3] == 3 && gTerrainDefenseStars[4] == 4);
    assert(gTerrainPropertyType[17] == 1 && gTerrainPropertyType[18] == 2 && gTerrainPropertyType[19] == 3);
    assert(data_ov000_021b56e0[0][0] == -1 && data_ov000_021b56e0[0][1] == 1);
    assert(gUnitProductionTerrain[9] && !gProductionSiteTerrain[9]);
    assert(sizeof(CommanderBonus) == 72);
    assert(sizeof(gCommanderBonusTable) == 2016);
    assert(offsetof(CommanderBonus, zoneRadius) == 12);
    assert(offsetof(CommanderBonus, kindEnabled) == 17);
    assert(offsetof(CommanderBonus, kindSelectable) == 44);
    assert(gCommanderBonusTable[0].zoneRadius == 2);
    assert(gCommanderBonusTable[1].base.stat[2] == 2);
    assert(gCommanderBonusTable[15].base.valueA == 300);
    for (int row = 0; row < COMMANDER_BONUS_RECORD_COUNT; ++row) {
        for (int kind = 0; kind < BATTLE_UNIT_KIND_COUNT; ++kind) {
            assert(gCommanderBonusTable[row].kindEnabled[kind] == 0 || gCommanderBonusTable[row].kindEnabled[kind] == 1);
            assert(gCommanderBonusTable[row].kindSelectable[kind] == 0 || gCommanderBonusTable[row].kindSelectable[kind] == 1);
        }
    }
    return 0;
}
'''
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--cc',default='cc');a=p.parse_args()
with tempfile.TemporaryDirectory() as d:
    src=Path(d)/'test.c';src.write_text(C);exe=Path(d)/'test'
    subprocess.run([a.cc,'-std=c99','-Wall','-Wextra','-Werror','-I',str(ROOT/'include'),str(src),*[str(x) for x in sorted((ROOT/'src/auto').glob('battle_data_*.c'))],'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('Host battle-rule data smoke test PASS')
