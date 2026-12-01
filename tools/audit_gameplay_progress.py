#!/usr/bin/env python3
"""Partition the complete ARM9 function inventory without changing build inputs.

Scope groups are review queues, not a proof of ownership or portability.
Run audit_game_scope.py and audit_game_readability.py for the matching checkpoint
before updating this inventory. The full objdiff configuration remains canonical.
"""
import argparse
import csv
import json
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GAME = {'game_named', 'game_overlay_review', 'main_game_region_review'}
GROUPS = {
    'game_named': 'gameplay_review', 'game_overlay_review': 'gameplay_review',
    'main_game_region_review': 'gameplay_review', 'mixed_review': 'mixed_review',
    'library_review': 'library_review', 'main_library_region_review': 'library_review',
    'platform_assembly': 'retained_assembly', 'non_function': 'non_function',
}
MODULES = {
    'main': 'Main game and shared libraries', 'itcm': 'Fast memory: game and hardware',
    'overlays/ov000': 'Battle and AI', 'overlays/ov001': 'Front end and wireless',
    'overlays/ov002': 'Battle animation', 'overlays/ov003': 'Battle setup and mode UI',
    'overlays/ov004': 'Campaign events', 'overlays/ov005': 'Records and results',
    'overlays/ov006': 'Save, keypad and map exchange', 'overlays/ov007': 'Map editor',
    'overlays/ov009': 'Link transport and UI', 'overlays/ov010': 'Online and voice',
    'overlays/ov011': 'Intro and title UI',
}

def read(path):
    with path.open(encoding='utf-8', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))

def write(path, rows, fields):
    with path.open('w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, fieldnames=fields, delimiter='\t', lineterminator='\n')
        w.writeheader(); w.writerows(rows)

def key(row):
    return (row['module'], int(row['address'], 16), row['symbol'])

def normal(path):
    return path.replace('\\', '/')

def metrics(rows):
    c = sum(r['language_category'] == 'matched_c' for r in rows)
    retain = sum(r['language_category'] == 'retain_asm' for r in rows)
    marker = sum(r['language_category'] == 'nonroutine_marker' for r in rows)
    pending = len(rows) - c - retain - marker
    epilogue = sum(r['language_category'] == 'compiler_epilogue_label' for r in rows)
    return dict(total_symbols=len(rows), matching_c=c, assembly_candidates=pending-epilogue, compiler_epilogue_labels=epilogue,
                retained_assembly=retain, non_function_markers=marker,
                named_and_comment_present=sum(r['readability_screen'] == 'named_and_comment_present' for r in rows),
                c_coverage_percent=round(100*c/(c+pending), 6) if c+pending else None)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--scope', type=Path, default=ROOT/'docs/game_scope_29.tsv')
    p.add_argument('--readability', type=Path, default=ROOT/'docs/game_readability_29.tsv')
    p.add_argument('--config', type=Path, default=ROOT/'objdiff.json')
    p.add_argument('--out', type=Path, default=ROOT/'docs/gameplay')
    args = p.parse_args()
    scope, readability = read(args.scope), read(args.readability)
    rd = {key(r): r for r in readability}
    if len(rd) != len(readability) or len({key(r) for r in scope}) != len(scope):
        raise ValueError('Duplicate function identities in the source inventories')
    if not set(rd).issubset({key(r) for r in scope}):
        raise ValueError('Readability inventory does not correspond to scope inventory')
    units = json.loads(args.config.read_text(encoding='utf-8-sig'))['units']
    paths = {normal(u['metadata']['source_path']):u['name'] for u in units if u.get('metadata',{}).get('source_path')}
    if len(paths) != len(units):
        raise ValueError('Expected one distinct source path per objdiff unit')
    rows, by_source = [], defaultdict(list)
    for r in scope:
        src = normal(r['source'])
        if src not in paths:
            raise ValueError(f"Missing active objdiff unit for {r['symbol']}: {src}")
        s = rd.get(key(r), {})
        if s and r['language_category'] != 'matched_c':
            raise ValueError('Stale readability inventory for non-C function')
        row = dict(review_group=GROUPS[r['scope']], module_role=MODULES.get(r['module'], r['module']),
                   **r, objdiff_unit=paths[src],
                   readability_screen=s.get('screening', 'not_screened'),
                   existing_comment=s.get('existing_comment', ''))
        rows.append(row); by_source[src].append(row)
    args.out.mkdir(parents=True, exist_ok=True)
    fields = list(rows[0])
    groups = {name:[r for r in rows if r['review_group']==name] for name in sorted(set(GROUPS.values()))}
    write(args.out/'all_functions.tsv', rows, fields)
    for name, rr in groups.items():
        write(args.out/(name+'.tsv'), rr, fields)
    pending = [r for r in groups['gameplay_review'] if r['language_category'] != 'matched_c']
    rank = {'first':0,'next':1,'review':2,'library_boundary_review':3}
    pending.sort(key=lambda r:(rank.get(r['priority'],9),-int(r['incoming_calls_snapshot_17']),r['module'],int(r['address'],16)))
    write(args.out/'gameplay_remaining.tsv', pending, fields)
    cleanup = [r for r in groups['gameplay_review'] if r['language_category']=='matched_c' and r['readability_screen']!='named_and_comment_present']
    write(args.out/'gameplay_readability_review.tsv', cleanup, fields)
    modrows=[]
    for module in sorted({r['module'] for r in rows}):
        for group in sorted(groups):
            rr=[r for r in groups[group] if r['module']==module]
            if rr: modrows.append(dict(module=module,module_role=MODULES.get(module,module),review_group=group,**metrics(rr)))
    write(args.out/'module_progress.tsv', modrows, list(modrows[0]))
    unitrows=[]
    for u in units:
        src=normal(u['metadata']['source_path']); rr=by_source[src]; counts=Counter(r['review_group'] for r in rr)
        unitrows.append(dict(objdiff_unit=u['name'],source=src,reference_object=u['target_path'],built_object=u['base_path'],
            review_groups='; '.join(f'{g}: {n}' for g,n in sorted(counts.items())) or 'no tracked function symbols; keep in full build',
            **metrics(rr)))
    write(args.out/'source_unit_map.tsv',unitrows,list(unitrows[0]))
    result={'warning':'Provisional review scope, not a final game/SDK boundary. No units excluded from the full build or objdiff.',
            'inputs':{'scope':args.scope.name,'readability':args.readability.name,'config':args.config.name},
            'all_tracked':metrics(rows),'groups':{g:metrics(rr) for g,rr in groups.items()},
            'objdiff_units':len(units),'gameplay_readability_review':len(cleanup),
            'gameplay_remaining':len(pending)}
    (args.out/'progress.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print(json.dumps(result,indent=2))

if __name__=='__main__': main()
