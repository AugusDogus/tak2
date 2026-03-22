#!/usr/bin/env python3

from __future__ import annotations

import argparse
import subprocess
import tempfile
from dataclasses import dataclass
from pathlib import Path


ROOT = Path("/home/augie/dev/tak2")
OBJ_DIR = ROOT / "build" / "G2FE78" / "obj"
COMPILER = ROOT / "build" / "compilers" / "GC" / "1.3.2" / "mwldeppc.exe"
WIBO = ROOT / "build" / "tools" / "wibo"

OBJECTS = [
    "auto_08_80406460_sdata2.o",
    "auto_07_80405B40_sbss.o",
    "auto_06_80404CE0_sdata.o",
    "auto_05_803BE9A0_bss.o",
    "auto_04_80390900_data.o",
    "auto_03_80344B40_rodata.o",
    "runtime/ctors_dtors.o",
    "auto_01_800034A0_text.o",
    "auto_00_80003100_init.o",
]


@dataclass(frozen=True)
class ProbeCase:
    name: str
    inserted_lines: list[str]


def build_lcf(inserted_lines: list[str]) -> str:
    inserted = "\n".join(f" {line}" for line in inserted_lines)
    return f"""MEMORY
{{
 text : origin = 0x80003100
}}

SECTIONS
{{
 GROUP:
 {{
{inserted}
 .init ALIGN(0x4):{{}}
 .text ALIGN(0x4):{{}}
 .BINARY ALIGN(0x4):{{}}
 .rodata ALIGN(0x40):{{}}
 .data ALIGN(0x4):{{}}
 .bss ALIGN(0x4):{{}}
 .sdata ALIGN(0x20):{{}}
 .sbss ALIGN(0x4):{{}}
 .sdata2 ALIGN(0x20):{{}}
 }} > text

 lbl_8040644C = 0x8040644c;
 _SDA2_BASE_ = 0x8041CCE0;
 _sdata2_end = 0x804074e0;
 _stack_addr = 0x804174e0;
 _db_stack_addr = 0x804194e0;
 _db_stack_end = 0x804174e0;
 __ArenaLo = 0x804194e0;
 __ArenaHi = 0x81700000;
}}
"""


def run_probe(case: ProbeCase) -> tuple[int, str]:
    with tempfile.TemporaryDirectory(prefix="mwldeppc-probe-") as temp_dir:
        temp = Path(temp_dir)
        lcf = temp / "probe.lcf"
        elf = temp / "probe.elf"
        lcf.write_text(build_lcf(case.inserted_lines), encoding="utf-8")

        cmd = [
            str(WIBO),
            str(COMPILER),
            "-fp",
            "hardware",
            "-nodefaults",
            "-lcf",
            str(lcf),
            "-o",
            str(elf),
        ] + [str(OBJ_DIR / obj) for obj in OBJECTS]
        result = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        return result.returncode, result.stdout + result.stderr


def main() -> None:
    parser = argparse.ArgumentParser(description="Probe mwldeppc linker script syntax quickly.")
    parser.add_argument(
        "--show-success-only",
        action="store_true",
        help="Only print cases that parse/link past the syntax stage.",
    )
    args = parser.parse_args()

    cases = [
        ProbeCase("obj-dot-section", [".probe ALIGN(0x4):{auto_00_80003100_init.o(.init)}"]),
        ProbeCase("obj-nodot-section", [".probe ALIGN(0x4):{auto_00_80003100_init.o(init)}"]),
        ProbeCase("obj-space-dot-section", [".probe ALIGN(0x4):{auto_00_80003100_init.o (.init)}"]),
        ProbeCase("obj-colon-dot-section", [".probe ALIGN(0x4):{auto_00_80003100_init.o:(.init)}"]),
        ProbeCase("obj-bare-colon-dot", [".probe ALIGN(0x4):{auto_00_80003100_init.o:.init}"]),
        ProbeCase("obj-only", [".probe ALIGN(0x4):{auto_00_80003100_init.o}"]),
        ProbeCase("wildcard-dot-section", [".probe ALIGN(0x4):{*(.init)}"]),
        ProbeCase("obj-dot-section-and-wildcard", [
            ".probe ALIGN(0x4):{auto_00_80003100_init.o(.init)}",
            ".probe2 ALIGN(0x4):{*(.init)}",
        ]),
    ]

    for case in cases:
        code, output = run_probe(case)
        syntax_error = any(
            marker in output
            for marker in (
                "expected in command file",
                "Expected an identifier in command file",
                "Expected operator '=' or '(' in command file",
                "command file error",
                "not allowed in linker command file",
            )
        )
        if args.show_success_only and syntax_error:
            continue
        print(f"=== {case.name} ===")
        print(f"exit={code} syntax_error={syntax_error}")
        print(output.strip()[:4000])
        print()


if __name__ == "__main__":
    main()
