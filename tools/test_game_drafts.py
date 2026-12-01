#!/usr/bin/env python3
"""Small host-side behavioral checks for one matching C body and two drafts.

These checks are NOT original-ROM differential tests or CodeWarrior matches.
Only well-formed movement streams are tested: retail routines have no lengths.
"""
from pathlib import Path
import os
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent.parent
DRAFTS = {
    'CountMovePathSteps': 'ov000_02169020_part_021697A0.c',
    'CopyMovePath': 'ov000_02169020_part_02169804.c',
    'AiGroupDirectCountWithinLimit': 'ov000_021A3DAC_part_021A4944.c',
}


def body(name, filename):
    text = (ROOT/'src/auto'/filename).read_text()
    m = re.search(r'(?m)^\w[^\n;]*\b'+re.escape(name)+r'\s*\([^;]*?\)\s*\{', text)
    if not m:
        raise ValueError('Definition not found: '+name)
    i, depth = m.end(), 1
    while depth:
        depth += (text[i] == '{') - (text[i] == '}')
        i += 1
    return text[m.start():i]


def main():
    # Extract the actual draft bodies rather than test an independently written substitute.
    source = '#include "common.h"\n#include "ov000_ai.h"\n#include <assert.h>\n#include <string.h>\n'
    source += '\n'.join(body(name, path) for name, path in DRAFTS.items())
    source += r'''
/* Independent test arrays mimic only the indexed field values, not the DS address layout. */
u8 gAiGroupDirectUnits[16], gAiGroupIndirectUnits[16], gAiGroupKind26Units[16];
int main(void) {
    s8 path[] = {0, 5, 1, 9, 4, 2, 10, 3, -1};
    s8 holds[] = {9, -1, 9, 10, 3, 4};
    s8 empty[] = {-1};
    s8 copy[16];
    memset(copy, 0x55, sizeof(copy));
    assert(CountMovePathSteps(path) == 3);
    assert(CountMovePathSteps(holds) == 1);
    assert(CountMovePathSteps(empty) == 0);
    CopyMovePath(path, copy);
    assert(memcmp(path, copy, sizeof(path)) == 0);
    assert(copy[sizeof(path)] == 0x55);
    memset(copy, 0x55, sizeof(copy));
    CopyMovePath(holds, copy);
    assert(memcmp(holds, copy, sizeof(holds)) == 0);
    assert(copy[sizeof(holds)] == 0x55);
    CopyMovePath(empty, copy);
    assert(copy[0] == -1);
    /* Exhaust the valid byte-count range and explicitly test group stride. */
    for (int indirect = 0; indirect <= 255; ++indirect) {
        for (int special = 0; special <= indirect; ++special) {
            int adjusted = indirect == special ? indirect : indirect - special + special/2;
            gAiGroupIndirectUnits[8] = indirect;
            gAiGroupKind26Units[8] = special;
            for (int direct = 0; direct <= 255; ++direct) {
                gAiGroupDirectUnits[8] = direct;
                assert(AiGroupDirectCountWithinLimit(1) == (direct <= adjusted*2));
            }
        }
    }
    assert(AiGroupDirectCountWithinLimit(0) == 1);
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as tmp:
        p = Path(tmp)/'draft_checks.c'
        p.write_text(source)
        out = Path(tmp)/'draft_checks'
        subprocess.run([os.environ.get('CC', 'cc'), '-std=c99', '-O2', '-I', str(ROOT/'include'), str(p), '-o', str(out)], check=True)
        subprocess.run([str(out)], check=True)
    print('PASS: actual draft bodies; movement steps, hold payloads, attack/copy distinction, AI composition and group stride.')
    print('Host checks only. CountMovePathSteps is linked; CopyMovePath and AiGroupDirectCountWithinLimit remain inactive.')


if __name__ == '__main__':
    main()
