# Naming the unnamed GX / GD / MTX functions (plan step 1)

Result (tables: `gx_names.tsv`, `symbol_proposals.txt`, per-function Aurora status: `aurora_coverage.tsv`):

| range | functions | named before | named now |
|---|---:|---:|---:|
| GX 0x8031D000-0x80324848 | 158 | 33 | **110** (33 dtk + 62 by differential execution + 8 by link order + 5 by hand from recorded evidence + 2 by register-write signature) |
| GD 0x80324848-0x803279A8 | 22 | 0 | **18** (13 differential, 5 read from the machine code) |
| MTX projection builders, DCStoreRangeNoSync, ARGetBaseAddress/Size (outside those ranges) | 6 | 0 | 6 |

On the boot path (133 SDK entry points the trace calls, 80M instructions) unidentified functions went **72 -> 19**: 8 small GX/FIFO helpers,
5 audio (AX) functions, 2 CARD, 2 OS, 2 VM-library (`fn_803279A8`, `fn_80327F9C`, the 12 MB virtual-memory heap setup).
`symbol_proposals.txt` lists 101 `fn_XXXXXXXX = Name;` lines the decomp sessions can adopt; nothing was written to `config/G2FE78/symbols.txt`.

## Why the first idea failed
Aligning this DOL's unnamed functions against the function order of the 2004 SDK sources (`doldecomp/dolsdk2004`) gave names for 2 of 198:
this SDK build has fewer functions than the 2004 one, so the counts between named anchors disagree almost everywhere. Order is still useful as a
*constraint* (all 33 named anchors are monotone in the 2004 link order) and fills 8 more, but it cannot be the primary method.

## The method that worked: differential execution
`tools/port/gxref/build.py` compiles the 2004 SDK's GX, GD and MTX sources for the host (a dylib; the FIFO write macros are redirected into a capture
buffer; MW inline asm functions are replaced by C; two layout traps fixed: the SDK's `u32` is `unsigned long` = 64 bits on this host, and
`void* userData` inside `GXTexObj` is 8 bytes - both change struct and array layouts). `tools/port/gxident.py` then, for every unnamed function `T`
and every source function `C` with a compatible argument shape:
1. takes a snapshot of the game after it initialised GX natively (the SDK's own GX code runs in the interpreter behind a capturing FIFO),
2. for 8 trials draws arguments (bool parameters walk all combinations, enums 0-3, floats positive) and, from trial 2 on, a **random GXData state**
   (random shadow registers, identical on both sides: this is what separates getters and read-modify-write setters from do-nothing look-alikes),
3. runs `T` in the interpreter and `C` in the host library from identical state and compares the return value, every buffer argument, the whole
   GXData struct (~1,400 fields) and the exact FIFO byte stream (GD: the display-list bytes). Pointer words in the FIFO are normalised.
A function that agrees on all 8 trials, with an observable effect in at least 2, and with exactly one candidate, is `diff-exact`.
Crashes and hangs of the reference code under random arguments are expected (worker process, 4 s timeout, one retry on a fresh worker, then the
candidate is dropped).

Validation: with the corrected reference build, **all 8 anchors the harness could drive (functions already named in symbols.txt) were identified
correctly and uniquely, 0 wrong** (GXInit, GXGetTexBufferSize, GXInitTexCacheRegion, GXInitTlutRegion, GXInvalidateTexAll, GXLoadPos/Nrm/TexMtxImm; 25 other
anchors cannot be driven standalone: FIFO/interrupt/poke functions that talk to hardware registers). Earlier iterations produced false matches until
three harness bugs were fixed (float tolerance applied to integer words, "effect" judged against the wrong baseline, 64-bit `u32`); those runs were discarded.

## What is weaker
- `order`, `signal` and `manual` rows are inferences, not behavioural proofs; the note column says what each rests on.
- `diff-exact` equates behaviour with the *2004* source. This is an older SDK build; a function that differs in a branch the trials did not reach
  would still be reported. The 8/8 anchors suggest the GX layer changed little between the builds.
- By-value `GXColor` setters, texture-object functions with real texture state, hardware-poking functions and the FIFO set-up code cannot be
  driven by the harness; those are the remaining `unknown` rows (48 GX, 4 GD).
- Functions that exist only in this build (not in the 2004 sources) can never be matched.

## Also found
- The game does not call GX for vertex data: vertex submission is inline FIFO stores in game code (`gxprobe.py` records the store sites as `inline_<pc>`).
- GD (display-list builders, `lbl_80406308` = `__GDCurrentDL`) is used heavily (the TEV/texture setters run 700-1,900 times per 80M instructions);
  Aurora provides a GD layer (89 symbols).
- MTX: `fn_8030E25C` is `MTXOrtho`, `fn_8030E18C` `MTXPerspective`, `fn_8030E0C0` `MTXLightPerspective` (the CSV had them as "VI/video helpers").
- `fn_80198560` (2,047 calls, the hottest unidentified SDK call) is `DCStoreRangeNoSync`: a no-op on a host.

## Reproduce
```
python3 tools/port/gxref/build.py                         # reference library (needs deps/dolsdk2004)
python3 tools/port/gxprobe.py --steps 60000000            # FIFO/state signatures (secondary evidence)
python3 tools/port/gxname.py                              # signature scoring -> build/port/gx_signal.tsv
python3 tools/port/gxident.py --named > build/port/gx_ident_all.tsv          # GX (about 10 minutes)
python3 tools/port/gxident.py --gd --named > build/port/gx_ident_gd.tsv      # GD
GXI_NATIVE=8030DF00-8030E338 python3 tools/port/gxident.py --range 8030DF00 8030E338 --named   # MTX builders
python3 tools/port/gxfinal.py && python3 tools/port/aurora_cov.py
```
