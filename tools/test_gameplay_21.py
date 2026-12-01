#!/usr/bin/env python3
"""Host tests of the actual C bodies, not differential emulator tests.
The AI view is populated through native fields here; retail DS offsets and
bitfield encodings are checked by CodeWarrior and the byte-identical ROM.
"""
from pathlib import Path
import os, subprocess, tempfile
from test_game_drafts import body, ROOT

FUNCTIONS = {
    'AiRangeReachesAssignedMoveTarget': 'ov000_02187188_part_02187E50.c',
    'AiAssignedTargetInMovementRange': 'ov000_02187F7C_part_021889AC.c',
    'MoveUnitRecordAlongPath': 'ov000_02169020_part_02169998.c',
    'ApplyMovePath': 'main_020A7738_part_020A83E4.c',
    'GetSpriteScriptDuration': 'main_02090E0C_part_02091A84.c',
    'GetSpriteScriptFrameCount': 'main_02090E0C_part_02091AC0.c',
}

def main():
    source = '#include "ai_movement_map.h"\n#include "sprite.h"\n#include <assert.h>\n#include <string.h>\n'
    source += 'void *mapPointer; void **gCurrentMap = &mapPointer;\n'
    source += '\n'.join(body(name, filename) for name, filename in FUNCTIONS.items())
    source += r'''
int main(void) {
    static AiMovementMapView map;
    static s8 row[64];
    mapPointer = &map;
    map.selectedUnit = &map.units[1];
    map.selectedUnit->firstCarried = 2;
    map.rows[3] = row;
    map.selectedUnit->targetX = 5;
    map.selectedUnit->targetY = 3;
    map.units[2].targetX = 6;
    map.units[2].targetY = 3;
    row[5] = 0; row[6] = 1;
    assert(AiRangeReachesAssignedMoveTarget() == 1);
    assert(AiAssignedTargetInMovementRange() == 0);
    row[5] = -1;
    assert(AiRangeReachesAssignedMoveTarget() == 0);
    assert(AiAssignedTargetInMovementRange() == 1);
    row[6] = 0;
    assert(AiAssignedTargetInMovementRange() == 0);
    map.selectedUnit->targetX = 63;
    map.selectedUnit->targetY = 63; /* sentinel short-circuits absent row */
    assert(AiRangeReachesAssignedMoveTarget() == 0);
    row[6] = 2;
    assert(AiAssignedTargetInMovementRange() == 1);
    /* Direction, facing, attack, and hold-duration bytes; no wrapping clamp. */
    s8 commands[] = {0,5,9,4,2,10,1,2,4,3,-1};
    u8 unit[14] = {0,5,6};
    MoveUnitRecordAlongPath(unit, commands);
    assert(unit[1] == 5 && unit[2] == 8);
    unit[1] = 5; unit[2] = 6;
    ApplyMovePath(unit, commands);
    assert(unit[1] == 5 && unit[2] == 8);
    s8 wrap[] = {0,3,-1};
    unit[1] = 0; unit[2] = 0;
    ApplyMovePath(unit, wrap);
    assert(unit[1] == 255 && unit[2] == 255);
    /* Timed entries contribute duration; nonterminal commands count, not time. */
    u16 script[] = {3,8,0,2,5,9,0,7,0,255,90,1};
    struct { u8 prefix[8]; u16 *entries; } sprite;
    sprite.entries = script;
    assert(GetSpriteScriptDuration(&sprite) == 8);
    assert(GetSpriteScriptFrameCount(&sprite) == 2);
    script[9] = 1;
    assert(GetSpriteScriptDuration(&sprite) == 8);
    script[9] = 0;
    assert(GetSpriteScriptFrameCount(&sprite) == 2);
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as tmp:
        p = Path(tmp)/'test.c'; p.write_text(source)
        out = Path(tmp)/'test'
        subprocess.run([os.environ.get('CC','cc'), '-std=c99', '-O2', '-I', str(ROOT/'include'), str(p), '-o', str(out)], check=True)
        subprocess.run([str(out)], check=True)
    print('PASS: six actual gameplay C bodies; target sentinel, cargo priority, grid zero boundary, movement commands, sprite duration/count.')
if __name__ == '__main__': main()
