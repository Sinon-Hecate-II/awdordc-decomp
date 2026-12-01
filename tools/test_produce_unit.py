#!/usr/bin/env python3
"""Host contract checks for the actual matching ProduceUnit body; not gameplay emulation."""
import os, subprocess, tempfile
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
text = (ROOT/'src/auto/main_020A67FC_part_020A67FC.c').read_text()
start = text.index('void *ProduceUnit(')
end = text.index('\n#pragma peephole off', start)
source = '#include "common.h"\n#include "battle_map.h"\n#include <assert.h>\n#include <string.h>\n' + text[start:end] + r'''
static u32 mapStorage[0x7000/4];
static void *mapPointer = mapStorage;
void **gCurrentMap = &mapPointer;
static u8 unitRecord[14];
static int human, allocationFails, creates, pays, records, refreshes;
s32 GetUnitBuildCost(u16 player, s32 kind) { assert(player == 2 && kind == 3); return 150; }
void *CreateOwnedMapUnit(s32 x, s32 y, s32 kind, s32 player) {
    assert(x == 4 && y == 5 && kind == 3 && player == 2);
    ++creates; return allocationFails ? NULL : unitRecord;
}
void PayPlayerFunds(u16 player, s32 cost) { assert(player == 2 && cost == 1500); ++pays; M2C_FIELD(mapStorage,s32 *,PLAYER_FUNDS_OFF+2*MAP_PLAYER_STRIDE)-=cost; }
s32 IsPlayerHuman(u16 player) { assert(player == 2); return human; }
void AddRecordValue(s32 id, s32 n) { assert(id == 0x2b && n == 1); ++records; }
void RefreshMapView(void) { ++refreshes; }
int main(void) {
    M2C_FIELD(mapStorage,u16 *,MAP_CURRENT_PLAYER)=2;
    M2C_FIELD(mapStorage,s32 *,PLAYER_FUNDS_OFF+2*MAP_PLAYER_STRIDE)=1499;
    assert(ProduceUnit(4,5,3)==NULL && !creates && !pays && !records && !refreshes);
    M2C_FIELD(mapStorage,s32 *,PLAYER_FUNDS_OFF+2*MAP_PLAYER_STRIDE)=3000;
    allocationFails=1;
    assert(ProduceUnit(4,5,3)==NULL && creates==1 && !pays && !records && !refreshes);
    allocationFails=0; human=1;
    assert(ProduceUnit(4,5,3)==unitRecord && creates==2 && pays==1 && records==1 && refreshes==1);
    assert(M2C_FIELD(mapStorage,s32 *,PLAYER_FUNDS_OFF+2*MAP_PLAYER_STRIDE)==1500);
    human=0;
    assert(ProduceUnit(4,5,3)==unitRecord && creates==3 && pays==2 && records==1 && refreshes==2);
    assert(M2C_FIELD(mapStorage,s32 *,PLAYER_FUNDS_OFF+2*MAP_PLAYER_STRIDE)==0);
    return 0;
}
'''
with tempfile.TemporaryDirectory() as d:
    p = Path(d)/'test.c'; p.write_text(source); exe=Path(d)/'test'
    subprocess.run([os.environ.get('CC','cc'),'-std=c99','-Wall','-Wextra','-Werror','-I',str(ROOT/'include'),str(p),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS: production cost, player argument, allocation failure, human records, AI and exact-funds purchase.')
