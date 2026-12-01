# Checkpoint 29 — movement and sprite-script reconstruction

Two previously assembly-backed gameplay routines now link from matching C.

| Routine | Module | Original address | Retail symbol size | Compiled region | Original compiler |
|---|---|---|---:|---:|---|
| CountMovePathSteps | ov000 (battle/AI) | 0x021697a0 | 96 | 100 | 2.0/sp1p5 |
| GetSpriteScriptFrameCount | main | 0x02091ac0 | 52 | 56 | 2.0/sp2p4 |

CountMovePathSteps consumes a terminated signed-byte command stream: count commands 0–3, skip the payload of hold command 9, terminate at -1, 4 or 10, and ignore other commands. The original pointer qualification and switch case order are retained for matching. The code assumes a valid terminated stream.

GetSpriteScriptFrameCount walks pairs of halfwords from the sprite's script pointer at offset 8. Despite its historical name, it counts only nonterminal zero-duration commands. Timed entries are skipped, and zero-duration STOP (0), END (1) or LOOP (255) ends the count. It assumes valid script data.

## Symbol preservation

Both C bodies emit an extra four-byte ARM return (1eff2fe1). This equals the immediately adjacent original return-only symbol (CopyMovePathNoOp and SpriteScriptNoop2, respectively). The original region bytes and relocation records match exactly. The existing metadata-only alias exporter restores each original symbol's address and size; no instruction editing is used. The previous assembly bodies are retained for reference in `docs/reference_assembly_29`, outside active build inputs. The two former independently linked C stubs are now metadata-only labels, not additional independent C reconstructions. This is a statement about the current compiler output, not proof of the historical origin of those retail symbols.

## Progress accounting

Two actual assembly candidates were resolved, including one in the battle/AI overlay. The legacy independently linked C count remains 4,642 / 5,046 gameplay symbols and 654 / 782 battle/AI symbols because the two former separately counted return-only C stubs now share compiler-generated bodies. The unchanged denominator retains the three compiler-emitted return labels for continuity; 401 genuine assembly-backed gameplay candidates remain (previously 403), including 127 battle/AI candidates (previously 128). The overall assembly candidate count falls from 1,063 to 1,061. The mechanical name/comment screen remains at 4,453. Scope classification is provisional.

## Other candidate investigation

Screened additional movement, AI composition, face sprite, sound slot and other battle/presentation drafts. Remaining differences include register allocation, stack layout and branch ordering. No nonmatching trial is linked or credited. Keep candidate experimentation on original compiler settings; do not promote on host semantics alone.

## Verification and reproduction

The incremental Linux build compiled the two new C bodies and the neighboring sprite source, relinked ARM9 and repackaged the ROM. Complete binary equality, original symbol checks and all 15 module hashes passed. Fresh objdiff covers 2,360 active units (one fewer after merging the return-only movement stub). Run `python tools/test_gameplay_29.py` to exercise both actual matching C bodies with undefined-behaviour sanitization on a host. Windows graph parsed but execution was not tested. No new clean compilation or emulator test was run; the previous verified emulator boot was checkpoint 27, YW2E Days of Ruin. See `verification_29.txt` for exact results.
