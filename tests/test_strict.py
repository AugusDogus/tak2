#!/usr/bin/env python3
"""Tests for tools/match/strict.py: python3 tests/test_strict.py

Each test compares a source with a small "retail" DOL that is compiled from RETAIL below and
linked with GNU ld, so the expected addresses do not come from strict.py. A source that
differs from RETAIL only in what it refers to must not be reported as a match.
Set MATCH_PY to test another copy of the script.
"""

import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

PROJECT = Path(__file__).absolute().parent.parent
MATCH = Path(os.environ.get("MATCH_PY", PROJECT / "tools" / "match" / "strict.py"))
BINUTILS = PROJECT / "build" / "binutils"
GAME = "G2FE78"

DECLARATIONS = """
extern "C" { int first(int); int second(int); void sink(const void*); void run(int (*)(int)); }
extern int small_a, small_b, big_a[40], big_b[40];
struct Shape { int size; Shape(); virtual int area(); virtual int edge(); };
"""
RETAIL = DECLARATIONS + """
int small_a = 1, small_b = 2, big_a[40] = {1}, big_b[40] = {2};
int first(int a) { return a + 1; }
int second(int a) { return a + 2; }
void sink(const void*) {}
void run(int (*)(int)) {}

int call(int a) { return first(a) + 5; }
int call_both(int a) { return first(a) + second(a); }
int load_small() { return small_a; }
int load_big(int i) { return big_a[i]; }
int load_element() { return big_a[3]; }
int load_elements() { return big_a[3] + big_a[5]; }
float scale(float x) { return x * 1.5f; }
double scale_double(double x) { return x * 1.1; }
void text() { sink("retail"); }
void copy() { int v[3] = {7, 0, 9}; sink(v); }
int table(int i) { static const int values[4] = {3, 1, 4, 1}; return values[i]; }
const char* pointers(int i) { static const char* names[] = {"tak", "lok"}; return names[i]; }
int counter() { static int count; return ++count; }
int jump(int i) {
    static void* const labels[] = {&&a, &&b, &&c};
    goto *labels[i];
a:  first(1);
b:  first(2);
c:  return first(3);
}
Shape::Shape() { size = 3; }
int Shape::area() { return size * size; }
int Shape::edge() { return size * 4; }
template <class T> int twice(T a) { return first(a) * 2; }
int use_twice(int a) { return twice(a); }
static int callback_a(int a) { return a * 3; }
static int callback_b(int a) { return a * 5; }
void pass() { run(callback_a); }
void pass_other() { run(callback_b); }
int early(int a) { if (a) return 7; return 9; }
"""
SCRIPT = """SECTIONS {
  .text 0x80004000 : { *(.text) *(.gnu.linkonce.t*) }
  .rodata 0x80344B40 : { *(.rodata) }
  .data 0x80390900 : { *(.data) *(.gnu.linkonce.d*) }
  .bss 0x803BE9A0 : { *(.bss) *(COMMON) }
  .sdata 0x80404CE0 : { *(.sdata) *(.sdata2) }
  .sbss 0x80405B40 : { *(.sbss) *(.scommon) }
}"""


class MatchTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temporary = tempfile.TemporaryDirectory(prefix="tak2-test-")
        cls.root = root = Path(cls.temporary.name)
        for name in ("tools/match", "include", f"config/{GAME}", f"orig/{GAME}/sys"):
            (root / name).mkdir(parents=True)
        (root / "build").symlink_to(PROJECT / "build")
        shutil.copy(MATCH, root / "tools" / "match" / "strict.py")
        (root / "tools" / "prodg_cc.py").symlink_to(PROJECT / "tools" / "prodg_cc.py")

        (root / "retail.cpp").write_text(RETAIL)
        (root / "script.ld").write_text(SCRIPT)
        prodg = PROJECT / "build" / "compilers" / "ProDG" / "3.9.3"
        subprocess.run([sys.executable, root / "tools" / "prodg_cc.py", "--dir", prodg, "--wrapper",
                        PROJECT / "build" / "tools" / "wibo", "-o", root / "retail.o", "--", "-O2", "retail.cpp"], cwd=root, check=True)
        elf = root / "retail.elf"
        # ngcas puts local symbols after global ones, which ld rejects; objcopy sorts them.
        subprocess.run([BINUTILS / "powerpc-eabi-objcopy", root / "retail.o"], check=True)
        subprocess.run([BINUTILS / "powerpc-eabi-ld", "-e", "0", "-T", root / "script.ld", root / "retail.o", "-o", elf], check=True)

        header, body = bytearray(0x100), b""
        for i, (section, address) in enumerate(((".text", 0x80004000), (".rodata", 0x80344B40), (".data", 0x80390900), (".sdata", 0x80404CE0))):
            subprocess.run([BINUTILS / "powerpc-eabi-objcopy", "-O", "binary", "-j", section, elf, root / "section.bin"], check=True)
            data = (root / "section.bin").read_bytes()
            for base, value in ((0, 0x100 + len(body)), (0x48, address), (0x90, len(data))):
                struct.pack_into(">I", header, base + i * 4, value)
            body += data
        (root / "orig" / GAME / "sys" / "main.dol").write_bytes(header + body)

        cls.symbols = {}
        listing = subprocess.run([BINUTILS / "powerpc-eabi-nm", "-S", elf], check=True, capture_output=True, text=True).stdout
        for address, size, kind, name in re.findall(r"^(\w{8}) (\w{8}) (\w) (\S+)$", listing, re.M):
            cls.symbols[name] = (int(address, 16), int(size, 16), "function" if kind in "TtW" and int(address, 16) < 0x80344B40 else "object")

    @classmethod
    def tearDownClass(cls):
        cls.temporary.cleanup()

    def address(self, name):
        return self.symbols[name][0]

    def match(self, source, *pairs, named=(), sizes=None, extra="", aliases="", renamed=None, compiler_names=None):
        """Run strict.py; NAME or NAME=RETAIL_NAME selects a function, `named` is in symbols.txt."""
        (self.root / "config" / GAME / "ldscript.lcf").write_text(aliases)
        (self.root / "config" / GAME / "cxx_names.tsv").write_text("".join(f"{a}\t{b}\n" for a, b in (compiler_names or {}).items()))
        lines = []
        for name, (address, size, kind) in self.symbols.items():
            shown = name if name in named else f"{'fn' if kind == 'function' else 'lbl'}_{address:08X}"
            shown = (renamed or {}).get(name, shown)
            size = (sizes or {}).get(name, size)
            if size:
                lines.append(f"{shown} = .x:0x{address:08X}; // type:{kind} size:0x{size:X}\n")
        (self.root / "config" / GAME / "symbols.txt").write_text("".join(lines) + extra)
        (self.root / "unit.cpp").write_text(DECLARATIONS + source)
        arguments = []
        for pair in pairs:
            name, _, target = pair.partition("=")
            arguments.append(f"{name}={target if target.startswith('0x') else hex(self.address(target or name))}")
        run = subprocess.run([sys.executable, self.root / "tools" / "match" / "strict.py", self.root / "unit.cpp", *arguments], capture_output=True, text=True)
        return run.returncode, run.stdout + run.stderr

    def assertMatch(self, *args, **kwargs):
        status, output = self.match(*args, **kwargs)
        self.assertEqual(status, 0, output)
        self.assertNotIn("error", output)
        return output

    def assertDiffers(self, message, *args, **kwargs):
        status, output = self.match(*args, **kwargs)
        self.assertEqual(status, 1, output)
        self.assertRegex(output, message)
        return output

    # Named references

    def test_call(self):
        source = "int call(int a) { return %s(a) + 5; }"
        self.assertMatch(source % "first", "call__Fi", named=("first", "second"))
        self.assertDiffers("uses second", source % "second", "call__Fi", named=("first", "second"))
        self.assertDiffers("retail uses first", source % "second", "call__Fi", named=("first",))

    def test_call_by_automatic_name(self):
        source = 'extern "C" int fn_%08X(int); int call(int a) { return fn_%08X(a) + 5; }'
        self.assertMatch(source % ((self.address("first"),) * 2), "call__Fi")
        self.assertDiffers("the source uses fn_", source % ((self.address("second"),) * 2), "call__Fi")

    def test_unknown_name_is_reported(self):
        output = self.assertMatch("int call(int a) { return first(a) + 5; }", "call__Fi")
        self.assertIn(f"assumed first={self.address('first'):#010x}\n", output)

    def test_one_name_at_two_addresses(self):
        self.assertDiffers("several addresses", "int call_both(int a) { return first(a) + first(a); }", "call_both__Fi")

    def test_conflict_between_functions_blames_both(self):
        output = self.assertDiffers("several addresses", "int call(int a) { return second(a) + 5; } int call_both(int a) { return first(a) + second(a); }",
                                    "call__Fi", "call_both__Fi")
        self.assertNotIn("MATCH", output)

    def test_two_names_at_one_address(self):
        self.assertDiffers("several names", "extern int other[]; int load_element() { return other[3]; } int load_big(int i) { return big_a[i]; }",
                           "load_element__Fv", "load_big__Fi")

    def test_small_data(self):
        self.assertMatch("int load_small() { return small_a; }", "load_small__Fv", named=("small_a", "small_b"))
        self.assertDiffers("small_b", "int load_small() { return small_b; }", "load_small__Fv", named=("small_a", "small_b"))

    def test_large_data(self):
        self.assertMatch("int load_big(int i) { return big_a[i]; }", "load_big__Fi", named=("big_a", "big_b"))
        self.assertDiffers("big_b", "int load_big(int i) { return big_b[i]; }", "load_big__Fi", named=("big_a", "big_b"))

    def test_addend(self):
        self.assertMatch("int load_element() { return big_a[3]; }", "load_element__Fv", named=("big_a",))
        self.assertDiffers(r"big_a\+0x10", "int load_element() { return big_a[4]; }", "load_element__Fv", named=("big_a",))
        self.assertDiffers("several addresses", "int load_element() { return big_a[4]; } int load_big(int i) { return big_a[i]; }", "load_element__Fv", "load_big__Fi")

    # Data defined by the source

    def test_float(self):
        self.assertMatch("float scale(float x) { return x * 1.5f; }", "scale__Ff")
        self.assertDiffers(r"retail 3fc00000 \(1.5\)", "float scale(float x) { return x * 2.5f; }", "scale__Ff")

    def test_linker_script_alias(self):
        source = 'extern "C" int other(int); int call(int a) { return other(a) + 5; }'
        self.assertDiffers("the source uses other", source, "call__Fi", named=("first", "second"), aliases="    other = second;\n")
        output = self.assertMatch(source, "call__Fi", named=("first", "second"), aliases="    other = first;\n")
        self.assertNotIn("assumed", output)

    def test_compiler_made_names(self):
        # symbols.txt calls the vtable Shape__vtable; the compiler says _vt.5Shape
        source, renamed = "Shape::Shape() { size = 3; }", {"_vt.5Shape": "Shape__vtable", "sink": "sink_it"}
        output = self.assertMatch(source, "__5Shape", renamed=renamed)
        self.assertIn(f"assumed _vt.5Shape={self.address('_vt.5Shape'):#x}", output)
        output = self.assertMatch(source, "__5Shape", renamed=renamed, compiler_names={"_vt.5Shape": "Shape__vtable"})
        self.assertNotIn("_vt.5Shape", output)
        self.assertDiffers("the source uses _vt.5Shape", source, "__5Shape", renamed=renamed, compiler_names={"_vt.5Shape": "sink_it"})

    def test_double(self):
        self.assertMatch("double scale_double(double x) { return x * 1.1; }", "scale_double__Fd")
        self.assertDiffers("constant", "double scale_double(double x) { return x * 1.10000001; }", "scale_double__Fd")

    def test_padding_after_constant_is_not_compared(self):
        # Here 1.5f is followed by padding and a double; in retail by the next constant.
        source = 'extern "C" void ext(double); void before() { ext(9.0); } float scale(float x) { return x * 1.5f; } void after() { ext(8.0); }'
        self.assertMatch(source, "scale__Ff")

    def test_string(self):
        self.assertMatch('void text() { sink("retail"); }', "text__Fv")
        self.assertDiffers("'retail'", 'void text() { sink("retaiL"); }', "text__Fv")
        self.assertDiffers("constant", 'void text() { sink("retai"); }', "text__Fv")

    def test_initializer(self):
        self.assertMatch("void copy() { int v[3] = {7, 0, 9}; sink(v); }", "copy__Fv")
        self.assertDiffers("constant", "void copy() { int v[3] = {7, 1, 9}; sink(v); }", "copy__Fv")

    def test_table(self):
        source = "int table(int i) { static const int values[4] = {3, 1, %d, 1}; return values[i]; }"
        self.assertMatch(source % 4, "table__Fi")
        self.assertDiffers("values", source % 5, "table__Fi")

    def test_missing_initializer(self):
        self.assertMatch("int small_a = 1; int load_small() { return small_a; }", "load_small__Fv")
        self.assertDiffers("no initializer", "int small_a; int load_small() { return small_a; }", "load_small__Fv")
        self.assertDiffers("no initializer", "static int hidden; int load_small() { return hidden; } void set() { hidden = 1; }", "load_small__Fv")
        self.assertDiffers("differs", "int small_a = 9; int load_small() { return small_a; }", "load_small__Fv")

    def test_pointer_table(self):
        source = 'const char* pointers(int i) { static const char* names[] = {"tak", "%s"}; return names[i]; }'
        self.assertMatch(source % "lok", "pointers__Fi")
        self.assertDiffers("lok", source % "jib", "pointers__Fi")

    def test_label_table(self):
        source = """int jump(int i) { static void* const labels[] = {&&a, &&%s, &&%s}; goto *labels[i];
            a: first(1); b: first(2); c: return first(3); }"""
        self.assertMatch(source % ("b", "c"), "jump__Fi")
        self.assertDiffers("jump__Fi", source % ("c", "b"), "jump__Fi")

    def test_vtable(self):
        good = "Shape::Shape() { size = 3; } int Shape::area() { return size * size; } int Shape::edge() { return size * 4; }"
        swapped = good.replace("size * size", "size * 5").replace("size * 4", "size * size").replace("size * 5", "size * 4")
        self.assertMatch(good, "__5Shape", "area__5Shape", "edge__5Shape")
        self.assertDiffers("area__5Shape", swapped, "__5Shape", "area__5Shape=edge__5Shape", "edge__5Shape=area__5Shape")

    # Kinds of functions

    def test_linkonce_function(self):
        source = "template <class T> int twice(T a) { return %s(a) * 2; } int use_twice(int a) { return twice(a); }"
        name = next(n for n in self.symbols if n.startswith("twice__"))
        self.assertMatch(source % "first", name, "use_twice__Fi", named=("first", "second"))
        self.assertDiffers("uses second", source % "second", name, named=("first", "second"))

    def test_static_function(self):
        source = "static int callback_a(int a) { return a * 3; } static int callback_b(int a) { return a * 5; } void pass() { run(callback_%s); } void pass_other() { run(callback_%s); }"
        names = ("callback_a__Fi", "callback_b__Fi", "pass__Fv")
        self.assertMatch(source % ("a", "b"), *names)
        self.assertDiffers("callback_b__Fi", source % ("b", "a"), *names)

    def test_static_local_number_is_ignored(self):
        name = next(n for n in self.symbols if n.startswith("count."))
        source = "int other() { static int a, b, c; return a++ + b++ + c++; } int counter() { static int count; return ++count; }"
        output = self.assertMatch(source, "counter__Fv", named=(name,))
        self.assertNotIn("assumed", output)

    # Lengths and symbols.txt

    def test_tail_of_another_function(self):
        address, size, _ = self.symbols["early__Fi"]
        self.assertDiffers("no function", "int nine() { return 9; }", f"nine__Fv={address + size - 8:#x}")

    def test_wrong_size_in_symbols(self):
        source = "int call(int a) { return first(a) + 5; }"
        size = self.symbols["call__Fi"][1]
        self.assertDiffers("the rest is in retail too.*wrong size", source, "call__Fi", sizes={"call__Fi": size - 8})
        self.assertDiffers("retail goes on.*wrong size", source, "call__Fi", sizes={"call__Fi": size + 8})

    def test_duplicate_name_in_symbols(self):
        extra = f"call__Fi = .x:0x{self.address('early__Fi'):08X}; // type:function size:0x8\n"
        status, output = self.match("int call(int a) { return first(a) + 5; }", named=("call__Fi",), extra=extra)
        self.assertEqual(status, 1, output)
        self.assertIn("several addresses", output)

    def test_uncompared_functions_are_listed(self):
        output = self.assertMatch("int call(int a) { return first(a) + 5; } int extra() { return 1; }", named=("call__Fi",))
        self.assertIn("SKIP  extra__Fv", output)

    def test_wrong_instruction(self):
        self.assertDiffers(r"\+addi r3,r3,6", "int call(int a) { return first(a) + 6; }", "call__Fi")


@unittest.skipUnless((PROJECT / "orig" / GAME / "sys" / "main.dol").exists(), "needs the retail DOL")
class RealGameTest(unittest.TestCase):
    """Functions that are known to match the real game, and near misses."""

    def match(self, source, *pairs):
        with tempfile.TemporaryDirectory(prefix="tak2-test-") as directory:
            path = Path(directory) / "unit.cpp"
            path.write_text(source)
            run = subprocess.run([sys.executable, PROJECT / "tools" / "match" / "strict.py", path, *pairs], capture_output=True, text=True)
        return run.returncode, run.stdout + run.stderr

    @staticmethod
    def name(address):
        """What symbols.txt calls this address at the moment: the judge rejects any other name for a named address."""
        symbols = (PROJECT / "config" / GAME / "symbols.txt").read_text()
        return re.search(rf"(?m)^(\S+) = \S+?:0x{address:08X};", symbols)[1]

    def test_globals_and_calls(self):
        do, world, start = self.name(0x800058C4), self.name(0x80404F64), self.name(0x80146D00)
        source = """struct Sub { char pad[1044]; char* p; }; struct World { char pad[988]; Sub* sub; int pad2; int flag; };
            extern World* %s; extern "C" void %s(char*, int);
            extern "C" void %s() { Sub* s = 0; if (%s->flag) s = %s->sub; %s(s->p + 8, 20); }"""
        status, output = self.match(source % (world, start, do, world, world, start), f"{do}=0x800058c4")
        self.assertEqual(status, 0, output)
        self.assertNotIn("assumed", output)
        status, output = self.match(source % (world, start, "wrong", world, world, start), "wrong=0x800058c4")
        self.assertEqual(status, 1, output)
        self.assertIn(do, output)
        status, output = self.match(source % (world, "wrong", do, world, world, "wrong"), f"{do}=0x800058c4")
        self.assertEqual(status, 1, output)
        self.assertIn(start, output)

    def test_float(self):
        width, height = self.name(0x8004F3D0), self.name(0x8004F3E0)
        source = f'extern "C" {{ float {width}(float x) {{ return x * %s; }} float {height}(float x) {{ return x * 448.0f; }} }}'
        pairs = (f"{width}=0x8004f3d0", f"{height}=0x8004f3e0")
        self.assertEqual(self.match(source % "640.0f", *pairs)[0], 0)
        status, output = self.match(source % "512.0f", *pairs)
        self.assertEqual(status, 1, output)
        self.assertIn("(640)", output)

    def test_string(self):
        name = self.name(0x80084780)
        source = f'extern "C" const char* {name}() {{ return "%s"; }} float after(float x) {{ return x * 3.0f; }}'
        self.assertEqual(self.match(source % "Weapon", f"{name}=0x80084780")[0], 0)
        self.assertEqual(self.match(source % "Weapo", f"{name}=0x80084780")[0], 1)


if __name__ == "__main__":
    unittest.main()
