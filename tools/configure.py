#!/usr/bin/env python3
"""Write build.ninja for this Nintendo DS decompilation, then run `ninja`.

    python tools/configure.py VERSION --dsd PATH --compilers DIR [--wibo PATH]

`ninja` builds everything and checks the ROM; `ninja prepare` only what decompiling needs; `ninja rom` the ROM check.
The build extracts your copy of the game (extract/baserom.nds), delinks its code into objects with ds-decomp (dsd),
compiles src/ with CodeWarrior for DS (each file with its own version when file_compilers.json names one), links everything with CodeWarrior's linker, rebuilds the ROM and checks it
against your copy, byte for byte. objdiff.json (for objdiff and decompdecomp) compares every source file with the
original. Made by decompdecomp, modeled on the build of one of AetiasHax's DS decomps (CC0).
"""

import argparse
import json
import os
import shlex
import subprocess
import sys
from pathlib import Path

import ninja_syntax

# Settings (decompdecomp wrote these for this game; change them if the game was built differently)
GAME = "yw2e"
MWCC_VERSION = "2.0/sp1p5"  # every file's, unless config/<version>/arm9/file_compilers.json names another for it
CC_FLAGS = ["-O4,p", "-enum", "int", "-char", "signed", "-str", "noreuse", "-proc", "arm946e", "-gccext,on", "-fp",
            "soft", "-inline", "noauto", "-Cpp_exceptions", "off", "-RTTI", "off", "-interworking", "-w", "off",
            "-sym", "on", "-gccinc", "-nolink", "-msgstyle", "gcc"]
# -nodead: every object is the game's own, and nothing points at an overlay holding only data (the game loads it
# by number), so dead stripping dropped those and moved every overlay after them
LD_FLAGS = ["-proc", "arm946e", "-nodead", "-nostdlib", "-interworking", "-map", "closure,unused", "-msgstyle", "gcc"]

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
parser = argparse.ArgumentParser(description="Writes build.ninja")
parser.add_argument("version", help="game version (a directory in config/)")
parser.add_argument("--dsd", required=True, help="path to ds-decomp's dsd")
parser.add_argument("--compilers", required=True, help="CodeWarrior for DS directory (holds 2.0/sp1p5/mwccarm.exe, ...)")
parser.add_argument("--assembler", default="clang", help="Clang executable for ARM assembly sources")
parser.add_argument("--wibo", default="", help="runs the Windows compilers on Linux and macOS")
args = parser.parse_args()

VERSION = args.version
CONFIG = Path("config") / VERSION / "arm9" / "config.yaml"
BUILD = Path("build") / VERSION
BASEROM = Path("extract") / "baserom.nds"
EXTRACT = Path("extract") / VERSION
FILE_COMPILERS = CONFIG.parent / "file_compilers.json"  # {"src/...c": "1.2/sp4"}: files a game built with another
FILE_OPTIONS = CONFIG.parent / "file_options.json"  # per-source optimization flags (compiler version stays independent)
FILE_SECTIONS = CONFIG.parent / "file_sections.json"  # explicit symbol to retain from a compiler-emitted section
FILE_DATA_ALIASES = CONFIG.parent / "file_data_aliases.json"
LD = str(Path(args.compilers) / MWCC_VERSION / "mwldarm.exe")
WRAP = f'"{args.wibo}" ' if args.wibo and sys.platform != "win32" else ""
# Windows: ninja starts commands without a shell, so a rule with && runs through cmd; and CodeWarrior's license check
# only looks in C:\flexlm unless LM_LICENSE_FILE points at the license.dat next to the compilers
SH = "cmd /c " if sys.platform == "win32" else ""
LICENSE = Path(args.compilers).resolve() / "license.dat"
if sys.platform == "win32" and LICENSE.exists():
    WRAP = f'cmd /c set "LM_LICENSE_FILE={LICENSE}" && '
# the Python the build's steps run with: on Windows python.exe, not the console-less pythonw.exe (under it, every
# compiler a step starts opens a console window of its own)
_W = Path(sys.executable)
PYTHON = str(_W.with_name("python.exe")) if _W.name.lower() == "pythonw.exe" and _W.with_name("python.exe").is_file() \
    else sys.executable
DSD_COMMAND = [PYTHON, args.dsd] if Path(args.dsd).suffix.lower() == ".py" else [args.dsd]
DSD = subprocess.list2cmdline(DSD_COMMAND) if sys.platform == "win32" else shlex.join(DSD_COMMAND)
PY = f'"{PYTHON}"'


def q(argv: list[str]) -> str:
    return subprocess.list2cmdline(argv) if sys.platform == "win32" else shlex.join(argv)


def cc(version: str) -> str:
    exe = Path(args.compilers) / version / "mwccarm.exe"
    if not exe.exists():
        sys.exit(f"configure: CodeWarrior for DS {version} isn't in {args.compilers} (file_compilers.json or MWCC_VERSION)")
    return str(exe)


def file_compilers() -> dict[str, str]:
    return json.loads(FILE_COMPILERS.read_text(encoding="utf-8")) if FILE_COMPILERS.exists() else {}


def sources() -> list[Path]:
    return sorted(p for p in Path("src").rglob("*") if p.suffix in (".c", ".cpp", ".s"))


def main() -> None:
    delinks = json.loads(subprocess.run([*DSD_COMMAND, "json", "delinks", "--config-path", str(CONFIG)], check=True,
                                        capture_output=True, text=True, encoding="utf-8", errors="replace").stdout)
    files = delinks["files"]
    dsd_configs = [str(p) for p in Path("config", VERSION).rglob("*.txt")]
    rom = BUILD / f"{GAME}.nds"
    with open("build.ninja", "w", encoding="utf-8") as f:
        n = ninja_syntax.Writer(f)
        n.rule("extract", f"{DSD} rom extract --rom $in --output-path {EXTRACT}")
        n.rule("delink", f"{DSD} delink --config-path {CONFIG}")
        n.rule("mwcc", f"{WRAP}\"$cc\"  $ccflags -i include $cflags -MD -c $in -o $basedir"
               + ("" if sys.platform == "win32" else f" && {PY} tools/transform_dep.py $basefile.d $basefile.d"),
               depfile="$basefile.d")
        n.rule("mwcc_selected", f"{SH if not WRAP else ''}{WRAP}\"$cc\" $ccflags -i include $cflags -MD -c $in -o $basedir"
               + ("" if sys.platform == "win32" else f" && {PY} tools/transform_dep.py $basefile.d $basefile.d")
               + f" && {PY} tools/select_compiled_section.py $out $symbol", depfile="$basefile.d")
        n.rule("mwcc_data_aliases", f"{SH if not WRAP else ''}{WRAP}\"$cc\" $ccflags -i include $cflags -MD -c $in -o $basedir"
               + ("" if sys.platform == "win32" else f" && {PY} tools/transform_dep.py $basefile.d $basefile.d")
               + f" && {PY} tools/export_data_aliases.py $out {FILE_DATA_ALIASES} $in", depfile="$basefile.d")
        n.rule("armasm", f'{PY} tools/assemble_arm.py "{args.assembler}" $in $out')
        n.rule("lcf", f"{DSD} lcf -c {CONFIG}")
        n.rule("mwld", f"{WRAP}\"{LD}\" {q(LD_FLAGS)} -m Entry @$objects $lcf -o $out")
        n.rule("rom_config", f"{DSD} rom config --elf $in --config {CONFIG}")
        n.rule("rom_build", f"{SH}{DSD} rom build --config $in --rom $out && {PY} tools/same.py --header $out {BASEROM}")
        n.rule("same", f"{PY} tools/same.py --strict $in {BASEROM} $out")
        n.rule("objdiff", f"{DSD} objdiff --config-path {CONFIG} --custom-make ninja")
        n.rule("check", f"{SH}{DSD} check modules --config-path {CONFIG} --fail && {PY} tools/same.py --touch $out")
        n.rule("check_symbols", f"{SH}{DSD} check symbols --config-path {CONFIG} --elf-path $in --fail && {PY} tools/same.py --touch $out")
        n.rule("configure", f"{PY} tools/configure.py {q(sys.argv[1:])}", generator=True)

        n.build(str(EXTRACT / "config.yaml"), "extract", str(BASEROM))
        targets = sorted({x["delink_file"] for x in files})
        n.build(targets or ["delink"], "delink", [*dsd_configs, str(EXTRACT / "config.yaml")])
        objs = []
        versions = file_compilers()
        options = json.loads(FILE_OPTIONS.read_text(encoding="utf-8")) if FILE_OPTIONS.exists() else {}
        sections = json.loads(FILE_SECTIONS.read_text(encoding="utf-8")) if FILE_SECTIONS.exists() else {}
        aliases = json.loads(FILE_DATA_ALIASES.read_text()) if FILE_DATA_ALIASES.exists() else {}
        for src in sources():
            obj = BUILD / src.with_suffix(".o")
            if src.suffix == ".s":
                n.build(str(obj), "armasm", str(src), implicit=["tools/assemble_arm.py"])
                objs.append(str(obj))
                continue
            lang = "-lang=c++" if src.suffix == ".cpp" else "-lang=c"
            section = sections.get(src.as_posix())
            has_aliases = src.as_posix() in aliases
            if section and has_aliases: raise ValueError("Cannot combine function selection and data alias export")
            rule = "mwcc_data_aliases" if has_aliases else ("mwcc_selected" if section else "mwcc")
            implicit = ["tools/export_data_aliases.py", str(FILE_DATA_ALIASES)] if has_aliases else (["tools/select_compiled_section.py"] if section else None)
            n.build(str(obj), rule, str(src), implicit=implicit, variables={
                "symbol": section or "",
                "cflags": lang, "ccflags": q(options.get(src.as_posix(), CC_FLAGS[:1]) + CC_FLAGS[1:]), "basefile": str(obj.with_suffix("")), "basedir": str(obj.parent),
                "cc": cc(versions.get(src.as_posix(), MWCC_VERSION))})
            objs.append(str(obj))
        lcf, objects = delinks["arm9_lcf_file"], delinks["arm9_objects_file"]
        n.build([lcf, objects], "lcf", [*dsd_configs, str(EXTRACT / "config.yaml")])
        linked = sorted({x["object_to_link"] for x in files})
        n.build(str(BUILD / "arm9.o"), "mwld", [*linked, lcf, objects], variables={"lcf": lcf, "objects": objects})
        rom_config = BUILD / "build" / "rom_config.yaml"
        n.build(str(rom_config), "rom_config", str(BUILD / "arm9.o"))
        n.build(str(rom), "rom_build", str(rom_config))
        n.build(str(BUILD / "rom.ok"), "same", str(rom), implicit=[str(BASEROM), "tools/same.py"])
        n.build(str(BUILD / "check.ok"), "check", str(rom_config))
        n.build("objdiff.json", "objdiff", dsd_configs)
        n.build("rom", "phony", str(BUILD / "rom.ok"))
        n.build(str(BUILD / "symbols.ok"), "check_symbols", str(BUILD / "arm9.o"))
        n.build("verify_link", "phony", [str(BUILD / "rom.ok"), str(BUILD / "check.ok"), str(BUILD / "symbols.ok")])
        # what decompiling needs (each function is judged against its delinked original): `ninja prepare`; every
        # source file's object, keeping going past work in progress: `ninja -k 0 all_source`
        n.build("all_source", "phony", objs)
        n.build("prepare", "phony", ["objdiff.json", *targets, *objs])
        n.build("build.ninja", "configure", ["tools/configure.py", *dsd_configs, *[str(s) for s in sources()],
                                             *([str(FILE_COMPILERS)] if FILE_COMPILERS.exists() else []),
                                             *([str(FILE_OPTIONS)] if FILE_OPTIONS.exists() else []),
                                             *([str(FILE_SECTIONS)] if FILE_SECTIONS.exists() else []),
                                             *([str(FILE_DATA_ALIASES)] if FILE_DATA_ALIASES.exists() else [])])
        n.default(["objdiff.json", str(BUILD / "rom.ok"), *objs])


if __name__ == "__main__":
    main()
