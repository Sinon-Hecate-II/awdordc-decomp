#!/usr/bin/env python3
"""Create a conservative game/SDK review inventory, not an exclusion proof.
The input ledger reflects the verified source linkage. Overlay roles and main
address regions are triage hints only; names and call references do not establish
runtime reachability or portability. Never use this output to remove functions.
"""
from pathlib import Path
from collections import Counter, defaultdict
import csv, re, json, argparse
ROOT = Path(__file__).resolve().parent.parent
DOC = ROOT / 'docs'
GAME_OVERLAYS = {'overlays/ov000':'battle and AI','overlays/ov002':'battle animation','overlays/ov004':'campaign event scripts','overlays/ov005':'records and results','overlays/ov007':'map editor','overlays/ov011':'intro and title UI'}
MIXED_OVERLAYS = {'overlays/ov001':'front-end, wireless, keyboard and menus','overlays/ov003':'battle setup, mode selection and link UI','overlays/ov006':'saves, keypad and map exchange','overlays/ov009':'link transport and presentation','overlays/ov010':'online/voice transport and presentation'}
# Explicit roots are more reliable than names inferred from an address region.
GAME_ROOTS = {'ProduceUnit','GetMapEventScript','CountMovePathSteps','CopyMovePath','AiGroupDirectCountWithinLimit','AiRangeReachesAssignedMoveTarget','AiAssignedTargetInMovementRange','SetMapCursor','InitUnitSprite','DrawTextSprite','RebuildMapPropertyCells','StoreSaveSlotProgress','ApplyMovePath','PopCarriedUnitMenuState','SetAllyTeamColor','func_020d0a08'}
SDK_PREFIX = re.compile(r'^(?:OS_|GX_|G3X_|DC_|IC_|MI_|WFC_|Wfc_|SND_|MB_|Mb_|gpi|gti2|gt2|ghi|Qr2|NatNeg_|SBServer|Tls|MD5|SHA1|RC4|BigNum|GsCrypt|Fifo|Arm7|Tcp|Socket|Dns|HttpClient|Nas_)')
GAME_PREFIX = re.compile(r'^(?:Ai|MapEditor|MapEdit|MapScript|ScriptCmd_|UnitMove_|UnitPath_|BattleResults_|ProductionMenu_|RecordsMenu_|HistoryMenu_|GetCoZone|GetCommander|SetCoPower|GetUnitKind|GetUnitMove|GetUnitAttack|GetUnitDamage|GetUnitMax|IsUnitVisible|GetCampaignMap|SetCampaignMap|LoadBattleMap|BeginPlayerTurn|AdvanceMapTurn|ApplyBattleDamage|LoadMapTileData|MarkAttackRange|MarkUnitAttackRange|GetPlayerRelation|IsSameTeam)')

def read(p):
    with p.open(encoding='utf-8', newline='') as f: return list(csv.DictReader(f, delimiter='\t'))
def write(p, rows):
    with p.open('w', encoding='utf-8', newline='') as f:
        w=csv.DictWriter(f, fieldnames=list(rows[0]), delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ledger', default='function_language_ledger_29.tsv')
    parser.add_argument('--checkpoint', default='29')
    args=parser.parse_args()
    ledger=read(DOC/args.ledger)
    roots=GAME_ROOTS | {r['symbol'] for r in read(DOC/'port_entrypoints_17.tsv') if r['subsystem'] != 'save' or r['symbol']=='StoreSaveSlotProgress'}
    calls=read(DOC/'arm9_direct_calls_17.tsv'); incoming=Counter((r['target_module'],r['target_address']) for r in calls)
    outgoing=defaultdict(set)
    for r in calls: outgoing[(r['source_module'],r['source_address'])].add(r['target'])
    rows=[]
    for f in ledger:
        name,module,addr,lang=f['symbol'],f['module'],f['address'],f['category']; key=(module,addr); a=int(addr,16)
        if lang=='nonroutine_marker': scope,why='non_function','zero-size marker, not executable routine'
        elif lang=='retain_asm': scope,why='platform_assembly','individual retention reason in verified language ledger'
        elif name in roots or GAME_PREFIX.match(name): scope,why='game_named','game-facing name or reviewed game entry point; inspect implementation'
        elif SDK_PREFIX.match(name): scope,why='library_review','SDK/library-style name; confirm ownership and replacement contract'
        elif module in GAME_OVERLAYS: scope,why='game_overlay_review',GAME_OVERLAYS[module]+' overlay; includes unknowns and presentation helpers'
        elif module in MIXED_OVERLAYS: scope,why='mixed_review',MIXED_OVERLAYS[module]+'; no blanket exclusion'
        elif module=='main' and a>=0x02078000: scope,why='main_game_region_review','main game-heavy address region, also contains middleware and platform wrappers'
        elif module=='main': scope,why='main_library_region_review','early main SDK/library-heavy region; mixed boundaries must be reviewed'
        else: scope,why='mixed_review','ITCM contains both hardware and game sprite/movement helpers'
        priority='review'
        if lang=='matched_c': priority='existing_c_review'
        elif lang=='compiler_epilogue_label': priority='review'
        elif scope in ('platform_assembly','non_function'): priority='retain'
        elif scope=='game_named' or module=='overlays/ov000': priority='first'
        elif scope=='game_overlay_review' or scope=='main_game_region_review': priority='next'
        elif scope=='library_review': priority='library_boundary_review'
        rows.append(dict(symbol=name,module=module,address=addr,size=f['size'],implementation=f['implementation'],language_category=lang,scope=scope,priority=priority,evidence=why,incoming_calls_snapshot_17=incoming[key],direct_targets_snapshot_17='; '.join(sorted(outgoing[key])),source=f['source'],c_draft=f['c_draft'],draft_status=f['draft_status'],retention_reason=f['reason'] if lang=='retain_asm' else ''))
    write(DOC/f'game_scope_{args.checkpoint}.tsv',rows)
    pending=[r for r in rows if r['language_category'] not in ('matched_c','retain_asm','nonroutine_marker')]
    rank={'first':0,'next':1,'review':2,'library_boundary_review':3}
    pending.sort(key=lambda r:(rank[r['priority']],-r['incoming_calls_snapshot_17'],r['module'],r['address']))
    write(DOC/f'game_remaining_{args.checkpoint}.tsv',pending)
    counts=Counter((r['scope'],r['language_category']) for r in rows)
    print(json.dumps({s:dict((l,n) for (sc,l),n in counts.items() if sc==s) for s in sorted({s for s,l in counts})},indent=2))
if __name__=='__main__':main()
