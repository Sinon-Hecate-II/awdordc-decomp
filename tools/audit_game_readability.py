#!/usr/bin/env python3
"""Inventory linked C bodies with descriptive symbol names and nearby comments.
This is a mechanical source-quality screening, not a semantic review, SDK
exclusion proof, or a claim that each function is portable. A comment can be
wrong. Retain unresolved names and missing comments in the output for review.
"""
import csv, re
from collections import Counter
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent

def main():
    with (ROOT/'docs/game_scope_29.tsv').open() as f:
        rows = list(csv.DictReader(f, delimiter='\t'))
    groups = {'game_named', 'game_overlay_review', 'main_game_region_review'}
    rows = [r for r in rows if r['language_category']=='matched_c' and r['scope'] in groups]
    cache, output = {}, []
    for r in rows:
        name = r['symbol']; p = ROOT/r['source']; comment = ''
        if not p.is_file(): status = 'missing_source'
        elif re.match(r'^(?:func_|FUN_|sub_|__sinit_|D_|loc_|thunk_|_dsd)', name, re.I): status = 'address_or_runtime_name'
        else:
            if p not in cache: cache[p] = p.read_text(errors='replace')
            s = cache[p]
            m = re.search(r'(?m)^\s*[\w*][^\n;{}]*\b'+re.escape(name)+r'\s*\([^;{}]*?\)\s*\{', s)
            if not m: status = 'body_not_found'
            else:
                c = re.search(r'/\*((?:(?!\*/).)*?)\*/\s*(?:#pragma[^\n]*\s*)*$', s[:m.start()].rstrip(), re.S)
                if not c: status = 'no_immediate_block_comment'
                else:
                    comment = ' '.join(x.strip(' *\t') for x in c.group(1).strip().splitlines()).strip()
                    if len(comment)<20 or re.match(r'^(?:Split from|original range|auto.generated)',comment,re.I): status = 'short_or_generic'
                    else: status = 'named_and_comment_present'
        output.append(dict(symbol=name,module=r['module'],address=r['address'],source=r['source'],scope=r['scope'],screening=status,existing_comment=comment))
    with (ROOT/'docs/game_readability_29.tsv').open('w',newline='') as f:
        w=csv.DictWriter(f, fieldnames=list(output[0]),delimiter='\t',lineterminator='\n'); w.writeheader();w.writerows(output)
    print(Counter(r['screening'] for r in output))
    print('Game-focused overlay subset:',Counter(r['module'] for r in output if r['screening']=='named_and_comment_present' and r['module'] in {'overlays/ov000','overlays/ov002','overlays/ov004','overlays/ov005','overlays/ov007','overlays/ov011'}))
if __name__=='__main__':main()
