#!/usr/bin/env python3
"""Exercise the active, matching C move-path routine with a host marking stub."""
from pathlib import Path
from test_game_drafts import body, ROOT
import os, subprocess, tempfile


def main():
    source = '#include "common.h"\n#include <assert.h>\n'
    source += body('MarkUnitMovePath', 'main_020A7738_part_020A8050.c')
    source += r'''
static s32 marked[32][2], calls;
static u8 unit;
void MarkEnemyUnitsInArea(void *p,s32 x,s32 y,s32 mode) {
    assert(p == &unit && mode == 1 && calls < 32);
    marked[calls][0] = x; marked[calls++][1] = y;
}
static void check(s8 *path, const s32 (*expected)[2], s32 n) {
    s16 xy[2]={5,7}; calls=0;
    MarkUnitMovePath(&unit,xy,123,path);
    assert(calls==n && xy[0]==5 && xy[1]==7);
    for(s32 i=0;i<n;i++) {
        assert(marked[i][0]==expected[i][0]);
        assert(marked[i][1]==expected[i][1]);
    }
}
int main(void) {
    s8 path[]={0,1,3,2,-1,1};
    const s32 expected[][2]={{5,7},{4,7},{5,7},{5,6},{5,7}};
    check(path,expected,5);
    s8 end1[]={-1,1},end2[]={4,1},end3[]={10,1};
    check(end1,expected,1);check(end2,expected,1);check(end3,expected,1);
    s8 unknown[]={5,6,7,8,9,11,-2,4};
    const s32 unchanged[][2]={{5,7},{5,7},{5,7},{5,7},{5,7},{5,7},{5,7},{5,7}};
    check(unknown,unchanged,8);
    return 0;
}'''
    with tempfile.TemporaryDirectory() as d:
        p=Path(d)/'check.c';p.write_text(source);out=Path(d)/'check'
        subprocess.run([os.environ.get('CC','cc'),'-std=c99','-O2','-fsanitize=undefined','-fno-sanitize-recover=undefined','-I',str(ROOT/'include'),str(p),'-o',str(out)],check=True)
        subprocess.run([str(out)],check=True)
    print('PASS: active MarkUnitMovePath: starting tile, all four directions, all three terminators, unknown directions, unchanged input coordinates (UBSan).')

if __name__=='__main__':main()
