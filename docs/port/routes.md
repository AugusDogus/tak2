# Scripted routes, warps and "save states"

Offscreen tests drive the game with `--press FRAME:BUTTONS[:HOLD]` (frames are VI retraces). Runs are deterministic (same input -> same step count and memory), so a route doubles as a save state: replaying it from boot reaches the same point.

* **Why no memory snapshots:** each guest thread runs on its own host thread (cooperative hand-off), so a snapshot would have to recreate host threads. Replay costs ~25 s offscreen to the first level; `--goto-level NAME FRAME` shortens that (below).
* **Boot route** (offscreen: no memory card, so the card prompt appears): DOWN at 650 (select "Continue Without Save"), A at 690, START at 1200 (title), then main menu DOWN 1290 / A 1330 (New Adventure) and A 1950 / DOWN 2100 / A 2140 for the follow-up prompts; the dream arena is controllable from about frame 2300. `tools/port/route_b.sh N` prints this route plus a walk/attack loop until frame N. `DOWN` needs a hold of 1 (hold 2 registers twice on menus). In zsh an unquoted `$ROUTE` is NOT word-split: use `${=ROUTE}`.
* **Clock:** the default game clock is locked to the retrace (10 s of game time per 600 frames, as on the console). The routes were tuned against an older clock that ran game time 3x fast, so every test script sets `TAK2_FAST_CLOCK=1` (or `--fast-clock`); with the real clock the front end takes ~3x as many frames and the frame numbers above no longer apply. Windowed play uses the real clock.
* **Warps:** `--goto-level NAME FRAME` (same call sequence as the script native Game__SwitchToLevel) at, e.g., frame 2400 jumps to any of ST1D1-3, ST1N2-4, ST1RR1/2, ST2MJINT, ST2RAA/AB, ST2RR3, ST2RWA-C, DRMFORT, DRMTWR, PLNTRM1A/B, FINAL. `tools/port/tour.sh LEVEL...` screenshots them; `tools/port/verify_all.sh` verifies the native functions on all of them.
* **Placing Tak:** `--tele FRAME x y z` (Avatar__PlaceInWorld's worker). Positions of actors can be read with `TAK2_SCAN`, `TAK2_FINDVEC`, `TAK2_PROBE` (guest memory at a frame) and the script-native log `TAK2_NATIVELOG=3`.
* **Debug aids:** `TAK2_DRAWLIMIT=F0:STEP` (draw only the first (frame-F0)*STEP draws: bisect which draw paints something), `TAK2_DRAWDBG=F`, `TAK2_TEXDBG=F`, `TAK2_MEMDUMP=F:path`, `TAK2_PROF=1` (hot guest functions), `--wav FILE` (audio capture).

## Real-clock routes (2026-10-04)
The scripted routes above were tuned against the legacy `--fast-clock` (game time 3x fast; all tour/verify scripts still export TAK2_FAST_CLOCK=1). With the default retrace-locked clock the menus take longer and 1-frame presses get lost:
* `tools/port/dream_real.sh FRAMES [args]`: boot (card prompt ~800, title ~1300, menu ~1900, card dialog ~2500, dream cutscene to ~3430) with every press held >= 4 frames; control from ~3700.
* `tools/port/dream_bot.sh FRAMES`: same plus the closed-loop driver `TAK2_BOT` (stages `F0:X:Z[:TOL[:EVERY[:BTN]]]` separated by `;`): beats the tutorial, first dream world at ~13500.
* `tools/port/regress.sh`: runs dream_bot to 14000 and checks Tak's x; PASS = in the first world. `tools/port/fuzz.sh SEED FRAMES LEVEL...`: random input (TAK2_FUZZ) per level.
* Shortcut into the first dream world without playing the intro: `--tele 3800 -224.99 124 6.31` (the world geometry is already loaded during the arena phase).
* Debug env vars: TAK2_TAKPOS=N (Tak's position every N frames), TAK2_CTXACT, TAK2_CALL, TAK2_UNHIDE, TAK2_HPWATCH, TAK2_CALLSET, TAK2_NATIVELOG=1..3 (see docs/port/dream_tutorial.md).
