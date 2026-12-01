#!/usr/bin/env python3
"""Host checks of the new active AI ordering function and two unlinked drafts.
Not an emulator differential test. The retail ROM check is separate."""
from pathlib import Path
from test_game_drafts import body, ROOT
import os, subprocess, tempfile

MATCH = 'ov000_0219C7EC_part_0219CDF4.c'
DRAFTS = {'ScoreAiUnitsByProperty':'ov000_0219C7EC_part_0219CD0C.c',
          'EnemyHasSeaUnit':'ov000_021A860C_part_021A860C.c'}

def run(source):
    with tempfile.TemporaryDirectory() as d:
        p = Path(d)/'check.c'; p.write_text(source)
        out = Path(d)/'check'
        subprocess.run([os.environ.get('CC','cc'),'-std=c99','-O2','-I',str(ROOT/'include'),str(p),'-o',str(out)],check=True)
        subprocess.run([str(out)],check=True)

def main():
    source = (ROOT/'src/auto'/MATCH).read_text() + r'''
#include <assert.h>
#include <string.h>
static AiUnitOrderMapView map;
static AiUnitOrderMapView *mapPtr = &map;
AiUnitOrderMapView **gCurrentMap = &mapPtr;
u8 gAiUnitList[8];
static BattleMapUnit *selectedUnit;
s32 IsUnitSelected(BattleMapUnit *unit) { return unit == selectedUnit; }
int main(void) {
    const u8 original[] = {1,2,3,4,0,0,0,0};
    const u8 first[] = {2,3,4,1,0,0,0,0};
    const u8 middle[] = {1,3,4,2,0,0,0,0};
    memcpy(gAiUnitList,original,8); selectedUnit=&map.units[1];
    MoveSelectedAiUnitLast(); assert(!memcmp(gAiUnitList,first,8));
    memcpy(gAiUnitList,original,8); selectedUnit=&map.units[2];
    MoveSelectedAiUnitLast(); assert(!memcmp(gAiUnitList,middle,8));
    memcpy(gAiUnitList,original,8); selectedUnit=&map.units[4];
    MoveSelectedAiUnitLast(); assert(!memcmp(gAiUnitList,original,8));
    selectedUnit=&map.units[5]; MoveSelectedAiUnitLast(); assert(!memcmp(gAiUnitList,original,8));
    gAiUnitList[0]=0; MoveSelectedAiUnitLast(); assert(gAiUnitList[0]==0);
    return 0;
}'''
    run(source)
    source = '#include "common.h"\n#include "battle_map.h"\n#include "ov000_ai.h"\n#include <assert.h>\n#include <string.h>\n'
    source += '\n'.join(body(n,f) for n,f in DRAFTS.items()) + r'''
static u8 map[0x8000]; static void *mapPtr=map; void **gCurrentMap=&mapPtr;
u8 gAiUnitList[8]; s8 gAiUnitScores[8];
u16 gPlayerUnitIdBase[5]={0,0,64,128,192};
u8 gUnitKindStats[27*UNIT_KIND_STATS_SIZE];
static u8 active[5]={0,1,1,0,1}; static int sorted;
s32 IsPlayerActive(s32 p){return active[p];}
s32 IsSameTeam(u16 a,s32 b){return a==b || (a==1 && b==4);}
s32 IsUnitProductionTerrain(u8 terrain){return (terrain & 31)==5;}
void SortAiUnitsBestFirst(s32 count){sorted=count;}
int main(void){
    BattleMapUnit *units=(BattleMapUnit*)(map+MAP_UNIT_RECORDS);
    M2C_FIELD(map,u16*,MAP_CURRENT_PLAYER)=1;
    gUnitKindStats[7*UNIT_KIND_STATS_SIZE+UNIT_KIND_STATS_FLAGS]=UNIT_KIND_FLAGS_SEA;
    units[1].kind=7; units[193].kind=7; units[129].kind=7; /* friendly, allied, inactive */
    assert(!EnemyHasSeaUnit());
    units[64+0x33].kind=7; /* exclusive bound */
    assert(!EnemyHasSeaUnit());
    units[64+0x32].kind=0xc7; /* packed kind with upper bits */
    assert(EnemyHasSeaUnit()); units[64+0x32].kind=0;
    assert(!EnemyHasSeaUnit());
    M2C_FIELD(map,u16*,MAP_ROW_OFFSETS)=0;
    for(int i=1;i<=6;i++) {gAiUnitList[i-1]=i; units[i].x=i; units[i].y=0; map[MAP_CELL_TERRAIN+i]=(i<=3?5:1);}
    units[2].firstCarried=10; units[2].nextCarried=11;
    units[3].firstCarried=10; units[3].nextCarried=0;
    units[5].firstCarried=10; units[5].nextCarried=11;
    units[6].firstCarried=10; units[6].nextCarried=0;
    ScoreAiUnitsByProperty(); assert(sorted==6);
    for(int i=0;i<6;i++)assert(gAiUnitScores[i]==5-i);
    return 0;
}'''
    run(source)
    print('PASS: AI order (first/middle/last/missing/empty), enemy naval scan boundaries and team filters, all six property/cargo scores.')
if __name__=='__main__': main()
