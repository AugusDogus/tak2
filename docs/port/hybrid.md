# Step 6: the hybrid build (decompiled functions running natively inside the live game)

**Latest (2026-10-04 morning): about 1,340 decompiled functions run natively in the real game and verify** (2,561 generated from 5,452 units; ~200 fail live verification, ~1,000 are not exercised by the routes). Verification is cumulative over the boot route and a walk through all 20 levels (`tools/port/verify_all.sh`, state in build/port/verify_state.tsv; a failure is final). The verifier compares RAM, r3/f1 and the direct callee calls; the generator refuses by-value structs, stack arguments, host locals that cannot live on the guest stack, and units that include the portable header but keep plain members. Virtual-slot classes (region B) run through the guest vtable (vtab twin). Disabled by hand: runtime/overrides_disabled.txt (see bad_overrides.md).

Status 2026-10-03 (after merging first-build, which had 32 newer commits / 521 files): **73 decompiled functions run as host code in the real game**, each one enabled only after a live differential check; with 53 of them on (before the merge), three screenshots
(title, main menu, intro cut-scene) are pixel-identical to the all-interpreted run (re-check with the 73 not repeated). The step is far from "every Matching/Equivalent function on the traced path":
that needs a typed guest-memory model (below), not more scripting.

## Pipeline (all in tools/port/, reproducible)
1. Candidates: functions called in the 80M-instruction boot trace (`build/port/all.tsv`) that have a `src/game/fn_*.cpp` unit: **476** (423 Matching + 53 Equivalent).
2. `hybrid_scan.py`: `gmtest/xform.py` makes a host unit (guest memory behind `gm.h`), then clang checks it. Result per function in `docs/port/hybrid_scan.tsv`:
   | status | count | meaning |
   |---|---:|---|
   | ok | 127 | builds, only byte-swapping access paths, no external symbols |
   | typed-memory | 219 | typed pointers/structs/`->`: the shim byte-swaps only through `F()`/`Ref`/`BeArr`; a typed deref reads native-endian bytes (first live run: `fn_801BD404` crashed on exactly that) |
   | compile-fail | 109 | transformer gaps (pointer-to-int casts, `memset` redeclarations, `section` attributes, unknown header types...) |
   | xform-fail | 13 | callee takes a function pointer (a host function cannot be handed to guest code) or no definition |
   | unresolved-lbl | 5 | a global declared in a shared header, not converted |
   | external-symbol | 3 | calls SDK functions by their real names (`DVDClose`...) |
   plus the "void forwarder" rule (a void function whose whole body is one call: the original returns the callee's result in r3, which assembly callers may use; this broke `fn_801C02A8`).
3. `gen_overrides.py --list build/port/hybrid_scan.tsv`: generates `runtime/generated/` (units, merged callee stubs that call back into guest code, invokers, registration,
   `host_override_addrs()/kinds()`); callee signature conflicts between units drop the later unit.
4. `tak2 --verify-overrides` (runtime/src/verify.h): wraps each override. For its first 2 calls it snapshots RAM (MEM1 + VM heap) and machine state, runs the HOST version
   (GX FIFO muted), restores, runs the ORIGINAL code for real, and compares return value (int/pointer/float; void functions' r3 is junk) and every byte of RAM except the dead stack.
   Pass twice -> enabled; any difference, a host exception or a non-returning original -> disabled for good. Calls made while a comparison runs are not themselves compared.
   Result of the 5,000-frame route (title, menus, intro, first level with stick input): **53 enabled, 8 failed, 66 not exercised enough** (called once or never); `runtime/overrides_enabled.txt` lists the 53,
   `docs/port/hybrid_verify.tsv` the reasons. Failures are all the typed-memory class that slipped through the filter (host threw bad read/write, 4-8 bytes of RAM differing).
5. `tak2 --overrides` runs exactly the enabled list.

## Why it stops at 53
The remaining decompiled code is written against the original struct layouts (`->`, typed pointers). A host build needs either (a) a transformer that rewrites every typed access to go
through big-endian accessors using the struct definitions, or (b) building the game's structs as real big-endian-layout classes (`be32<T>` fields). Both are a source-to-source job that
needs the C++ front end (clang AST), not regexes; it was not started. The 67 functions that pass the filter but are called fewer than twice would need a longer route.

## After merging first-build
`src/game` grew from 3,871 to 4,370 units. The trace list is the old 80M-instruction boot trace (1,157 called functions), now 963 of them decompiled. Scan: ok 212, typed-memory 342,
compile-fail 375 (292 are "unknown type name": the newer units define structs, i.e. the typed-memory class again), xform-fail 23, external-symbol 6, unresolved-lbl 5.
Generated 198 overrides; the 5,000-frame route enabled **73**, failed 17, left 108 under-exercised. The trace itself was not re-run on the merged tree (the DOL and the
interpreter are unchanged; only the candidate list depends on which functions are decompiled).
