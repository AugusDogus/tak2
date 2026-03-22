#!/usr/bin/env python3

from __future__ import annotations

import struct
import sys
from pathlib import Path


DATA_OPCODES = {
    32, 33, 34, 35, 36, 37, 38, 39,
    40, 41, 42, 43, 44, 45, 46, 47,
    48, 49, 50, 51, 52, 53, 54, 55,
}

TEXT_SECTIONS = {".init", ".text"}
LATE_START = 0x80406460
LATE_END = 0x804074E0
SDA_BASE = 0x8040CCE0
ORIG_SDA2_BASE = 0x8041CCE0
SDA2_SETUP_HI_ADDR = 0x80003108
SDA2_SETUP_LO_ADDR = 0x8000310C
EXPECTED_PATCHED = 3271


def s16(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def hi16(value: int) -> int:
    return (value >> 16) & 0xFFFF


def lo16(value: int) -> int:
    return value & 0xFFFF


def read_u32(buf: bytes | bytearray, offset: int) -> int:
    return struct.unpack_from(">I", buf, offset)[0]


def write_u32(buf: bytearray, offset: int, value: int) -> None:
    struct.pack_into(">I", buf, offset, value)


def load_sections(buf: bytes) -> list[dict[str, int | str]]:
    if buf[:4] != b"\x7fELF" or buf[4] != 1 or buf[5] != 2:
        raise ValueError("Expected ELF32 big-endian input")

    e_shoff = read_u32(buf, 0x20)
    e_shentsize = struct.unpack_from(">H", buf, 0x2E)[0]
    e_shnum = struct.unpack_from(">H", buf, 0x30)[0]
    e_shstrndx = struct.unpack_from(">H", buf, 0x32)[0]

    sections: list[dict[str, int | str]] = []
    for idx in range(e_shnum):
        off = e_shoff + idx * e_shentsize
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign, sh_entsize = struct.unpack_from(">10I", buf, off)
        sections.append(
            {
                "name_off": sh_name,
                "type": sh_type,
                "flags": sh_flags,
                "addr": sh_addr,
                "offset": sh_offset,
                "size": sh_size,
                "link": sh_link,
                "info": sh_info,
                "align": sh_addralign,
                "entsize": sh_entsize,
            }
        )

    shstr = sections[e_shstrndx]
    shstrtab = buf[shstr["offset"] : shstr["offset"] + shstr["size"]]
    for section in sections:
        end = shstrtab.find(b"\x00", section["name_off"])
        section["name"] = shstrtab[section["name_off"] : end].decode()
    return sections


def section_for_addr(sections: list[dict[str, int | str]], addr: int) -> tuple[dict[str, int | str], int]:
    for section in sections:
        if section["name"] not in TEXT_SECTIONS:
            continue
        start = int(section["addr"])
        end = start + int(section["size"])
        if start <= addr < end:
            file_off = int(section["offset"]) + (addr - start)
            return section, file_off
    raise KeyError(f"address 0x{addr:08X} not found in text sections")


def patch_word_for_late_sda(word: int, build_sda2_base: int) -> int | None:
    opcode = (word >> 26) & 0x3F
    ra = (word >> 16) & 0x1F
    if ra != 2 or (opcode not in DATA_OPCODES and opcode != 14):
        return None

    target = build_sda2_base + s16(word & 0xFFFF)
    if not (LATE_START <= target < LATE_END):
        return None

    new_word = (word & ~0x001F0000) | (13 << 16)
    return (new_word & 0xFFFF0000) | ((target - SDA_BASE) & 0xFFFF)


def main() -> int:
    if len(sys.argv) not in (2, 3):
        print("usage: patch_sda_base.py <elf> [stamp]", file=sys.stderr)
        return 2

    elf_path = Path(sys.argv[1])
    stamp_path = Path(sys.argv[2]) if len(sys.argv) == 3 else None

    data = bytearray(elf_path.read_bytes())
    sections = load_sections(data)

    _, hi_off = section_for_addr(sections, SDA2_SETUP_HI_ADDR)
    _, lo_off = section_for_addr(sections, SDA2_SETUP_LO_ADDR)
    build_sda2_base = (read_u32(data, hi_off) & 0xFFFF) << 16 | (read_u32(data, lo_off) & 0xFFFF)

    patched = 0
    for section in sections:
        if section["name"] not in TEXT_SECTIONS:
            continue
        section_off = int(section["offset"])
        section_size = int(section["size"])
        for off in range(0, section_size, 4):
            file_off = section_off + off
            word = read_u32(data, file_off)
            new_word = patch_word_for_late_sda(word, build_sda2_base)
            if new_word is None or new_word == word:
                continue
            write_u32(data, file_off, new_word)
            patched += 1

    # Restore the original SDA2 startup constant; the original binary never uses r2 SDA accesses.
    write_u32(data, hi_off, 0x3C400000 | hi16(ORIG_SDA2_BASE))
    write_u32(data, lo_off, 0x60420000 | lo16(ORIG_SDA2_BASE))

    if patched not in (0, EXPECTED_PATCHED):
        print(f"unexpected patch count: {patched}", file=sys.stderr)
        return 1

    elf_path.write_bytes(data)
    if stamp_path is not None:
        stamp_path.write_text(f"{patched}\n", encoding="utf-8")
    print(f"patched {patched} late SDA instructions in {elf_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
