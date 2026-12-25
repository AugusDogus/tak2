#!/usr/bin/env python3
"""Promote functions to Matching, in one batch, only if the DOL still matches retail.

    integrate.py fn_X[=candidate.cpp] ...      (cwd = repo root)

A function without a unit gets one: a split, an entry in configure.py and its source file.
A unit that configure.py calls Matching but that has no split was never linked; it gets one too.
Each function must pass strict.py. The DOL is then linked once; if its hash is wrong, the
first difference names the unit to drop, and the rest is linked again. Without a candidate
path, the source already in src/game is promoted as it is. On failure every file is restored.
"""

import bisect
import concurrent.futures
import re
import struct
import subprocess
import sys
from pathlib import Path
from typing import Dict, List, Optional, Tuple

VERSION = "G2FE78"
CONFIGURE = Path("configure.py")
SYMBOLS = Path("config") / VERSION / "symbols.txt"
RETAIL = Path("orig") / VERSION / "sys" / "main.dol"
BUILT = Path("build") / VERSION / "main.dol"
SPLITS = Path("config") / VERSION / "splits.txt"
JOBS = 8


class BuildFailed(Exception):
    pass


def unit_path(name: str) -> Path:
    return Path(f"src/game/{name}.cpp")


def strict_error(name: str, path: Path) -> Optional[str]:
    check = subprocess.run(
        [sys.executable, "tools/match/strict.py", path, f"{name}=0x{name[3:]}", "--quiet"],
        capture_output=True, text=True,
    )
    return None if check.returncode == 0 else " ".join((check.stdout + check.stderr).split())[-200:]


def build() -> Optional[str]:
    """Link the DOL. Returns the unit named by a unit-level error, or None if it built."""
    subprocess.run([sys.executable, "configure.py"], check=True, capture_output=True)
    result = subprocess.run(["ninja", f"-j{JOBS}", str(BUILT)], capture_output=True, text=True)
    if result.returncode == 0:
        return None
    output = result.stdout + result.stderr
    named = re.search(r"(?:sn_sda: |Referenced from '|FAILED: .*?)\S*?(fn_[0-9A-F]{8})", output)
    print(" ".join(line for line in output.splitlines() if "sn_sda:" in line or "undefined:" in line)[:300])
    if named is None:
        raise BuildFailed(output[-2000:])
    return named[1]


def text_size(name: str) -> int:
    obj = (BUILT.parent / "src" / "game" / f"{name}.o").read_bytes()
    shoff = struct.unpack_from(">I", obj, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", obj, 0x2E)
    headers = [struct.unpack_from(">10I", obj, shoff + i * shentsize) for i in range(shnum)]
    names = headers[shstrndx][4]
    return next(h[5] for h in headers if obj[names + h[0] :].startswith(b".text\0"))


def oversized(names: List[str]) -> Optional[str]:
    """Name a unit that emits more code than its function, such as an unused inline."""
    sizes = {m[1]: int(m[2], 16) for m in re.finditer(
        r"(?m)^(fn_[0-9A-F]{8}) = \.text:.*size:0x([0-9A-F]+)", SYMBOLS.read_text())}
    return next((name for name in names if text_size(name) != sizes[name]), None)


def first_difference(names: List[str]) -> Optional[str]:
    """Name the promoted unit at, or last before, the first difference in the DOL's text."""
    built, retail = BUILT.read_bytes(), RETAIL.read_bytes()
    if built == retail:
        return None
    position = next((i for i in range(0x100, min(len(built), len(retail))) if built[i] != retail[i]), 0)
    header = struct.unpack_from(">54I", retail)
    address = next((header[18 + i] + position - header[i] for i in range(18)
                    if header[i] <= position < header[i] + header[36 + i]), 0)
    starts = sorted(int(name[3:], 16) for name in names)
    at = bisect.bisect_right(starts, address) - 1
    if at < 0:
        raise BuildFailed(f"the DOL differs at {address:#x}, before every promoted unit")
    return f"fn_{starts[at]:08X}"


def read_file(path: Path) -> Optional[str]:
    return path.read_text() if path.exists() else None


def write_files(wanted: Dict[Path, Optional[str]]) -> None:
    for path, text in wanted.items():
        if text is None:
            path.unlink(missing_ok=True)
        elif read_file(path) != text:
            path.write_text(text)


def add_unit(configure: str, splits: str, name: str) -> Tuple[str, str]:
    """Register a Matching unit: its split, and its place in configure.py unless it has one."""
    size = re.search(rf"(?m)^{name} = \.text:.*size:0x([0-9A-F]+)", SYMBOLS.read_text())
    if size is None:
        raise BuildFailed(f"{name} has no size in symbols.txt")
    start = int(name[3:], 16)
    entry = f'            Object(Matching, "game/{name}.cpp"),\n'
    for found in [] if entry in configure else re.finditer(r'(?m)^            Object\(\w+, "game/fn_([0-9A-F]{8})\.cpp".*\n', configure):
        if int(found[1], 16) > start:
            configure = configure[: found.start()] + entry + configure[found.start():]
            break
    else:
        if entry not in configure:  # behind the last game unit
            end = list(re.finditer(r'(?m)^            Object\(\w+, "game/fn_[0-9A-F]{8}\.cpp".*\n', configure))[-1].end()
            configure = configure[:end] + entry + configure[end:]
    splits = splits.rstrip("\n") + f"\n\ngame/{name}.cpp:\n\t.text       start:0x{start:08X} end:0x{start + int(size[1], 16):08X}\n"
    return configure, splits


def promote(candidates: Dict[str, Path], originals: Dict[Path, Optional[str]]) -> List[str]:
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        errors = dict(zip(candidates, pool.map(lambda name: strict_error(name, candidates[name]), candidates)))
    accepted = {}
    for name, path in candidates.items():
        entry = re.search(rf'Object\((\w+), "game/{name}\.cpp"', originals[CONFIGURE])
        linked = f"\ngame/{name}.cpp:\n" in (originals[SPLITS] or "")
        if entry is not None and entry[1] != "Equivalent" and linked:
            errors[name] = f"already a linked {entry[1]} unit"
        if errors[name] is None:
            accepted[name] = path.read_text()
        else:
            print(f"REJECTED {name}: {errors[name]}")
    while accepted:
        wanted = dict(originals)
        for name, source in accepted.items():
            wanted[unit_path(name)] = source
            old, new = f'Object(Equivalent, "game/{name}.cpp")', f'Object(Matching, "game/{name}.cpp")'
            if old in wanted[CONFIGURE]:
                wanted[CONFIGURE] = wanted[CONFIGURE].replace(old, new)
            else:
                wanted[CONFIGURE], wanted[SPLITS] = add_unit(wanted[CONFIGURE], wanted[SPLITS], name)
        write_files(wanted)
        bad = build() or oversized(list(accepted)) or first_difference(list(accepted))
        if bad is None:
            return list(accepted)
        if bad not in accepted:
            raise BuildFailed(f"the build fails in {bad}, which is not being promoted")
        print(f"REJECTED {bad}: does not link to the retail DOL")
        del accepted[bad]
    raise BuildFailed("no candidate is left")


def main() -> int:
    candidates = {}
    for argument in sys.argv[1:]:
        name, _, path = argument.partition("=")
        candidates[name] = Path(path) if path else unit_path(name)
    originals = {path: read_file(path) for path in (CONFIGURE, SPLITS, *map(unit_path, candidates))}
    try:
        promoted = promote(candidates, originals)
    except BaseException as error:
        write_files(originals)
        if not isinstance(error, BuildFailed):
            raise
        print(f"integrate: every file was restored: {error}", file=sys.stderr)
        return 1
    print(f"PROMOTED {len(promoted)} of {len(candidates)}; the DOL matches retail")
    print(" ".join(promoted))
    return 0


if __name__ == "__main__":
    sys.exit(main())
