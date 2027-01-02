#!/usr/bin/env python3
"""Tests for whole source files of the game: own_data in tools/sn_sda.py and tools/match/unit.py.

    python3 -m unittest tests.test_units

The sources below are compiled with the game's compiler, and the retail symbols are invented, so that main.dol is only
needed for the tests against the disc.
"""

import json
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

PROJECT = Path(__file__).absolute().parent.parent
sys.path[:0] = [str(PROJECT / "tools"), str(PROJECT / "tools" / "match")]
import sn_sda  # noqa: E402
import unit  # noqa: E402
import units  # noqa: E402

COMPILER = PROJECT / "build" / "compilers" / "ProDG" / "3.9.3"
WIBO = PROJECT / "build" / "tools" / "wibo"
RETAIL = PROJECT / "orig" / "G2FE78" / "sys" / "main.dol"

SOURCE = """
int sink(const void*);
struct Shape { virtual ~Shape() {} virtual int Area() { return sink("area"); } };
struct Global { int value; Global(int v) : value(v) {} };
struct Counter { static int count; };
int Counter::count;
static int first = 5;
Global global(3);
float used(float x) { return x * 3.0f + first; }
float dropped(float x) { return x * 7.0f; }
int elsewhere(int x) { return x + 1; }
extern const int kPrimes[3];
const int kPrimes[3] = { 2, 3, 5 };
int caller(int x) { return elsewhere(x) + Counter::count; }
Shape* make() { return new Shape; }
"""
TEXT, RODATA = 0x80010000, 0x80300000
RANGES = {".text": (TEXT, TEXT + 0x1000), ".rodata": (RODATA, RODATA + 0x100), ".bss": (0x80390000, 0x80390100)}
SYMBOLS = {
    "used__Ff": (".text", TEXT),
    "caller__Fi": (".text", TEXT + 0x40),
    "make__Fv": (".text", TEXT + 0x80),
    "StaticInit": (".text", TEXT + 0xC0),
    "elsewhere__Fi": (".text", 0x80005000),  # retail has the copy of a file before this one
    "Shape__dtor": (".text", 0x80005100),
    "Shape__Area": (".text", 0x80005200),
    "Shape__vtable": (".rodata", 0x802F0000),
    "gCounterCount": (".sbss", 0x80400000),
    "kPrimes": (".rodata", RODATA + 0x10),
}
NAMES = {"_._5Shape": "Shape__dtor", "Area__5Shape": "Shape__Area", "_vt.5Shape": "Shape__vtable", "_7Counter.count": "gCounterCount"}


def compile_source(text, *flags):
    with tempfile.TemporaryDirectory(prefix="unit-test-") as tmp:
        source, output = Path(tmp) / "a.cpp", Path(tmp) / "a.o"
        source.write_text(text, encoding="utf-8")
        command = [sys.executable, "tools/prodg_cc.py", "--dir", str(COMPILER), "--wrapper", str(WIBO), "-o", str(output), "--"]
        subprocess.run([*command, "-O2", "-ffast-math", *flags, str(source)], cwd=PROJECT, check=True, capture_output=True)
        return output.read_bytes()


class Object:
    def __init__(self, data):
        self.elf = elf = sn_sda.Elf(data)
        self.sections = [elf.name(i) if i else "" for i in range(elf.shnum)]
        table = next(i for i, h in enumerate(elf.sections) if h[1] == sn_sda.SHT_SYMTAB)
        strings = elf.contents[elf.sections[table][6]]
        self.table = [(strings[e[0] : strings.index(b"\0", e[0])].decode(), *e[1:]) for e in struct.iter_unpack(">IIIBBH", elf.contents[table])]
        self.symbols = {e[0]: e[1:] for e in self.table if e[0]}

    def content(self, name):
        return self.elf.contents[self.sections.index(name)]

    def section_of(self, symbol):
        index = self.symbols[symbol][4]
        return self.sections[index] if 0 < index < len(self.sections) else index

    def targets(self, section):
        """Names of the symbols that the relocations of a section refer to."""
        index = self.sections.index(section)
        return [
            self.table[info >> 8][0]
            for i, h in enumerate(self.elf.sections) if h[1] == sn_sda.SHT_RELA and h[7] == index
            for _, info, _ in struct.iter_unpack(">IIi", self.elf.contents[i])
        ]


class FakeDol:
    def __init__(self, memory):
        self.memory = memory  # address -> bytes

    def read(self, address, size):
        start = max(a for a in self.memory if a <= address)
        return self.memory[start][address - start :][:size]


@unittest.skipUnless(COMPILER.is_dir() and WIBO.is_file(), "the compiler is not installed (ninja gets it)")
class BorrowedGlobals(unittest.TestCase):
    """A part of a unit that is not converted may define its global variables."""

    SOURCE = "int gTable[4] = { 1, 2, 3, 4 }; int get() { return gTable[1]; }"
    SYMBOLS = {"get__Fv": (".text", TEXT), "gTable": (".data", 0x80390000), "lbl_80390000": (".data", 0x80390000)}

    def borrow(self, *values):
        dol = FakeDol({TEXT: bytes(0x100), 0x80390000: struct.pack(">4I", *values)})
        return Object(sn_sda.borrow_data(compile_source(self.SOURCE), self.SYMBOLS, 0x8040CCE0, dol, "test"))

    def test_equal_definition_becomes_a_reference(self):
        part = self.borrow(1, 2, 3, 4)
        self.assertEqual(part.symbols["gTable"][4], 0)
        self.assertIn("gTable", part.targets(".text"))
        self.assertEqual(part.content(".data"), b"")

    def test_other_contents_are_refused(self):
        with self.assertRaisesRegex(SystemExit, r"gTable\+0x8 is 00000003, retail has 00000009"):
            self.borrow(1, 2, 9, 4)

    def test_static_variable_is_found_by_the_nearest_name(self):
        base, place = 0x8040CCE0, 0x80405BA4
        source = "int get() { static int count; return ++count; }"
        symbols = {"get__Fv": (".text", TEXT), "lbl_80405B00": (".sbss", 0x80405B00), "gCount": (".sbss", place), "lbl_80405C00": (".sbss", 0x80405C00)}
        dol = FakeDol({TEXT: struct.pack(">I", place - base & 0xFFFF) * 16})
        part = Object(sn_sda.borrow_data(compile_source(source), symbols, base, dol, "test"))
        self.assertEqual(set(part.targets(".text")), {"gCount"})

    def test_a_name_at_the_place_goes_before_a_label_far_away(self):
        base, place = 0x8040CCE0, 0x80405BA4
        source = "int get() { static int count; return ++count; }"
        symbols = {"get__Fv": (".text", TEXT), "gCount": (".sbss", place), "lbl_80405B00": (".sbss", 0x80405B00)}
        dol = FakeDol({TEXT: struct.pack(">I", place - base & 0xFFFF) * 16})
        part = Object(sn_sda.borrow_data(compile_source(source), symbols, base, dol, "test"))
        self.assertEqual(set(part.targets(".text")), {"gCount"})

    def test_pointers_of_a_table_that_only_other_parts_use_are_followed(self):
        source = 'extern "C" { const char* gNames[3] = { "abc", "de", 0 }; } int get() { return 1; }'
        symbols = {"get__Fv": (".text", TEXT), "gNames": (".data", 0x80390000), "lbl_80390000": (".data", 0x80390000),
                   "lbl_80350000": (".rodata", 0x80350000)}

        def borrow(text):
            dol = FakeDol({TEXT: bytes(0x100), 0x80390000: struct.pack(">3I", 0x80350000, 0x80350004, 0), 0x80350000: text})
            return Object(sn_sda.borrow_data(compile_source(source), symbols, 0x8040CCE0, dol, "test"))

        self.assertEqual(borrow(b"abc\0de\0\0").content(".data"), b"")
        with self.assertRaisesRegex(SystemExit, r"differs from retail at 0x80350004"):
            borrow(b"abc\0xy\0\0")

    def test_constants_of_a_dropped_copy_are_not_compared(self):
        source = """
            struct Part { float x; Part() { Set(); } void Set() { x = 2.5f; } };
            float get() { return 1.5f; }
            Part* make() { return new Part; }
        """
        data = compile_source(source)
        symbols = {"get__Fv": (".text", TEXT), "Set__4Part": (".text", TEXT + 0x1000), "lbl_80350000": (".rodata", 0x80350000)}
        lis_and_lfs = struct.pack(">2I", 0x3D208035, 0xC0290000)
        dol = FakeDol({TEXT: lis_and_lfs * 16, 0x80350000: struct.pack(">2f", 1.5, 9.0)})
        unused = sn_sda.constants_of_copies(data)
        self.assertEqual(len(unused), 1)
        part = sn_sda.adopt_vtables(data, symbols, dol, "test")
        with self.assertRaisesRegex(SystemExit, "differs from retail at 0x80350000"):
            sn_sda.borrow_data(part, symbols, 0x8040CCE0, dol, "test")
        self.assertEqual(Object(sn_sda.borrow_data(part, symbols, 0x8040CCE0, dol, "test", unused)).content(".rodata"), b"")


@unittest.skipUnless(COMPILER.is_dir() and WIBO.is_file(), "the compiler is not installed (ninja gets it)")
class OwnData(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.raw = compile_source(SOURCE, "-fno-weak")
        cls.before = Object(cls.raw)
        cls.after = Object(sn_sda.own_data(cls.raw, SYMBOLS, NAMES, RANGES, "test"))

    def test_local_names_are_specific_to_the_unit(self):
        helper = "__static_initialization_and_destruction_0"
        names = {**NAMES, f"one:{helper}": "InitOne", f"two:{helper}": "InitTwo"}
        renamed = Object(sn_sda.own_data(self.raw, SYMBOLS, names, RANGES, "test", "one"))
        self.assertEqual(renamed.symbols["InitOne"], self.after.symbols[helper])
        self.assertNotIn("InitTwo", renamed.symbols)
        self.assertEqual(renamed.content(".text"), self.after.content(".text"))

    def test_library_local_does_not_take_a_global_name(self):
        with tempfile.TemporaryDirectory() as tmp:
            names = Path(tmp) / "names.tsv"
            names.write_text("first\tGlobalFirst\none:first\tLocalFirst\n", encoding="utf-8")
            one = Object(sn_sda.translate_names(self.raw, str(names), "one"))
            two = Object(sn_sda.translate_names(self.raw, str(names), "two"))
        self.assertEqual(one.symbols["LocalFirst"], self.before.symbols["first"])
        self.assertEqual(two.symbols["first"], self.before.symbols["first"])

    def test_pool_labels_preserve_pointer_targets(self):
        raw = compile_source('extern int f(); const char *words[] = {"first", "second", "third"}; int call() { return f(); }', "-fno-weak")
        before = Object(raw)
        after = Object(sn_sda.normalize_data(raw))
        self.assertEqual(before.content(".data"), struct.pack(">III", 0, 8, 16))
        self.assertEqual(after.content(".data"), bytes(12))
        self.assertEqual(after.content(".rela.data"), before.content(".rela.data"))
        self.assertEqual(after.content(".rodata"), before.content(".rodata"))
        self.assertEqual(after.targets(".text"), ["f__Fv"])
        pools = [(value, size, info) for name, value, size, info, _, _ in after.table if name.startswith("__pool_")]
        self.assertEqual(pools, [(0, 8, 1), (8, 8, 1), (16, 8, 1)])

        # A different word at the relocation is not a redundant addend.
        before.elf.contents[before.sections.index(".data")] = struct.pack(">III", 0, 7, 16)
        changed = Object(sn_sda.normalize_data(before.elf.write()))
        self.assertEqual(changed.content(".data"), struct.pack(">III", 0, 7, 0))

    def test_unused_function_goes_and_its_constant_stays(self):
        self.assertEqual(self.before.section_of("dropped__Ff"), ".text")
        self.assertEqual(self.after.symbols["dropped__Ff"][4], 0)
        self.assertLess(len(self.after.content(".text")), len(self.before.content(".text")))
        self.assertEqual(self.after.content(".rodata"), self.before.content(".rodata"))
        self.assertIn(struct.pack(">f", 7.0), self.after.content(".rodata"))

    def test_functions_behind_a_dropped_one_move(self):
        old, new = self.before.symbols["caller__Fi"], self.after.symbols["caller__Fi"]
        self.assertLess(new[0], old[0])
        self.assertEqual(self.before.content(".text")[old[0] :][: old[1]], self.after.content(".text")[new[0] :][: new[1]])

    def test_copy_of_a_function_of_another_file_goes(self):
        self.assertEqual(self.after.symbols["elsewhere__Fi"][4], 0)
        self.assertEqual(self.after.symbols["Shape__Area"][4], 0)
        self.assertIn("elsewhere__Fi", self.after.targets(".text"))

    def test_second_copy_of_a_vtable_stays_but_the_first_is_used(self):
        self.assertEqual(len(self.after.content(".rodata")), len(self.before.content(".rodata")))
        self.assertEqual(self.after.symbols["Shape__vtable"][4], 0)
        self.assertIn("Shape__vtable", self.after.targets(".text"))
        self.assertIn("Shape__Area", self.after.targets(".rodata"))

    def test_tables_among_the_constants_have_no_size(self):
        value, size = self.before.symbols["kPrimes"][:2]
        self.assertEqual(size, 12)
        self.assertEqual(self.after.symbols["kPrimes"][:3], (value, 0, sn_sda.STB_GLOBAL << 4))
        self.assertEqual(self.after.section_of("kPrimes"), ".rodata")

    def test_common_variable_is_taken_from_the_file_of_the_commons(self):
        self.assertEqual(self.before.symbols["_7Counter.count"][4], sn_sda.SHN_COMMON)
        self.assertEqual(self.after.symbols["gCounterCount"][4], 0)

    def test_constructor_gets_the_name_of_the_last_function(self):
        self.assertEqual(self.after.section_of("StaticInit"), ".text")
        self.assertNotIn(".ctors", self.after.sections)

    def test_small_data_starts_at_a_multiple_of_eight(self):
        for obj, alignment in ((self.before, 4), (self.after, 8)):
            self.assertEqual(obj.elf.sections[obj.sections.index(".sdata")][8], alignment)

    def test_weak_sections_are_refused(self):
        with self.assertRaisesRegex(SystemExit, "-fno-weak"):
            sn_sda.own_data(compile_source(SOURCE), SYMBOLS, NAMES, RANGES, "test")


class Tables(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory(prefix="unit-test-")
        self.addCleanup(self.folder.cleanup)
        self.config, unit.CONFIG = unit.CONFIG, Path(self.folder.name)
        self.addCleanup(setattr, unit, "CONFIG", self.config)

    def write(self, name, text):
        path = Path(self.folder.name) / name
        path.write_text(text, encoding="utf-8")
        return path

    def test_symbols_are_cut_at_the_end_of_a_unit(self):
        path = self.write("symbols.txt", "gA = .sdata:0x80405760; // type:object size:0x8 data:4byte\ngB = .sdata:0x80405768; // type:object size:0x4\n")
        self.assertEqual(unit.cut_symbols([0x80405764, 0x80405768]), 1)
        self.assertEqual(path.read_text(encoding="utf-8").splitlines(), [
            "gA = .sdata:0x80405760; // type:object size:0x4 data:4byte",
            "lbl_80405764 = .sdata:0x80405764; // type:object size:0x4",
            "gB = .sdata:0x80405768; // type:object size:0x4",
        ])

    def test_a_symbol_around_a_section_is_cut_twice(self):
        path = self.write("symbols.txt", "kA = .sdata2:0x80406F54; // type:object size:0x14 data:4byte\n")
        self.assertEqual(unit.cut_symbols([0x80406F60, 0x80406F64]), 2)
        self.assertEqual(path.read_text(encoding="utf-8").splitlines(), [
            "kA = .sdata2:0x80406F54; // type:object size:0xC data:4byte",
            "lbl_80406F60 = .sdata2:0x80406F60; // type:object size:0x4",
            "lbl_80406F64 = .sdata2:0x80406F64; // type:object size:0x4",
        ])

    def test_names_stay_sorted_and_single(self):
        path = self.write("cxx_names.tsv", "a__Fv\tfn_1\nc__Fv\tfn_3\n")
        unit.add_names({"b__Fv": "fn_2", "a__Fv": "fn_1"})
        self.assertEqual(path.read_text(encoding="utf-8"), "a__Fv\tfn_1\nb__Fv\tfn_2\nc__Fv\tfn_3\n")

    def test_ranges_and_sources(self):
        table = self.write("units.tsv", "section\tstart\tend\tunit\tconfidence\n.text\t0x80003000\t0x80004000\tone\thigh\n")
        self.assertEqual(units.retail_ranges(table), {"one": {".text": (0x80003000, 0x80004000)}})
        splits = self.write("splits.txt", "Sections:\n\t.text type:code\n\ngame/units/one.cpp:\n\t.text start:0x1 end:0x2\n\nlibc/a.c:\n\t.text start:0x2 end:0x3\n")
        self.assertEqual(units.game_sources(splits), ["game/units/one.cpp"])

    def test_only_small_data_is_padded(self):
        self.assertEqual(unit.aligned_end(".sdata", 0x80405764), 0x80405768)
        self.assertEqual(unit.aligned_end(".sdata", 0x80405768), 0x80405768)
        self.assertEqual(unit.aligned_end(".sbss", 0x80405764), 0x80405764)


class Differences(unittest.TestCase):
    def test_long_lists_are_covered_completely(self):
        theirs = [str(i % 7) if i % 3 else f"unique {i}" for i in range(6000)]
        ours = [*theirs[:900], "new", *theirs[903:4000], *theirs[4001:]]
        changed = []
        at = (0, 0)
        for tag, i, i2, j, j2 in unit.differences(theirs, ours):
            self.assertEqual((i, j), at)
            at = (i2, j2)
            if tag == "equal":
                self.assertEqual(theirs[i:i2], ours[j:j2])
            else:
                changed.append((theirs[i:i2], ours[j:j2]))
        self.assertEqual(at, (len(theirs), len(ours)))
        self.assertEqual(changed, [(theirs[900:903], ["new"]), (theirs[4000:4001], [])])


class Crash(unittest.TestCase):
    def test_half_a_file_for_the_assembler_is_a_crash_and_an_error_is_not(self):
        crash = 'First pass...\nZ:\\tmp\\actC96F.TMP(29232) : error: Missing / misplaced comma, " fsubs 1"'
        self.assertTrue(unit.has_crashed(crash, Path("none.o")))
        self.assertFalse(unit.has_crashed("src/game/a.cpp:16: redefinition of `int Bool(int)'", Path("none.o")))


class Items(unittest.TestCase):
    def texts(self, content, cuts=(), pointers=None):
        return [(item.at, item.text) for item in unit.Report.items(None, content, 0, list(cuts), pointers or {})]

    def test_strings_numbers_and_the_conversion_constant(self):
        self.assertEqual(self.texts(b"text\0\0\0\0" + struct.pack(">fI", 0.5, 7) + b"\x43\x30\0\0\x80\0\0\0"), [
            (0, '"text"'), (8, "0.5f"), (12, "7"), (16, "(double) magic of int to float"),
        ])

    def test_pointers_are_shown_by_their_target(self):
        self.assertEqual(self.texts(b"\0\0\0\x10\0\0\0\0", pointers={0: "-> Shape__Area"}), [(0, "-> Shape__Area"), (4, "0")])

    def test_numbers_that_look_like_a_text_are_numbers(self):
        self.assertEqual(self.texts(struct.pack(">f", 2.0), cuts=[0]), [(0, "2f")])
        self.assertEqual(self.texts(struct.pack(">fI", 0.9, 0), pointers={4: "-> Shape__Area"}), [(0, "0.899999976f"), (4, "-> Shape__Area")])


@unittest.skipUnless(RETAIL.is_file() and COMPILER.is_dir() and WIBO.is_file(), "needs main.dol and the compiler")
class ConvertedUnit(unittest.TestCase):
    def run_unit(self, *args):
        return subprocess.run([sys.executable, "tools/match/unit.py", *args], cwd=PROJECT, capture_output=True, text=True, check=False)

    def test_converted_unit_is_equal(self):
        result = self.run_unit("fmv_queue")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_members_of_a_struct_without_symbols_are_cut_on_both_sides(self):
        result = self.run_unit("renderer", "--section", ".data")    # farZ of gDisplay, 190.0f, looks like the text "C>"
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_missing_string_and_its_place_are_reported(self):
        with tempfile.TemporaryDirectory(prefix="unit-test-") as tmp:
            source, output = Path(tmp) / "a.cpp", Path(tmp) / "a.o"
            text = (PROJECT / "src/game/units/fmv_queue.cpp").read_text(encoding="utf-8")
            source.write_text(text.replace('#include "game/inline/new.h"\n', ""), encoding="utf-8")
            self.assertEqual(unit.compile_source(source, output), "")
            result = self.run_unit("fmv_queue", "--object", str(output))
        self.assertEqual(result.returncode, 1)
        self.assertRegex(result.stdout, r'retail 0x8037FFCC  "bad_alloc"')


@unittest.skipUnless((PROJECT / "objdiff.json").is_file() and (PROJECT / "build/G2FE78/report.json").is_file(), "needs a matching build")
class LinkedInputs(unittest.TestCase):
    def test_data_including_anonymous_bytes_and_padding(self):
        # objdiff stops at the last visible symbol. Also compare the rest of each section.
        for unit_config in json.loads((PROJECT / "objdiff.json").read_text(encoding="utf-8"))["units"]:
            original = Object((PROJECT / unit_config["target_path"]).read_bytes())
            compiled = Object((PROJECT / unit_config["base_path"]).read_bytes())
            for section in sn_sda.DATA_SECTIONS:
                with self.subTest(unit=unit_config["name"], section=section):
                    expected = original.content(section) if section in original.sections else b""
                    actual = compiled.content(section) if section in compiled.sections else b""
                    # The linker may add zero alignment bytes between files.
                    self.assertEqual(actual.ljust(len(expected), b"\0"), expected)


@unittest.skipUnless(RETAIL.is_file() and (PROJECT / "build/G2FE78/sda/src/libsn").is_dir(), "needs a matching build")
class LocalBranches(unittest.TestCase):
    def test_assembled_branches_match_the_disc(self):
        # objdiff can treat two destinations outside the current function as equal.
        disc = sn_sda.Dol(str(RETAIL))
        for name in ("crt0", "ppcdown", "fileserver", "proview"):
            section = ".init" if name == "crt0" else ".text"
            start = sn_sda.split_starts(str(PROJECT / "config/G2FE78/splits.txt"), f"libsn/{name}")[section]
            obj = Object((PROJECT / f"build/G2FE78/sda/src/libsn/{name}.o").read_bytes())
            relocated = {
                offset for i, h in enumerate(obj.elf.sections)
                if h[1] == sn_sda.SHT_RELA and h[7] == obj.sections.index(section)
                for offset, _, _ in struct.iter_unpack(">IIi", obj.elf.contents[i])
            }
            code = obj.content(section)
            for offset in range(0, len(code), 4):
                # PowerPC conditional and unconditional direct branches.
                if code[offset] >> 2 in (16, 18) and offset not in relocated:
                    self.assertEqual(code[offset:offset + 4], disc.read(start + offset, 4), f"{name} at {start + offset:#x}")


if __name__ == "__main__":
    unittest.main()
