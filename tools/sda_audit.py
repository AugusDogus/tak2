#!/usr/bin/env python3

from __future__ import annotations

import argparse
import collections
import re
import struct
from dataclasses import dataclass
from pathlib import Path


DATA_OPCODES = {
    32, 33, 34, 35, 36, 37, 38, 39,
    40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55,
}


@dataclass(frozen=True)
class DolSection:
    name: str
    offset: int
    address: int
    size: int

    @property
    def end(self) -> int:
        return self.address + self.size


@dataclass(frozen=True)
class Access:
    instruction_addr: int
    base_reg: int
    target_addr: int
    word: int


SYMBOL_RE = re.compile(
    r"^(?P<name>[^=\s]+)\s*=\s*(?P<section>\.[^:;]+):(?P<addr>0x[0-9A-Fa-f]+);"
)


def u32be(buf: bytes, off: int) -> int:
    return struct.unpack_from(">I", buf, off)[0]


def s16(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def load_dol_sections(buf: bytes) -> list[DolSection]:
    out: list[DolSection] = []
    for idx in range(7):
        offset = u32be(buf, idx * 4)
        address = u32be(buf, 0x48 + idx * 4)
        size = u32be(buf, 0x90 + idx * 4)
        if size:
            out.append(DolSection(f"text{idx}", offset, address, size))
    for idx in range(11):
        offset = u32be(buf, 0x1C + idx * 4)
        address = u32be(buf, 0x64 + idx * 4)
        size = u32be(buf, 0xAC + idx * 4)
        if size:
            out.append(DolSection(f"data{idx}", offset, address, size))
    return out


def word_at(buf: bytes, sections: list[DolSection], addr: int) -> int:
    for section in sections:
        if section.address <= addr < section.end:
            return u32be(buf, section.offset + (addr - section.address))
    raise KeyError(hex(addr))


def parse_symbol_ranges(path: Path) -> dict[str, tuple[int, int]]:
    mins: dict[str, int] = {}
    maxs: dict[str, int] = {}
    with path.open("r", encoding="utf-8") as f:
        for line in f:
            match = SYMBOL_RE.match(line.strip())
            if not match:
                continue
            section = match.group("section")
            addr = int(match.group("addr"), 16)
            mins[section] = min(addr, mins.get(section, addr))
            maxs[section] = max(addr, maxs.get(section, addr))
    return {section: (mins[section], maxs[section]) for section in mins}


def classify_section(addr: int, ranges: dict[str, tuple[int, int]]) -> str:
    for section, (start, end) in ranges.items():
        if start <= addr <= end:
            return section
    return "<unmapped>"


def collect_small_data_accesses(
    dol: bytes,
    sections: list[DolSection],
    sda_base: int,
    sda2_base: int,
) -> list[Access]:
    accesses: list[Access] = []
    for section in sections:
        if not section.name.startswith("text"):
            continue
        for offset in range(0, section.size, 4):
            insn_addr = section.address + offset
            word = u32be(dol, section.offset + offset)
            opcode = (word >> 26) & 0x3F
            ra = (word >> 16) & 0x1F
            if opcode not in DATA_OPCODES or ra not in (2, 13):
                continue
            target = (sda2_base if ra == 2 else sda_base) + s16(word & 0xFFFF)
            accesses.append(Access(insn_addr, ra, target, word))
    return accesses


def classify_same_target_diffs(
    orig: bytes,
    build: bytes,
    sections: list[DolSection],
    orig_sda: int,
    orig_sda2: int,
    build_sda: int,
    build_sda2: int,
) -> tuple[list[tuple[int, int, int]], list[int]]:
    same_target: list[tuple[int, int, int]] = []
    other: list[int] = []
    for section in sections:
        if not section.name.startswith("text"):
            continue
        for offset in range(0, section.size, 4):
            addr = section.address + offset
            orig_word = u32be(orig, section.offset + offset)
            build_word = u32be(build, section.offset + offset)
            if orig_word == build_word:
                continue

            orig_op = (orig_word >> 26) & 0x3F
            build_op = (build_word >> 26) & 0x3F
            orig_ra = (orig_word >> 16) & 0x1F
            build_ra = (build_word >> 16) & 0x1F
            if (
                orig_op == build_op
                and orig_ra in (2, 13)
                and build_ra in (2, 13)
            ):
                orig_target = (orig_sda2 if orig_ra == 2 else orig_sda) + s16(orig_word & 0xFFFF)
                build_target = (build_sda2 if build_ra == 2 else build_sda) + s16(build_word & 0xFFFF)
                if orig_target == build_target:
                    same_target.append((addr, orig_ra, build_ra))
                    continue
            other.append(addr)
    return same_target, other


def main() -> None:
    parser = argparse.ArgumentParser(description="Audit SDA/SDA2 usage for Tak 2 bootstrap debugging.")
    parser.add_argument("--orig", type=Path, default=Path("orig/G2FE78/sys/main.dol"))
    parser.add_argument("--build", type=Path, default=Path("build/G2FE78/main.dol"))
    parser.add_argument("--symbols", type=Path, default=Path("config/G2FE78/symbols.txt"))
    parser.add_argument("--sda-base", type=lambda s: int(s, 16), default=0x8040CCE0)
    parser.add_argument("--orig-sda2-base", type=lambda s: int(s, 16), default=0x8041CCE0)
    parser.add_argument("--build-sda2-base", type=lambda s: int(s, 16), default=0x8040E460)
    args = parser.parse_args()

    orig = args.orig.read_bytes()
    build = args.build.read_bytes()
    sections = load_dol_sections(orig)
    symbol_ranges = parse_symbol_ranges(args.symbols)

    accesses = collect_small_data_accesses(orig, sections, args.sda_base, args.orig_sda2_base)
    by_reg = collections.Counter(access.base_reg for access in accesses)
    by_section_and_reg = collections.Counter(
        (classify_section(access.target_addr, symbol_ranges), access.base_reg)
        for access in accesses
    )

    print("Original small-data access counts by base register:")
    for reg in (13, 2):
        print(f"  r{reg}: {by_reg.get(reg, 0)}")

    print("\nCurrent symbol section ranges:")
    for name in (".sdata", ".sbss", ".sdata2"):
        if name in symbol_ranges:
            start, end = symbol_ranges[name]
            print(f"  {name}: 0x{start:08X}..0x{end:08X}")

    print("\nOriginal accesses by current symbol section:")
    for (section, reg), count in sorted(by_section_and_reg.items()):
        if section in (".sdata", ".sbss", ".sdata2", "<unmapped>"):
            print(f"  {section:9s} via r{reg}: {count}")

    same_target, other = classify_same_target_diffs(
        orig,
        build,
        sections,
        args.sda_base,
        args.orig_sda2_base,
        args.sda_base,
        args.build_sda2_base,
    )
    print("\nRebuild code mismatches:")
    print(f"  same-target wrong-base diffs: {len(same_target)}")
    print(f"  other diffs: {len(other)}")

    hot_targets = collections.Counter()
    for access in accesses:
        if classify_section(access.target_addr, symbol_ranges) == ".sdata2":
            hot_targets[access.base_reg] += 1
    print("\nOriginal accesses into current .sdata2 range:")
    for reg in (13, 2):
        print(f"  via r{reg}: {hot_targets.get(reg, 0)}")

    print("\nSample same-target wrong-base diffs:")
    for addr, orig_reg, build_reg in same_target[:16]:
        print(f"  0x{addr:08X}: orig r{orig_reg}, build r{build_reg}")


if __name__ == "__main__":
    main()
