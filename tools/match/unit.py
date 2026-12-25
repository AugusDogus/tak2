#!/usr/bin/env python3
"""Compare a whole source file of the game (src/game/units/NAME.cpp) with retail, without a link.

    unit.py NAME [-n COUNT] [--object FILE] [--section .rodata ...] [--dump]
    unit.py NAME --convert
    unit.py --all
    unit.py --uses START END

Prints the functions that differ, then for each data section the first differences: what retail has at an address, what the
unit has instead, and which function uses it. Works for units that are not converted as well. The place of a section
comes from splits.txt, or else from the retail code that uses it. Exit status is 0 only if everything is equal.
--uses lists the variables or constants of a stretch of retail with the units that use them, to find where a unit's data ends.
"""

import argparse
import bisect
import contextlib
import difflib
import marshal
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Dict, List, NamedTuple, Optional, Tuple

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import sn_sda  # noqa: E402
import units  # noqa: E402

VERSION = "G2FE78"
CONFIG = ROOT / "config" / VERSION
SDA_BASE = 0x8040CCE0
BUILD_FLAGS = [f"-I build/{VERSION}/include", "-DBUILD_VERSION=0", f"-DVERSION_{VERSION}"]
DATA = (".rodata", ".data", ".sdata", ".sbss", ".bss", ".sdata2")
ADDR32, ADDR16_LO, ADDR16_HA, REL24, REL14, SDA21 = 1, 4, 6, 10, 11, 109
FIELD = {ADDR32: 0xFFFFFFFF, ADDR16_LO: 0xFFFF, ADDR16_HA: 0xFFFF, REL24: 0x03FFFFFC, REL14: 0xFFFC, SDA21: 0x1FFFFF}
# Names g++ makes: _vt.6CActor _._6CActor __6CActor Update__6CActorf
MANGLED = re.compile(r"_vt[.$]|_[.$]_|\w*?__C?(?:\d|[Qt]\d|F)")
NEIGHBOURS = 6  # variables on each side that say to which units one can belong; more than one, since some lie out of order
ALIASES = re.compile(r"^\s*(\w+) = (\w+);", re.M)


class Item(NamedTuple):
    at: int  # address in retail, offset in the unit
    size: int
    text: str  # what is compared


def signed(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


class Retail:
    def __init__(self) -> None:
        self.dol = sn_sda.Dol(str(ROOT / "orig" / VERSION / "sys" / "main.dol"))
        self.symbols = sn_sda.load_symbols(str(CONFIG / "symbols.txt"))
        self.names = sn_sda.load_names(str(CONFIG / "cxx_names.tsv"))
        self.functions: List[Tuple[int, int, str]] = []
        self.sizes: Dict[int, int] = {}
        pattern = re.compile(r"^(\S+) = (\.\w+):0x(\w+); // type:(\w+)(?: size:0x(\w+))?")
        with open(CONFIG / "symbols.txt", encoding="utf-8") as f:
            for line in f:
                m = pattern.match(line)
                if m and m[4] == "function":
                    self.functions.append((int(m[3], 16), int(m[5], 16), m[1]))
                elif m and m[5]:
                    self.sizes[int(m[3], 16)] = int(m[5], 16)
        self.functions.sort()
        self.by_address = {address: name for name, (section, address) in self.symbols.items()}
        script = (CONFIG / "ldscript.lcf").read_text(encoding="utf-8")
        self.aliases = {new: old for new, old in ALIASES.findall(script)}
        # Units in the order of the link, which is that of their sections too
        self.units = sorted((r[".text"][0], r[".text"][1], unit) for unit, r in units.retail_ranges(CONFIG / "units.tsv").items() if ".text" in r)

        splits = (CONFIG / "splits.txt").read_text(encoding="utf-8")
        self.owned = sorted((int(a, 16), int(b, 16)) for a, b in re.findall(r"(?m)^\t\.(?!text)\w+\s+start:0x(\w+) end:0x(\w+)", splits))

    def is_owned(self, address: int) -> bool:
        """Whether splits.txt gives this data to a source file."""
        i = bisect.bisect_right(self.owned, (address, 0xFFFFFFFF)) - 1
        return i >= 0 and address < self.owned[i][1]

    def unit_of(self, address: int) -> int:
        """Number of the unit that a function belongs to, or -1."""
        i = bisect.bisect_right([start for start, _, _ in self.units], address) - 1
        return i if i >= 0 and address < self.units[i][1] else -1

    def address(self, name: str) -> Optional[int]:
        name = self.names.get(name, name)
        found = self.symbols.get(self.aliases.get(name, name)) or self.symbols.get(name)
        return found[1] if found else None

    def word(self, address: int) -> int:
        return struct.unpack(">I", self.dol.read(address, 4))[0]

    def uses(self) -> Dict[int, List[int]]:
        """Data addresses that retail's code refers to, with the functions that do. Kept in build/, since it takes a second."""
        stamp = (CONFIG / "symbols.txt").stat().st_mtime_ns
        cache = ROOT / "build" / f"unit-uses-{stamp}.cache"
        with contextlib.suppress(OSError, ValueError, EOFError):
            return marshal.loads(cache.read_bytes())
        found: Dict[int, List[int]] = {}
        for address, size, _ in self.functions:
            high: Dict[int, int] = {13: SDA_BASE}
            for (word,) in struct.iter_unpack(">I", self.dol.read(address, size)):
                op, rt, ra, low = word >> 26, word >> 21 & 31, word >> 16 & 31, signed(word & 0xFFFF)
                if op == 15 and ra == 0:
                    high[rt] = (word & 0xFFFF) << 16
                elif (op == 14 or 32 <= op < 56) and ra in high:
                    users = found.setdefault(high[ra] + low, [])
                    if address not in users:
                        users.append(address)
                    if op == 14 and rt != 13:
                        high.pop(rt, None)
        for old in (ROOT / "build").glob("unit-uses-*.cache"):
            old.unlink(missing_ok=True)
        cache.write_bytes(marshal.dumps(found))
        return found


def describe_uses(retail: Retail, start: int, end: int) -> List[str]:
    """Variables or constants between two addresses, with the units whose code uses them."""
    names = {address: name for address, _, name in retail.functions}
    uses = retail.uses()
    lines = []
    for address in sorted(a for a in retail.by_address if start <= a < end):
        users: Dict[str, List[str]] = {}
        for function in uses.get(address, []):
            i = retail.unit_of(function)
            users.setdefault(retail.units[i][2] if i >= 0 else "library", []).append(names[function])
        text = "; ".join(f"{unit}: {', '.join(names[:2])}{f' and {len(names) - 2} more' if len(names) > 2 else ''}" for unit, names in users.items())
        lines.append(f"0x{address:08X} {retail.by_address[address]} (0x{retail.sizes.get(address, 0):X})   {text or 'no code uses it'}")
    return lines


def disassemble(code: bytes, labels: Dict[int, str]) -> List[str]:
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(code)
        f.flush()
        command = [ROOT / "build/binutils/powerpc-eabi-objdump", "-D", "-z", "-EB", "-b", "binary", "-m", "powerpc:750", f.name]
        text = subprocess.run(command, capture_output=True, text=True, check=True).stdout
    lines = re.findall(r"(?m)^\s*([0-9a-f]+):\t(?:[0-9a-f]{2} ){4}\s*(.*)$", text)
    return [f"{line.replace(chr(9), ' ')}{'   # ' + labels[int(at, 16)] if int(at, 16) in labels else ''}" for at, line in lines]


def add_names(names: Dict[str, str]) -> None:
    """Add rows to cxx_names.tsv, which is sorted: new rows of different units do not meet in one place."""
    path = CONFIG / "cxx_names.tsv"
    rows = {*path.read_text(encoding="utf-8").splitlines(), *(f"{a}\t{b}" for a, b in names.items())}
    path.write_text("".join(f"{row}\n" for row in sorted(rows)), encoding="utf-8")


def cut_symbols(boundaries: List[int]) -> int:
    """Divide the objects in symbols.txt that run over the end of a source file; dtk refuses to split there."""
    path = CONFIG / "symbols.txt"
    pattern = re.compile(r"(\S+) = (\.\w+):0x(\w+); // type:object size:0x(\w+)(.*)")
    lines, count = [], 0
    for line in path.read_text(encoding="utf-8").splitlines():
        m = pattern.match(line)
        if m:
            start, size = int(m[3], 16), int(m[4], 16)
            name, rest = m[1], m[5]
            for cut in sorted(set(boundaries)):
                if start < cut < start + size:
                    lines.append(f"{name} = {m[2]}:0x{start:08X}; // type:object size:0x{cut - start:X}{rest}")
                    name, rest, size, start = f"lbl_{cut:08X}", "", start + size - cut, cut
                    line = f"{name} = {m[2]}:0x{start:08X}; // type:object size:0x{size:X}"
                    count += 1
        lines.append(line)
    if count:
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return count


def functions_of(data: bytes) -> List[Tuple[str, int]]:
    """Names and sizes of the functions in an object of the compiler, in their order."""
    elf = sn_sda.Elf(data)
    index = next(i for i, h in enumerate(elf.sections) if h[1] == sn_sda.SHT_SYMTAB)
    strtab = elf.contents[elf.sections[index][6]]
    found = sorted((value, strtab[name : strtab.index(b"\0", name)].decode(), size)
                   for name, value, size, info, _, shndx in struct.iter_unpack(">IIIBBH", elf.contents[index]) if info & 15 == 2 and shndx)
    return [(name, size) for _, name, size in found]


class Unit:
    """Object of a unit after the link step of tools/sn_sda.py."""

    def __init__(self, retail: Retail, data: bytes, ranges: Dict[str, Tuple[int, int]], name: str) -> None:
        self.retail = retail
        self.elf = elf = sn_sda.Elf(sn_sda.own_data(data, retail.symbols, retail.names, ranges, name))
        self.sections = [elf.name(i) if i else "" for i in range(elf.shnum)]
        index = next(i for i, h in enumerate(elf.sections) if h[1] == sn_sda.SHT_SYMTAB)
        strtab = elf.contents[elf.sections[index][6]]
        self.symbols = [
            (strtab[e[0] : strtab.index(b"\0", e[0])].decode(), *e[1:]) for e in struct.iter_unpack(">IIIBBH", elf.contents[index])
        ]
        self.text = self.sections.index(".text")
        self.functions = sorted(
            (value, size, name) for name, value, size, info, _, shndx in self.symbols if shndx == self.text and info & 15 == 2
        )
        # What the link step dropped because it knows no name for it: copies of inline members, or functions to name
        kept = {name for _, _, name in self.functions}
        self.unnamed = [(size, name) for name, size in functions_of(data) if name not in kept and name not in retail.names and name not in retail.symbols]
        self.relocations: Dict[int, List[Tuple[int, int, int, int]]] = {}  # section -> (offset, type, symbol, addend)
        for i, hdr in enumerate(elf.sections):
            if hdr[1] == sn_sda.SHT_RELA:
                self.relocations.setdefault(hdr[7], []).extend(
                    (offset, info & 0xFF, info >> 8, addend) for offset, info, addend in struct.iter_unpack(">IIi", elf.contents[i])
                )

    def size(self, section: str) -> int:
        return next((h[5] for n, h in zip(self.sections, self.elf.sections) if n == section), 0)


def differences(a: List[str], b: List[str]) -> List[Tuple[str, int, int, int, int]]:
    """Opcodes like difflib's. Long lists are first cut at the items that both have exactly once, since difflib's time grows
    with the square of the length."""
    cuts: List[Tuple[int, int]] = []
    if len(a) > 2000:
        count_a, count_b = Counter(a), Counter(b)
        place = {text: j for j, text in enumerate(b) if count_b[text] == 1}
        common = [(i, place[text]) for i, text in enumerate(a) if count_a[text] == 1 and text in place]
        # The longest rising run of places: ends[n] is the last of the best run of n + 1 items
        ends: List[int] = []
        last: List[int] = []
        before = [-1] * len(common)
        for k, (_, j) in enumerate(common):
            n = bisect.bisect_left(ends, j)
            before[k] = last[n - 1] if n else -1
            ends[n:n + 1], last[n:n + 1] = [j], [k]
        k = last[-1] if last else -1
        while k >= 0:
            cuts.append(common[k])
            k = before[k]
        cuts.reverse()
    found: List[Tuple[str, int, int, int, int]] = []
    i = j = 0
    for i2, j2 in [*cuts, (len(a), len(b))]:
        for tag, x, x2, y, y2 in difflib.SequenceMatcher(None, a[i:i2], b[j:j2], autojunk=False).get_opcodes():
            if found and found[-1][0] == tag == "equal":
                found[-1] = (tag, found[-1][1], i + x2, found[-1][3], j + y2)
            else:
                found.append((tag, i + x, i + x2, j + y, j + y2))
        i, j = i2, j2
    return found


def aligned_end(section: str, end: int) -> int:
    """End of a section with the padding behind it, which belongs to its range in splits.txt."""
    return -(-end // sn_sda.SDATA_ALIGNMENT) * sn_sda.SDATA_ALIGNMENT if section == ".sdata" else end


class Report:
    def __init__(self, retail: Retail, unit: Unit, ranges: Dict[str, Tuple[int, int]], certain: Dict[str, Tuple[int, int]]) -> None:
        self.retail, self.unit, self.ranges, self.certain = retail, unit, ranges, certain
        start, end = ranges[".text"]
        self.theirs = [f for f in retail.functions if start <= f[0] < end]
        names = {address: name for address, _, name in retail.functions}
        self.uses: Dict[int, List[str]] = {}
        self.own: Dict[str, List[int]] = {}  # section -> addresses that only this unit uses
        self.owners: Dict[str, List[Tuple[int, int]]] = {}  # section -> addresses that only one unit uses, with its number
        for address, users in retail.uses().items():
            here = [names[a] for a in users if start <= a < end]
            if here:
                self.uses[address] = here
                name = retail.by_address.get(address)
                mine = any(low <= address < high for low, high in certain.values())
                if name and len(here) == len(users) and (mine or not retail.is_owned(address)):  # not the common variables
                    self.own.setdefault(retail.symbols[name][0], []).append(address)
            owner = {retail.unit_of(a) for a in users}
            if len(owner) == 1 and address in retail.by_address:
                self.owners.setdefault(retail.symbols[retail.by_address[address]][0], []).append((address, owner.pop()))
        self.pairs = self.align()
        self.globals: Dict[str, List[int]] = {}  # section -> addresses of the variables that the unit defines under a known name
        self.bases: Dict[str, Dict[int, int]] = {}  # section -> retail address of offset 0 -> number of uses that say so
        self.renamed: Dict[str, str] = {}  # guesses: functions that the link step dropped, by their size
        self.bad = self.compare_functions()

    def align(self) -> List[Tuple[Optional[Tuple[int, int, str]], Optional[Tuple[int, int, str]]]]:
        """Pairs of (our function, retail's). Functions without a known name go by their order between the known ones."""
        known = {name for _, _, name in self.theirs}
        ours = [f if f[2] in known else (f[0], f[1], "") for f in self.unit.functions]
        matcher = difflib.SequenceMatcher(None, [f[2] for f in ours], [f[2] for f in self.theirs], autojunk=False)
        pairs: List[Tuple[Optional[Tuple[int, int, str]], Optional[Tuple[int, int, str]]]] = []
        for _, i, i2, j, j2 in matcher.get_opcodes():
            count = max(i2 - i, j2 - j)
            left = [*self.unit.functions[i:i2], *[None] * count][:count]
            right = [*self.theirs[j:j2], *[None] * count][:count]
            pairs += zip(left, right)
        return pairs

    def compare_functions(self) -> List[str]:
        """Differences in code; also collects where retail has the data that equal functions use."""
        unit, retail = self.unit, self.retail
        code = unit.elf.contents[unit.text]
        relocations: Dict[int, List[Tuple[int, int, int, int]]] = {}
        starts = [f[0] for f in unit.functions]
        for entry in unit.relocations.get(unit.text, []):
            relocations.setdefault(bisect.bisect_right(starts, entry[0]) - 1, []).append(entry)
        index = {f[0]: i for i, f in enumerate(unit.functions)}
        bad = []
        self.equal: List[Tuple[Tuple[int, int, str], Tuple[int, int, str]]] = []
        for ours, theirs in self.pairs:
            if ours is None:
                known = next((name for size, name in unit.unnamed if size == theirs[1] and name not in self.renamed), "")
                bad.append(f"missing    {theirs[2]} (0x{theirs[0]:08X})" + (f"; is it {known}? --names adds that to cxx_names.tsv" if known else ""))
                if known:
                    self.renamed[known] = theirs[2]
                continue
            if theirs is None:
                bad.append(f"extra      {ours[2]} (0x{ours[1]:X} bytes): retail has no such function here")
                continue
            label = f"{theirs[2]} (0x{theirs[0]:08X})"
            if ours[1] != theirs[1]:
                bad.append(f"size       {label}: 0x{ours[1]:X}, retail 0x{theirs[1]:X}")
                continue
            entries = relocations.get(index[ours[0]], [])
            mask = {entry[0] & ~3: 0xFFFFFFFF ^ FIELD[entry[1]] for entry in entries}
            mine, real = code[ours[0] : ours[0] + ours[1]], retail.dol.read(theirs[0], theirs[1])
            wrong = [
                i for i in range(0, ours[1], 4)
                if (struct.unpack_from(">I", mine, i)[0] ^ struct.unpack_from(">I", real, i)[0]) & mask.get(ours[0] + i, 0xFFFFFFFF)
            ]
            if wrong:
                bad.append(f"code       {label}: {len(wrong)} instructions, the first at +0x{wrong[0]:X}")
                continue
            self.equal.append((ours, theirs))
            bad += [f"reference  {label}: {text}" for text in self.references(entries, theirs[0] - ours[0])]
        for name, value, _, _, _, shndx in unit.symbols:  # globals under their own names also say where their section is
            section = unit.sections[shndx] if 0 < shndx < len(unit.sections) else ""
            if section in (".data", ".sdata", ".sbss", ".bss") and retail.symbols.get(name, ("",))[0] == section:
                base = retail.symbols[name][1] - value
                self.bases.setdefault(section, {}).setdefault(base, 1)
                self.globals.setdefault(section, []).append(retail.symbols[name][1])
        return bad

    def references(self, entries: List[Tuple[int, int, int, int]], shift: int) -> List[str]:
        """Check what the relocated fields of a function refer to. Data of the unit only votes for the place of its section."""
        unit, retail = self.unit, self.retail
        high: Dict[Tuple[int, int], List[int]] = {}
        wrong = []
        for offset, kind, symbol, addend in entries:
            if kind == ADDR16_HA:
                high.setdefault((symbol, addend), []).append(retail.word((offset & ~3) + shift) & 0xFFFF)
        for offset, kind, symbol, addend in entries:
            name, value, _, _, _, shndx = unit.symbols[symbol]
            at = (offset & ~3) + shift
            word = retail.word(at)
            if kind == REL24:
                target = at + ((word & 0x03FFFFFC) - (0x04000000 if word & 0x02000000 else 0))
            elif kind == SDA21:
                target = SDA_BASE + signed(word & 0xFFFF)
            elif kind == ADDR16_LO:
                target = ((high.get((symbol, addend), [0])[0] << 16) + signed(word & 0xFFFF)) & 0xFFFFFFFF
            else:
                continue
            section = unit.sections[shndx] if 0 < shndx < len(unit.sections) else ""
            if section in DATA:
                votes = self.bases.setdefault(section, {})
                votes[target - value - addend] = votes.get(target - value - addend, 0) + 1
            elif section == ".text":
                pass  # the order of the functions is compared
            elif retail.address(name) is None:
                wrong.append(f"{name} is not in symbols.txt or cxx_names.tsv; retail refers to {self.name(target)}")
            elif retail.address(name) + addend != target:
                wrong.append(f"{name}{f'+0x{addend:X}' if addend else ''}, retail refers to {self.name(target)}")
        return list(dict.fromkeys(wrong))

    def name(self, address: int) -> str:
        name = self.retail.by_address.get(address)
        return f"{name} (0x{address:08X})" if name else f"0x{address:08X}"

    # Data

    def items(self, content: bytes, first: int, cuts: List[int], pointers: Dict[int, str]) -> List[Item]:
        """Split data into strings, numbers and pointers. Items start at cuts, addresses that the code refers to."""
        items = []
        at, marks = 0, sorted({c - first for c in cuts})
        while at < len(content):
            word = content[at : at + 4]
            following = next((m for m in marks[bisect.bisect_right(marks, at) :]), len(content))
            if first + at in pointers:
                items.append(Item(first + at, 4, pointers[first + at]))
                at += 4
                continue
            if word == b"\x43\x30\0\0" and content[at + 4 : at + 8] in (b"\x80\0\0\0", b"\0\0\0\0") and (first + at) % 8 == 0:
                items.append(Item(first + at, 8, "(double) magic of int to float" if content[at + 4] else "(double) magic of unsigned to float"))
                at += 8
                continue
            stop = content.find(b"\0", at)
            text = content[at : stop if stop >= 0 else len(content)]
            if any(first + i in pointers for i in range(at + 4, at + len(text) + 1, 4)):
                text = b""  # a number before a pointer that is still zero, such as 0.9f, "?fff"
            # A short text can be a float as well: 2f is "@". The marks do not decide it, retail's have false ones.
            is_float = len(word) == 4 and 1e-7 < abs(struct.unpack(">f", word)[0]) < 1e12
            if text and all(32 <= c < 127 or c in b"\t\n\r\x1b" for c in text) and (len(text) > 2 or at in marks and not is_float or len(text) == 2 and text.isalnum()):
                size = min(-(-(len(text) + 1) // 4) * 4, max(following - at, len(text) + 1))
                size += -(first + at + size) % 4
                items.append(Item(first + at, size, '"' + text.decode().replace("\n", "\\n").replace("\t", "\\t") + '"'))
                at += size
                continue
            if len(word) < 4 or (first + at) % 4:
                size = 4 - (first + at) % 4
                items.append(Item(first + at, size, content[at : at + size].hex()))
                at += size
                continue
            number, value = struct.unpack(">I", word)[0], struct.unpack(">f", word)[0]
            shown = "0" if not number else f"{value:.9g}f" if 1e-7 < abs(value) < 1e12 else str(number) if number < 0x10000 else f"0x{number:08X}"
            items.append(Item(first + at, 4, shown))
            at += 4
        return items

    def place(self, section: str) -> Optional[Tuple[int, int]]:
        """Range of a section in retail: from splits.txt, or around the variables that only this unit uses."""
        if section in self.certain:
            return self.certain[section]
        # Variables that other units use as well count if this unit defines them
        size = self.unit.size(section)
        defined = [base for base in self.bases.get(section, {}) if section != ".rodata"]
        if section != ".rodata" and defined and not self.own.get(section):
            start = max(defined, key=lambda base: self.bases[section][base])
            return start, aligned_end(section, start + size)
        own = self.own.get(section, [])
        if section == ".rodata" or not own:
            return self.ranges.get(section)
        start, last = min([*own, *defined]), max([*own, *self.globals.get(section, [])])
        # symbols.txt often counts variables behind the last one to it that no code uses. They can be another unit's.
        end = last + self.retail.sizes.get(last, 4)
        return start, aligned_end(section, min(end, max(last + 4, start + size)))

    def unused(self, section: str, end: int) -> List[str]:
        """What lies between a section placed by use and the next variable that code uses."""
        if section in self.certain or section == ".rodata" or not self.own.get(section):
            return []
        stop = max(a + self.retail.sizes.get(a, 4) for a in self.own[section])
        return [f"  note: no code uses 0x{end:08X}..0x{stop:08X}; they are statics of a header, of this unit or the next"] if stop > end else []

    def compare_data(self, section: str, count: int, dump: bool) -> Tuple[bool, List[str]]:
        unit, retail = self.unit, self.retail
        ours = unit.size(section)
        place = self.place(section)
        used = sorted(a for a in self.uses if retail.by_address.get(a) and retail.symbols[retail.by_address[a]][0] == section)
        if place is None:
            return not ours, [f"{section}: 0x{ours:X} bytes, retail's place is unknown"] if ours else []
        base, end = place
        if section == ".sdata2" and not ours and section not in self.certain:
            # The constants of the headers have one copy each, in the file that defines them.
            names = [f"{retail.by_address[a]}" for a in self.own.get(section, [])]
            return True, [f"note: only this unit uses {', '.join(names[:count])}{' ...' if len(names) > count else ''} in .sdata2; it may own them"]
        head = f"{section}: retail 0x{base:08X}..0x{end:08X} (0x{end - base:X} bytes{'' if section in self.certain or section == '.rodata' else ' by use'}), unit 0x{ours:X} bytes"
        users = {a: self.uses[a] for a in self.uses}

        def user(address: int) -> str:
            return f"   used by {', '.join(users[address][:3])}" if address in users else ""

        if section in (".sbss", ".bss"):
            good, lines = self.compare_variables(section, base, end, ours, head, count, user)
            return good, lines + self.unused(section, end)
        index = unit.sections.index(section) if section in unit.sections else -1
        content = unit.elf.contents[index] if ours else b""
        mine_pointers: Dict[int, str] = {}
        cuts = [value for name, value, _, _, _, shndx in unit.symbols if shndx == index]
        for offset, kind, symbol, addend in [e for entries in unit.relocations.values() for e in entries]:
            if unit.symbols[symbol][5] == index:
                cuts.append(unit.symbols[symbol][1] + addend)
        for offset, kind, symbol, addend in unit.relocations.get(index, []):
            name, value, _, _, _, shndx = unit.symbols[symbol]
            home = unit.sections[shndx] if 0 < shndx < len(unit.sections) else ""
            address = retail.address(name)
            if home == ".text":
                function = next((theirs for mine, theirs in self.pairs if mine and theirs and mine[0] == value + addend), None)
                address = function[0] if function else None
                name = name or next((f[2] for f in unit.functions if f[0] == value + addend), name)
            elif home:
                own = unit.sections.index(home)
                stop = unit.elf.contents[own].find(b"\0", value + addend)
                text = unit.elf.contents[own][value + addend : stop]
                there = self.place(home)
                if text and all(32 <= c < 127 for c in text):
                    name = f'"{text.decode()}"'
                else:
                    name = self.name(there[0] + value + addend) if there else f"{home}+0x{value + addend:X}"
                address = None
            mine_pointers[offset] = f"-> {self.name(address + (addend if not home else 0)) if address is not None else name}"
        theirs_bytes = retail.dol.read(base, end - base)
        theirs_pointers = {}
        for at in range(0, len(theirs_bytes) - 3, 4):
            value = struct.unpack_from(">I", theirs_bytes, at)[0]
            if 0x80003100 <= value < 0x80407500 and value & 0xFFFF:
                symbol = retail.by_address.get(value)
                home = retail.symbols[symbol][0] if symbol else ""
                text = b""
                if home in (".rodata", ".data", ".sdata"):
                    text = retail.dol.read(value, min(256, max(1, retail.sizes.get(value, 1)))).split(b"\0")[0]
                if text and all(32 <= c < 127 for c in text):
                    theirs_pointers[base + at] = f'-> "{text.decode()}"'
                elif symbol:
                    theirs_pointers[base + at] = f"-> {self.name(value)}"
        a = self.items(theirs_bytes, base, [x for x in (*self.uses, *retail.by_address) if base <= x < end], theirs_pointers)
        b = self.items(content, 0, cuts, mine_pointers)
        if dump:
            return False, [head, *(f"    {i.at:08X} {i.text}{user(i.at)}" for i in a), "  unit", *(f"    {i.at:+06X} {i.text}" for i in b)]
        # Zeros at the end are padding before the next file.
        while a and a[-1].text == "0" and len(a) > len(b) and a[-1].at not in users:
            a.pop()
        lines, equal, hunks = [], 0, 0
        for tag, i, i2, j, j2 in differences([x.text for x in a], [x.text for x in b]):
            if tag == "equal":
                equal += i2 - i
                continue
            hunks += 1
            if tag == "replace" and i2 - i == j2 - j:
                for x, y in zip(a[i:i2], b[j:j2]):
                    unknown, there = y.text[3:], x.text[3:].split(" ")[0]
                    if x.text.startswith("-> ") and y.text.startswith("-> ") and MANGLED.search(unknown) and " " not in unknown and unknown not in retail.names:
                        self.renamed[unknown] = there
            if hunks > count:
                continue
            if i == i2:
                lines.append(f"  before 0x{a[i].at if i < len(a) else end:08X}")
            lines += [f"  retail 0x{x.at:08X}  {x.text}{user(x.at)}" for x in a[i : min(i2, i + 12)]]
            if i2 - i > 12:
                lines.append(f"         ... {i2 - i - 12} more up to 0x{a[i2 - 1].at:08X}")
            lines += [f"    unit +0x{x.at:06X}  {x.text}" for x in b[j : min(j2, j + 12)]]
            if j2 - j > 12:
                lines.append(f"         ... {j2 - j - 12} more")
        if hunks > count:
            lines.append(f"  ... {hunks - count} more differences (-n)")
        if not hunks and section in self.certain and ours > end - base:
            lines.append("  the unit is longer than its range in splits.txt")
            hunks = 1
        lines += self.unused(section, end)
        return not hunks, [f"{head}: {'equal' if not hunks else f'{equal} of {len(a)} items equal'}", *lines]

    def compare_variables(self, section, base, end, ours, head, count, user) -> Tuple[bool, List[str]]:
        """Sections without contents: compare the places of the variables that the code uses."""
        unit = self.unit
        index = unit.sections.index(section) if section in unit.sections else -1
        mine = {value: name for name, value, _, info, _, shndx in unit.symbols if shndx == index and info & 15 != 3}
        votes = self.bases.get(section, {})
        wrong = {b: n for b, n in votes.items() if b != base}
        lines = []
        if wrong:
            for b, n in sorted(wrong.items())[:count]:
                lines.append(f"  {n} uses in equal functions want offset 0 at 0x{b:08X}")
            lines += [f"    unit +0x{value:06X}  {name}" for value, name in sorted(mine.items())[:40]]
        spans = [(base + value, base + value + max(size, 1)) for name, value, size, info, _, shndx in unit.symbols if shndx == index and info & 15 != 3]
        missing = [
            a for a in sorted(self.uses)
            if not any(start <= a < stop for start, stop in spans) and base <= a < end and a in self.retail.by_address and self.retail.symbols[self.retail.by_address[a]][0] == section
        ]
        lines += [f"  retail 0x{a:08X}  {self.retail.by_address[a]}{user(a)}" for a in missing[: count * 3]]
        if section in self.certain and ours > end - base:
            lines.append("  the unit is longer than its range in splits.txt")
        return not lines, [f"{head}: {'equal' if not lines else 'differs'}", *lines]

    def new_names(self) -> Dict[str, str]:
        """What the compiler calls the functions of this unit whose names are not known yet -> the name in symbols.txt."""
        known = self.retail.names
        return {
            ours[2]: theirs[2]
            for ours, theirs in self.equal
            if ours[2] != theirs[2] and ours[2] not in known and MANGLED.search(ours[2])
        }

    def convert(self, name: str) -> List[str]:
        """Give the unit its place in splits.txt instead of its parts, and its functions their names in cxx_names.tsv."""
        lines, boundaries = [], []
        for section in (".text", *DATA):
            place = self.ranges[section] if section == ".text" else self.place(section)
            size = self.unit.size(section)
            if section == ".text":
                assert place is not None
                lines.append(f"\t{section:<11} start:0x{place[0]:08X} end:0x{place[1]:08X}\n")
            elif size:
                if place is None:
                    return [f"not converted: the place of {section} is unknown; write it into splits.txt"]
                if place[0] + size > place[1] and section == ".rodata":
                    return [f"not converted: {section} is longer than retail's"]
                end = place[1] if section == ".rodata" else aligned_end(section, place[0] + size)
                lines.append(f"\t{section:<11} start:0x{place[0]:08X} end:0x{end:08X}\n")
                boundaries += [place[0], end]
        cut_symbols(boundaries)
        parts = re.findall(r'(?m)^#include "((?:game|zlib)/\S+\.(?:cpp|c))"', (ROOT / "src" / units.UNIT_DIR / f"{name}.cpp").read_text(encoding="utf-8"))
        path = CONFIG / "splits.txt"
        text = path.read_text(encoding="utf-8")
        entry = f"{units.UNIT_DIR}/{name}.cpp:\n{''.join(lines)}"
        for part in [f"{units.UNIT_DIR}/{name}.cpp", *parts]:
            pattern = re.compile(rf"(?m)^{re.escape(part)}:\n(?:\t.*\n)+\n?")
            text, count = pattern.subn(lambda _, new=entry: f"{new}\n" if new else "", text, count=1)
            entry = "" if count else entry
        path.write_text(text.rstrip("\n") + "\n", encoding="utf-8")
        new = self.new_names()
        add_names(new)
        return [f"splits.txt: {name}.cpp instead of {len(parts)} parts", *(line.rstrip() for line in lines), f"cxx_names.tsv: {len(new)} names added"]

    def diff(self, name: str) -> List[str]:
        """Instructions of one function, ours and retail's, with the relocated fields left out on both sides."""
        unit, code = self.unit, self.unit.elf.contents[self.unit.text]
        pair = next(((a, b) for a, b in self.pairs if a and b and name in (a[2], b[2])), None)
        if pair is None:
            return [f"{name} is not in both the unit and retail"]
        ours, theirs = pair
        entries = {e[0] & ~3: e for e in unit.relocations.get(unit.text, []) if ours[0] <= e[0] < ours[0] + ours[1]}
        labels = {
            at - ours[0]: (unit.symbols[e[2]][0] or f"{unit.sections[unit.symbols[e[2]][5]]}") + (f"+0x{unit.symbols[e[2]][1] + e[3]:X}" if e[3] else "")
            for at, e in entries.items() if e[1] != REL14
        }
        mine = disassemble(code[ours[0] : ours[0] + ours[1]], labels)
        real = disassemble(self.retail.dol.read(theirs[0], theirs[1]), {})
        plain = [re.sub(r"\s*(#.*|0x[0-9a-f]+|-?\d+\(r|-?\d+$).*", "", line) for line in mine], [re.sub(r"\s*(#.*|0x[0-9a-f]+|-?\d+\(r|-?\d+$).*", "", line) for line in real]
        lines = [f"--- {theirs[2]}: retail (-), unit (+)"]
        for tag, i, i2, j, j2 in difflib.SequenceMatcher(None, plain[1], plain[0], autojunk=False).get_opcodes():
            if tag == "equal":
                lines += [f"  {4 * k:5X}  {real[k]}" for k in range(i, i2)] if i2 - i < 8 else [f"  {4 * k:5X}  {real[k]}" for k in range(i, i + 3)] + ["        ..."] + [f"  {4 * k:5X}  {real[k]}" for k in range(i2 - 3, i2)]
                continue
            lines += [f"- {4 * k:5X}  {real[k]}" for k in range(i, i2)] + [f"+ {4 * k:5X}  {mine[k]}" for k in range(j, j2)]
        return lines

    def foreign(self, count: int) -> List[str]:
        """Constants and variables that the unit still takes from elsewhere by an address name."""
        unit = self.unit
        used = {symbol for entries in unit.relocations.values() for _, _, symbol, _ in entries}
        start, end = self.ranges.get(".rodata", (0, 0))
        names = []
        for i in used:
            name, _, _, _, _, shndx = unit.symbols[i]
            address = self.retail.address(name) if shndx == 0 else None
            if address is not None and start <= address < end and (address, name) not in names:
                names.append((address, name))
        names.sort()
        lines = [f"  0x{address:08X}  {name}{'   used by ' + ', '.join(self.uses[address][:2]) if address in self.uses else ''}" for address, name in names[:count]]
        return [f"declared extern, but in the unit's own .rodata: {len(names)}", *lines] if names else []

    def unclaimed(self, count: int) -> List[str]:
        """Variables that no file in splits.txt owns, that several units use, and that lie where its own variables would be."""
        unit, retail = self.unit, self.retail
        me = retail.unit_of(self.ranges[".text"][0])
        referred = {retail.address(unit.symbols[symbol][0]) for entries in unit.relocations.values() for _, _, symbol, _ in entries}
        defined = {base + value for section, votes in self.bases.items() for base in votes
                   for _, value, _, _, _, shndx in unit.symbols if 0 < shndx < len(unit.sections) and unit.sections[shndx] == section}
        lines = []
        for section in (".data", ".sdata", ".sbss", ".bss"):
            owners = sorted(self.owners.get(section, []))
            single = {address for address, _ in owners}
            place = self.place(section) if unit.size(section) else None
            for address, name in retail.by_address.items():
                if retail.symbols[name][0] != section or address in single or address in defined or retail.is_owned(address):
                    continue
                if place and place[0] <= address < place[1]:
                    continue
                i = bisect.bisect(owners, (address, -1))
                before = max((n for _, n in owners[max(0, i - NEIGHBOURS) : i]), default=-1)
                after = min((n for _, n in owners[i : i + NEIGHBOURS]), default=len(retail.units))
                if before <= me <= after and address in retail.uses():
                    others = {retail.units[n][2] for n in map(retail.unit_of, retail.uses().get(address, [])) if n >= 0}
                    text = f"used by {', '.join(sorted(others)[:4])}{' ...' if len(others) > 4 else ''}"
                    lines.append((address not in referred, address, f"  0x{address:08X}  {name}, {section}, {text}"))
        lines.sort()
        shown = [text for _, _, text in lines[:count]] + ([f"  ... {len(lines) - count} more (-n)"] if len(lines) > count else [])
        return [f"variables of retail that this unit perhaps has to define, by their place: {len(lines)}", *shown] if lines else []


def compile_source(source: Path, output: Path) -> str:
    """Compile a file like a unit; returns the compiler's errors."""
    compiler = ROOT / "build" / "compilers" / "ProDG" / "3.9.3"
    flags = [part for flag in [*units.UNIT_CFLAGS, *BUILD_FLAGS] for part in flag.split()]
    command = [
        sys.executable, "tools/prodg_cc.py", "--dir", str(compiler), "--wrapper", "build/tools/wibo", "-o", str(output),
        "--", *flags, str(source),
    ]
    result = subprocess.run(command, cwd=ROOT, stderr=subprocess.PIPE, text=True, errors="replace", check=False)
    if result.returncode == 0:
        return ""
    lines = [l for l in result.stderr.splitlines() if "warning:" not in l and not l.lstrip().startswith(("from ", "In file included"))]
    return "\n".join(lines) or f"the compiler stopped with exit code {result.returncode}"


def has_crashed(errors: str, output: Path) -> bool:
    """Whether the compiler crashed, which it does without a message: the assembler gets half a file, or an empty one."""
    if errors:
        return ": error:" not in errors.replace(" : error:", "") and ".TMP(" in errors
    data = output.read_bytes()
    return b".text\0" not in data or any(not size for _, size in functions_of(data))


def failing_parts(name: str, folder: Path) -> Tuple[List[str], str]:
    """The includes of the shortest run of parts that does not compile, with the errors: a short run often gives a message
    where the whole unit crashes the compiler."""
    text = (ROOT / "src" / units.UNIT_DIR / f"{name}.cpp").read_text(encoding="utf-8")
    lines = re.findall(r"(?m)^#include .*$", text)
    head = [line for line in lines if line.endswith('.h"')]
    parts = [line for line in lines if line not in head]
    source, output = folder / "crash.cpp", folder / "crash.o"

    def fails(run: List[str]) -> bool:
        source.write_text("\n".join([*head, *run]) + "\n", encoding="utf-8")
        output.unlink(missing_ok=True)
        errors.append(compile_source(source, output))
        return bool(errors[-1]) or has_crashed("", output)

    errors: List[str] = []
    low, high = 0, len(parts)  # parts[:low] compile, parts[:high] do not
    while high - low > 1:
        middle = (low + high) // 2
        low, high = (low, middle) if fails(parts[:middle]) else (middle, high)
    end, low, high = high, 0, high  # parts[low:end] crash, parts[high:end] do not
    while high - low > 1:
        middle = (low + high) // 2
        low, high = (middle, high) if fails(parts[middle:end]) else (low, middle)
    fails(parts[low:end])
    return parts[low:end], errors[-1]


def check(retail: Retail, name: str, args: argparse.Namespace) -> Tuple[bool, List[str]]:
    splits = str(CONFIG / "splits.txt")
    certain = sn_sda.split_ranges(splits, f"{units.UNIT_DIR}/{name}")
    ranges = {**units.retail_ranges(CONFIG / "units.tsv").get(name, {}), **certain}
    if ".text" not in ranges:
        sys.exit(f"unit.py: {name} is not in config/{VERSION}/units.tsv; the units are the files in src/{units.UNIT_DIR}")
    with tempfile.TemporaryDirectory(prefix="unit-") as tmp:
        path = args.object or Path(tmp) / f"{name}.o"
        errors = "" if args.object else compile_source(Path(f"src/{units.UNIT_DIR}/{name}.cpp"), path)
        if has_crashed(errors, path):
            text = [f"{name}: the compiler crashed without a message, see the traps in docs/source_layout.md. Often two parts define the same thing."]
            if not args.object:
                parts, errors = failing_parts(name, Path(tmp))
                text += ["  The shortest run of parts that fails; its first and last part do not go together:", *("    " + line for line in parts)]
                text += [f"  {line}" for line in errors.splitlines()[:60]] if errors and not has_crashed(errors, path) else []
            return False, text
        if errors:
            return False, [f"{name}: does not compile", *("  " + line for line in errors.splitlines()[:60])]
        data = path.read_bytes()
    everywhere = {section: ranges[section] for section in ranges}
    unit = Unit(retail, data, everywhere, name)
    for section, _, address in (place.partition("=") for place in args.at or []):
        certain[section] = (int(address, 16), int(address, 16) + unit.size(section))
    report = Report(retail, unit, ranges, certain)
    lines = [f"{name}: {'converted' if ".text" in certain else 'not converted'}; {len(report.theirs) - len(report.bad)} of {len(report.theirs)} functions equal"]
    if args.diff:
        return False, report.diff(args.diff)
    limit = args.count * 4
    lines += [f"  {text}" for text in report.bad[:limit]]
    if len(report.bad) > limit:
        lines.append(f"  ... {len(report.bad) - limit} more (-n)")
    good = not report.bad
    for section in args.section or DATA:
        equal, text = report.compare_data(section, args.count, args.dump)
        good &= equal
        lines += text
    lines += report.foreign(args.count) + report.unclaimed(args.count * 2)
    if args.names:
        add_names({**report.renamed, **report.new_names()})
        lines.append(f"cxx_names.tsv: {len(report.renamed) + len(report.new_names())} names added; run this again")
    if args.convert:
        lines += report.convert(name) if good or args.force else ["not converted: it differs (--force to convert it anyway)"]
    elif ".text" in certain:
        absent = [section for section in DATA if unit.size(section) and section not in certain]
        if absent:
            good = False
            lines.append(f"splits.txt gives this unit no {', '.join(absent)}: run --convert again")
    return good, lines


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("unit", nargs="?", help="name of the unit, or its file")
    parser.add_argument("-n", dest="count", type=int, default=6, help="differences to print for each section (default 6)")
    parser.add_argument("--object", type=Path, help="compare this object instead of compiling the unit")
    parser.add_argument("--section", action="append", help="only this data section")
    parser.add_argument("--names", action="store_true", help="add names that the report finds missing to cxx_names.tsv")
    parser.add_argument("--diff", metavar="FUNCTION", help="print only the instructions of this function that differ")
    parser.add_argument("--dump", action="store_true", help="print retail's and the unit's data side by side in full")
    parser.add_argument("--at", action="append", metavar="SECTION=ADDRESS", help="place of a section that no code gives away")
    parser.add_argument("--convert", action="store_true", help="if all is equal, replace the parts by the unit in splits.txt and add its names to cxx_names.tsv")
    parser.add_argument("--force", action="store_true", help="convert a unit that still differs")
    parser.add_argument("--all", action="store_true", help="one line for each unit")
    parser.add_argument("--uses", nargs=2, metavar=("START", "END"), type=lambda text: int(text, 16), help="who uses the variables or constants between two addresses")
    args = parser.parse_args()
    retail = Retail()
    if args.uses:
        print("\n".join(describe_uses(retail, *args.uses)))
        return 0
    if args.all:
        names = sorted(p.stem for p in (ROOT / "src" / units.UNIT_DIR).glob("*.cpp"))
        with ThreadPoolExecutor(8) as pool:
            for name, (good, lines) in zip(names, pool.map(lambda n: check(retail, n, args), names)):
                sections = [m[1] for line in lines for m in [re.match(r"(\.\w+): .*(?:items equal|differs)$", line)] if m]
                print(f"{'OK ' if good else '   '} {lines[0]}{'; differs: ' + ' '.join(sections) if sections else ''}")
        return 0
    if not args.unit:
        parser.error("name a unit, or use --all")
    good, lines = check(retail, Path(args.unit).stem, args)
    print("\n".join(lines))
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
