#!/usr/bin/env python3
"""Host regression tests for the two matching C bodies; not an emulator test."""
from pathlib import Path
from test_game_drafts import body, ROOT
import os, subprocess, tempfile

source = '#include "common.h"\n#include "sprite.h"\n#include <assert.h>\n#include <stddef.h>\n'
source += body('CountMovePathSteps','ov000_02169020_part_021697A0.c') + '\n'
source += body('GetSpriteScriptFrameCount','main_02090E0C_part_02091AC0.c') + '\n'
source += r'''
struct SpriteHost { u8 prefix[SPRITE_LOOP_PTR]; u16 *script; };
int main(void) {
    const s8 ends[] = {-1,4,10};
    for (unsigned e=0;e<3;e++) {
        s8 empty[]={ends[e],0};
        assert(CountMovePathSteps(empty)==0);
        for(int hold=-128;hold<=127;hold++) {
            s8 path[]={0,9,(s8)hold,1,5,6,7,8,2,-2,3,ends[e],0};
            assert(CountMovePathSteps(path)==4);
        }
    }
    const u16 commands[]={SPRITE_CMD_STOP,SPRITE_CMD_END,SPRITE_CMD_LOOP};
    for(unsigned e=0;e<3;e++) {
        u16 entries[]={1,0,2,1,3,255,0,2,4,9,0,3,0,commands[e],0,4};
        struct SpriteHost sprite={{0},entries};
        assert(offsetof(struct SpriteHost,script)==SPRITE_LOOP_PTR);
        assert(GetSpriteScriptFrameCount(&sprite)==2);
        sprite.script=entries+12;
        assert(GetSpriteScriptFrameCount(&sprite)==0);
    }
    return 0;
}
'''
if __name__=='__main__':
    with tempfile.TemporaryDirectory() as d:
        p=Path(d)/'check.c'; p.write_text(source); out=Path(d)/'check'
        subprocess.run([os.environ.get('CC','cc'),'-std=c99','-O2','-fsanitize=undefined','-fno-sanitize-recover=undefined','-I',str(ROOT/'include'),str(p),'-o',str(out)],check=True)
        subprocess.run([str(out)],check=True)
    print('PASS: both matching C bodies; movement directions, all 256 hold bytes, three path terminators, ignored commands, timed sprite entries, three sprite terminators (UBSan).')
