# Port plan: native window showing the game's first screen (macOS first, Android later)

Written 2026-10-03 on branch `port` (base `first-build` @ 5de5090). Every number below comes from the artefacts in `docs/port/` and `tools/port/`;
things I did not verify are marked.

## 0. Status (updated after steps 1 and 2)

- **Step 1 (name the GX functions): done to 110 of 158 GX, 18 of 22 GD, 6 others; unidentified boot-path SDK functions 72 -> 19** (docs/port/gx_naming.md).
  The method is differential execution against the 2004 SDK sources compiled for the host; it re-identified 8 of 8 drivable already-named functions with 0 wrong.
- **Step 2 (C++ runtime core): done** (docs/port/runtime.md). 190-210 MIPS interpreter; call trace identical to the Python reference over 80M instructions (1,138,543 calls);
  per-guest-thread host threads; 11 decompiled functions run natively inside the live game (9 byte-identical to the interpreted run on live state, 2 with explained differences).
- Revised first blocker: no longer naming. It is now **step 3/4 (the SDK layer in C++ and the Aurora shell) and, behind it, step 5 (the GX bridge)**; the 19 unidentified
  functions are FIFO plumbing, audio, CARD and the VM heap, none of them in the draw path.
- Estimates below are revised for what is done.

- **Steps 3 and 4: done, Milestone A reached** (docs/port/shell.md): native Aurora window running the real game at 59.7 fps for 60 s with GX stubbed; `trace` parity kept.
  Next: step 5 (GX bridge), starting with a way to see which screen the game is on.
- **Milestone B reached (2026-10-03): the game's screens render in the Aurora window** and can be checked without screen recording: `tak2 --screenshot PATTERN --shot-frames ...`
  (hidden offscreen window by default, `--window` to show one; docs/port/gx_bridge.md "Stage 2", pictures in docs/port/shots/). Rendered and checked by screenshot: memory-card
  dialogs, copyright screen, title (3D jungle behind it), main menu (3D ring via render-to-texture), Extras menu, intro cut-scene, first level with Tak under pad/keyboard control.
  Step 8 (input) is in: keyboard + any SDL gamepad through Aurora's PAD layer and a scripted `--press FRAME:BUTTONS[:HOLD]` (S* names = left stick). Step 7 (Bink) default skip is in.
  The big fixes were runtime bugs the pictures exposed (MTX projection builders stubbed, AX/ARQ/DVD callbacks), not GX mapping.
  Known visual issues are listed in docs/port/gx_bridge.md.
- **Step 5, stage 1 done** (docs/port/gx_bridge.md): `ScreenWatch` shows the current screen (window title, `--screen-log`); `--native-gx` runs the SDK GX code in the interpreter and `GxFifo` decodes its command stream with 0 undecodable bytes over 700 frames. Milestone B (pixels) needs the stage-2 sink (state -> Aurora calls).

## 1. What the evidence changed

1. **The game does not have to be fully decompiled to reach its first screen.** The whole DOL is available, and `tools/port/dolemu.py` (a PowerPC interpreter written for this task)
   runs it from the SN crt0 through `main`, system init, thread creation, the DBL/zlib/Jenkins-checked font load, the 4-frame logo loop, the title screen state machine and into the
   Game main loop and the switch to the in-game world object (80,000,000 emulated instructions, 690 vblanks, 1,231 distinct functions), with the Dolphin SDK replaced by ~500 lines of stubs
   (`tools/port/hle.py`). The earlier research report named "most game functions are still assembly" as the first blocker; under a hybrid design (below) it is not.
2. **Memory model: guest memory** (flat big-endian block, `Ref<T>` shim, host-built decompiled functions reach it through helpers). Proven on 11 decompiled functions against the original
   PPC code (docs/port/memory-model.md). The same model lets an interpreter and host-built functions share memory, which is what makes (1) usable.
3. **GX naming was the first blocker and is now mostly cleared.** 58 of the 133 boot-path SDK entry points were unnamed; after step 1 only 19 of the 133 are (docs/port/gx_naming.md).
   Aurora provides 79 of the 133 (the game's GX/GD calls map onto its GX and GD layers by name), 35 identified ones need writing (OS threads, VI timing, draw-sync token, audio, ARAM DMA;
   prototypes exist in hle.py / os_hle.cpp for most). Vertex data is inline FIFO stores in game code, not GX calls: the FIFO writes have to be captured and parsed (section 3, step 5).
4. **The intro logos are Bink videos, but the traced first screen does not touch them.** `avlogo.bik`, `binklogo.bik`, `thq.bik`, `nick.bik` and `intro.bik` exist on the disc and are played by
   mode 4 of `fn_80053388`. The trace reaches the title/copyright state machine first and never opens a `.bik`. So the first-screen milestone does not need Bink at all; skipping is the default and costs nothing there.
5. **The decomp range in CLAUDE.md is wrong at its lower edge.** Application code (`main` fn_801AC710, system init fn_801AC900, the pad/disk watchdog thread fn_801AC9EC, the Game main loop
   fn_801ABE04, the System constructor fn_801AB7C4, 163 functions in 0x801AA348-0x801B0000) is outside the 0x801B0000+ range the decomp passes use and was counted as SDK by the research CSV.
   It is on the boot path and nobody has attempted it. (It cost me an afternoon too: stubbing it made the game "quit" after the logos.)

## 2. Architecture for the first screen

```
 Aurora (SDL3 window, GX->WebGPU/Metal, PAD, DVD, CARD)          <- provides 29 of the 133 boot SDK calls
        ^                                   ^
 SDK layer (C++, new): OS threads/mutex/msgq/alarm/tick (port of hle.py), VI retrace + post-retrace callback,
        GX bridge (the 58+ unnamed functions -> Aurora GX calls), AR DMA, AI/AX no-ops
        ^                                   ^
 Guest memory block 0x7E000000-0x81800000 (one reservation; MEM1 24 MB + the 12 MB VM heap the game maps at 0x7E000000)
        ^                                   ^
 Game code, per function address:  host-built decompiled unit (Matching/Equivalent via gm.h + xform.py)
                                   or PowerPC interpreter (anything not yet decompiled)
```

The interpreter is a scaffold that shrinks as the decomp grows: `priority.tsv` is its work list (546 not-decompiled functions on the traced path, 39,319 instructions in total,
median 33 instructions, 465 of them 100 instructions or fewer; four are over 1,000: `fn_80093D68` 2,713, `fn_802DAA14` 1,315, `fn_802D7140` 1,141, `fn_8017FF88` 1,078).
Performance: the Python interpreter does about 1M instructions/s and needed 2.5M to the first frame and 27M to reach the Game main loop; a C++ interpreter should do 50-100x that, so boot and menus are fine;
gameplay (a 486 MHz CPU's worth of work per second) is not guaranteed and is not part of this milestone.

## 3. Steps, in order, with honest estimates

Estimates are engineer-days for one person who knows this repo; ranges are wide where I have not done a comparable piece of work. "Verified" means I have a prototype or measurement; the rest is judgement.

| # | step | est. | depends on | done when | risk |
|---:|---|---:|---|---|---|
| 1 | **DONE.** **Name the GX functions** (58 on the boot path; ~200 total). Method: run each unnamed GX function against a mock FIFO/BP/XF/CP register file in the interpreter and decode the register ids it writes (viewport, scissor, zmode, tev stage, texobj...); match against the 2004 SDK sources' register ids and the argument shapes seen at the call sites. Vertex submitters are recognisable by their direct FIFO writes. | 4-8 | dolemu (verified) | `gx_names.tsv` with one confidence per function; ≥50 of the 58 | **high**: nothing verified yet except that the alignment-by-order shortcut fails |
| 2 | **DONE.** **C++ runtime core**: guest memory reservation, PowerPC interpreter (port of dolemu: integer, FP, cr, LR/CTR, paired-single load/store if the SDK is ever run), address-indexed override table (host function or interpreter), call-trace facility to diff against the Python trace. | 6-8 | memory-model.md | C++ run reproduces the Python trace's call order for the first 2.5M instructions | medium; interpreter is well-understood, the trace is the test |
| 3 | **DONE.** **SDK layer** in C++: threads (cooperative, priority preemption on wake-up: hle.py semantics), mutex, message queue, alarms, tick clock, interrupts as no-ops, VI retrace and post-retrace callback driven from the frame loop, GX token (`GXSetDrawSync/ReadDrawSync`), AR DMA as memcpy to a 16 MB buffer, AI/AX as no-ops, DVD through Aurora or a plain VFS over the disc (the trace reads `DBUS/preload.dbu` 2.6 MB, `sound/m/menu.dba`, `VoiceOverDB.tup`). | 4-6 | 2 | `boot_trace` equivalent reaches the title loop in C++ | low-medium |
| 4 | **DONE.** **Aurora shell**: `aurora_initialize` window, event loop, `aurora_begin_frame/end_frame` at each retrace, PAD -> game Pads object (zero input first), CARD stub. **Milestone A: a native Mac window running the real game code through the logo loop and the title state machine, GX still stubbed (blank/clear frames).** | 3-4 | 3, aurora.md build | window up, frame counter advancing, no crash for 60 s | low (Aurora's sample already opens a window here) |
| 5 | **GX bridge**: wire the identified functions to Aurora (`GXSetViewport`, texture objects, TEV, vertex submission via the display-list/immediate APIs), upload textures from game memory (big-endian TPL/GX formats come straight from guest memory). **Milestone B: the first screen visible.** | 6-12 | 1, 4 | title/copyright screen renders recognisably | **high**: depends on 1; GX state-order bugs are slow to find |
| 6 | **PARTLY DONE (73 verified functions run natively; see hybrid.md).** **Hybrid build**: scale `xform.py` to the ~480 Matching/Equivalent functions on the traced path (424 Matching, 53 Equivalent), register them in the override table, run the differential harness (`gmtest`) on each before enabling. Roughly 60% should need no edit; 569 files use `virtual` and 861 typed structs repo-wide and need the small edits seen in gmtest (fix `Vec3f`, `Heap`, pools once in shared headers). | 5-8 | 2 | the same screen with the decompiled functions running natively instead of interpreted | medium |
| 7 | **DONE (skip by default; `--fmv` plays them with ffmpeg).** **Bink**: default skip (below). | 0.5-1 | 4 | `--no-fmv` default, mode 4 advances | low |
| 8 | **Input and save**: Aurora PAD mapping, CARD behind the game's `Card` object (the game never calls CARD directly on this path). | 3-5 | 5 | controller drives the front-end menu | medium |

Total to Milestone A (window running the game, no picture): **about 2-3 weeks left** (steps 3-4). To Milestone B (first screen visible): **about 4-7 weeks left**, one engineer. Confidence: low-medium.
The swing factor is now step 5: the game writes vertices straight into the FIFO from game code (inline stores), so the bridge needs a FIFO-stream front end (parse vertex data against the VCD/VAT state the named setters maintain) in addition to mapping the named calls; GD display lists also have to be consumed. The interpreter/SDK work (3-4) is the part I would bet on. Steps 6-8 are not on the path to Milestone B but are what makes this a port "built from the
decompiled source" rather than an emulator, so they should start as soon as step 2 lands.

What I would do next, in order: (a) step 3 in C++: the remaining SDK layer (alarms, GX token already there, AR DMA, VI callback timing) and an Aurora-backed DVD; (b) step 4, the Aurora shell with the GX calls still no-ops
(Milestone A); (c) the FIFO capture/parse design for step 5 (the capturing FIFO in `gxprobe.py` and the 2004 `GXVert.h` formats are the starting point); (d) hand `symbol_proposals.txt` and `priority.tsv` to the decomp contributors (section 5).

## 4. Bink intro videos

Facts (read from the disc image and the DOL):
- 53 `.bik` files, 695 MB, all `BIKi` (Bink 1, revision i), 640x432 (the Bink logo is 432x432), 30 fps. The logos: `avlogo` 10 s, `binklogo` 5 s, `thq` 7.8 s, `nick` 5.3 s; `intro` is 290 s; `tak2_intro` 105 s.
- RAD's GameCube Bink library is linked into the DOL ("Not a Bink file." string, a `BinkLogo` resource name). The game's player is driven from mode 4 of `fn_80053388` ("switch game mode: create game object, play intro/cut-scene movies").
- The traced run reaches the title screen first and never opens a `.bik`.

Decision: **skip by default.** Implementation, in order of preference:
1. Hook the game-level "play movie" call that mode 4 makes and return "finished" immediately so the state machine proceeds. I have not found that function yet (the movie object is built with `fn_802383FC`/`fn_8023857C` in `fn_80053388`
   case 4); finding it is a few hours with the interpreter by running mode 4 once with a call trace. Verify no deadlock by running the interpreter past it.
2. If the wrapper cannot be hooked cleanly, make the Bink open call fail and check the game's failure path; the library is RAD's, running it under an interpreter is not an option anyway (it expects GC DSP audio and GX YUV textures).
A runtime flag `--fmv` can re-enable playback later. Playback options when someone wants them: (a) FFmpeg's `bink` video and `binkaudio` decoders, which read Bink 1 including revision i (my recollection of FFmpeg's capability, not tested here;
LGPL, so dynamic linking and no redistribution of disc data), (b) RAD's licensed SDK (see RAD's FAQ in the research report). Either needs your own disc; neither is needed for the first screen.

## 5. Handing work to the decomp contributors

- `docs/port/priority.tsv` (546 rows, call order, with instruction counts and virtual/tail annotations). First-frame set: 185 functions, 13,647 instructions in total.
- Correction for CLAUDE.md/the pass queues: application code starts at **0x801AA348**, not 0x801B0000; `main` and the Game main loop are in it. The traced boot path alone has 50 not-decompiled functions there (1,961 instructions).
- `docs/port/symbol_proposals.txt`: 101 `fn_XXXXXXXX = Name;` lines for GX/GD/MTX/OS/AR functions (differential evidence; not applied to symbols.txt). With real names the SDK can be told apart from game code when reading the priority list; one hot function is `DCStoreRangeNoSync` (2,047 calls).
- The 4 functions over 1,000 instructions on the path are listed above; they are the ones to give to a deferred pass.

## 6. Risks I could not retire

- GX bridge (step 5): the fallback of emulating the SDK's own GX code against a FIFO decoder and translating the command stream to Aurora calls is now the *primary* candidate for vertex data (it is inline FIFO stores); how much of the state can be taken from the named calls instead is the open design question.
- A C++ interpreter's speed under the title/menu loops is unmeasured (the Python figure is 1M instr/s). If it is poor, the first recompiled hot spot is `fn_80198560` (2,047 calls in the trace; the research CSV files it under OS, unidentified) and the vertex submitters.
- Threads: the game's own critical sections are OS mutexes (3,468 lock/unlock pairs in the traced run) and the streaming thread (prio 14) is preempted by the HUD thread (prio 3); host threads without a faithful scheduler will deadlock or race. hle.py's cooperative scheduler is the model; I have not tested it beyond this boot.
- `nod` (Aurora's disc layer) on an `.nkit.iso` is untested; the plan assumes the port can read the disc FST itself, as the trace does.
- Aurora on this Mac needed four local fixes (docs/port/aurora.md); the `-undefined dynamic_lookup` link flag for a macOS 15 Metal class must not ship. A current Xcode likely removes all four.
- I could not view the Aurora sample's pixels (no screen-recording permission in this session); the window exists and is on screen per CoreGraphics.
- Android: `-fsigned-char` for game code (arm64 Android `char` is unsigned by default), guest reservation via mmap (fine there, pagezero is not an issue), Vulkan backend from Aurora's Android package, a touch-to-pad mapping, lifecycle (pause/resume) onto Aurora's `AURORA_PAUSED`. None of it is started.

## 7. Where everything is

| file | what |
|---|---|
| `docs/port/boot_path.md` | every function reached from entry to the first frame (563) and onward (668), status per function, timeline, stub caveats |
| `docs/port/priority.tsv` | not-yet-decompiled functions on that path, in call order |
| `docs/port/boot_sdk_calls.tsv`, `aurora_coverage.tsv` | SDK entry points hit on the path; Aurora provides / needs writing / unidentified |
| `docs/port/memory-model.md` | guest-memory decision and the 11-function proof |
| `docs/port/aurora.md`, `aurora-local.patch` | Aurora build on this Mac, local fixes, sample result |
| `tools/port/dolemu.py`, `hle.py`, `boot_trace.py`, `bootpath_report.py` | interpreter, SDK stubs, trace driver, report generator (`python3 tools/port/boot_trace.py --steps 80000000 --all build/port/all.tsv && python3 tools/port/bootpath_report.py build/port/all.tsv`) |
| `tools/port/gmtest/` | shim (`gm.h`), source transformer, replay harness, differential driver, mutation check |
| `runtime/` , `docs/port/runtime.md` | C++ runtime core (interpreter, guest memory, HLE OS, host overrides, trace tool) and its checks |
| `docs/port/gx_naming.md`, `gx_names.tsv`, `symbol_proposals.txt`, `tools/port/gxref/`, `gxident.py`, `gxfinal.py` | GX/GD/MTX naming by differential execution against the 2004 SDK |

## 4b. Bink: evaluation and result (2026-10-03)
FFmpeg's `bink` decoders read the game's Bink 1 revision-i files: `ffmpeg 7.1` (static build from the `imageio-ffmpeg` wheel) decoded `thq.bik` (640x432, 30 fps) and its audio at 111x real time.
Implemented as an option, off by default (personal use with your own disc; FFmpeg is LGPL and is run as a separate process, never linked):
`tak2 --fmv` (+ `TAK2_FFMPEG=/path/to/ffmpeg`): the game's movie-name queue (`fn_8023857C`) is recorded, the play step (`fn_802386CC`) extracts each movie from the disc image
to /tmp/tak2_fmv, the window thread decodes with ffmpeg (video as RGBA, audio as s16 through SDL) and shows frames as a GX quad (`shell::play_movie`), START skips.
Hidden test runs decode unpaced and silent. Checked by screenshot: the Bink logo plays. `intro.bik` (290 s) and the other 53 files were not played end to end.
Default without `--fmv`: the play step reports "done" immediately and the state machine continues.

## 2026-10-04 status (overnight run; details and timestamps in docs/port/overnight.md)
- **Playable (updated later on 2026-10-04)**: the dream tutorial (ST1N1) is BEATEN end to end by a closed-loop input driver (TAK2_BOT, tools/port/dream_bot.sh): cage broken, enemies appear and are beaten, the game moves Tak to the first dream world, cutscene plays, Tak is controllable there (docs/port/dream_tutorial.md). Native overrides: 1555 enabled. Regression: tools/port/regress.sh; robustness: tools/port/fuzz.sh. Earlier: boot -> front end -> New Adventure -> the dream arena (controllable, audio, HUD hints) renders; `--goto-level NAME FRAME` warps to any of the 20 levels (ST1D1-3, ST1N2-4, ST1RR1/2, ST2MJINT, ST2RAA/AB, ST2RR3, ST2RWA-C, DRMFORT, DRMTWR, PLNTRM1A/B, FINAL), all of which load and run (tools/port/tour.sh). The dream tutorial does not advance (it waits for a "breakable_cage" to be destroyed; the cage and arena are not visible - open, see overnight.md).
- **Speed**: build-time translation of the 800 hottest guest functions (tools/port/aot.py, runtime/aot, shared instruction semantics in runtime/src/ppc_exec.h) + bulk GX upload: ST1D1 18.0 -> 7.6 ms/frame offscreen on an M-series Mac, guest-visible behaviour identical.
- **Native decompiled code**: live verifier now also compares callee calls; ~160-270 functions verified at a time (see hybrid.md, bad_overrides.md); the generator rejects by-value struct and stack arguments.
- **Memory card**: the game's SDK CARD entry points run on Aurora's CARD module (docs/port/memory_card.md); active in windowed runs.
- **Portability**: runtime/src/platform.h (Windows + POSIX), CI draft, docs/port/portability.md. Not yet built on Windows/Linux/iOS/Android.
