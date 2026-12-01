#!/usr/bin/env python3
"""Host regression tests for the two inactive AI range drafts; not ROM differential tests."""
from pathlib import Path
from test_game_drafts import body, ROOT
import os, subprocess, tempfile

DRAFT = 'ov000_02178E84_part_02178E84.c'

def main():
    source = '#include "common.h"\n#include "battle_map.h"\n#include "ov000_ai.h"\n#include <assert.h>\n'
    source += '\n'.join(body(n, DRAFT) for n in ('func_ov000_02179b08', 'GetAiUnitRange'))
    source += r'''
static union { void *align; u8 bytes[0x6000]; } map;
static union { u16 align; u8 bytes[32]; } command;
static u8 settings[32], unit[16], other[16];
static void *mapPtr = map.bytes;
void **gCurrentMap = &mapPtr;
void *gAiCommandState = command.bytes, *gAiSettings = settings;
u8 gUnitKindFlags[64 * UNIT_KIND_STATS_SIZE];
static s32 moveValue, moveCalls, footCalls, switchCursor;
s32 IsFootUnitKind(u32 id) {
    ++footCalls;
    if (switchCursor) M2C_FIELD(map.bytes, void **, MAP_CURSOR_UNIT) = other;
    return id == 1;
}
s32 GetAiUnitMoveRange(void *p) { assert(p == unit); ++moveCalls; return moveValue; }
static void check(s32 current, s32 explicitUnit) {
    assert(GetAiUnitRange(0,0,0) == current);
    assert(func_ov000_02179b08(unit) == explicitUnit);
}
int main(void) {
    settings[14]=3; settings[15]=7;
    check(110,110); assert(!footCalls && !moveCalls); /* disabled, no cursor */
    M2C_FIELD(command.bytes,u16*,AI_COMMAND_STATE_MODE)=0xff20;
    M2C_FIELD(map.bytes,void**,MAP_CURSOR_UNIT)=unit;
    unit[0]=0xc1; command.bytes[AI_COMMAND_STATE_MOVE_RANGE]=2;
    check(110,110); /* kind flag absent */
    gUnitKindFlags[UNIT_KIND_STATS_SIZE]=1;
    unit[11]=0x80; check(110,110); assert(!footCalls && !moveCalls);
    unit[11]=0; check(12,12); assert(!moveCalls); /* foot floor */
    unit[11]=0x10; check(28,28);
    unit[11]=0x20; check(12,12); /* target flag not scale selector */
    unit[0]=0xc2; gUnitKindFlags[2*UNIT_KIND_STATS_SIZE]=4;
    moveValue=5; check(6,15); assert(moveCalls==1);
    command.bytes[AI_COMMAND_STATE_MOVE_RANGE]=22; moveValue=22; settings[14]=5;
    check(110,110); /* exactly at cap */
    moveValue=23; command.bytes[AI_COMMAND_STATE_MOVE_RANGE]=23; check(110,110);
    settings[14]=0; check(0,0);
    settings[14]=3; unit[11]=0; other[11]=0x10;
    command.bytes[AI_COMMAND_STATE_MOVE_RANGE]=2; switchCursor=1;
    assert(GetAiUnitRange(0,0,0)==14); /* reload after foot check */
    return 0;
}'''
    with tempfile.TemporaryDirectory() as d:
        p=Path(d)/'check.c'; p.write_text(source); out=Path(d)/'check'
        subprocess.run([os.environ.get('CC','cc'),'-std=c99','-O2','-fsanitize=undefined','-fno-sanitize-recover=undefined','-I',str(ROOT/'include'),str(p),'-o',str(out)],check=True)
        subprocess.run([str(out)],check=True)
    print('PASS: actual AI range drafts, disabled mode, packed kind, bypass, floor, scale selection, cap, explicit movement budget and cursor reload (UBSan).')
    print('Inactive C only; no matching function promoted.')
if __name__=='__main__': main()
