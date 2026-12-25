#!/usr/bin/env python3
"""Compile one source file and compare its functions with the retail DOL.

Independent of ninja and of the split configuration, so any number of these can run at
once.

    strict.py FILE [SYMBOL=ADDRESS ...] [--version 3.9.3] [--flags="-O2 ..."] [--quiet]

Without SYMBOL=ADDRESS pairs, every function in the object whose name appears in
symbols.txt is compared. Exit status is 0 only if every compared function matches.

MATCH means that the instructions are equal and that everything they refer to agrees:
  - a name in symbols.txt, or an automatic name such as fn_80003BAC, must be used for that address;
  - data this file defines (floats, strings, tables, vtables) must have the retail contents;
  - any other name is printed as "assumed NAME=ADDRESS". One name at two addresses, or two
    names at one address, is an error. An assumed line is a claim to check, not a fact.
References are checked only once all instructions of the function are equal.
"""

import argparse
import difflib
import fcntl
import random
import re
import shlex
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import IO, Dict, List, NamedTuple, Optional, Set, Tuple

ROOT = Path(__file__).resolve().parents[2]
VERSION = "G2FE78"
DOL = ROOT / "orig" / VERSION / "sys" / "main.dol"
SYMBOLS = ROOT / "config" / VERSION / "symbols.txt"
LINKER_SCRIPT = ROOT / "config" / VERSION / "ldscript.lcf"
CXX_NAMES = ROOT / "config" / VERSION / "cxx_names.tsv"  # what the compiler calls a method, constructor or vtable -> symbols.txt
OBJDUMP = ROOT / "build" / "binutils" / "powerpc-eabi-objdump"

DEFAULT_COMPILER = "3.9.3"
DEFAULT_FLAGS = "-O2 -ffast-math"
SDA_BASE = 0x8040CCE0  # r13; the game never uses r2

SHT_SYMTAB, SHT_RELA, SHT_NOBITS = 2, 4, 8
SHF_EXECINSTR = 4
STB_LOCAL = 0
STT_FUNC, STT_SECTION = 2, 3
SHN_COMMON = 0xFFF2
R_ADDR32, R_ADDR16_LO, R_ADDR16_HI, R_ADDR16_HA = 1, 4, 5, 6
R_REL24, R_REL14, R_REL32, R_EMB_SDA21 = 10, 11, 26, 109
FIELD_MASK = {
    R_ADDR32: 0xFFFFFFFF,
    R_ADDR16_LO: 0x0000FFFF,
    R_ADDR16_HI: 0x0000FFFF,
    R_ADDR16_HA: 0x0000FFFF,
    R_REL24: 0x03FFFFFC,
    R_REL14: 0x0000FFFC,
    R_REL32: 0xFFFFFFFF,
    R_EMB_SDA21: 0x001FFFFF,
}
LOAD_WIDTH = {32: 4, 34: 1, 40: 2, 42: 2, 48: 4, 50: 8}  # lwz lbz lhz lha lfs lfd
# Names g++ 2.95 makes for vtables, destructors, constructors and methods: _vt.6CActor _._6CActor __6CActor Update__6CActorf
MANGLED = re.compile(r"_vt[.$]|_[.$]_|\w*?__C?(?:\d|[Qt]\d)")
AUTO_NAME = re.compile(r"(?:fn|lbl|jumptable)_([0-9A-Fa-f]{8})(?![0-9A-Za-z])")


class Symbol(NamedTuple):
    name: str
    value: int
    size: int
    type: int
    bind: int
    section: int


class Reloc(NamedTuple):
    type: int
    symbol: Symbol
    addend: int


class Function(NamedTuple):
    symbol: Symbol
    words: List[int]
    masks: List[int]
    relocs: Dict[int, Reloc]  # by offset; only those whose final value is not known yet


class Use(NamedTuple):
    """The retail code at `where` shows that `symbol` is at `base`; it refers to base+addend."""
    symbol: Symbol
    base: int
    addend: int
    where: str


class RetailSymbol(NamedTuple):
    name: str
    address: int
    type: str
    size: int


def signed(value: int, bits: int) -> int:
    value &= (1 << bits) - 1
    return value - (1 << bits) if value >> (bits - 1) else value


def show(data: bytes) -> str:
    text = data.rstrip(b"\0")
    shown = repr(text.decode()) if len(text) > 1 and is_text(text) else ""
    number = {4: ">f", 8: ">d"}.get(len(data))
    if number:
        return f"{data.hex()} ({struct.unpack(number, data)[0]:g}) {shown}".rstrip()
    return shown or data[:32].hex()


def is_text(data: bytes) -> bool:
    return all(c in b"\t\n\r" or 0x20 <= c < 0x7F for c in data)


class Object:
    """A relocatable object, assembled with -L so that each constant keeps its .LC label."""

    def __init__(self, path: Path) -> None:
        self.data = data = path.read_bytes()
        shoff = struct.unpack_from(">I", data, 0x20)[0]
        shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
        self.sections = [struct.unpack_from(">10I", data, shoff + i * shentsize) for i in range(shnum)]
        self.symbols: List[Symbol] = []
        self.relocs: Dict[Tuple[int, int], Reloc] = {}
        for section in self.sections:
            if section[1] == SHT_SYMTAB:
                for offset in range(section[4], section[4] + section[5], 16):
                    name, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", data, offset)
                    start = self.sections[section[6]][4] + name
                    text = data[start : data.index(b"\0", start)].decode()
                    self.symbols.append(Symbol(text, value, size, info & 0xF, info >> 4, shndx))
        for section in self.sections:
            if section[1] == SHT_RELA:
                for offset in range(section[4], section[4] + section[5], 12):
                    where, info, addend = struct.unpack_from(">IIi", data, offset)
                    self.relocs[(section[7], where & ~3)] = Reloc(info & 0xFF, self.symbols[info >> 8], addend)

    def defined(self, symbol: Symbol) -> bool:
        return 0 < symbol.section < len(self.sections)

    def is_code(self, symbol: Symbol) -> bool:
        return self.defined(symbol) and bool(self.sections[symbol.section][2] & SHF_EXECINSTR)

    def functions(self) -> List[Symbol]:
        return [s for s in self.symbols if s.type == STT_FUNC and self.defined(s)]

    def size(self, symbol: Symbol) -> int:
        """The recorded size, or the distance to the next symbol for labels, which have none."""
        others = self.functions() if symbol.type == STT_FUNC else self.symbols
        limits = [s.value for s in others if s.section == symbol.section and s.value > symbol.value]
        return symbol.size or min(limits, default=self.sections[symbol.section][5]) - symbol.value

    def read(self, symbol: Symbol) -> bytes:
        start = self.sections[symbol.section][4] + symbol.value
        return self.data[start : start + self.size(symbol)]

    def owner(self, symbol: Symbol, addend: int) -> Tuple[Symbol, int]:
        """Turn section+offset, or a label inside a function, into the item that holds it."""
        code = self.is_code(symbol)
        if not self.defined(symbol) or not (symbol.type == STT_SECTION or (code and symbol.type != STT_FUNC)):
            return symbol, addend
        target = symbol.value + addend
        items = self.functions() if code else [s for s in self.symbols if s.type != STT_SECTION]
        before = [s for s in items if s.section == symbol.section and s.value <= target]
        best = max(before, key=lambda s: (s.value, not s.name.startswith(".L")), default=symbol)
        return (best, target - best.value) if target < best.value + self.size(best) else (symbol, addend)

    def function(self, symbol: Symbol) -> Function:
        words, masks, unknown = [], [], {}
        code = self.read(symbol)
        for offset in range(0, len(code), 4):
            word, mask = struct.unpack_from(">I", code, offset)[0], 0xFFFFFFFF
            reloc = self.relocs.get((symbol.section, symbol.value + offset))
            if reloc is not None:
                if reloc.type not in FIELD_MASK:
                    sys.exit(f"strict: unsupported relocation type {reloc.type} in {symbol.name}+{offset:#x}")
                field = FIELD_MASK[reloc.type]
                target = reloc.symbol.value + reloc.addend - symbol.value
                if reloc.type in (R_REL24, R_REL14) and reloc.symbol.section == symbol.section and 0 <= target < len(code):
                    word = (word & ~field) | ((target - offset) & field)
                else:
                    word, mask = word & ~field, mask & ~field
                    unknown[offset] = reloc
            words.append(word)
            masks.append(mask)
        return Function(symbol, words, masks, unknown)


class Retail:
    def __init__(self) -> None:
        self.dol = DOL.read_bytes()
        self.by_name: Dict[str, List[RetailSymbol]] = {}
        self.by_address: Dict[int, List[RetailSymbol]] = {}
        pattern = re.compile(r"^(\S+) = [^:]+:0x([0-9A-F]+); // type:(\w+)(?:.*?size:0x([0-9A-F]+))?", re.I)
        for line in SYMBOLS.read_text().splitlines():
            found = pattern.match(line)
            if found:
                symbol = RetailSymbol(found[1], int(found[2], 16), found[3], int(found[4] or "0", 16))
                self.by_name.setdefault(symbol.name, []).append(symbol)
                self.by_address.setdefault(symbol.address, []).append(symbol)
        # Second names that the linker script gives to a symbol: __builtin_new = fn_801BB8D8;
        for alias, name in re.findall(r"(?m)^\s*(\w+) = (\w+);", LINKER_SCRIPT.read_text()):
            if name in self.by_name:
                self.by_name.setdefault(alias, []).extend(self.by_name[name])
        if CXX_NAMES.exists():
            for line in CXX_NAMES.read_text().splitlines():
                mangled, name = line.split("\t")
                self.by_name.setdefault(mangled, []).extend(self.by_name.get(name, []))
        self.named = [s for symbols in self.by_name.values() for s in symbols if not AUTO_NAME.match(s.name)]

    def read(self, address: int, size: int) -> Optional[bytes]:
        for i in range(18):
            offset, start, length = (struct.unpack_from(">I", self.dol, base + i * 4)[0] for base in (0, 0x48, 0x90))
            if start <= address and address + size <= start + length:
                return self.dol[offset + address - start : offset + address - start + size]
        return None

    def function(self, address: int) -> Optional[RetailSymbol]:
        return next((s for s in self.by_address.get(address, []) if s.type == "function"), None)

    def homes(self, name: str) -> Set[int]:
        """Addresses this exact name stands for, from symbols.txt or from the name itself."""
        auto = AUTO_NAME.match(name)
        return {int(auto[1], 16)} if auto else {s.address for s in self.by_name.get(name, [])}


def bare(name: str) -> str:
    """GCC numbers function-local statics (count.51); the number depends on the whole file."""
    return re.sub(r"\.\d+$", "", name)


class References:
    """Collects what one instruction-identical function refers to, and what is wrong with it."""

    def __init__(self, obj: Object, retail: Retail, function: Function, address: int) -> None:
        self.obj, self.retail = obj, retail
        self.uses = [Use(function.symbol, address, 0, "start")]
        self.errors: List[str] = []
        self.seen: Set[Tuple[Symbol, int, int]] = set()

        size = len(function.words) * 4
        code = struct.unpack(f">{size // 4}I", retail.read(address, size) or b"")
        # The registers are already known to agree, so equal relocations form lis/addi pairs.
        high: Dict[Tuple[Symbol, int], Tuple[int, int]] = {}
        unpaired: Dict[Tuple[Symbol, int], int] = {}
        for offset, reloc in function.relocs.items():
            if reloc.type in (R_ADDR16_HA, R_ADDR16_HI):
                half = (reloc.type, code[offset // 4] & 0xFFFF)
                unpaired[reloc[1:]] = offset
                if high.setdefault(reloc[1:], half) != half:
                    self.errors.append(f"+{offset:#x}: retail uses different addresses where the source uses {reloc.symbol.name} twice")
        for offset, reloc in function.relocs.items():
            word, here, where = code[offset // 4], address + offset, f"+{offset:#x}"
            if reloc.type in (R_ADDR16_HA, R_ADDR16_HI):
                continue
            if reloc.type == R_REL24:
                target = signed(word & 0x03FFFFFC, 26) + (0 if word & 2 else here)
            elif reloc.type == R_REL14:
                target = signed(word & 0xFFFC, 16) + (0 if word & 2 else here)
            elif reloc.type == R_ADDR32:
                target = word
            elif reloc.type == R_REL32:
                target = (word + here) & 0xFFFFFFFF
            elif reloc.type == R_EMB_SDA21:
                target = SDA_BASE + signed(word, 16)
                if word >> 16 & 31 != 13:
                    self.errors.append(f"{where}: retail does not address {reloc.symbol.name} through r13")
                    continue
            elif reloc[1:] in high:
                unpaired.pop(reloc[1:], None)
                kind, top = high[reloc[1:]]
                target = (top << 16) + (signed(word, 16) if kind == R_ADDR16_HA else word & 0xFFFF)
            else:
                self.errors.append(f"{where}: cannot check {reloc.symbol.name}: no matching lis")
                continue
            self.refer(reloc, target, where, LOAD_WIDTH.get(word >> 26, 0) if reloc.type in (R_ADDR16_LO, R_EMB_SDA21) else 0)
        for (symbol, _), offset in unpaired.items():
            self.errors.append(f"+{offset:#x}: cannot check {symbol.name}: lis without a matching low half")

    def refer(self, reloc: Reloc, target: int, where: str, width: int) -> None:
        symbol, addend = self.obj.owner(reloc.symbol, reloc.addend)
        base = target - addend
        anonymous = symbol.type == STT_SECTION or symbol.name.startswith(".L")
        if not anonymous:
            self.uses.append(Use(symbol, base, addend, where))
        used = addend + width if anonymous and width else 0
        if (symbol, base, used) in self.seen:
            return
        self.seen.add((symbol, base, used))
        zeroed = symbol.section == SHN_COMMON or (self.obj.defined(symbol) and self.obj.sections[symbol.section][1] == SHT_NOBITS)
        holds_data = self.obj.defined(symbol) and not self.obj.is_code(symbol)
        if symbol.type == STT_SECTION or (anonymous and not holds_data):
            self.errors.append(f"{where}: cannot check {reloc.symbol.name}+{reloc.addend:#x}: it belongs to no symbol")
        elif zeroed:
            if self.retail.read(base, 1) is not None:
                self.errors.append(f"{where}: {symbol.name} has no initializer here, but retail {base:#x} is in an initialized section")
        elif holds_data:
            self.compare_data(symbol, base, where, used)

    def compare_data(self, symbol: Symbol, base: int, where: str, used: int) -> None:
        ours = bytearray(self.obj.read(symbol))
        retail = self.retail.read(base, len(ours))
        if retail is None:
            self.errors.append(f"{where}: {symbol.name} has initial data here, but retail {base:#x} does not")
            return
        for (section, position), reloc in self.obj.relocs.items():
            offset = position - symbol.value
            if section == symbol.section and 0 <= offset < len(ours):
                if reloc.type != R_ADDR32:
                    self.errors.append(f"{where}: cannot check {symbol.name}+{offset:#x}: unsupported relocation type {reloc.type}")
                    continue
                ours[offset : offset + 4] = retail[offset : offset + 4]
                self.refer(reloc, struct.unpack_from(">I", retail, offset)[0], f"{where} -> {symbol.name}+{offset:#x}", 0)
        if ours == retail:
            return
        # A label has no size, so its last word may be padding before an 8-aligned neighbour.
        # Ignore that word only if the constant provably ends before it.
        end = len(ours) - 4
        text = ours[: ours.find(b"\0")] if 0 in ours else b""
        ends_before = 0 < used <= end or (used == 0 and 0 < len(text) < end and is_text(text))
        if symbol.name.startswith(".L") and ends_before and (symbol.value + end) % 8 == 4 and not any(ours[end:]) and ours[:end] == retail[:end]:
            return
        what = "constant" if symbol.name.startswith(".L") else symbol.name
        first = next(i for i in range(len(ours)) if ours[i] != retail[i]) & ~3 if len(ours) > 32 else 0
        self.errors.append(f"{where}: {what} at {base + first:#x} differs: retail {show(retail[first:])}, compiled {show(bytes(ours[first:]))}")


def check_name(retail: Retail, use: Use) -> Tuple[Optional[str], Optional[str]]:
    """Return (error, assumption) for one name; both None if symbols.txt confirms it."""
    name, base, target = use.symbol.name, use.base, use.base + use.addend
    local = use.symbol.bind == STB_LOCAL
    homes = retail.homes(name)
    if base in homes or (local and any(bare(s.name) == bare(name) for s in retail.by_address.get(base, []))):
        return None, None
    offset = f"+{use.addend:#x}" if use.addend else ""
    if homes and (not local or AUTO_NAME.match(name)):
        places = ", ".join(f"{home:#x}" for home in sorted(homes))
        return f"{use.where}: the source uses {name}{offset} with {name} at {places}, but retail uses {target:#x}", None
    owner = next((s for s in retail.named if s.address <= target < s.address + max(s.size, 1)), None)
    if owner is not None and not (MANGLED.match(name) and base == owner.address):
        return f"{use.where}: the source uses {name}{offset}, but retail uses {owner.name}+{target - owner.address:#x} ({target:#x})", None
    return None, f"assumed {name}={base:#010x}"


def disassemble(words: List[int], directory: Path) -> List[str]:
    blob = directory / "code.bin"
    blob.write_bytes(b"".join(struct.pack(">I", w) for w in words))
    listing = subprocess.run(
        [OBJDUMP, "-D", "-z", "-b", "binary", "-m", "powerpc:750", "-M", "gekko", "-EB", blob],
        check=True, capture_output=True, text=True,
    ).stdout
    # Branch operands print as absolute offsets; keep them, both sides start at 0.
    return [" ".join(m[1].split()) for m in re.finditer(r"^\s*[0-9a-f]+:\t(?:[0-9a-f]{2} ){4}\t(.*)$", listing, re.M)]


def count_equal(pairs: List[Tuple[int, int, int]]) -> int:
    return sum((word & mask) == (retail & mask) for word, mask, retail in pairs)


class Result:
    """The comparison of one function: its instructions first, then its references."""

    def __init__(self, obj: Object, retail: Retail, symbol: Symbol, address: int) -> None:
        self.name, self.address = symbol.name, address
        self.function = obj.function(symbol)
        self.errors: List[str] = []
        self.assumed: List[str] = []
        self.uses: List[Use] = []
        words, masks = self.function.words, self.function.masks
        if not words:
            sys.exit(f"strict: {symbol.name} is empty in the compiled object")
        known = retail.function(address)
        size = known.size if known and known.size else len(words) * 4
        code = retail.read(address, size)
        if code is None or address % 4:
            sys.exit(f"strict: {address:#x}..{address + size:#x} is not code inside one DOL section")
        self.retail = list(struct.unpack(f">{size // 4}I", code))
        self.pairs = list(zip(words, masks, self.retail))
        self.same = count_equal(self.pairs)
        self.identical = self.same == len(self.retail) == len(words)
        if self.identical:
            found = References(obj, retail, self.function, address)
            self.errors, self.uses = found.errors, found.uses
        elif self.same == len(self.pairs):
            hint = "retail goes on where the compiled code ends"
            if len(words) > len(self.retail):
                code = retail.read(address, len(words) * 4) or b""
                more = count_equal(list(zip(words, masks, (w for (w,) in struct.iter_unpack(">I", code)))))
                hint = "the rest is in retail too" if more == len(words) else "the rest is not in retail"
            self.errors.append(f"equal up to the end of the shorter one; {hint}. If the source is right, symbols.txt has the wrong size")
        if known is None or not known.size:
            self.errors.append(f"symbols.txt has no function with a size at {address:#x}, so its length is unknown; fix symbols.txt first")

    def print(self, quiet: bool, directory: Path) -> None:
        matched = self.identical and not self.errors
        extra = (f", {len(self.errors)} errors" if self.identical and self.errors else "") + (f", {len(self.assumed)} assumed names" if self.assumed else "")
        print(f"{'MATCH' if matched else 'DIFF '} {self.name} @ {self.address:#x}: {self.same}/{len(self.retail)} retail instructions, {len(self.function.words)} compiled{extra}")
        if quiet:
            return
        for line in [f"error: {e}" for e in self.errors] + self.assumed:
            print("   ", line)
        if not self.identical:
            # Show masked fields with the retail value so only real differences stand out.
            shown = [w | (r & ~m & 0xFFFFFFFF) for w, m, r in self.pairs] + self.function.words[len(self.pairs):]
            left, right = disassemble(self.retail, directory), disassemble(shown, directory)
            for line in difflib.unified_diff(left, right, "retail", "compiled", lineterm="", n=3):
                print("   ", line)


def check_names(retail: Retail, results: List[Result]) -> None:
    """Check every name against symbols.txt and against all other uses in this run."""
    bases: Dict[Symbol, Set[int]] = {}
    names: Dict[int, Set[str]] = {}
    for result in results:
        for use in result.uses:
            bases.setdefault(use.symbol, set()).add(use.base)
            # A confirmed name may stand beside one compiler-made name of the same thing.
            if not (use.base in retail.homes(use.symbol.name) and use.symbol.bind != STB_LOCAL):
                names.setdefault(use.base, set()).add(use.symbol.name)
    for result in results:
        for use in result.uses:
            error, assumption = check_name(retail, use)
            messages = [error] if error else []
            if len(bases[use.symbol]) > 1:
                messages.append(f"{use.symbol.name} would be at several addresses: {', '.join(f'{b:#x}' for b in sorted(bases[use.symbol]))}")
            if len(names.get(use.base, ())) > 1:
                messages.append(f"{use.base:#x} has several names: {', '.join(sorted(names[use.base]))}")
            result.errors += [m for m in messages if m not in result.errors]
            if assumption and use.where != "start" and assumption not in result.assumed:
                result.assumed.append(assumption)


class Slot:
    """Limits how many copies work at once on a shared machine: one per file in build/slots.

    Without that directory there is no limit. A process that holds a slot can nest freely.
    """

    held = 0

    def __enter__(self) -> None:
        Slot.held += 1
        files = sorted((ROOT / "build" / "slots").glob("[0-9]*"))
        if Slot.held > 1 or not files:
            return
        began, told = time.monotonic(), False
        while True:
            for path in random.sample(files, len(files)):
                handle = path.open()
                try:
                    fcntl.flock(handle, fcntl.LOCK_EX | fcntl.LOCK_NB)
                    self.handle = handle
                    return
                except OSError:
                    handle.close()
            if not told and time.monotonic() - began > 3:
                told = True
                print("strict: waiting for a slot (build/slots); score many variants with bulk.py instead", file=sys.stderr)
            time.sleep(0.05)

    def __exit__(self, *_: object) -> None:
        Slot.held -= 1
        handle, self.handle = self.handle, None
        if handle is not None:
            handle.close()

    handle: Optional[IO[str]] = None


def compile_source(source: Path, version: str, flags: str, output: Path) -> int:
    with Slot():
        return run_compiler(source, version, flags, output)


def run_compiler(source: Path, version: str, flags: str, output: Path) -> int:
    source = source.resolve()
    if ROOT in source.parents:
        source = source.relative_to(ROOT)  # as ninja names it, for __FILE__
    return subprocess.run(
        [sys.executable, ROOT / "tools" / "prodg_cc.py",
         "--dir", ROOT / "build" / "compilers" / "ProDG" / version,
         "--wrapper", ROOT / "build" / "tools" / "wibo", "-o", output, "--",
         *shlex.split(flags), "-Wa,-L", "-Iinclude", f"-Ibuild/{VERSION}/include", source],
        cwd=ROOT,
    ).returncode


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source", type=Path)
    parser.add_argument("pairs", nargs="*", metavar="SYMBOL=ADDRESS")
    parser.add_argument("--version", default=DEFAULT_COMPILER)
    parser.add_argument("--flags", default=DEFAULT_FLAGS)
    parser.add_argument("--quiet", action="store_true", help="print only the summary lines")
    args = parser.parse_args()

    retail = Retail()
    with tempfile.TemporaryDirectory(prefix="tak2-match-") as tmp:
        directory = Path(tmp)
        status = compile_source(args.source, args.version, args.flags, directory / "unit.o")
        if status != 0:
            return status
        obj = Object(directory / "unit.o")
        functions: Dict[str, List[Symbol]] = {}
        for symbol in obj.functions():
            functions.setdefault(symbol.name, []).append(symbol)

        targets: List[Tuple[str, int]] = []
        for pair in args.pairs:
            name, _, address = pair.partition("=")
            if name not in functions:
                sys.exit(f"strict: {name} is not defined by {args.source}; it defines: {', '.join(functions)}")
            targets.append((name, int(address, 16)))
        if not args.pairs:
            for name in functions:
                homes = retail.homes(name)
                if len(homes) == 1:
                    targets.append((name, min(homes)))
                else:
                    print(f"SKIP  {name}: {'several addresses' if homes else 'not'} in symbols.txt; pass {name}=ADDRESS")
            if not targets:
                sys.exit("strict: nothing to compare; pass SYMBOL=ADDRESS")
        for name, _ in targets:
            if len(functions[name]) > 1:
                sys.exit(f"strict: {args.source} defines {name} {len(functions[name])} times, so the name does not say which one to compare")

        results = [Result(obj, retail, functions[name][0], address) for name, address in targets]
        check_names(retail, results)
        for result in results:
            result.print(args.quiet, directory)
    return 0 if all(r.identical and not r.errors for r in results) else 1


if __name__ == "__main__":
    with Slot():
        status = main()
    sys.exit(status)
