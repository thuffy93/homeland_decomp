#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GHEE91",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.9.0"
config.objdiff_tag = "v3.8.3"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# Homeland game code flags.
# Verified by exact matches on sample functions in main.dol and alone.rel:
#   -O4,s          (size opt; -O4,p mis-codes bool conversions)
#   -inline on     (no auto-inlining of same-TU functions)
#   -fp_contract off (no fused fmadds/fnmsubs)
#   -RTTI on       (vtables carry typeinfo pointers)
# Codegen was identical for GC/1.3.2 through GC/2.7 on every sample; GC/2.6 is
# the period-appropriate choice (2004 SDK). Revisit if a function discriminates.
GAME_MW_VERSION = "GC/2.6"
# Substitute (not append): mwcc accumulates "-inline auto" with "-inline on".
_game_overrides = {
    "-O4,p": "-O4,s",
    "-inline auto": "-inline on",
    "-fp_contract on": "-fp_contract off",
    "-RTTI off": "-RTTI on",
}
cflags_game = [_game_overrides.get(flag, flag) for flag in cflags_base]

# REL flags
cflags_rel = [
    *cflags_game,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = GAME_MW_VERSION


# Helper function for game code linked into main.dol
def GameLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": GAME_MW_VERSION,
        "cflags": cflags_game,
        "progress_category": "game",
        "objects": objects,
    }


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": GAME_MW_VERSION,
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
]


# Game code. Add objects here as they are split out.
config.libs += [
    GameLib(
        "game",
        [
            Object(NonMatching, "game/main.cpp"),
            Object(NonMatching, "game/unk_80005794.cpp"),
            Object(NonMatching, "game/unk_80005C5C.cpp"),
            Object(NonMatching, "game/unk_80005D38.cpp"),
            Object(NonMatching, "game/unk_8000713C.cpp"),
            Object(NonMatching, "game/unk_80007390.cpp"),
            Object(NonMatching, "game/unk_80007520.cpp"),
            Object(NonMatching, "game/unk_8000770C.cpp"),
            Object(NonMatching, "game/unk_80007B20.cpp"),
            Object(NonMatching, "game/unk_80007CF4.cpp"),
            Object(NonMatching, "game/unk_800081BC.cpp"),
            Object(NonMatching, "game/angle.cpp"),  # code matches; .sbss order of header statics is reversed in orig
            Object(NonMatching, "game/unk_80008738.cpp"),
            Object(NonMatching, "game/unk_80008E84.cpp"),
            Object(NonMatching, "game/unk_800091C0.cpp"),
            Object(NonMatching, "game/unk_80009558.cpp"),
            Object(NonMatching, "game/unk_80009CF0.cpp"),
            Object(NonMatching, "game/unk_8000A81C.cpp"),
            Object(NonMatching, "game/unk_8000B738.cpp"),
            Object(NonMatching, "game/unk_8000BF78.cpp"),
            Object(NonMatching, "game/unk_8000C100.cpp"),
            Object(NonMatching, "game/unk_8000C408.cpp"),
            Object(NonMatching, "game/unk_8000D380.cpp"),
            Object(NonMatching, "game/unk_8000D598.cpp"),
            Object(NonMatching, "game/unk_8000DAF0.cpp"),
            Object(NonMatching, "game/unk_8000E38C.cpp"),
            Object(NonMatching, "game/unk_8000F21C.cpp"),
            Object(NonMatching, "game/unk_8000FBE4.cpp"),
            Object(NonMatching, "game/unk_80010248.cpp"),
            Object(NonMatching, "game/unk_800111BC.cpp"),
            Object(NonMatching, "game/unk_80012F64.cpp"),
            Object(NonMatching, "game/unk_80013120.cpp"),
            Object(NonMatching, "game/unk_800135C0.cpp"),
            Object(NonMatching, "game/unk_800139F4.cpp"),
            Object(NonMatching, "game/unk_80013DF0.cpp"),
            Object(NonMatching, "game/unk_80014334.cpp"),
            Object(NonMatching, "game/unk_80014AE4.cpp"),
            Object(NonMatching, "game/unk_80014EE4.cpp"),
            Object(NonMatching, "game/unk_80015418.cpp"),
            Object(NonMatching, "game/unk_80015EAC.cpp"),
            Object(NonMatching, "game/unk_800161CC.cpp"),
            Object(NonMatching, "game/unk_800168CC.cpp"),
            Object(NonMatching, "game/unk_80016B04.cpp"),
            Object(NonMatching, "game/unk_80016D5C.cpp"),
            Object(NonMatching, "game/unk_800176F0.cpp"),
            Object(NonMatching, "game/unk_80017894.cpp"),
            Object(NonMatching, "game/unk_80017D84.cpp"),
            Object(NonMatching, "game/unk_80018648.cpp"),
            Object(NonMatching, "game/unk_800189CC.cpp"),
            Object(NonMatching, "game/unk_80018CF0.cpp"),
            Object(NonMatching, "game/unk_80019344.cpp"),
            Object(NonMatching, "game/unk_80019524.cpp"),
            Object(NonMatching, "game/unk_800199FC.cpp"),
            Object(NonMatching, "game/unk_80019C8C.cpp"),
            Object(NonMatching, "game/unk_80019FA8.cpp"),
            Object(NonMatching, "game/unk_8001A1A4.cpp"),
            Object(NonMatching, "game/unk_8001A354.cpp"),
            Object(NonMatching, "game/unk_8001A608.cpp"),
            Object(NonMatching, "game/unk_8001AD78.cpp"),
            Object(NonMatching, "game/unk_8001AEA8.cpp"),
            Object(NonMatching, "game/unk_8001B364.cpp"),
            Object(NonMatching, "game/unk_8001B4AC.cpp"),
            Object(NonMatching, "game/unk_8001BC04.cpp"),
            Object(NonMatching, "game/unk_800203F4.cpp"),
            Object(NonMatching, "game/unk_80020638.cpp"),
            Object(NonMatching, "game/unk_800207C4.cpp"),
            Object(NonMatching, "game/unk_80020950.cpp"),
            Object(NonMatching, "game/unk_80020B38.cpp"),
            Object(NonMatching, "game/unk_80020D54.cpp"),
            Object(NonMatching, "game/unk_800210A4.cpp"),
            Object(NonMatching, "game/unk_80021170.cpp"),
            Object(NonMatching, "game/unk_800214A8.cpp"),
            Object(NonMatching, "game/unk_800215D0.cpp"),
            Object(NonMatching, "game/unk_8002169C.cpp"),
            Object(NonMatching, "game/unk_80021768.cpp"),
            Object(NonMatching, "game/unk_80021834.cpp"),
            Object(NonMatching, "game/unk_80021900.cpp"),
            Object(NonMatching, "game/unk_80022FAC.cpp"),
            Object(NonMatching, "game/unk_800231B0.cpp"),
            Object(NonMatching, "game/unk_8002327C.cpp"),
            Object(NonMatching, "game/unk_800241D8.cpp"),
            Object(NonMatching, "game/unk_80024600.cpp"),
            Object(NonMatching, "game/unk_80024A3C.cpp"),
            Object(NonMatching, "game/unk_80024E70.cpp"),
            Object(NonMatching, "game/unk_80024F80.cpp"),
            Object(NonMatching, "game/unk_800255B4.cpp"),
            Object(NonMatching, "game/unk_800265A4.cpp"),
            Object(NonMatching, "game/unk_800267D8.cpp"),
            Object(NonMatching, "game/unk_80026C24.cpp"),
            Object(NonMatching, "game/unk_80026FA8.cpp"),
            Object(NonMatching, "game/unk_80027274.cpp"),
            Object(NonMatching, "game/unk_80027654.cpp"),
            Object(NonMatching, "game/unk_80027B98.cpp"),
            Object(NonMatching, "game/unk_80027FC0.cpp"),
            Object(NonMatching, "game/unk_80028354.cpp"),
            Object(NonMatching, "game/unk_8002843C.cpp"),
            Object(NonMatching, "game/unk_800287C0.cpp"),
            Object(NonMatching, "game/unk_8002A3E4.cpp"),
            Object(NonMatching, "game/unk_8002A6D0.cpp"),
            Object(NonMatching, "game/unk_8002A8CC.cpp"),
            Object(NonMatching, "game/unk_8002B1C8.cpp"),
            Object(NonMatching, "game/unk_8002BF6C.cpp"),
            Object(NonMatching, "game/unk_8002CA60.cpp"),
            Object(NonMatching, "game/unk_8002CBA0.cpp"),
            Object(NonMatching, "game/unk_8002D31C.cpp"),
            Object(NonMatching, "game/unk_8002E8E8.cpp"),
            Object(NonMatching, "game/unk_8002EFF4.cpp"),
            Object(NonMatching, "game/unk_800308CC.cpp"),
            Object(NonMatching, "game/unk_800317C8.cpp"),
            Object(NonMatching, "game/unk_800321D4.cpp"),
            Object(NonMatching, "game/unk_80032A70.cpp"),
            Object(NonMatching, "game/unk_80032B5C.cpp"),
            Object(NonMatching, "game/unk_80032C28.cpp"),
            Object(NonMatching, "game/unk_800335D4.cpp"),
            Object(NonMatching, "game/unk_80033838.cpp"),
            Object(NonMatching, "game/unk_800339E0.cpp"),
            Object(NonMatching, "game/unk_80033B88.cpp"),
            Object(NonMatching, "game/unk_80033D30.cpp"),
            Object(NonMatching, "game/unk_80033ED8.cpp"),
            Object(NonMatching, "game/unk_800340C0.cpp"),
            Object(NonMatching, "game/unk_80034260.cpp"),
            Object(NonMatching, "game/unk_8003442C.cpp"),
            Object(NonMatching, "game/unk_800345F8.cpp"),
            Object(NonMatching, "game/unk_800347C4.cpp"),
            Object(NonMatching, "game/unk_80034990.cpp"),
            Object(NonMatching, "game/unk_80034B1C.cpp"),
            Object(NonMatching, "game/unk_80034C94.cpp"),
            Object(NonMatching, "game/unk_80034E0C.cpp"),
            Object(NonMatching, "game/unk_80034F84.cpp"),
            Object(NonMatching, "game/unk_800350FC.cpp"),
            Object(NonMatching, "game/unk_8003528C.cpp"),
            Object(NonMatching, "game/unk_800354D4.cpp"),
            Object(NonMatching, "game/unk_800356B0.cpp"),
            Object(NonMatching, "game/unk_80035848.cpp"),
            Object(NonMatching, "game/unk_800359E0.cpp"),
            Object(NonMatching, "game/unk_80035B78.cpp"),
            Object(NonMatching, "game/unk_80035DAC.cpp"),
            Object(NonMatching, "game/unk_80035FE0.cpp"),
            Object(NonMatching, "game/unk_80036214.cpp"),
            Object(NonMatching, "game/unk_800363AC.cpp"),
            Object(NonMatching, "game/unk_80036544.cpp"),
            Object(NonMatching, "game/unk_800366DC.cpp"),
            Object(NonMatching, "game/unk_80036870.cpp"),
            Object(NonMatching, "game/unk_80039F94.cpp"),
            Object(NonMatching, "game/unk_8003AC5C.cpp"),
            Object(NonMatching, "game/unk_8003B73C.cpp"),
            Object(NonMatching, "game/unk_8003B87C.cpp"),
            Object(NonMatching, "game/unk_8003CC18.cpp"),
            Object(NonMatching, "game/unk_8003CFC4.cpp"),
            Object(NonMatching, "game/unk_8003D284.cpp"),
            Object(NonMatching, "game/unk_8003D544.cpp"),
            Object(NonMatching, "game/unk_8003D804.cpp"),
            Object(NonMatching, "game/unk_8003DAC4.cpp"),
            Object(NonMatching, "game/unk_8003DC40.cpp"),
            Object(NonMatching, "game/unk_8003E6B8.cpp"),
            Object(NonMatching, "game/unk_8003F148.cpp"),
            Object(NonMatching, "game/unk_8003F408.cpp"),
            Object(NonMatching, "game/unk_8003F5BC.cpp"),
            Object(NonMatching, "game/unk_8003F948.cpp"),
            Object(NonMatching, "game/unk_8003FC80.cpp"),
            Object(NonMatching, "game/unk_80040ECC.cpp"),
            Object(NonMatching, "game/unk_800415E8.cpp"),
            Object(NonMatching, "game/unk_80041C4C.cpp"),
            Object(NonMatching, "game/unk_80042090.cpp"),
            Object(NonMatching, "game/unk_80042580.cpp"),
            Object(NonMatching, "game/unk_80042738.cpp"),
            Object(NonMatching, "game/unk_800429F4.cpp"),
            Object(NonMatching, "game/unk_80043010.cpp"),
            Object(NonMatching, "game/unk_80043850.cpp"),
            Object(NonMatching, "game/unk_80043B1C.cpp"),
            Object(NonMatching, "game/unk_80043FC8.cpp"),
            Object(NonMatching, "game/unk_800442F8.cpp"),
            Object(NonMatching, "game/unk_800446DC.cpp"),
            Object(NonMatching, "game/unk_80045260.cpp"),
            Object(NonMatching, "game/unk_80046844.cpp"),
            Object(NonMatching, "game/unk_800476E8.cpp"),
            Object(NonMatching, "game/unk_80047BB0.cpp"),
            Object(NonMatching, "game/unk_80047CBC.cpp"),
            Object(NonMatching, "game/unk_80048174.cpp"),
            Object(NonMatching, "game/unk_80049388.cpp"),
            Object(NonMatching, "game/unk_80049620.cpp"),
            Object(NonMatching, "game/unk_8004AB40.cpp"),
            Object(NonMatching, "game/unk_8004ADE4.cpp"),
        ],
    ),
    Rel("start", []),
    Rel("alone", []),
    Rel("client", []),
    Rel("server", []),
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
