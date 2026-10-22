# Steps 3 and 4: SDK layer additions and the Aurora shell (Milestone A)

Status 2026-10-03: **Milestone A reached.** `tak2` opens a native window (Aurora/SDL3/Metal) and runs the real game, DOL on the C++ interpreter
(optionally with the 11 host-built decompiled functions), through the logo loop and the title state machine. GX is still stubbed: the window shows a
clear colour that drifts with the frame counter (a frozen colour = a frozen game). Nothing is drawn from game data yet (step 5).

## Run
```
.venv/bin/pip install ninja cmake
cmake -S runtime -B build/port/rt -G Ninja -DTAK2_AURORA=ON -DCMAKE_CXX_FLAGS=-fexperimental-library -DCMAKE_EXE_LINKER_FLAGS=-Wl,-undefined,dynamic_lookup
cmake --build build/port/rt --target tak2 trace          # needs deps/aurora with docs/port/aurora-local.patch applied (see aurora.md)
build/port/rt/tak2 --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "<disc>.iso" [--overrides] [--seconds S] [--frames N] [--headless]
```
`--headless` runs the same code without a window (used for CI-style checks). The two Aurora flags above are the Command Line Tools workarounds from aurora.md; drop them with a current Xcode.

## Results (this Mac, Apple Silicon, macOS 14.4)
| check | result |
|---|---|
| `trace` call trace after the SDK changes (80M instructions) | byte-identical to the file recorded before (`cmp` clean): the additions are off by default |
| `tak2 --headless --steps 80000000` | 690 frames, same as the reference run, with ARAM/alarms/PAD enabled |
| headless 3000 frames (404M instructions) | no halt, no deadlock |
| window, 62 s | 3703 frames (59.7 fps), no crash, exits cleanly on `--seconds`; CoreGraphics lists the window |
| window with `--overrides`, 20 s | 1185 frames, no crash |

## Design
- **Threads.** Main thread: window + frame loop (SDL and Metal want the main thread on macOS). One emulation thread runs the guest's main OS thread; other guest
  threads are host threads created by `OsHle`. At every retrace, `OsHle::vblank` calls `on_retrace(frame)`, which hands the baton to the main thread
  and blocks until that frame was presented. So the window paces the game and no Aurora call is ever made from a guest thread.
- **Pacing.** Aurora vsync follows the display (120 Hz on ProMotion: the first run did 118 frames/s, i.e. double game speed). The main loop sleeps to 59.94 Hz and
  does not burst to catch up after a stall.
- **Closing the window** sets `Cpu::stop_flag` through `on_retrace`; the existing step-limit unwind path ends every guest host thread, then `OsHle::shutdown` joins them.
- **Aurora isolation.** Aurora's SDK headers define their own `u32`/`BOOL`, which clash with `guest_mem.h`; everything touching Aurora is in `shell_aurora.cpp` behind
  `shell.h`. Aurora is built with `mem1Size = mem2Size = 0` (its OS arena is unused; the game's memory is the runtime's own reservation) and without its DVD layer
  (`disc.cpp` reads the image; nod on an `.nkit.iso` is still untested).
- **SDK additions** (`OsHle::Options`, all default off so `trace` stays reference-identical, all on in `tak2`):
  `ARStartDMA` copies MEM1 <-> a 16 MB ARAM buffer synchronously (`ARGetDMAStatus` is always 0; the reference ignored the transfer);
  `OSCreateAlarm/OSSetAlarm/OSCancelAlarm` fire from the virtual tick clock at retrace (the boot path never calls `OSSetAlarm`, so this is untested on real game traffic);
  `PADRead` reports channel 0 connected with zero input, channels 1-3 absent (`pad_source` is the hook for real input).
- Already present from step 2 and unchanged: threads, mutexes, message queues, tick clock, VI retrace + post-retrace callback, GX draw-sync token, DVD over the disc image.
  AI/AX/DSP/CARD/EXI/SI stay as return-0 stubs; the game ran 3000+ frames that way.

## Design notes
- `main_trace.cpp` keeps its own boot code instead of using the new `Game` class (`boot.cpp`), so the verified trace tool cannot drift. The two copies must be kept in step.
- No keyboard-to-pad mapping yet (zero input), and no FMV skipping: neither is needed to run the loop; both belong to later steps.

## Not done / known
- "Frames advance" is the only game-state evidence; I did not identify which screen the game is on at 60 s (pc sits in the retrace wait, `0x802B35F8`).
  A debug overlay or a title-state read is the first thing to add before step 5.
- The "Device lost: Device was destroyed" warning at exit is Aurora/Dawn teardown; harmless here.
- Pixel output was not inspected (no screen-recording permission); window existence was checked with CoreGraphics, as for the Aurora sample.
- Alarm firing and `ARStartDMA` data movement are exercised only to the extent the first 3700 frames use them.
