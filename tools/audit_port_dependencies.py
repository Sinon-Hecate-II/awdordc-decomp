#!/usr/bin/env python3
"""Build a conservative, module-qualified ARM9 direct-call inventory for port planning.

This is NOT a reachability proof: callback tables, virtual methods, indirect calls,
and intra-object branches without relocation records may be absent. Hardware
boundaries are review suggestions based on names, not final portability decisions.
"""
from pathlib import Path
from collections import defaultdict, deque
from bisect import bisect_right
import csv
import re

ROOT = Path(__file__).resolve().parent.parent
CFG = ROOT / 'config/yw2e/arm9'
DOC = ROOT / 'docs'
ROOTS = {
    'battle': ['BeginPlayerTurn', 'AdvanceMapTurn', 'ApplyBattleDamage', 'LoadBattleMap'],
    'ai': ['UpdateAiTurn', 'ProcessAiCommandPhase', 'ProcessAiCommandStep'],
    'movement': ['UpdateMapCursor', 'SetMapCursor', 'CountMovePathSteps', 'CopyMovePath', 'UnitMove_ReadCommand'],
    'campaign_events': ['GetMapEventScript', 'EvalScriptConditions', 'IsMapEventConditionMet'],
    'map_data': ['LoadMapTileData', 'RebuildMapPropertyCells'],
    'save': ['SaveManager_ScanArchive', 'StoreSaveSlotProgress', 'VerifySaveBlock'],
    'presentation': ['InitUnitSprite', 'DrawTextSprite', 'ApplyScreenMode'],
}


def module_name(p):
    rel = p.parent.relative_to(CFG).as_posix()
    return 'main' if rel == '.' else rel


def target_module(m):
    if m.startswith('overlay('):
        return 'overlays/ov%03d' % int(m[8:-1])
    return m


def write_tsv(path, rows, fields):
    with path.open('w', encoding='utf-8', newline='') as f:
        writer = csv.DictWriter(f, delimiter='\t', fieldnames=fields, lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def main():
    with (DOC / 'function_build_inventory_16.tsv').open(encoding='utf-8') as f:
        functions = list(csv.DictReader(f, delimiter='\t'))
    by_key = {(f['module'], int(f['address'], 16)): f for f in functions}
    by_name = defaultdict(list)
    by_module = defaultdict(list)
    for key, f in by_key.items():
        by_name[f['symbol']].append(key)
        if int(f['size']):
            by_module[key[0]].append(key[1])
    for addresses in by_module.values():
        addresses.sort()

    def owner(module, addr):
        addresses = by_module[module]
        i = bisect_right(addresses, addr) - 1
        if i < 0:
            return None
        key = (module, addresses[i])
        return key if addr < key[1] + int(by_key[key]['size']) else None

    graph = defaultdict(set)
    edges = []
    unknown = 0
    for p in sorted(CFG.rglob('relocs.txt')):
        module = module_name(p)
        for line in p.read_text().splitlines():
            m = re.search(r'from:(0x[\da-fA-F]+)\s+kind:(\S+)\s+to:(0x[\da-fA-F]+)\s+module:(\S+)', line)
            if not m or 'call' not in m[2]:
                continue
            source_addr, target_addr = int(m[1], 16), int(m[3], 16)
            src, dst = owner(module, source_addr), (target_module(m[4]), target_addr)
            # Some Thumb pointers encode the state in bit zero.
            if dst not in by_key and dst[1] & 1:
                dst = (dst[0], dst[1] & ~1)
            if src is None or dst not in by_key:
                unknown += 1
                continue
            graph[src].add(dst)
            edges.append(dict(source_module=src[0], source=by_key[src]['symbol'], source_address=f'0x{src[1]:08x}', callsite=f'0x{source_addr:08x}', kind=m[2], target_module=dst[0], target=by_key[dst]['symbol'], target_address=f'0x{dst[1]:08x}'))
    write_tsv(DOC/'arm9_direct_calls_17.tsv', edges, ['source_module','source','source_address','callsite','kind','target_module','target','target_address'])

    # Two hops are a triage window, not the full dependency closure.
    reached = defaultdict(dict)
    roots_found = []
    for group, names in ROOTS.items():
        queue = deque()
        for name in names:
            for key in by_name[name]:
                roots_found.append(dict(subsystem=group, symbol=name, module=key[0], address=f'0x{key[1]:08x}', source=by_key[key]['source']))
                reached[key][group] = 0
                queue.append((key, 0))
        while queue:
            key, depth = queue.popleft()
            if depth >= 2:
                continue
            for nxt in sorted(graph[key]):
                if reached[nxt].get(group, 99) > depth + 1:
                    reached[nxt][group] = depth + 1
                    queue.append((nxt, depth + 1))
    write_tsv(DOC/'port_entrypoints_17.tsv', roots_found, ['subsystem','symbol','module','address','source'])

    def suggested_work(f):
        if f['category'] == 'retain_asm':
            return 'hardware/calling-contract boundary: preserve retail; review native equivalent'
        if f['category'] == 'review_compiler_thunk':
            return 'review native class layout and compiler-generated thunk'
        if f['category'] == 'review_low_level':
            return 'review low-level boundary or compiler intrinsic'
        if re.match(r'^(GX_|G2_|G3_|G3X_|OS_|DC_|IC_|MI_|PXI_|SND_|CARD_|FS_|WM_|SPI_|SaveDevice_|Fifo|Dma|DMA|Nitro|Runtime|_+[a-z])', f['symbol']):
            return 'review SDK/runtime interface before native implementation'
        if re.match(r'^(WFC|Wcm|DWC|Http|Gti|GT2|NatNeg|VoiceChat|SBServer|gpi|qr2|Mb_)', f['symbol']):
            return 'review optional network/platform dependency; do not discard retail code'
        return 'recover readable C and semantic types; inspect hardware dependencies'

    rows = []
    for key, f in by_key.items():
        if f['category'] in ('matched_c', 'nonroutine_marker'):
            continue
        distances = reached.get(key, {})
        rows.append(dict(symbol=f['symbol'], module=key[0], address=f['address'], category=f['category'], min_direct_call_depth=min(distances.values()) if distances else '', root_subsystems=', '.join(sorted(distances)), direct_relocation_references=f['direct_relocation_references'], active_source=f['source'], c_draft=f['c_draft'], suggested_work=suggested_work(f)))
    rows.sort(key=lambda r: (r['min_direct_call_depth'] if r['min_direct_call_depth'] != '' else 99, -int(r['direct_relocation_references']), r['module'], r['address']))
    write_tsv(DOC/'port_function_priorities_17.tsv', rows, ['symbol','module','address','category','min_direct_call_depth','root_subsystems','direct_relocation_references','active_source','c_draft','suggested_work'])
    print(f'{len(roots_found)} verified-address entrypoints; {len(edges)} resolved direct-call relocations; {unknown} unresolved direct-call relocations (not discarded from retail).')
    print(f'{len(rows)} assembly-side routines; {sum(r["min_direct_call_depth"] != "" for r in rows)} within the selected two-hop window.')
    print('Unseen in the window does not mean unused or safe to omit.')


if __name__ == '__main__':
    main()
