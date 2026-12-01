#!/usr/bin/env python3
"""Prepare all comparison pairs, then generate a complete ByteMatch report."""
import argparse
import gzip
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
CONFIG = Path('objdiff.json')
REPORT = Path('build/yw2e/report.json')
GZIP = REPORT.with_suffix('.json.gz')


def resolve_executable(value, label):
    """Resolve native executables before launching subprocesses (especially on Windows)."""
    path = Path(os.path.expandvars(value)).expanduser()
    if path.is_file():
        return str(path.resolve())
    # An explicit path must be honoured, never silently substituted.
    if path.is_absolute() or path.parent != Path('.') or '/' in value or '\\' in value:
        raise RuntimeError(f'{label} executable not found: {path.resolve()}')
    if os.name == 'nt' and not path.suffix:
        local_exe = path.with_suffix('.exe')
        if local_exe.is_file():
            return str(local_exe.resolve())
    found = shutil.which(str(path))
    if found:
        return str(Path(found).resolve())
    if os.name == 'nt' and label == 'Ninja' and value.lower() in ('ninja', 'ninja.exe'):
        local = os.environ.get('LOCALAPPDATA')
        roots = [ROOT / 'tools', ROOT / 'bin', ROOT / '.tools']
        if local:
            roots += [Path(local) / 'decompnet' / 'toolchains',
                      Path(local) / 'Programs' / 'decompdecomp']
        candidates = set()
        for root in roots:
            if root.is_dir():
                candidates.update(p.resolve() for p in root.rglob('ninja.exe') if p.is_file())
        if len(candidates) == 1:
            return str(next(iter(candidates)))
        if candidates:
            raise RuntimeError('Multiple Ninja executables found; pass -Ninja with the full path: ' + '; '.join(map(str, sorted(candidates))))
    hint = ' Install Ninja or run .\\report.ps1 -Ninja "C:\\path\\to\\ninja.exe".' if label == 'Ninja' else ''
    raise RuntimeError(f'{label} executable not found: {value}. Not found in the project or PATH.' + hint)


def run(*args):
    cmd = [str(a) for a in args]
    try:
        subprocess.run(cmd, check=True)
    except OSError as exc:
        raise RuntimeError(f'Could not launch {cmd[0]} ({" ".join(cmd[1:3])}): {exc}') from exc
    except subprocess.CalledProcessError as exc:
        raise RuntimeError(f'{cmd[0]} ({" ".join(cmd[1:3])}) exited with code {exc.returncode}. See the command output above.') from exc


def relative(path):
    return Path(path).resolve().relative_to(ROOT).as_posix()


def generate(args):
    REPORT.parent.mkdir(parents=True, exist_ok=True)
    # Invalidate previous report outputs even if preflight fails.
    for path in (REPORT, GZIP):
        path.unlink(missing_ok=True)
    if not Path('build.ninja').is_file():
        raise RuntimeError('Run tools/configure.py for checkpoint 18 with your local DSD, CodeWarrior and Clang paths first.')
    ninja = resolve_executable(args.ninja, 'Ninja')
    exe = resolve_executable(args.objdiff, 'objdiff')
    print(f'Ninja: {ninja}\nobjdiff: {exe}\nPython: {sys.executable}', flush=True)
    run(ninja, '--version')
    print('Regenerating objdiff.json from the current build graph...', flush=True)
    old = CONFIG.read_bytes() if CONFIG.is_file() else None
    try:
        # The build graph, not an old downloaded JSON file, defines the comparison layout.
        CONFIG.unlink(missing_ok=True)
        run(ninja, 'objdiff.json')
        cfg = json.loads(CONFIG.read_text(encoding='utf-8-sig'))
        units = cfg['units']
        if not units or len({u['name'] for u in units}) != len(units):
            raise RuntimeError('Empty or duplicate objdiff units.')
        targets, bases = set(), set()
        for u in units:
            for key, paths in [('target_path', targets), ('base_path', bases)]:
                if not u.get(key):
                    raise RuntimeError(f"{u['name']}: missing {key}; no comparisons will be skipped.")
                u[key] = relative(u[key])
                paths.add(u[key])
            source = u.get('metadata', {}).get('source_path')
            if not source or not Path(source).is_file():
                raise RuntimeError(f"{u['name']}: missing source {source}")
            u['metadata']['source_path'] = relative(source)
        manifest = Path('config/yw2e/clean/objects.txt')
        if manifest.is_file():
            expected = {relative(s.strip().strip('"')) for s in manifest.read_text().splitlines() if s.strip()}
            if expected != bases:
                raise RuntimeError(f'Clean-link manifest differs from objdiff: {len(expected-bases)} missing, {len(bases-expected)} extra. Reconfigure using the complete checkpoint; update the manifest only for intentional layout changes.')
        for key in ('base_dir', 'target_dir'):
            if cfg.get(key):
                cfg[key] = relative(cfg[key])
        for pattern in ('*.s', '*.S', '*.asm'):
            if pattern not in cfg.setdefault('watch_patterns', []):
                cfg['watch_patterns'].append(pattern)
        CONFIG.write_text(json.dumps(cfg, indent=2)+'\n', encoding='utf-8')
    except BaseException:
        if old is not None:
            CONFIG.write_bytes(old)
        raise
    print(f'Preparing {len(units)} units, including data and assembly...', flush=True)
    # Windows command-line length is limited. Build only the active comparison pairs,
    # not all the inactive C drafts in the all_source/prepare targets.
    for label, group in [('Original comparison objects', sorted(targets)), ('Reconstructed source objects', sorted(bases))]:
        print(f'{label}: {len(group)} objects', flush=True)
        for start in range(0, len(group), 100):
            run(ninja, *group[start:start+100])
    missing = [p for p in targets | bases if not Path(p).is_file()]
    if missing:
        raise RuntimeError(f'{len(missing)} objects still missing: {sorted(missing)[:10]}')
    temp = REPORT.with_name('report.tmp.json')
    temp.unlink(missing_ok=True)
    try:
        run(exe, 'report', 'generate', '-o', temp)
        report = json.loads(temp.read_text(encoding='utf-8-sig'))
        if len(report['units']) != len(units):
            raise RuntimeError('Report unit count differs from project configuration.')
        temp.replace(REPORT)
    finally:
        temp.unlink(missing_ok=True)
    print(f'Report saved: {REPORT}')
    print(json.dumps(report.get('measures', {}), indent=2))


def compress():
    if not REPORT.is_file():
        raise RuntimeError('Run report.ps1 successfully first.')
    temp = GZIP.with_name('report.tmp.json.gz')
    try:
        with REPORT.open('rb') as src, gzip.open(temp, 'wb', compresslevel=9) as dst:
            shutil.copyfileobj(src, dst)
        temp.replace(GZIP)
    finally:
        temp.unlink(missing_ok=True)
    print(f'Compressed {REPORT.stat().st_size} bytes to {GZIP.stat().st_size} bytes: {GZIP}')


def check_compressed():
    if not REPORT.is_file() or not GZIP.is_file():
        raise RuntimeError('Run report.ps1 and compress.ps1 first.')
    with REPORT.open('rb') as src, gzip.open(GZIP, 'rb') as dst:
        while True:
            a, b = src.read(1024*1024), dst.read(1024*1024)
            if a != b:
                raise RuntimeError('Compressed report is stale; run compress.ps1 again.')
            if not a:
                break


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('action', choices=['generate', 'compress', 'check-compressed'])
    p.add_argument('--objdiff', default='objdiff-cli1.exe')
    p.add_argument('--ninja', default='ninja')
    args = p.parse_args()
    try:
        {'generate': lambda: generate(args), 'compress': compress, 'check-compressed': check_compressed}[args.action]()
    except (OSError, ValueError, RuntimeError, KeyError, subprocess.CalledProcessError) as exc:
        print(f'ERROR: {exc}', file=sys.stderr)
        if args.action == 'generate':
            print('Fix the specific error above. No missing units are ignored; old reports are invalidated.', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
