# Recording and replaying a play session

A tape (`.t2rec`) holds the controller state of every emulated frame (the 12-byte PADStatus the game reads, indexed by the VI retrace counter), so a replay does not depend on
wall-clock speed, window or frame rate. Replays are deterministic: same tape + same build options + same memory-card image = the same game, bit for bit
(verified with `tools/port/replay_check.sh`, which compares guest-memory hashes of two replays).

## Record a session (windowed, from boot)
```sh
cd tak2-public   # the repository root
build/port/rt/tak2 --dol orig/G2FE78/sys/main.dol --env build/port/env \
  --iso "orig/G2FE78/game.iso" \
  --overrides --window --fps --record build/port/mysession.t2rec
```
* The file is written every 600 frames and when you quit, so a crash loses at most 10 s. Start from a cold boot every time (the tape starts at frame 0).
* `--fps` shows `Hz / emu ms / wait ms` in the top-left corner (emulation time per frame vs time waiting for the renderer; the game needs `emu` < 16.7 ms to hold 60 Hz).
* The windowed run uses the real memory card image (`~/Library/Application Support/Tak 2/MemoryCardA.USA.raw`). **A replay must see the same card file**:
  copy it away before recording (`cp "~/Library/Application Support/Tak 2/MemoryCardA.USA.raw" build/port/mysession.card`) and, if your session saved anything, restore that copy before replaying.
* Keyboard / gamepad / touch all end up in the tape (see docs/port/controls.md).

## Replay it offscreen (no window, as fast as the machine allows)
```sh
build/port/rt/tak2 --dol orig/G2FE78/sys/main.dol --env build/port/env \
  --iso "orig/G2FE78/game.iso" \
  --overrides --card --replay build/port/mysession.t2rec --frames 30000 \
  --screenshot "build/port/shots/s%05d.png" --shot-frames 6000,12000,24000
```
* Use the SAME options as when recording: `--overrides` (or not), and `--card` (offscreen runs have no memory card unless asked; windowed runs do). A mismatch desynchronises the game at the first screen that depends on it.
* Check determinism: `TAK2_REPLAY_ARGS="--card" tools/port/replay_check.sh build/port/mysession.t2rec 12000 1000` replays twice and prints `REPLAY DETERMINISTIC` or the first diverging frame.
* `--hash-every N [--hash-from F]` prints `[hash] fFRAME ram=.. aram=..` lines (FNV-1a over MEM1 / ARAM) for your own comparisons. Hashes differ between runs with and without `--overrides` (host code leaves different dead-stack bytes) although gameplay is identical (positions match to the last digit over the 24k-frame tape).
* `TAK2_TAKPOS=30` prints Tak's position every 30 frames; `TAK2_FRAMESTATS=1` prints frame times.

## Kept tapes
* `docs/port/tapes/session_run1.t2rec`: 24,109 frames (dream tutorial, first dream world, "Press Y to throw" platform section; ended at (-134.3, 109.0, 9.9) when it was recorded; since the AX frame-rate fix of 2026-10-05 (docs/port/audio.md) the game's timing follows the audio like the console and the replay ends at (-236.1, 60.5, 10.8), identical with overrides on and off).
  Replay: options `--overrides --card` (card image unmodified). Screenshots: docs/port/shots/session_run1_*.png. Use it as a regression route: after a change replay with `--hash-every 2000`
  and compare Tak's position at the end (`TAK2_TAKPOS=30`; expected last line `f24090 ... pos -236.10 60.54 10.77`).

## Save states
`--save-state FILE:FRAME` writes a state at the end of that retrace (and keeps running); `--load-state FILE` resumes from it. A state holds MEM1 + the extra 32 MB window below it (0x7E000000..0x81800000), the L2
locked cache, ARAM, all guest thread contexts, the HLE OS state (queues, alarms, pending DVD callbacks, clock, audio DMA), and the GX register files (CP/BP with write masks/XF), which are pushed to the renderer
as a synthetic command stream on load. File size ~34-41 MB (zero pages are elided); they are not committed (`build/port/states/`).
* Verified: saved at frame 4000 of the dream tutorial, the loaded run executes the identical 5000 calls and has identical RAM/ARAM hashes every 100 frames afterwards; screenshots are pixel-identical from ~290 frames after the load
  (the first frames differ slightly: render-to-texture copies of the previous frames are not part of a state).
* Load with the same options as the run that made it: same clock mode (`--fast-clock` or not), `--overrides` or not. A snapshot is deferred (message `[state] snapshot deferred`) while a host-native override is executing on any
  guest thread (its C++ frame cannot be saved); with `--no-overrides` it always happens at exactly the requested frame.
* Not captured: the memory card (windowed runs), screenshots/recording state, bot/fuzz state (these are functions of the frame number and the guest memory).
* Ready-made states: `tools/port/make_states.sh` -> `build/port/states/dream_start.t2state` (control in the dream arena, frame 3700), `first_world.t2state` (first dream world, frame 14000), `L_<LEVEL>.t2state` (each level right after its warp, `--fast-clock`).
  Example: `tools/port/dream_real.sh 5000 --load-state build/port/states/dream_start.t2state`.
* Replaying a tape from a state: record from that state (`--load-state S --record T`) and replay with the same `--load-state S --replay T`; frame numbers continue from the state's frame.
