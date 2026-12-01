#!/usr/bin/env python3
"""Build the verified YW2E ARM9 layout without original objects or delinking.
ROM packaging additionally requires locally extracted ARM7 and game assets.
The frozen link layout is checkpoint-specific; regenerate and review it after
changing the linked source inventory using the normal matching build.
"""
import argparse
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
CFG = Path('config/yw2e/arm9')
LAYOUT = Path('config/yw2e/clean')
BUILD = Path('build/yw2e')
DEFAULT = '2.0/sp1p5'
CC_FLAGS = ['-O4,p', '-enum', 'int', '-char', 'signed', '-str', 'noreuse', '-proc', 'arm946e', '-gccext,on', '-fp', 'soft', '-inline', 'noauto', '-Cpp_exceptions', 'off', '-RTTI', 'off', '-interworking', '-w', 'off', '-sym', 'on', '-gccinc', '-nolink', '-msgstyle', 'gcc']
LD_FLAGS = ['-proc', 'arm946e', '-nodead', '-nostdlib', '-interworking', '-map', 'closure,unused', '-msgstyle', 'gcc']

def run(cmd):
    p = subprocess.run([str(x) for x in cmd], capture_output=True, text=True)
    if p.returncode:
        raise RuntimeError(f'Command failed: {cmd}\n{p.stdout}\n{p.stderr}')
    return p.stdout + p.stderr

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

def source_for(obj):
    relative = obj.relative_to(BUILD)
    if relative.parts[0] != 'src' or '..' in relative.parts:
        raise ValueError(f'Not a source object: {obj}')
    matches = [relative.with_suffix(s) for s in ('.c', '.cpp', '.s') if relative.with_suffix(s).is_file()]
    if len(matches) != 1:
        raise ValueError(f'Expected exactly one source for {obj}: {matches}')
    return matches[0]

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--compilers', required=True, type=Path)
    p.add_argument('--wibo', type=Path)
    p.add_argument('--assembler', default='clang')
    p.add_argument('--dsd', type=Path, help='Required only for packaging a ROM')
    p.add_argument('--rom', action='store_true', help='Also package ROM using local extract/yw2e assets')
    p.add_argument('--jobs', type=int, default=4)
    a = p.parse_args()
    if a.jobs < 1: p.error('--jobs must be positive')
    if (BUILD/'src').exists(): p.error(f'{BUILD} already exists; use a fresh project directory or move the old build aside')
    if a.rom and not a.dsd: p.error('--rom requires --dsd')
    compilers = a.compilers.resolve()
    wrapper = [a.wibo.resolve()] if a.wibo else []
    objects = [Path(s.strip().strip('"')) for s in (LAYOUT/'objects.txt').read_text().splitlines() if s.strip()]
    if len(set(objects)) != len(objects): raise ValueError('Duplicate link inputs')
    sources = [source_for(o) for o in objects]
    versions = json.loads((CFG/'file_compilers.json').read_text())
    options = json.loads((CFG/'file_options.json').read_text())
    sections = json.loads((CFG/'file_sections.json').read_text())
    alias_manifest = CFG/'file_data_aliases.json'
    aliases = json.loads(alias_manifest.read_text()) if alias_manifest.exists() else {}
    groups = defaultdict(list)
    tasks = []
    for src, obj in zip(sources, objects):
        obj.parent.mkdir(parents=True, exist_ok=True)
        if src.suffix == '.s': tasks.append(('asm', src, obj))
        else:
            v = versions.get(src.as_posix(), DEFAULT)
            flags = tuple(options.get(src.as_posix(), CC_FLAGS[:1]) + CC_FLAGS[1:])
            language = '-lang=c++' if src.suffix == '.cpp' else '-lang=c'
            groups[(v, flags, language, obj.parent)].append((src,obj))
    for key, items in groups.items():
        for i in range(0,len(items),32): tasks.append(('c',key,items[i:i+32]))
    def compile_task(t):
        if t[0] == 'asm':
            _,src,obj=t
            run([sys.executable,'-S','tools/assemble_arm.py',a.assembler,src,obj])
            return 1
        _, (v, flags, lang, dest), items = t
        run([*wrapper,compilers/v/'mwccarm.exe',*flags,'-i','include',lang,'-c',*[s for s,o in items],'-o',dest])
        for src,obj in items:
            if not obj.is_file(): raise RuntimeError(f'Compiler did not produce {obj}')
            if symbol := sections.get(src.as_posix()):
                run([sys.executable,'-S','tools/select_compiled_section.py',obj,symbol])
            if src.as_posix() in aliases:
                run([sys.executable,'-S','tools/export_data_aliases.py',obj,alias_manifest,src.as_posix()])
        return len(items)
    print(f'Building {len(sources)} active source files only ({sum(s.suffix==".s" for s in sources)} assembly). No original ARM9 objects.',flush=True)
    done=0; next_report=200
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for f in as_completed([ex.submit(compile_task,t) for t in tasks]):
            done+=f.result()
            if done>=next_report:
                print(f'Compiled {done}/{len(objects)}',flush=True); next_report+=200
    if not all(o.is_file() for o in objects): raise RuntimeError('Missing source object')
    shutil.copyfile(LAYOUT/'arm9.lcf',BUILD/'arm9.lcf')
    shutil.copyfile(LAYOUT/'objects.txt',BUILD/'objects.txt')
    (BUILD/'build').mkdir()
    print(run([*wrapper,compilers/DEFAULT/'mwldarm.exe',*LD_FLAGS,'-m','Entry','@'+str(BUILD/'objects.txt'),BUILD/'arm9.lcf','-o',BUILD/'arm9.o']),flush=True)
    expected=json.loads((LAYOUT/'verification.json').read_text())
    for name,digest in expected['modules_sha256'].items():
        out=BUILD/'build'/name
        if sha(out)!=digest: raise RuntimeError(f'Module mismatch: {out}')
    print(f'All {len(expected["modules_sha256"])} freshly linked ARM9 module hashes match.',flush=True)
    if not a.rom: return
    for name in ('arm9.yaml','itcm.yaml','dtcm.yaml','arm9_overlays.yaml','rom_config.yaml'):
        shutil.copyfile(LAYOUT/name,BUILD/'build'/name)
    rom=BUILD/'yw2e.nds'
    print(run([a.dsd.resolve(),'rom','build','--config',BUILD/'build'/'rom_config.yaml','--rom',rom]),flush=True)
    from same import crc16
    data=bytearray(rom.read_bytes())
    if struct.unpack_from('<I',data,0x20)[0]!=0x4000 or hashlib.sha256(data[0x4000:0x8000]).hexdigest()!=expected['secure_area_sha256']:
        raise RuntimeError('Secure area differs; refusing checksum normalization')
    struct.pack_into('<H',data,0x6c,expected['secure_area_checksum'])
    struct.pack_into('<H',data,0x15e,crc16(data[:0x15e]))
    rom.write_bytes(data)
    if len(data)!=expected['rom_size'] or sha(rom)!=expected['rom_sha256']:
        raise RuntimeError('Packaged ROM differs from the verified retail digest')
    print(f'ROM SHA-256 matches: {sha(rom)} ({len(data)} bytes)',flush=True)

if __name__=='__main__': main()
