# Overrides that verify but break the running game (disabled)

`tools/port/ddmin.py N --enabled` bisects the enabled set against the scripted route (must reach the first level, >2e9 emulated instructions at frame 5000).
Disabled functions are listed here AND in `runtime/overrides_disabled.txt` (read by the runtime in every mode, so the verifier and plain `--overrides` never install them; `hybrid_all.sh` regeneration keeps them off).

| function | symptom | cause | for decomp contributors |
|---|---|---|---|
| fn_802BB9C0 | host crash: bad read 02FFFFFF in fn_80322D50 (frame 1180) | passes `struct Color {u8 r,g,b,a}` BY VALUE to fn_80322D50. The guest ABI (GCC 2.95 SVR4) passes small structs by address in a register; the generated call stub passes the 4 bytes as the integer, so the callee dereferences the colour. Live verification does not see it because the callee is stubbed. | pass colours as `unsigned` (or `Color*` to a guest scratch copy) instead of by-value structs; the generator should reject by-value struct arguments to callees (todo). |
| fn_8029EBE8 | live verify FAILED (2 bytes differ at 8040630A) | unexplained difference in a sprite-batch function; call sequence through stubs differs from the original. Kept disabled by verification itself. | check order/arguments of the fn_802B1920/fn_802B22BC calls under ppcdiff with --verbose. |
| fn_8029AA88 (with fn_8020E088 + fn_802B209C) | warp to ST1D1 (`--goto-level`), ~270 frames later: HALT bad read of a float used as a pointer in the heap free path (fn_801BD404 via fn_801BAFD4); any two of the three are fine | NOT a wrong result: every call of all three verifies bit-exact (RAM and r3), and each alone leaves RAM identical to the interpreter apart from dead stack. A host override does not write the callee's dead stack frame, so garbage the original leaves below r1 differs, and some game code reads uninitialised stack (as ppcdiff's PPC_ACCEPT note says for fn_8006B48C). The changed garbage steers the heap allocator down a different path (heap pointers differ by frame 3150) and later a stale pointer is freed. | decomp contributors: initialise locals the original leaves uninitialised... or tell me which function reads them; found by tools/port/ddmin.py with DD_HALT=1 (3 functions, 60 min). The draw function was disabled because it is the least valuable of the three. |
| fn_802B39F8 (found 2026-10-04) | black ground in many levels (the in-game light map, rendered to the EFB and copied to a texture, was cleared to black) | passes `Color` BY VALUE to GXSetCopyClear (fn_80320FE0): same ABI class as fn_802BB9C0 | fixed in the generator: xform.py now refuses any function whose own or callee prototype takes a unit-defined struct by value (xform-fail "takes struct X by value"), so none of this class can be enabled. 10 more functions dropped out of the native set (273 enabled after the change). Decomp agents: pass colours as `unsigned`/`const Color*` or keep the struct by value only where the callee is also decompiled. |
| fn_8004671C | live verification HALT (executes the thread-exit sentinel 0x80000004) | memory-card task body: ends with fn_801BC1C4 (end task), which terminates the guest thread; the verifier runs every function twice (host + original) so a function that exits the thread cannot be checked | keep native only if the generator learns "calls a thread-exit function": disabled via runtime/overrides_disabled.txt |
| fn_80049440 | live verification HALT (sentinel executed) | calls fn_801BC184 (task wait / yield): the guest thread blocks inside the host function; the verifier's run-twice protocol cannot handle a function that suspends the thread | the generator should reject callees that block (wait/sleep/yield: fn_801BC184, OSSleepThread, OSYieldThread...); disabled via runtime/overrides_disabled.txt |
| fn_802B86B0, fn_802B742C | live verification never finished: the host version (or the original in a state the host run had left) spun forever (list walk / repeated-subtraction loop) | both are tiny loops over guest structures; the host copy read a cell with the wrong byte order or width in the verification snapshot state | the verifier now aborts a host run after 3 s (SIGALRM guard) and reports "host version crashed or hung"; both functions are disabled until the source layout is re-checked |
| fn_80236DB8 + fn_80236EDC (2026-10-13; also affects fn_802377A8, fn_80237668) | the player's crash at 13:54 (~f69690, 60 fps): SIGSEGV at host 0x100000210 in host_fn_80236EDC reading `*p` (guest p = 0x210) | NOT a null the original tolerates: `BeArr<T>` stepped `sizeof(T)` bytes, 8 for a pointer element on the host, so native fn_80236DB8 read `lbl_803A81F4[2 * b]` (the per-mesh vertex arrays, 256 guest pointers indexed by record byte 0x1F) instead of `[b]`, got a NULL entry and passed NULL + 44 * 12 = 0x210 on. The two centroid functions index the same table. Fixed in tools/port/gmtest/gm.h (guest stride: 4 for pointers). Also: from_guest/to_guest now fold the low physical alias (0x0..0x017FFFFF) and the uncached mirror onto MEM1 as GuestMem::canon does, and NULL + offset round-trips, so native code reads what the original reads there. Tests: `tools/match/hostdiff.py fn_80236EDC fn_80236DB8 fn_802377A8 fn_80237668` (targeted setups; the old headers segfault or fail 62/100, the new pass 100/100). | fn_80236EDC / fn_80236DB8 removed from the app's enabled list (aot_app34, 2026-10-13 14:04); re-enable all four only from a build with the fixed headers that passes the 60 fps suite |

<!-- AUTO-GENERATED BELOW (tools/port/bad_report.py) -->

## Failed live verification (2026-10-05): 144 functions

Each host version was run next to the original machine code on the live game (same RAM snapshot) and differed. Grouped by symptom; the first column lists the functions, the detail is in `build/port/hybrid_verify.tsv` (not committed).

* **N bytes differ (first X)** (62): fn_800330A4 fn_8003AB84 fn_8003C968 fn_8003CA38 fn_8003CC08 fn_80052DA4 fn_80053B90 fn_80053D18 fn_80055868 fn_80055F20 fn_80068928 fn_80069F40 fn_8006D18C fn_80070E4C fn_8007177C fn_80093D68 fn_801AEE5C fn_801B99AC fn_801B9E58 fn_801BC8D4 fn_801BF5C4 fn_801BFEA8 fn_801CB398 fn_801CDC3C fn_801CDC88 fn_801CE3A8 fn_801CE824 fn_801D59D4 fn_801E1C9C fn_801E1E04 fn_801E1E30 fn_80204A04 fn_8020B538 fn_8020FA64 fn_8020FD74 fn_80210F9C fn_8021CF54 fn_802323FC fn_80237904 fn_8023BF5C fn_8026648C fn_80273BEC fn_802760C4 fn_802809E4 fn_80281F08 fn_80299138 fn_80299188 fn_802AB650 fn_802AC4EC fn_802ACB30 fn_802AEC24 fn_802B8F4C fn_802BBE14 fn_802BC950 fn_802BCDF0 fn_802CE21C fn_802D11D8 fn_802D3EEC fn_802D44E0 fn_802DCB94 ...
* **host version crashed or hung (bad pointer / no return within N s)** (41): fn_8003CD40 fn_8003CE3C fn_8003CF38 fn_8003D034 fn_8003D130 fn_8004436C fn_800443E8 fn_8005F440 fn_801AC300 fn_801AEB84 fn_801B5270 fn_80232068 fn_8025BD14 fn_8025BDD8 fn_8025D044 fn_8025D734 fn_80272310 fn_80278358 fn_802808FC fn_8029BA24 fn_802A5A0C fn_802AA240 fn_802C722C fn_802C7518 fn_802C87BC fn_802C8A1C fn_802CD75C fn_802CEA2C fn_802CEB14 fn_802CEB50 fn_802CF1E4 fn_802D24E4 fn_802D259C fn_802D2CB8 fn_802D3024 fn_802D5EA8 fn_802D6DF4 fn_802D6F8C fn_802D70F4 fn_802D8550 fn_802D896C
* **callee call count differs (orig N, host N)** (29): fn_800F48C8 fn_801BFBC8 fn_801E8554 fn_8021467C fn_802351B4 fn_80268614 fn_802686CC fn_8026880C fn_8026F704 fn_80272D24 fn_8027389C fn_802756BC fn_8027585C fn_802776E0 fn_80281F58 fn_80284200 fn_8028AA0C fn_8028B854 fn_8028BA6C fn_8028BC3C fn_8029901C fn_8029A404 fn_8029BAC8 fn_8029E9D4 fn_802A080C fn_802C4864 fn_802D21F8 fn_802D6380 fn_802EBEB8
* **host threw: bad write X** (3): fn_80055E38 fn_80264854 fn_802685BC
* **host threw: bad read X** (3): fn_801C34A4 fn_802AFDE8 fn_802D6D6C
* **call #N to X float arg fN orig N host N** (3): fn_8020F15C fn_802B9D70 fn_802BA0AC
* **host threw: unimplemented opcode N at X** (2): fn_8006A754 fn_801B7784
* **original did not return** (1): fn_80056A40

## Not generated at all (scan result): ok 5973, typed-memory 920, compile-fail 291, xform-fail 107, external-symbol 97, unresolved-lbl 4

* xform-fail (34): vtab twin: data members besides char pad[]
* external-symbol (33): N,N,N,N,N,N,N,lbl_N
* external-symbol (31): N,N,N,N,N,N,N,lbl_NCN
* external-symbol (10): N
* xform-fail (8): callee N takes struct Color by value (the guest ABI passes it by address; not bridged)
* external-symbol (8): N,N
* xform-fail (7): new/delete expression the rewriter does not handle
* xform-fail (7): callee N has more than N integer or N float arguments (stack float arguments are not bridged)
* xform-fail (5): vtab twin: virtual Get returns VecNf
* unresolved-lbl (4): N (declared in a header)
* xform-fail (4): vtab twin: virtual VN returns VecNf
* external-symbol (4): N,N,N,N,N,N,N,lbl_NA
* xform-fail (4): function takes struct Pr by value (not bridged)
* xform-fail (4): vtab twin: virtual SN returns VN
* external-symbol (3): N,N,N,N,N,N,N,lbl_ND
- 801B6E0C: level ST1N4 diverges from the overrides-off run (position, bisected from random input); 8020F15C: levels ST1RR1 and ST2RR3 diverge. Both passed live verification.
- 801E4F90 + 801FC19C (together): level ST1D2 diverges from the overrides-off run.
- 80232AB4: crashes (garbage pointer) when run as an enabled override in L_ST1D1; found by verify_states.sh
- 80186460: crashes (garbage pointer) when run as an enabled override in L_ST1D1; found by verify_states.sh
- 802462AC: crashes (garbage pointer) when run as an enabled override in L_ST1D1; found by verify_states.sh
- 802503A4: crashes (garbage pointer) when run as an enabled override in L_ST1D1; found by verify_states.sh
- 8005F7C0: crashes (garbage pointer) when run as an enabled override in tape; found by verify_states.sh
- 8004246C: crashes (garbage pointer) when run as an enabled override in tape; found by verify_states.sh
- 801C0258: forwards to fn_80273724 (file loader, may not return the normal way); breaks the real run (halt at frame 540 of the tape) although it passes live verification
- 801C02F8: forwards to fn_80273724 (file loader, may not return the normal way); breaks the real run (halt at frame 540 of the tape) although it passes live verification
- 80273690: forwards to fn_80273724 (file loader, may not return the normal way); breaks the real run (halt at frame 540 of the tape) although it passes live verification
- 80273724: forwards to fn_80273724 (file loader, may not return the normal way); breaks the real run (halt at frame 540 of the tape) although it passes live verification
- 801B7C98: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification
- 80086AF4: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification
- 80018380: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification
- 8002485C: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification
- 80018D18: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification
- 80034200: breaks the smoke test (boot / tape replay / level warp / tape end position) although it passed live verification
- 801C02F8 (halt at 801BA0F0 right after the memory-card prompt, real clock, card on or off): the committed enabled list still contained it (and 9 other disabled entries) and a launcher copy without the current overrides_disabled.txt ran it. Fixed: runtime/overrides_enabled.txt no longer contains any disabled entry (smoke_par asserts it); the fn_80273724 forwarder family is the cause: for the fix-up agent, these forward to the file loader and break the allocator state when run natively.
- 80163DAC: crashes (garbage pointer) when run as an enabled override in L_ST1D3; found by verify_states.sh
- 80058400: crashes (garbage pointer) when run as an enabled override in menu_options7; found by verify_states.sh
- 802D9C94: crashes (garbage pointer) when run as an enabled override in menu_options7; found by verify_states.sh
- 8004C938: crashes (garbage pointer) when run as an enabled override in menu_options7; found by verify_states.sh
- 800B8D04: passes fewer arguments to fn_800D7AF4 than it reads (f1 f2 f3 f4 set by the original caller, not by the native one); tools/port/proto_asm.py 2026-10-06
- 800C1FAC: passes fewer arguments to fn_801E8AE8 than it reads (f1 set by the original caller, not by the native one); tools/port/proto_asm.py 2026-10-06
- 80269F38: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 80269874: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 8013DD94: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 802C42DC: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 801AEB84: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 80099988: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 80267AA4: declared void, but it implements a virtual method whose int result the caller reads (8026907C in fn_8026900C, TAK2_VOIDRET); the original returns fn_80267DC0(o, 0)'s value. This was the f576 audio divergence of the pair 8026900C + 80267AA4 (2026-10-06)
- 80267AA4: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-06)
- 802627C4: declared void, but its result is read by native code (a typed host call; TAK2_VOIDRET in the overrides-ON gate's on_vs_off runs, 2026-10-06)
- 801E236C: declared void, but its result is read by native code (TAK2_VOIDRET, L_ST1D1 ON vs OFF, 2026-10-06)
- 801E2348: declared void, but its result is read by native code (TAK2_VOIDRET, L_ST1D1 ON vs OFF, 2026-10-06)
- 801C0A78: declared void, but its result is read by native code (TAK2_VOIDRET in the overrides-ON gate's on_vs_off, 2026-10-06)


## Re-test after the call-budget fix (2026-10-06 23:xx)
Blamed by bisection or a crash while native-to-guest calls were still cut off after 2M instructions (which abandoned long guest calls and could cause any of these); off the bad list until re-verified on cycle30:
  * 80293840: particle emitter update; overrides ON vs OFF on session_run1 (deterministic clock) the PICTURE diverges at f2729 (up to 5.9 in 48-cell means, runs of frames to f4549) with positions identical; ov_compare bisection of the 838 overrides that ran in f2723-2729 named it alone (2026-10-06). Also failed a probe since (host crash).
  * 80252904: world collide: its local mark record char M[0x14] stayed on the HOST stack and was linked into the guest pool list (pool+0x30 = M) -> truncated host address in guest memory, bad reads at ...FFC in the opening (f4788, ddmin). Converter fix (stack_locals: arrays that decay anywhere go to the guest stack, fix27); disabled until re-judged on the fixed conversion (2026-10-06)
  * 8026900C + 80267AA4 (pair; both Matching units, so a PORT-side difference): together native they change the audio loudness counter at f576 of docs/port/tapes/gate_route_qclock.t2rec (deterministic, reproducible; each alone matches OFF). Disabled pending call-level logging (2026-10-06).
  * 800F905C: sphere vs world push-out; with it native the picture differs from f3565 and Tak's position from f3708 (0.1 units) on L_ST1D1 (level state + docs/port/tapes/L_ST1D1_fuzz_qclock.t2rec, deterministic clock); ov_compare bisection of the 803 overrides of f3559-3565 named it alone (2026-10-06)
- 8016A880: declared void, but the original returns fn_8023D758's result (forwarder; CALLVAL) and a virtual caller uses it: L_ST1RR2 and L_ST2RR3 halt right after their state load with overrides ON (jump to 0x18, lr 80222A98); ring + ddmin named it alone (2026-10-07)
- 8012E9E0: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-07) [FIXER: the reader is fn_80111894 (State::Begin slot 7 stores r3 to pl+0x408); the original leaves a leftover callee pointer there, not a computed result: kept interpreted]
- 8003BDDC: experimental opening on cycle34 (2936-function list): HALT unimplemented opcode 0 at 801BA108 (f2092); make_experimental ddmin named it (2026-10-07)
- 8021912C: experimental opening on cycle34 (2936-function list): HALT unimplemented opcode 0 at 801BA108 (f2092); make_experimental ddmin named it (2026-10-07)
- 801E5EE8: all-on discovery on cycle50 (2026-10-10 22:20, corrected whole-list ddmin): minimal failing set {fn_801E5EE8} on L_FINAL and L_PLNTRM1A (crash at the state load) after FIXER's boot-crash fix; back on the list until it passes a level replay
- 802C06D8: crashes when run as an enabled override in L_FINAL; found by verify_states3.sh
- 801187FC: calls a guest callback (typedef Map) through a host function pointer = a jump into guest memory when chk is set (cycle <= 54 conversion; fixed by the GFnPtr typedef rewrite, cycle55+); off until re-verified on the fixed conversion
- 8021D2EC: calls a guest callback through a raw host function-pointer cast (fixed as PORT_FNAT, cycle56+); off until re-verified on the fixed conversion
- 80263AB8: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 802D406C: reads a host float's bits through *(S32*)& (big-endian cell type: byte-swapped bits); fixed in xform (plain type for host locals), off until re-verified
- 800F4D2C: fabs by *(U32*)&at &= 0x7fffffff on a host float (cell type: masks the wrong bit); fixed in xform, off until re-verified
- 802538AC: native NULL dereference (guest address 0x60) at boot in the cycle50 candidate (called from fn_80253468), after FIXER's GP(Nd) first fix; same signature as fn_80245E6C / fn_80246050 verification failures. Back on the list.
- 801150F4: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 802D5154: Widget::UpdateSprites; with it native the opening halts at f576-584 (bad read in fn_8029F578, set sprite quad) - named by make_experimental ddmin (cycle50 candidate) and by all-on (L_ST1N3). Its cycle<=58 conversion also read colour bits byte-swapped (fixed in cycle59+); off until re-verified and re-checked.
- 80113E44 + 80114FD8: with both native, L_ST1RR2 crashes at the state load (host_fn_8023D758 reads guest 9C000030 deep in a native chain from fn_80113E44); the pair was isolated by all-on ddmin on the same level and symptom; cycle50 candidate
- 802E6B4C + 8014F9D4: L_ST1D1 Tak's position differs by 0.1 from f3720 (cycle50 candidate, level_reach bisection); fn_802E6B4C has 30 fused multiply-adds in the original and was missing from the contraction list (fixed for cycle65+)
- 802A2C8C: picture differs slightly (1.02-1.10 vs tolerance 1.0) in L_ST1D2, L_ST1D3, L_ST2MJINT (cycle50 candidate, level_reach bisection)
- 80214814: L_DRMFORT picture differs (29) at f3799, position 0.1 at f4098 (cycle50 candidate, level_reach bisection)
- 80293840: particle emitter update; picture differs (1.04 at f4057) in L_ST1D2 again on the cycle50 candidate (level_reach bisection, 2026-10-11): back on the list
- 80132880: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 8013296C: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 80132B90: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 80133154: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 8013C2A4: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 8013C610: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-11)
- 80131DD0 + 80133728: camera follow-target latch + camera update; with BOTH native Tak's position becomes NaN at f2136 in the village during the opening (respawned at -50.7 27.6 37.6, never reaches the dream world); each alone is fine (cycle67 candidate, nan_bisect ddmin, 2026-10-11)
- 80182028: crashes when run as an enabled override in tape; found by verify_states3.sh
- 80181060: crashes when run as an enabled override in tape; found by verify_states3.sh
- 802BA708 + 802BA8E8 + 802BB590: matrix math beside fn_802BA698; with all three native the picture differs slightly from overrides OFF on session_run1 at f6019 (mean abs diff 1.12, tolerance 1.0); found by ov_compare --bisect-all on the whole-game AOT candidate's ON gate (2026-10-12); likely float contraction/rounding order
- 801188B0 + 8011DA3C: with both native the opening halts at f4002 (fn_80074D00 walks list nodes with garbage: bad reads 43300000 / 1B784804 / 417230B6); fn_8011DA3C links 0x14-byte pool marks into the pool's mark list (guest heap bookkeeping); each alone is fine (dd4002 ddmin, 2026-10-12)
- 801C0190: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-12)
- 801C0280: declared void, but the original returns a value the game reads (TAK2_VOIDRET in the experimental opening, 2026-10-12)
- 80058C80: crashes when run as an enabled override in L_ST2RAB; found by verify_states3.sh
