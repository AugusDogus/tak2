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
# With --retail it also lends retail's literals to a one-function unit. SN's compiler pools
# strings and constants per source file, and retail's files hold many functions, so a
# single function cannot own its literals: others use the same copies. Each literal the
# unit defines is located through the retail code that loads it, compared byte for byte,
# and then dropped in favour of the retail copy.
#
# Usage:
#   python3 tools/sn_sda.py --symbols config/G2FE78/symbols.txt --sda-base 0x8040CCE0
#       [--retail orig/G2FE78/sys/main.dol] in.o out.o
###

import argparse
import bisect
import re
import shutil
import struct
import sys
from typing import Dict, List, Tuple

R_PPC_ADDR32, R_PPC_ADDR16_LO, R_PPC_ADDR16_HA = 1, 4, 6
R_PPC_EMB_SDA21 = 109
SHT_SYMTAB = 2
SHT_RELA = 4
SHT_NOBITS = 8
STB_GLOBAL = 1
STT_NOTYPE = 0

SYMBOL_LINE = re.compile(r"^(\S+) = (\.[A-Za-z0-9.]+):0x([0-9A-Fa-f]+);")
LOCAL_SUFFIX = re.compile(r"^(.+)_([0-9A-F]{8})$")


def load_symbols(path: str) -> Dict[str, Tuple[str, int]]:
    symbols: Dict[str, Tuple[str, int]] = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = SYMBOL_LINE.match(line)
            if m:
                symbols[m.group(1)] = (m.group(2), int(m.group(3), 16))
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
            target = symbols.get(name)
            if target is None:
                # dtk exports local symbols as <name>_<ADDRESS>, e.g. "@290_80407348"
                m = LOCAL_SUFFIX.match(name)
                if m and symbols.get(m.group(1), (None, None))[1] == int(m.group(2), 16):
                    target = symbols[m.group(1)]
            if target is None:
                # A local .sdata2 symbol we cannot place would silently go r2-relative
                (_, _, _, _, shndx) = struct.unpack_from(">IIIBxH", symtab, (r_info >> 8) * 16)
                if 0 < shndx < len(elf.sections) and elf.name(shndx) in (".sdata2", ".sbss2"):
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


class Dol:
    def __init__(self, path: str) -> None:
        with open(path, "rb") as f:
            self.data = f.read()
        words = struct.unpack_from(">54I", self.data)
        self.sections = [(words[18 + i], words[i], words[36 + i]) for i in range(18)]

    def read(self, address: int, size: int) -> bytes:
        for start, offset, length in self.sections:
            if start <= address and address + size <= start + length:
                return self.data[offset + address - start :][:size]
        sys.exit(f"sn_sda: {address:#x} is not in the retail DOL")


def borrow_literals(data: bytes, symbols: Dict[str, Tuple[str, int]], retail: Dol, obj_name: str) -> bytes:
    elf = Elf(data)
    names = [elf.name(i) if i else "" for i in range(elf.shnum)]
    if ".rodata" not in names or not elf.contents[names.index(".rodata")]:
        return data
    rodata, text = names.index(".rodata"), names.index(".text")
    symtab_index = next(i for i, h in enumerate(elf.sections) if h[1] == SHT_SYMTAB)
    strtab_index = elf.sections[symtab_index][6]
    symtab, strtab = bytearray(elf.contents[symtab_index]), bytearray(elf.contents[strtab_index])

    def fail(message: str) -> None:
        sys.exit(f"sn_sda: {obj_name}: {message}")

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

    # (relocation table, offset in it, relocation type, place, offset of the literal)
    uses: List[Tuple[int, int, int, int, int]] = []
    fields: Dict[Tuple[int, int], set] = {}
    # Pointers inside the literals: (place, target symbol or "" for another literal, value)
    pointers: List[Tuple[int, str, int]] = []
    for index, hdr in enumerate(elf.sections):
        if hdr[1] != SHT_RELA:
            continue
        for off in range(0, len(elf.contents[index]), 12):
            place, info, addend = struct.unpack_from(">IIi", elf.contents[index], off)
            st_name, value, shndx = struct.unpack_from(">II4x2xH", symtab, (info >> 8) * 16)
            if hdr[7] == rodata:
                if info & 0xFF != R_PPC_ADDR32:
                    fail(f"a literal contains relocation type {info & 0xFF}")
                name = strtab[st_name : strtab.index(b"\0", st_name)].decode()
                if shndx != rodata and name not in symbols:
                    fail(f"a literal points to {name}, which is not in symbols.txt")
                pointers.append((place, "" if shndx == rodata else name, value + addend if shndx == rodata else addend))
                continue
            if shndx != rodata:
                continue
            kind, literal = info & 0xFF, value + addend
            if hdr[7] != text or kind not in (R_PPC_ADDR16_HA, R_PPC_ADDR16_LO):
                fail(f"a literal is used by relocation type {kind} in {names[hdr[7]]}")
            uses.append((index, off, kind, place, literal))
            fields.setdefault((literal, kind), set()).add(retail.read(text_base + (place & ~3) + 2, 2))

    addresses: Dict[int, int] = {}
    for literal in sorted({use[4] for use in uses}):
        high = fields.get((literal, R_PPC_ADDR16_HA), set())
        low = fields.get((literal, R_PPC_ADDR16_LO), set())
        if len(high) != 1 or len(low) != 1:
            fail(f"retail does not load the literal at .rodata+{literal:#x} from one address")
        addresses[literal] = (struct.unpack(">H", high.pop())[0] << 16) + struct.unpack(">h", low.pop())[0]

    # Follow pointers inside located literals; they may lead to literals no code loads.
    contents = bytearray(elf.contents[rodata])
    pending = sorted(pointers)
    while pending:
        remaining = []
        for place, name, value in pending:
            known = [literal for literal in addresses if literal <= place]
            if not known:
                remaining.append((place, name, value))
                continue
            found = struct.unpack(">I", retail.read(addresses[max(known)] + place - max(known), 4))[0]
            if name and found != symbols[name][1] + value:
                fail(f"a literal points to {name}+{value:#x}, but retail has {found:#x}")
            if not name and addresses.setdefault(value, found) != found:
                fail(f"the literal at .rodata+{value:#x} is at two retail addresses")
            struct.pack_into(">I", contents, place, found)
        if len(remaining) == len(pending):
            fail("a literal contains a pointer but nothing loads that literal")
        pending = remaining

    ordered = sorted(addresses)
    for literal, end in zip(ordered, [*ordered[1:], len(contents)]):
        address, ours = addresses[literal], contents[literal:end]
        # Trailing zeros may be padding that retail does not have here.
        size = max(len(ours.rstrip(b"\0")), min(len(ours), 4 if not any(ours) else 0))
        if retail.read(address, size) != ours[:size]:
            fail(f"the literal at .rodata+{literal:#x} differs from retail at {address:#x}")

    labels = sorted((address, name) for name, (section, address) in symbols.items()
                    if section == ".rodata" and name.startswith("lbl_"))
    indices: Dict[str, int] = {}
    tables = {use[0]: bytearray(elf.contents[use[0]]) for use in uses}
    for table, off, kind, place, literal in uses:
        at = bisect.bisect_right(labels, (addresses[literal], "~")) - 1
        address, name = labels[at]
        if name not in indices:
            indices[name] = len(symtab) // 16
            symtab += struct.pack(">IIIBBH", len(strtab), 0, 0, (STB_GLOBAL << 4) | STT_NOTYPE, 0, 0)
            strtab += name.encode() + b"\0"
        struct.pack_into(">IIi", tables[table], off, place, (indices[name] << 8) | kind, addresses[literal] - address)
    for table, relocations in tables.items():
        elf.contents[table] = bytes(relocations)
    elf.contents[symtab_index], elf.contents[strtab_index] = bytes(symtab), bytes(strtab)
    elf.contents[rodata] = b""
    for index, hdr in enumerate(elf.sections):
        if hdr[1] == SHT_RELA and hdr[7] == rodata:
            elf.contents[index] = b""
    elf.sections[rodata][8] = 1  # an empty section must not align its neighbours
    return elf.write()


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--symbols", required=True, help="symbols.txt")
    parser.add_argument("--sda-base", required=True, type=lambda s: int(s, 0))
    parser.add_argument("--retail", help="retail DOL: use its copies of the unit's literals")
    parser.add_argument("input")
    parser.add_argument("output")
    args = parser.parse_args()

    symbols = load_symbols(args.symbols)
    with open(args.input, "rb") as f:
        data = original = f.read()
    if args.retail:
        data = borrow_literals(data, symbols, Dol(args.retail), args.input)
    out, _ = fix_object(data, symbols, args.sda_base, pick_anchor(symbols), args.input)
    if out is original:
        shutil.copyfile(args.input, args.output)
    else:
        with open(args.output, "wb") as f:
            f.write(out)


if __name__ == "__main__":
    main()
