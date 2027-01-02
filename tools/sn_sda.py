#!/usr/bin/env python3

###
# Emulate SN ngcld's small data addressing for mwld.
#
# SN's linker resolves R_PPC_EMB_SDA21 against whichever SDA base (r13 or r2) has the
# target address in range. In this game .sdata2 sits inside r13's window, so every
# access to it is r13-relative. mwld instead picks the base from the section name and
# always uses r2 for .sdata2/.sbss2.
#
# This rewrites each R_PPC_EMB_SDA21 relocation whose target is an .sdata2/.sbss2 symbol
# inside the r13 window so that it targets an .sbss anchor symbol plus an addend. mwld
# then resolves it against r13 and emits the same offset SN's linker did. Addresses come
# from symbols.txt, which is exact for a matching build.
#
# With --retail it also lends retail's data to a one-function unit. SN's compiler pools
# strings and constants per source file, and retail's files hold many functions, so a
# single function cannot own its literals: others use the same copies. The same goes for
# its static variables. Each object the unit defines is located through the retail code
# that uses it, compared byte for byte, and then dropped in favour of the retail copy.
#
# With both --retail and --names, game objects may contain real classes: the table config/G2FE78/cxx_names.tsv
# says which symbol a compiler-made name (Update__6CActorf, _vt.6CActor) stands for. A vtable that the object
# emits is compared with retail's, slot by slot, and then dropped in favour of it.
#
# With --unit and --names, the object is a whole source file of the game (src/game/units) and owns all its sections. It is
# compiled with -fno-weak, which puts the vtables and the inline functions where the original has them, but makes them
# private copies. SN's linker kept only the first copy of a function and dropped functions that nothing refers to; own_data does that.
#
# With --names, library objects may use the real names of functions (strcmp) that symbols.txt
# still lists by address (fn_80190D44). The table is config/G2FE78/library_names.tsv.
# Such objects may own .sdata2: --splits gives its address. SN's linker dropped unused functions
# but kept all data, so the data of CodeWarrior objects is flagged for mwld not to drop it.
#
# Usage:
#   python3 tools/sn_sda.py --symbols config/G2FE78/symbols.txt --sda-base 0x8040CCE0
#       [--retail orig/G2FE78/sys/main.dol] in.o out.o
###

import argparse
import bisect
import marshal
import os
import re
import shutil
import struct
import sys
from typing import Dict, Iterable, List, Set, Tuple

R_PPC_ADDR32, R_PPC_ADDR16_LO, R_PPC_ADDR16_HA = 1, 4, 6
R_PPC_EMB_SDA21 = 109
SHT_SYMTAB = 2
SHT_RELA = 4
SHT_NOBITS = 8
STB_GLOBAL = 1
STB_WEAK = 2
STT_NOTYPE = 0

SYMBOL_LINE = re.compile(r"^(\S+) = (\.[A-Za-z0-9.]+):0x([0-9A-Fa-f]+);")
LOCAL_SUFFIX = re.compile(r"^(.+)_([0-9A-F]{8})$")


def load_symbols(path: str) -> Dict[str, Tuple[str, int]]:
    # Thousands of objects need the same table, and parsing it takes longer than the rest.
    stamp = os.stat(path)
    cache = os.path.join("build", f"symbols-{stamp.st_mtime_ns}-{stamp.st_size}.cache")
    try:
        with open(cache, "rb") as f:
            return marshal.load(f)
    except (OSError, ValueError, EOFError):
        pass
    symbols: Dict[str, Tuple[str, int]] = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = SYMBOL_LINE.match(line)
            if m:
                symbols[m.group(1)] = (m.group(2), int(m.group(3), 16))
    if os.path.isdir("build"):
        with open(f"{cache}.{os.getpid()}", "wb") as f:
            marshal.dump(symbols, f)
        os.replace(f"{cache}.{os.getpid()}", cache)
    return symbols


def pick_anchor(symbols: Dict[str, Tuple[str, int]]) -> Tuple[str, int]:
    # Last .sbss symbol: closest to .sdata2, and mwld accepts it as small data
    candidates = [(addr, name) for name, (sec, addr) in symbols.items() if sec == ".sbss"]
    if not candidates:
        sys.exit("sn_sda: no .sbss symbol in symbols.txt to use as anchor")
    addr, name = max(candidates)
    return name, addr


class Elf:
    def __init__(self, data: bytes) -> None:
        if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
            raise ValueError("not a 32-bit big-endian ELF")
        self.ehdr = bytearray(data[:52])
        (self.shoff,) = struct.unpack_from(">I", data, 0x20)
        self.shentsize, self.shnum, self.shstrndx = struct.unpack_from(">HHH", data, 0x2E)
        self.sections: List[List[int]] = []
        self.contents: List[bytes] = []
        for i in range(self.shnum):
            hdr = list(struct.unpack_from(">10I", data, self.shoff + i * self.shentsize))
            self.sections.append(hdr)
            _, sh_type, _, _, off, size = hdr[:6]
            self.contents.append(b"" if sh_type == SHT_NOBITS else data[off : off + size])

    def name(self, index: int) -> str:
        strtab = self.contents[self.shstrndx]
        start = self.sections[index][0]
        return strtab[start : strtab.index(b"\0", start)].decode()

    def write(self) -> bytes:
        out = bytearray(self.ehdr)
        for i, hdr in enumerate(self.sections):
            if i == 0:
                continue
            align = max(hdr[8], 1)
            out += b"\0" * (-len(out) % align)
            hdr[4] = len(out)
            if hdr[1] != SHT_NOBITS:
                hdr[5] = len(self.contents[i])
                out += self.contents[i]
        out += b"\0" * (-len(out) % 4)
        struct.pack_into(">I", out, 0x20, len(out))
        for hdr in self.sections:
            out += struct.pack(">10I", *hdr)
        return bytes(out)


def fix_object(
    data: bytes,
    symbols: Dict[str, Tuple[str, int]],
    sda_base: int,
    anchor: Tuple[str, int],
    obj_name: str,
    owned: Dict[str, int],
) -> Tuple[bytes, int]:
    elf = Elf(data)
    symtab_index = next(
        (i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB), None
    )
    if symtab_index is None:
        return data, 0
    strtab_index = elf.sections[symtab_index][6]
    symtab = bytearray(elf.contents[symtab_index])
    strtab = bytearray(elf.contents[strtab_index])

    def sym_name(index: int) -> str:
        (st_name,) = struct.unpack_from(">I", symtab, index * 16)
        return strtab[st_name : strtab.index(b"\0", st_name)].decode()

    anchor_name, anchor_addr = anchor
    anchor_index = None
    count = 0
    for rela_index, hdr in enumerate(elf.sections):
        if hdr[1] != SHT_RELA or hdr[6] != symtab_index:
            continue
        rela = bytearray(elf.contents[rela_index])
        for off in range(0, len(rela), 12):
            r_offset, r_info, r_addend = struct.unpack_from(">IIi", rela, off)
            if r_info & 0xFF != R_PPC_EMB_SDA21:
                continue
            name = sym_name(r_info >> 8)
            (_, value, _, _, shndx) = struct.unpack_from(">IIIBxH", symtab, (r_info >> 8) * 16)
            home = elf.name(shndx) if 0 < shndx < len(elf.sections) else ""
            # A file's own literals have names like @157, which other files use as well
            target = (home, owned[home] + value) if home in owned else symbols.get(name)
            if target is None:
                # dtk exports local symbols as <name>_<ADDRESS>, e.g. "@290_80407348"
                m = LOCAL_SUFFIX.match(name)
                if m and symbols.get(m.group(1), (None, None))[1] == int(m.group(2), 16):
                    target = symbols[m.group(1)]
            if target is None:
                # A local .sdata2 symbol we cannot place would silently go r2-relative
                if home in (".sdata2", ".sbss2"):
                    sys.exit(
                        f"sn_sda: {obj_name}: small data symbol '{name}' is not in "
                        "symbols.txt, so its address (and SDA base) is unknown"
                    )
                continue
            section, addr = target
            if section not in (".sdata2", ".sbss2"):
                continue
            if not -0x8000 <= addr + r_addend - sda_base < 0x8000:
                continue  # Out of r13 range: SN would use r2 as well
            if anchor_index is None:
                anchor_index = next(
                    (i for i in range(len(symtab) // 16) if sym_name(i) == anchor_name),
                    None,
                )
                if anchor_index is None:
                    anchor_index = len(symtab) // 16
                    st_name = len(strtab)
                    strtab += anchor_name.encode() + b"\0"
                    symtab += struct.pack(
                        ">IIIBBH", st_name, 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0
                    )
            struct.pack_into(
                ">IIi",
                rela,
                off,
                r_offset,
                (anchor_index << 8) | R_PPC_EMB_SDA21,
                r_addend + addr - anchor_addr,
            )
            count += 1
        elf.contents[rela_index] = bytes(rela)

    if count == 0:
        return data, 0
    elf.contents[symtab_index] = bytes(symtab)
    elf.contents[strtab_index] = bytes(strtab)
    return elf.write(), count


def split_ranges(path: str, unit: str) -> Dict[str, Tuple[int, int]]:
    """Range of each section that splits.txt gives to a source file (named without suffix)."""
    ranges: Dict[str, Tuple[int, int]] = {}
    current = None
    with open(path, encoding="utf-8") as f:
        for line in f:
            if line[0] not in "\t \n":
                current = os.path.splitext(line.rstrip("\n:"))[0]
            elif current == unit and "start:" in line:
                start, end = (int(line.split(f"{key}:")[1].split()[0], 16) for key in ("start", "end"))
                ranges[line.split()[0]] = (start, end)
    return ranges


def split_starts(path: str, unit: str) -> Dict[str, int]:
    return {section: start for section, (start, _) in split_ranges(path, unit).items()}


COMMENT_HEADER = 0x2C  # CodeWarrior's .comment: a header, then 8 bytes for each symbol
FORCE_ACTIVE = 0x08  # what #pragma force_active sets
DATA_SECTIONS = (".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2")


def keep_data(data: bytes) -> bytes:
    """Make mwld treat a CodeWarrior object's data like SN's linker: whole, and never shared."""
    elf = Elf(data)
    names = [elf.name(i) if i else "" for i in range(elf.shnum)]
    if ".comment" not in names:
        return data
    index = names.index(".comment")
    symtab_index = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    comment, symtab = bytearray(elf.contents[index]), bytearray(elf.contents[symtab_index])
    if comment[:11] != b"CodeWarrior" or len(comment) != COMMENT_HEADER + len(symtab) // 2:
        return data
    kept = {i for i, name in enumerate(names) if name in DATA_SECTIONS}

    # Data that points to code, such as a jump table, would keep functions retail does not have.
    pointers = set()
    for i, hdr in enumerate(elf.sections):
        if hdr[1] == SHT_RELA and hdr[7] in kept:
            for offset, info, _ in struct.iter_unpack(">IIi", elf.contents[i]):
                if struct.unpack_from(">H", symtab, (info >> 8) * 16 + 14)[0] not in kept:
                    pointers.add((hdr[7], offset))

    for off in range(0, len(symtab), 16):
        value, size, info, shndx = struct.unpack_from(">4xIIBxH", symtab, off)
        if not size or shndx not in kept:
            continue
        if not any(section == shndx and value <= at < value + size for section, at in pointers):
            comment[COMMENT_HEADER + off // 2 + 5] |= FORCE_ACTIVE
        if info >> 4 == STB_WEAK:  # the constants of inline functions (sqrtf): each file has its own
            symtab[off + 12] = info & 15
    elf.contents[index], elf.contents[symtab_index] = bytes(comment), bytes(symtab)
    return elf.write()


def load_names(path: str) -> Dict[str, str]:
    with open(path, encoding="utf-8") as f:
        return dict(line.rstrip("\n").split("\t") for line in f if line.strip())


def translate_names(data: bytes, path: str, unit: str) -> bytes:
    """Local names such as OnReset are qualified by their unit in the name table."""
    names = load_names(path)
    elf = Elf(data)
    index = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    strings = elf.sections[index][6]
    symtab, strtab = bytearray(elf.contents[index]), bytearray(elf.contents[strings])
    for off in range(0, len(symtab), 16):
        (st_name,) = struct.unpack_from(">I", symtab, off)
        name = strtab[st_name : strtab.index(b"\0", st_name)].decode()
        if symtab[off + 12] >> 4 == 0:
            name = f"{unit}:{name}"
        if name in names:
            struct.pack_into(">I", symtab, off, len(strtab))
            strtab += names[name].encode() + b"\0"
    elf.contents[index], elf.contents[strings] = bytes(symtab), bytes(strtab)
    return elf.write()


VTABLE = ".gnu.linkonce.d._vt."


def adopt_vtables(data: bytes, symbols: Dict[str, Tuple[str, int]], retail: "Dol", obj_name: str) -> bytes:
    """Check the vtables this object emits against retail and use retail's instead. Copies of inline functions are dropped."""
    elf = Elf(data)
    names = [elf.name(i) if i else "" for i in range(elf.shnum)]
    tables = {i for i, n in enumerate(names) if n.startswith(VTABLE)}
    copies = {i for i, n in enumerate(names) if n.startswith(".gnu.linkonce.") and i not in tables}
    if not tables and not copies:
        return data
    symtab_index = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    symtab, strtab = bytearray(elf.contents[symtab_index]), elf.contents[elf.sections[symtab_index][6]]

    def name_of(off: int) -> str:
        start = struct.unpack_from(">I", symtab, off)[0]
        return strtab[start : strtab.index(b"\0", start)].decode()

    where: Dict[int, int] = {}
    for off in range(0, len(symtab), 16):
        value, _, info, shndx = struct.unpack_from(">4xIIBxH", symtab, off)
        if shndx in copies and info >> 4 != 0:
            if name_of(off) not in symbols:
                sys.exit(f"sn_sda: {obj_name}: emits the inline function {name_of(off)}, which is not in symbols.txt or cxx_names.tsv")
            struct.pack_into(">IIBBH", symtab, off + 4, 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0)
        if shndx in tables and info >> 4 != 0:
            name = name_of(off)
            if name not in symbols:
                sys.exit(f"sn_sda: {obj_name}: {name} is not in symbols.txt; add it to cxx_names.tsv")
            where[shndx] = symbols[name][1] - value
            struct.pack_into(">IIIBBH", symtab, off, struct.unpack_from(">I", symtab, off)[0], 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0)
    for index, hdr in enumerate(elf.sections):
        if index in copies or hdr[1] == SHT_RELA and hdr[7] in copies:
            elf.contents[index] = b""
            hdr[5], hdr[8] = 0, 1
        if hdr[1] != SHT_RELA or hdr[7] not in tables:
            continue
        ours = bytearray(elf.contents[hdr[7]])
        for offset, info, addend in struct.iter_unpack(">IIi", elf.contents[index]):
            name = name_of((info >> 8) * 16)
            if name not in symbols:
                sys.exit(f"sn_sda: {obj_name}: {names[hdr[7]]}+{offset:#x} points to {name}, which is not in symbols.txt or cxx_names.tsv")
            struct.pack_into(">I", ours, offset, symbols[name][1] + addend)
        elf.contents[hdr[7]] = bytes(ours)
        elf.contents[index] = b""
    for table in tables:
        theirs = retail.read(where[table], len(elf.contents[table]))
        if theirs != elf.contents[table]:
            at = next(i for i in range(len(theirs)) if theirs[i] != elf.contents[table][i]) & ~3
            sys.exit(f"sn_sda: {obj_name}: {names[table]}+{at:#x} is {elf.contents[table][at:at + 4].hex()}, retail has {theirs[at:at + 4].hex()} (slot {(at - 8) // 8})")
        elf.contents[table] = b""
        elf.sections[table][5], elf.sections[table][8] = 0, 1
    elf.contents[symtab_index] = bytes(symtab)
    return elf.write()


def constants_of_copies(data: bytes) -> Set[Tuple[int, int]]:
    """Section and offset of what the copies of inline functions use. adopt_vtables drops the copies, but not their constants."""
    elf = Elf(data)
    copies = {i for i in range(1, elf.shnum) if elf.name(i).startswith(".gnu.linkonce.") and not elf.name(i).startswith(VTABLE)}
    symtab = elf.contents[next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)]
    found = set()
    for index, hdr in enumerate(elf.sections):
        if hdr[1] == SHT_RELA and hdr[7] in copies:
            for _, info, addend in struct.iter_unpack(">IIi", elf.contents[index]):
                value, shndx = struct.unpack_from(">4xI4x2xH", symtab, (info >> 8) * 16)
                found.add((shndx, value + addend))
    return found


STT_OBJECT, STT_FUNC, STT_SECTION = 1, 2, 3
SHN_COMMON = 0xFFF2
CONSTRUCTORS = ("_GLOBAL_.I.", "_GLOBAL_.D.")
SDATA_ALIGNMENT = 8


def normalize_data(data: bytes) -> bytes:
    """Give ProDG's unnamed constant pools local symbols and store each pointer addend only in RELA."""
    elf = Elf(data)
    names = [elf.name(i) if i else "" for i in range(elf.shnum)]
    if ".comment" in names:  # CodeWarrior has its own per-symbol records and already names its constants.
        return data
    table = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    symbols = list(struct.iter_unpack(">IIIBBH", elf.contents[table]))
    references: Dict[int, Set[int]] = {}
    for i, hdr in enumerate(elf.sections):
        section = hdr[7]
        if hdr[1] != SHT_RELA or names[section] not in DATA_SECTIONS:
            continue
        contents = bytearray(elf.contents[section])
        for offset, info, addend in struct.iter_unpack(">IIi", elf.contents[i]):
            if info & 0xFF != R_PPC_ADDR32:
                continue
            _, value, _, kind, _, target = symbols[info >> 8]
            if kind & 15 == STT_SECTION and names[target] == ".rodata":
                references.setdefault(target, set()).add(value + addend)
            # ProDG writes the explicit addend into the pointer too. Leave any other bytes alone.
            if addend and struct.unpack_from(">i", contents, offset)[0] == addend:
                struct.pack_into(">I", contents, offset, 0)
        elf.contents[section] = bytes(contents)

    strings = elf.sections[table][6]
    strtab = bytearray(elf.contents[strings])
    labels = bytearray()
    for section, name in enumerate(names):
        if name not in (".rodata", ".sdata"):
            continue
        contents = elf.contents[section]
        size = len(contents)
        spans = sorted((v, v + z) for _, v, z, kind, _, s in symbols if s == section and z and kind & 15 != STT_SECTION)
        # Section-relative pointers identify distinct literals between named objects.
        # The remaining tail can be an anonymous pool or just alignment after the last object.
        starts = sorted(references.get(section, set()))
        pos = 0
        for start, end in spans + [(size, size)]:
            if pos < start:
                cuts = starts[bisect.bisect_left(starts, pos):bisect.bisect_left(starts, start)]
                if not cuts and start == size and (pos == 0 or any(contents[pos:])):
                    cuts = [pos]
                for lo, hi in zip(cuts, cuts[1:] + [start]):
                    labels += struct.pack(">IIIBBH", len(strtab), lo, hi - lo, STT_OBJECT, 0, section)
                    strtab += f"__pool_{name[1:]}_{lo:x}".encode() + b"\0"
            pos = max(pos, end)

    if labels:
        # Insert local symbols before the globals. Relocations in code and data use symbol indices.
        first = elf.sections[table][7]
        count = len(labels) // 16
        elf.sections[table][7] += count
        symtab = elf.contents[table]
        elf.contents[table] = symtab[:first * 16] + labels + symtab[first * 16:]
        elf.contents[strings] = bytes(strtab)
        for i, hdr in enumerate(elf.sections):
            if hdr[1] == SHT_RELA and hdr[6] == table:
                elf.contents[i] = b"".join(
                    struct.pack(">IIi", offset, info + (count << 8) if info >> 8 >= first else info, addend)
                    for offset, info, addend in struct.iter_unpack(">IIi", elf.contents[i])
                )
    return elf.write()


def own_data(
    data: bytes,
    symbols: Dict[str, Tuple[str, int]],
    names: Dict[str, str],
    ranges: Dict[str, Tuple[int, int]],
    obj_name: str,
    unit: str = "",
) -> bytes:
    """Do for a whole source file what SN's linker did. Of each function it kept the first copy, and none that nothing uses.
    It kept all data, also the copies of a vtable, but everything refers to the first one."""
    elf = Elf(data)
    sections = [elf.name(i) if i else "" for i in range(elf.shnum)]
    stray = [n for n, h in zip(sections, elf.sections) if n.startswith(".gnu.linkonce.") and h[5]]
    if stray:
        sys.exit(f"sn_sda: {obj_name}: has the section {stray[0]}; compile it with -fno-weak")
    text = sections.index(".text")
    symtab_index = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    strtab_index = elf.sections[symtab_index][6]
    strtab = bytearray(elf.contents[strtab_index])
    table = [list(entry) for entry in struct.iter_unpack(">IIIBBH", elf.contents[symtab_index])]
    relocations = {i: [list(r) for r in struct.iter_unpack(">IIi", elf.contents[i])] for i, h in enumerate(elf.sections) if h[1] == SHT_RELA}

    def in_unit(section: int, name: str) -> bool:
        home, address = symbols.get(name, ("", 0))
        start, end = ranges.get(home, (0, 0))
        return home == sections[section] and start <= address < end

    # The compiler ends .text with the functions that construct and destroy the globals. Their names (_GLOBAL_.I.first_global)
    # depend on the source; symbols.txt has names of its own for the functions in that place.
    count = sum(sections[i] in (".ctors", ".dtors") and h[5] > 0 for i, h in enumerate(elf.sections))
    last = sorted((symbols[name][1], name) for name in symbols if in_unit(text, name))[-count:] if count else []
    constructors = dict(zip(CONSTRUCTORS, (name for _, name in last)))

    elsewhere: Dict[int, int] = {}  # vtable of this file -> the undefined symbol for the first copy
    dropped: Dict[int, Tuple[int, int]] = {}  # symbol -> its range in .text
    unnamed: Dict[int, Tuple[int, int]] = {}
    for index, symbol in enumerate(list(table)):
        st_name, value, size, info, _, shndx = symbol
        name = strtab[st_name : strtab.index(b"\0", st_name)].decode()
        if not name:
            continue
        known = next((new for prefix, new in constructors.items() if name.startswith(prefix)), names.get(name, name))
        # Static initializers share a compiler name across files. Give them their
        # per-unit names for objdiff without changing their linkage or reachability.
        display_name = names.get(f"{unit}:{name}", known) if info >> 4 == 0 else known
        if display_name != name:
            symbol[0] = len(strtab)
            strtab += display_name.encode() + b"\0"
        if shndx == SHN_COMMON and known in symbols:  # its storage is in src/libsn/commons.cpp
            symbol[1:] = [0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0]
        if not 0 < shndx < len(sections):
            continue
        if shndx == text and info & 15 == STT_FUNC:
            if known not in symbols:
                unnamed[index] = (value, value + size)
            elif not in_unit(text, known):  # retail kept the copy of another file
                dropped[index] = (value, value + size)
                continue
        if in_unit(shndx, known):
            symbol[3] = (STB_GLOBAL << 4) | (info & 15)
            if sections[shndx] == ".rodata" and not name.startswith("_vt."):
                # mwld splits a section at objects with a size and leaves the pointers between two of them without a value
                symbol[2:4] = [0, STB_GLOBAL << 4 | STT_NOTYPE]
        elif info >> 4 == 0 and known in symbols:
            if name.startswith("_vt."):
                elsewhere[index] = len(table)
                table.append([symbol[0], 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0])
            symbol[0] = 0  # mwld would take it for the global of that name

    def target(info: int, addend: int) -> int:
        """Offset in .text that a relocation refers to, or -1."""
        _, value, _, _, _, shndx = table[info >> 8]
        return value + addend if shndx == text else -1

    # Who uses what in .text. A use counts if it comes from data or from a function that stays.
    functions = sorted((value, value + size, index) for index, (_, value, size, info, _, shndx) in enumerate(table)
                       if info & 15 == STT_FUNC and shndx == text or index in dropped)
    firsts = [start for start, _, _ in functions]

    def function_at(at: int) -> int:
        i = bisect.bisect_right(firsts, at) - 1
        return functions[i][2] if i >= 0 and at < functions[i][1] else -1

    users: Dict[int, set] = {}
    for i, entries in relocations.items():
        for offset, info, addend in entries:
            to = target(info, addend)
            if to >= 0:
                users.setdefault(function_at(to), set()).add(function_at(offset) if elf.sections[i][7] == text else -1)
    while True:
        unused = {index: span for index, span in unnamed.items()
                  if index not in dropped and not any(user != index and user not in dropped for user in users.get(index, ()))}
        if not unused:
            break
        dropped.update(unused)

    for entries in relocations.values():
        for entry in entries:
            if entry[1] >> 8 in elsewhere:
                entry[1] = elsewhere[entry[1] >> 8] << 8 | entry[1] & 0xFF

    # Cut the dropped functions out. SN's assembler keeps a relocation for every branch, so that nothing else has to change.
    starts = {start: index for index, (start, _) in dropped.items()}
    cuts = sorted(dropped.values())

    ends = [end for _, end in cuts]
    removed = [0]
    for start, end in cuts:
        removed.append(removed[-1] + end - start)

    def moved(at: int) -> int:
        return at - removed[bisect.bisect_right(ends, at)]

    for i, entries in relocations.items():
        kept = []
        for offset, info, addend in entries:
            if elf.sections[i][7] == text:
                if function_at(offset) in dropped:
                    continue
                offset = moved(offset)
            to = target(info, addend)
            if to in starts:
                info, addend = starts[to] << 8 | info & 0xFF, 0
            elif to >= 0 and table[info >> 8][3] & 15 == STT_SECTION:
                addend = moved(to)
            kept.append((offset, info, addend))
        elf.contents[i] = b"".join(struct.pack(">IIi", *entry) for entry in kept)
    for index, symbol in enumerate(table):
        if index in dropped:
            symbol[1:] = [0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0]
        elif symbol[5] == text:
            symbol[1] = moved(symbol[1])
    code = elf.contents[text]
    for start, end in reversed(cuts):
        code = code[:start] + code[end:]
    elf.contents[text] = code

    # The assembler asks for 4 here, but in retail the .sdata of every source file of the game starts at a multiple of 8.
    if ".sdata" in sections:
        elf.sections[sections.index(".sdata")][8] = SDATA_ALIGNMENT

    # The lists of these functions are written out in src/libgcc/ctor_lists.c
    for i, hdr in enumerate(elf.sections):
        if sections[i] in (".ctors", ".dtors") or i in relocations and sections[hdr[7]] in (".ctors", ".dtors"):
            elf.contents[i] = b""
            elf.sections[i] = [0] * 10  # mwld refuses even an empty .ctors
            for symbol in table:
                if symbol[5] == i:
                    symbol[:] = [0] * 6
    elf.contents[symtab_index] = b"".join(struct.pack(">IIIBBH", *symbol) for symbol in table)
    elf.contents[strtab_index] = bytes(strtab)
    return elf.write()


class Dol:
    def __init__(self, path: str) -> None:
        with open(path, "rb") as f:
            self.data = f.read()
        words = struct.unpack_from(">54I", self.data)
        self.sections = [(words[18 + i], words[i], words[36 + i]) for i in range(18)]

    def read(self, address: int, size: int) -> bytes:
        for start, offset, length in self.sections:
            if start <= address and address + size <= start + length:
                at = offset + address - start
                return self.data[at : at + size]
        sys.exit(f"sn_sda: {address:#x} is not in the retail DOL")


BORROWED = (".rodata", ".data", ".sdata", ".bss", ".sbss")
Place = Tuple[int, int]  # section index, offset in it


def borrow_data(
    data: bytes, symbols: Dict[str, Tuple[str, int]], sda_base: int, retail: Dol, obj_name: str, unused: Iterable[Place] = ()
) -> bytes:
    elf = Elf(data)
    names = [elf.name(i) if i else "" for i in range(elf.shnum)]
    owned = {i for i, h in enumerate(elf.sections) if names[i] in BORROWED and h[5]}
    text = names.index(".text")
    symtab_index = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    strtab_index = elf.sections[symtab_index][6]
    symtab, strtab = bytearray(elf.contents[symtab_index]), bytearray(elf.contents[strtab_index])

    def fail(message: str) -> None:
        sys.exit(f"sn_sda: {obj_name}: {message}")

    def where(place: Place) -> str:
        return f"{names[place[0]]}+{place[1]:#x}"

    # A global variable that symbols.txt knows is retail's as well, once its contents are compared.
    relocated = {(h[7], offset) for i, h in enumerate(elf.sections) if h[1] == SHT_RELA for offset, _, _ in struct.iter_unpack(">IIi", elf.contents[i])}
    changed = False
    globals_at: Dict[Place, int] = {}  # those with contents -> retail address
    for off in range(0, len(symtab), 16):
        st_name, value, size, info, shndx = struct.unpack_from(">IIIBxH", symtab, off)
        name = strtab[st_name : strtab.index(b"\0", st_name)].decode()
        if info >> 4 == 0 or name not in symbols or shndx not in owned and shndx != SHN_COMMON:
            continue
        section, address = symbols[name]
        if shndx in owned and section != names[shndx]:
            fail(f"defines {name} in {names[shndx]}, retail has it in {section}")
        if shndx in owned and elf.sections[shndx][1] != SHT_NOBITS:
            ours, theirs = elf.contents[shndx][value : value + size], retail.read(address, size)
            for at in range(0, size, 4):
                if ours[at : at + 4] != theirs[at : at + 4] and (shndx, value + at) not in relocated:
                    fail(f"{name}+{at:#x} is {ours[at:at + 4].hex()}, retail has {theirs[at:at + 4].hex()}")
            globals_at[(shndx, value)] = address
        struct.pack_into(">IIBBH", symtab, off + 4, 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0)
        changed = True
    if not owned:
        elf.contents[symtab_index] = bytes(symtab)
        return elf.write() if changed else data

    # Retail address of offset 0 of this object's .text
    bases = set()
    for off in range(0, len(symtab), 16):
        st_name, value, _, _, shndx = struct.unpack_from(">IIIBxH", symtab, off)
        name = strtab[st_name : strtab.index(b"\0", st_name)].decode()
        if shndx == text and symbols.get(name, ("",))[0] == ".text":
            bases.add(symbols[name][1] - value)
    if len(bases) != 1:
        fail(f"needs exactly one retail position for .text, found {len(bases)}")
    text_base = bases.pop()

    # Uses in the code: (relocation table, offset in it, type, offset in .text, object, retail field)
    uses: List[Tuple[int, int, int, int, Place, int]] = []
    # Pointers inside the data: (where, target symbol or "" for an own object, target section, value)
    pointers: List[Tuple[Place, str, int, int]] = []
    for index, hdr in enumerate(elf.sections):
        if hdr[1] != SHT_RELA:
            continue
        for off in range(0, len(elf.contents[index]), 12):
            offset, info, addend = struct.unpack_from(">IIi", elf.contents[index], off)
            st_name, value, shndx = struct.unpack_from(">II4x2xH", symtab, (info >> 8) * 16)
            kind = info & 0xFF
            if hdr[7] in owned:
                if kind != R_PPC_ADDR32:
                    fail(f"{names[hdr[7]]} contains relocation type {kind}")
                name = strtab[st_name : strtab.index(b"\0", st_name)].decode()
                if shndx in owned:
                    pointers.append(((hdr[7], offset), "", shndx, value + addend))
                elif name in symbols:
                    pointers.append(((hdr[7], offset), name, 0, addend))
                else:
                    fail(f"{names[hdr[7]]} points to {name}, which is not in symbols.txt")
            elif shndx in owned:
                if hdr[7] != text or kind not in (R_PPC_ADDR16_HA, R_PPC_ADDR16_LO, R_PPC_EMB_SDA21):
                    fail(f"{names[shndx]} is used by relocation type {kind} in {names[hdr[7]]}")
                field = struct.unpack(">h", retail.read(text_base + (offset & ~3) + 2, 2))[0]
                uses.append((index, off, kind, offset, (shndx, value + addend), field))

    # Retail addresses of each object. Retail can hold several copies of an equal literal, as
    # long as they share the upper half, so that it is clear which copy each use means.
    addresses: Dict[Place, List[int]] = {}
    high = {place: {use[5] & 0xFFFF for use in uses if use[4] == place and use[2] == R_PPC_ADDR16_HA} for place in {use[4] for use in uses}}

    def address_of(kind: int, place: Place, field: int) -> int:
        if kind == R_PPC_EMB_SDA21:
            return sda_base + field
        if len(high[place]) != 1:
            fail(f"retail uses {len(high[place])} upper halves for {where(place)}")
        return (min(high[place]) << 16) + field

    for _, _, kind, _, place, field in uses:
        known = addresses.setdefault(place, [])
        if kind != R_PPC_ADDR16_HA and address_of(kind, place, field) not in known:
            known.append(address_of(kind, place, field))
    for place, known in addresses.items():
        if not known:
            fail(f"retail never completes the address of {where(place)}")
    # Tables of pointers may be used by other files only
    for place, address in globals_at.items():
        addresses.setdefault(place, [address])

    # Follow pointers inside located objects; they may lead to objects no code uses.
    contents = {i: bytearray(elf.contents[i]) for i in owned}
    pending = sorted(pointers)
    while pending:
        remaining = []
        for place, name, section, value in pending:
            holders = [known for known in addresses if known[0] == place[0] and known[1] <= place[1]]
            if not holders:
                remaining.append((place, name, section, value))
                continue
            holder = max(holders)
            found = struct.unpack(">I", retail.read(addresses[holder][0] + place[1] - holder[1], 4))[0]
            if name and found != symbols[name][1] + value:
                fail(f"{where(place)} points to {name}+{value:#x}, but retail has {found:#x}")
            if not name and found not in addresses.setdefault((section, value), [found]):
                addresses[(section, value)].append(found)
            struct.pack_into(">I", contents[place[0]], place[1], found)
        if len(remaining) == len(pending):
            fail("a pointer is in an object that nothing uses")
        pending = remaining

    ordered = sorted(addresses)
    for place, following in zip(ordered, [*ordered[1:], (-1, 0)]):
        section, start = place
        if elf.sections[section][1] == SHT_NOBITS:
            for address in addresses[place]:
                if not any(name == names[section] and at <= address for name, at in symbols.values()):
                    fail(f"{where(place)} is not in {names[section]} in retail ({address:#x})")
            continue
        # An object ends where the next one starts, even if only a dropped copy uses that.
        ends = [at for i, at in [following, *unused] if i == section and at > start]
        ours = contents[section][start : min(ends, default=None)]
        # Trailing zeros may be padding that retail does not have here.
        size = max(len(ours.rstrip(b"\0")), min(len(ours), 4 if not any(ours) else 0))
        for address in addresses[place]:
            if retail.read(address, size) != ours[:size]:
                fail(f"{where(place)} differs from retail at {address:#x}")

    # The nearest symbol of retail before the place: it is in the same unit, whose variables no other file defines yet
    labels = {i: sorted((address, name) for name, (section, address) in symbols.items() if section == names[i]) for i in owned}
    # A static that is named like its retail counterpart would confuse mwld, which looks names up.
    for off in range(0, len(symtab), 16):
        if struct.unpack_from(">H", symtab, off + 14)[0] in owned and symtab[off + 12] >> 4 == 0:
            struct.pack_into(">I", symtab, off, 0)

    indices: Dict[str, int] = {}
    tables = {use[0]: bytearray(elf.contents[use[0]]) for use in uses}
    for table, off, kind, offset, place, field in uses:
        # Any copy serves the upper half; they share it.
        target = addresses[place][0] if kind == R_PPC_ADDR16_HA else address_of(kind, place, field)
        at = bisect.bisect_right(labels[place[0]], (target, "~")) - 1
        if at < 0:
            fail(f"{where(place)} is at {target:#x}, before every symbol of {names[place[0]]}")
        address, name = labels[place[0]][at]
        if name not in indices:
            indices[name] = len(symtab) // 16
            symtab += struct.pack(">IIIBBH", len(strtab), 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0)
            strtab += name.encode() + b"\0"
        struct.pack_into(">IIi", tables[table], off, offset, (indices[name] << 8) | kind, target - address)
    for table, relocations in tables.items():
        elf.contents[table] = bytes(relocations)
    elf.contents[symtab_index], elf.contents[strtab_index] = bytes(symtab), bytes(strtab)
    for index, hdr in enumerate(elf.sections):
        if index in owned:
            elf.contents[index] = b""
            hdr[5], hdr[8] = 0, 1  # an empty section must not align its neighbours
        elif hdr[1] == SHT_RELA and hdr[7] in owned:
            elf.contents[index] = b""
    return elf.write()


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--symbols", required=True, help="symbols.txt")
    parser.add_argument("--sda-base", required=True, type=lambda s: int(s, 0))
    parser.add_argument("--retail", help="retail DOL: use its copies of the unit's data")
    parser.add_argument("--names", help="table of real and symbols.txt names, for library objects")
    parser.add_argument("--unit", action="store_true", help="the object is a whole source file of the game")
    parser.add_argument("--splits", help="splits.txt, for library objects that own small data")
    parser.add_argument("input")
    parser.add_argument("output")
    args = parser.parse_args()

    symbols = load_symbols(args.symbols)
    with open(args.input, "rb") as f:
        data = original = f.read()
    unit = os.path.splitext(args.input)[0].replace(os.sep, "/").split("/src/", 1)[-1]
    if args.names and not args.unit:
        data = translate_names(data, args.names, unit)
    owned = {}
    if args.unit:
        ranges = split_ranges(args.splits, unit)
        owned = {section: start for section, (start, _) in ranges.items()}
        data = own_data(data, symbols, load_names(args.names), ranges, args.input, unit)
    elif args.splits:
        owned = split_starts(args.splits, unit)
        data = keep_data(data)
    if args.retail:
        unused = constants_of_copies(data)
        if args.names:
            data = adopt_vtables(data, symbols, Dol(args.retail), args.input)
        data = borrow_data(data, symbols, args.sda_base, Dol(args.retail), args.input, unused)
    out, _ = fix_object(data, symbols, args.sda_base, pick_anchor(symbols), args.input, owned)
    if args.splits and not args.retail:
        out = normalize_data(out)
    if out is original:
        shutil.copyfile(args.input, args.output)
    else:
        with open(args.output, "wb") as f:
            f.write(out)


if __name__ == "__main__":
    main()
