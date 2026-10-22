# Memory model for the native port

Decision: **guest memory** (a flat big-endian GameCube address space owned by the port, accessed through a thin shim), keeping the
decompiled code's `F(T, p, off)` / `char*` style. Typed host structures come later, per subsystem, where they pay for themselves.
Evidence below is from an experiment run on this Mac (arm64, Apple clang), not from reasoning alone.

## What the code looks like (3,871 files in `src/game` at `first-build`)

Crude pattern counts (heuristic regexes, so treat as ±10%):

| pattern | files | consequence |
|---|---:|---|
| uses `F(T, p, off)` raw-offset access | 2,062 | class layout is *not* known, only offsets |
| no virtual / typed struct / `Vec3f` / `new` / varargs / raw cast at all | 2,343 (60%) | mechanical transform is enough |
| `struct` with int/float/pointer members | 861 | layout must become BE/32-bit |
| `virtual` (host vptr cannot have the guest layout) | 569 | needs guest-vtable dispatch |
| `Vec3f`/`Quat` | 344 | members are host floats; need BE view or by-value copies |
| `new`/`delete` | 262 | allocator must hand out guest addresses |
| raw `*(T*)` casts | 29 | hand fix |
| `va_list` | 7 | GCC 2.95 ABI by hand |

Because most objects are accessed by offset, a typed host-structure port first needs every class reconstructed (names, member types, sizes).
That is the same work as finishing the decompilation of those classes, so it cannot be the way to the first screen.

## Options

**A. Guest memory (chosen).** One block of host memory holds MEM1 (24 MB, 0x80000000) plus the 12 MB VM heap the game maps at
0x7E000000 (found while tracing the boot; see boot_path.md). All game "pointers" are guest addresses; code reaches them through helpers.
- (+) Offsets, sizes and pointer fields stay exactly as decompiled, so Matching/Equivalent code ports without reconstructing classes.
- (+) Only model in which not-yet-decompiled functions can keep running: a PowerPC interpreter (or later a recompiler) works on the same
  memory, so a host function can call an assembly function and the reverse. The boot trace in this branch is that architecture in prototype form
  (`tools/port/dolemu.py` + `hle.py`). With typed host structs this hybrid is impossible, and 546 of the game functions on the traced boot path alone
  are still assembly.
- (+) Asset loaders and DVD data need no endian conversion pass, the data is used as read (big-endian) behind `Ref<T>`.
- (-) Every scalar access pays a byte swap and a pointer conversion (negligible next to GX; only matters for hot math, which can be converted).
- (-) Source edits where code is not offset-style (typed structs, virtual classes, `Vec3f` members).

**B. Typed host structures.** Native layout, native pointers, `std::` containers. Best end state and fastest, but needs the full class
reconstruction first, breaks the interpreter hybrid, and pointer fields in loaded assets (the `.dbl` etc. files are big-endian blobs, with offsets
or pointers inside that we have not catalogued) need explicit relocation. Not viable before the first screen; fine per subsystem later
(e.g. the vector/matrix math, which is already clean).

**C. Hybrid, which is where A leads.** Guest memory first; convert a subsystem to typed host structures only when it is fully decompiled and its
boundary (a handful of entry points) is the only place guest memory is touched. Typed code converts at the edge with the same `Ref`/`gptr` helpers.

**D. Static recompilation of the whole DOL** (DolRecomp/gcrecomp, see the research report). Needs the same guest-memory model, so A does not
close this door; it is also how the unfinished remainder could be covered later if an interpreter turns out too slow.

## The proof: ten (really eleven) decompiled functions built for this Mac

`tools/port/gmtest/` (all committed; `python3 tools/port/gmtest/gmtest.py [--trials N] [FN...]`, mutation check `tools/port/gmtest/mutate.sh`).

How it works
1. `xform.py` rewrites `src/game/fn_X.cpp` mechanically: drops the unit's own `F` macro, turns each `extern T lbl_XXXXXXXX` into a macro that is a
   typed view of guest address 0xXXXXXXXX, and generates stubs for every `fn_XXXXXXXX` callee and an entry wrapper.
2. `gm.h` is the shim (128 lines): `Ref<T>` (byte-swapping proxy returned by `F()`), `gptr<T>`/`Be<T>` for layout structs, `BeArr<T>` for scalar
   arrays, `to_guest()/from_guest()` for pointers, `gvcall()` for virtual calls through the **guest** vtable (GCC 2.95 layout: 8-byte header,
   entry = s16 delta + u32 function address).
3. The reference is the original PowerPC code run from the real `main.dol` image in `dolemu.py`. For each of 200 random trials per function it
   records: return value, every call out of the function (target + arguments, with deterministic or chosen return values), and the full diff of
   guest memory (24 MB compared byte for byte, stack excluded).
4. The host build (`clang++ -O2 -fno-strict-aliasing -ffp-contract=off`) starts from the same memory image, replays the recorded callee answers,
   and must produce the same call sequence, arguments, return value and memory diff.

Results: **11/11 functions, 200/200 trials each, 0 differences.**

| function | what it exercises | source edits |
|---|---|---|
| fn_8000FBA0 | 4x4 float matrix copy through `float*` | none |
| fn_80052DA4 | 20 int stores, pointer stores of global addresses, `strcpy` | none |
| fn_80055420 | `memset`, byte/float/int stores, `extern const float[]` read | none |
| fn_8003C8D8 | float compare/subtract via `F(float)`, two callees | none |
| fn_8003C968 | switch, float global array, float arguments to callees | none |
| fn_8003C2E8 | constructor, global vtable address store, loop of member ctor calls | none |
| fn_80053F78 | constructor, float global, three callees | none |
| fn_801BF868 | pointer fields, conditional callees | none |
| fn_801B9AC8 | typed struct (`LH` list header) on a global, callee returning a node | 8 lines: `LH` members become `gptr`/`be32` |
| fn_801C33E8 | virtual call | 4-line override: `gvcall<void>(v, 4, 1)` |
| fn_80070FA0 | virtual call through a global `Heap*` | 8 lines: `gvcall<char*>(heap, 0xc, 18, size)` |

Does the harness fail when it should? Eight deliberately wrong versions (constant changed, wrong vtable slot, wrong callee in one switch case, `-=`
turned into `+=`, one matrix element, a callee argument, `+1` turned into `+2`, no byte swap) were all reported as failing (10-100% of trials,
whichever the mutation touched). With the byte swap removed the host code also crashes through the garbage pointers.

### What the shim cost
- Shim + transformer + harness + driver: ~600 lines of new code (gm.h 128, xform.py 134, main.cpp 115, gmtest.py 229). The interpreter and SDK stubs it
  reuses are another ~1,150 lines (dolemu.py, hle.py), written for the boot trace.
- Host build: 0.6 s per function (own executable each).
- Source edits: 8 of 11 functions needed none. The three that did are exactly the pattern counts above (typed struct, virtual).
- Extrapolation from the table at the top: about 60% of the decompiled files should go through the transformer unchanged; the other ~40%
  (virtual/typed struct/Vec3f/new) need a hand edit of a few lines each, or a shared type (`Vec3f` once, `Heap`/`Pool` once) fixed in a header.

### What broke (each of these cost time, and each will recur)
1. **A guest address cannot be a host pointer on Apple Silicon.** First design was identity mapping (mmap MAP_FIXED at 0x80000000 so a guest
   address *is* a valid `char*`, no conversions). The kernel kills any arm64 macOS executable linked with a small `__PAGEZERO` (exit 137), so the
   low 4 GB cannot be mapped; iOS is the same. (Linux/Android arm64 would allow it, but a design that works on one platform only is a trap.)
   Fix: base-relative pointers: `GM(a) = gm_mem + (a - 0x80000000)`, `to_guest/from_guest` at every store/load of a pointer into guest
   memory and at every call out. Consequence to remember: **a host pointer that is not inside guest memory (a local struct, a string literal)
   must never be stored into guest memory**; the original code does this freely with stack objects and literals only where the callee copies
   immediately, so each such site needs a look. `to_guest()` should assert in debug builds.
2. **Pointers are 4 bytes in the guest, 8 on the host.** Any struct with a pointer member (the `LH` list header) has the wrong layout until the member
   is a `gptr<T>`. `F(T*, ...)` is fine (it reads 4 bytes).
3. **Host vtables.** `struct V { char pad[4]; virtual ...}` has a host vptr of 8 bytes at an ABI-chosen place, not the guest's `vptr at +4` with
   delta/pfn entries. Every `virtual` class used on guest-resident objects must dispatch through the guest vtable. In the port `gm_call()` resolves the
   function address to a decompiled host function if one exists and otherwise to the interpreter; the vtable *contents* stay big-endian guest data.
4. **Globals.** `extern int lbl_804055B0;` would be a host symbol; the transformer turns each into a view of the right guest address and the element
   type decides the shape (`Ref<T>`, `BeArr<T>`, struct pointer). A scalar array read as `lbl[0]` on a plain `float*` would silently read
   byte-swapped data: only the `BeArr` rewrite makes it right. Copies (`d[i] = s[i]`) survive unconverted only because they move bits.
5. **libc prototypes.** The sources declare `void* memset(void*, int, unsigned int)`; on the host `size_t` is 64-bit, so the declaration conflicts
   with `<string.h>`. The transformer drops them. Same for any `unsigned long` assumption.
6. **`char` signedness.** ProDG's `char` is signed (CLAUDE.md). Apple arm64 clang agrees, **Android arm64 does not** (unsigned by default): build the
   game code with `-fsigned-char` there.
7. **Floats.** The original is `-ffast-math` with fused multiply-add; the host build uses `-ffp-contract=off`. The harness compares floats with a
   1e-6 relative tolerance; every case here was bit-exact anyway. Functions feeding sin/cos with large angles may differ in the last bit; check
   them when they come up (CLAUDE.md already documents the association-order issue on the PPC side).
8. **Strict aliasing.** The build uses `-fno-strict-aliasing`; the decomp style (casts between struct and `char*`) is not safe without it.
9. **The existing matching tools could not host the check.** `tools/match/ppcdiff.py` runs the original asm against the ProDG-*compiled* object
   inside its own text interpreter; it cannot execute host code, and `ppcemu.py` is a 110-line single-function float helper. The reference run here uses
   the new whole-program `dolemu.py` instead (same idea as ppcdiff: random inputs, stubbed callees, compare calls/memory/return). It is validated
   by the fact that it runs the real game's own checksummed decompression (Jenkins hash + zlib inflate of the font blob) correctly and by the mutation
   test above. I also tried to cross-run `ppcdiff.py` on these functions, but its ProDG compile step (wibo) hung on this machine during the session
   (uninterruptible wait, also seen in the other worktrees), so no ppcdiff numbers are reported.

## Rules for code that goes into the port build
- Pointers into guest memory are only stored via `Ref<T*>` / `gptr<T>`. Pass pointers to the SDK shim as guest addresses.
- No host `virtual` on anything that lives in guest memory; use `gvcall`. Host-only helper classes may keep host virtuals.
- Layout structs use `Be<T>`/`gptr<T>`; scalar arrays in guest memory use `BeArr<T>`.
- Compile with `-fno-strict-aliasing -fsigned-char -ffp-contract=off` (revisit contract for speed).
- The guest block should be one reservation covering 0x7E000000-0x81800000 (56 MB virtual, lazily committed) so the VM heap and MEM1 share a base.
- The decomp sources stay the source of truth: the transformer runs at build time; hand overrides live in the port tree and are listed in a
  manifest so decomp contributors know a unit has a port variant.
