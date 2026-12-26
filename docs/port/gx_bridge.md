# Step 5: the GX bridge (stage 1: screen identification and FIFO decoder; stage 2: translation to Aurora, Milestone B)

Status 2026-10-03. Milestone B (first screen visible) is **not** reached; this stage gives the two things the bridge needs first: a way to see which
screen the game is on, and a verified decoder for the GX command stream the game produces.

## Which screen is the game on (`runtime/src/screen.h`)
`ScreenWatch` hooks the interpreter's call hook (chained, no game code is changed) and records calls to the three functions that identify a screen.
The window title shows it (`Tak 2 - frame N (fps) - <screen>`), `--screen-log` prints every change to stderr with the frame number, and the final
line `last screen:` is printed at exit (also with `--headless`).
- `fn_80053388(h, mode)`: mode switch. Mode 1 builds the 0xEF0-byte object with the title state machine, mode 2 the 0x46A08-byte object.
- `fn_8003C968(p)`: title frame; state = int at `p+0xEE4`.
- `fn_8003CC08(p)`: frame of the mode-2 object.

Observed (interpreted, no overrides, 700 frames): title state 1 from frame 8 (about 6 s: this is the longest stretch, 350 frames), state 0 at 358,
state 2 at 362, mode switch -> 1 at 366, title state 2 at 370, mode switch -> 2 at 374, mode-2 frame loop from 378 to the end.
**Naming caveat:** `src/game/fn_80053388.cpp` and boot_path.md disagree on what modes 1 and 2 are ("front end/title" and "title/in-game world"). The
frame code of the mode-2 object (fn_8003CC08: menu clock, no world update) says front-end menu, so the labels print "(front-end menu?)". It will be
settled once pixels are visible; the title state names (0/1/2) are likewise unverified.

## The FIFO decoder (`runtime/src/gx_fifo.{h,cpp}`, `tak2 --native-gx [--gx-log]`)
Decision (the plan's "primary candidate"): do not re-implement ~160 GX calls as host functions. Run the SDK's own GX/GD code in the interpreter
(`--native-gx`: the 0x8031D000-0x803279A8 stubs are removed except GXSetDrawSync/GXReadDrawSync and GXDrawDone, the same rule as bootenv.py native_gx),
capture what it writes to the write-gather pipe at 0xCC008000 (game code also stores vertices there inline), and decode it. Other hardware registers
keep their last written value. The decoder handles NOP, CP loads (0x08, 6 bytes), XF loads (0x10: u16 count-1, u16 address), indexed XF loads, display-list
calls (0x40, the list is read from guest memory and parsed recursively), BP loads (0x61) and the primitive opcodes 0x80-0xBF with vertex sizes computed
from the CP VCD/VAT registers (position/normal/colour/texcoord, direct and indexed). `GxFifo::Sink` is the interface the next stage implements.
`GXTRACE=1` prints every top-level command.

Result, headless, 700 frames: **0 undecodable bytes**, no halt. The game submits a frame every second retrace (30 Hz rendering, odd frames):
| frames | what the stream shows |
|---|---|
| 1-3, 5, 7 | init and EFB-copy-only frames (about 250 bytes, 2 copies) |
| 9 onwards | one 2600-vertex quad draw (650 quads) per frame, 4 display lists, 26 XF loads, 59 BP writes (the title state 1 screen, to frame ~361) |
| 391 | an EFB-copy-only frame |
| 421-571 | one 456-vertex quad draw per frame (mode-2 screen first part) |
| 601+ | 8 draws, 576 vertices, 14 display-list calls per frame |

## Fixes made on the way
- The first decoder version treated a CP load as 5 bytes and an XF count as 4 bits; both wrong (6 bytes, 16 bits). The desync read a display-list call at
  address 0x20 with a 0x61280490-byte length and crashed the host; `GuestMem::read_bytes/write_bytes` now range-check the whole span and throw `Halt`
  instead, and the display-list reader refuses lengths over 1 MB.

## Next (stage 2, in order)
1. A `Sink` that keeps BP/XF/CP state and, at each draw, turns it into Aurora calls: viewport/scissor (BP 0x40-0x43 / XF 0x101a..), projection (XF 0x1020..),
   position/texture matrices (XF 0x0000+, 0x0500+), TEV stages (BP 0xC0+), texture objects (BP 0x80-0xBF + image address), blend/z/cull (BP 0x41, 0x40, 0x42),
   then the vertices as an immediate-mode draw. Aurora's GX layer is its own `GX*` API, so the sink calls those, not raw registers.
2. Texture upload: read the image address/format/size from the BP texture registers and decode from guest memory.
3. EFB copy (BP 0x52) and clear: map to Aurora's copy/clear calls.
4. Draw a first colour-only test (the title state's quads) before textures and TEV.

## Decisions (safer option each time, no questions asked)
- Kept the stub-everything path as the default; `--native-gx` is opt-in until the sink exists (stubbed GX is the verified Milestone A behaviour).
- Did not touch `main_trace.cpp`/`trace`: the native-GX switch lives in the `Game` class only, so the trace reference stays byte-identical.
- Labelled the mode-2 screen as uncertain instead of picking one name.


---

# Stage 2 (2026-10-03): the stream goes to Aurora - Milestone B reached

**Design that worked.** Aurora's GX layer is not only an API: `aurora::gx::fifo::process` is a command processor for (nearly) the hardware stream (BP/CP/XF loads,
indexed XF loads, primitives with inline vertex data). So the bridge is a *translator*, not a re-implementation: `GxFifo` (emu thread) decodes the stream it captured
from the SDK's own GX code and re-emits it for Aurora with only the differences Aurora needs; at each finished game frame the main thread feeds the bytes through
`GXCmd1u8` between `aurora_begin_frame/end_frame`. What the translator changes:
- display lists (CALL_DL) are expanded inline (Aurora ignores nested calls);
- display copies (BP 0x52 with bit 14) end the frame and are dropped; texture copies (render to texture) become `GX_AURORA_LOAD_COPY_SRC/DST/DEST` + the BP write;
- CP array bases (0xA0+) become `GX_AURORA_LOAD_ARRAYBASE` carrying a HOST pointer into guest memory. Vertex arrays are sized from the largest index in the draw's
  vertex data (an early version used 1 MB per array and overflowed Aurora's frame buffers); matrix arrays get 64 KB;
- texture maps: any write to a texture register marks the map dirty and the next draw is preceded by `GX_AURORA_LOAD_TEXOBJ` (host pointer, size, format, TLUT slot,
  mip flag from the min filter). TLUT loads map BP 0x64/0x65 + the per-map TLUT register to `GX_AURORA_LOAD_TLUT` slots. Texture object ids are 0 (Aurora hashes the
  contents every time it binds): correct, but not free;
- NOP and metrics (0x44) are dropped.

**Hacks to Aurora (docs/port/aurora-local.patch, regenerate with `git diff` in the Aurora checkout):** `aurora_request_screenshot` (copies the GX framebuffer before
window scaling to a PNG), `AURORA_HIDDEN` (the window is never shown and never takes focus; used by default), `AURORA_OFFSCREEN` (no window and no
surface, software renderer only), larger per-frame buffers (vertex 64 MB, index 32 MB,
storage 64 MB, uniform 48 MB; the originals overflowed in the first level), and the viewport origin 342 (Aurora used 340, the newer SDK value; the 2004 SDK this game
was built with uses 342: the symptom was a 2-pixel strip of clear colour on the left and top edges).

**Things that were wrong in the runtime, found through the pictures:**
- The projection builders `fn_8030E18C` (MTXPerspective) and `fn_8030E25C` (MTXOrtho), plus `fn_8030DFF8`, were in the stub list as "video helpers". As no-ops no 3D
  projection existed and the game submitted *no 3D draws at all* (title background, centre of the menu ring and every level were flat clear colour). With
  `--native-gx` they now run natively.
- Render-to-texture copies (the menu ring's 3D view is rendered to a texture) were not forwarded to Aurora.
- Native AX: `--native-ax` runs the SDK's AX voice allocator and the ARQ queue natively (`fn_8030FDD4`..`0x80315BD4`); `DSPAddTask` calls the task's init callback;
  `ARStartDMA` fires the registered DMA-complete callback a few SDK calls later (that is what the ARQ queue's service routine hangs on); `ARGetSize/BaseAddress` return
  16 MB / 0x4000. Without a working AX voice allocator the first level crashed in the sound engine (a voice-priority sort over an empty list).
- DVD: async read callbacks (`opt.dvd_delay`) fire a few SDK calls or one retrace after the read, `DVDCancel` fires the callbacks of that file with -3, and
  `Cpu::poll` delivers pending callbacks every 65,536 instructions so a guest spin loop cannot starve them.
- Bink: the movie player's "play step" `fn_802386CC` is replaced by "done" (default; `--fmv` keeps the original).

**Run it.** `tak2 --dol ... --env ... --iso ... --native-ax [--screenshot PATTERN --shot-frames F1,F2,..] [--press FRAME:BUTTONS[:HOLD]]` (hidden window by default;
`--window` to show it). `tools/port/run_shots.sh` and `tools/port/play.sh PREFIX FRAMES` (scripted route to New Adventure) wrap it, `tools/port/sheet.py` makes contact sheets.
Debug aids: `--screen-log`, `--gx-log`, `--trace-tail`, `TAK2_WATCHDOG=SECS` (+`TAK2_WATCHDOG_REGS=1`), `TAK2_DRAWDBG=FRAME`, `TAK2_WATCH=ADDR[-ADDR]`, `TAK2_DUMP=ADDR,..`,
`TAK2_HALT_DUMP=1`, `TAK2_DVDLOG=1`, `TAK2_DVDDBG=1`, `TAK2_HLECOUNTS=1`.

**What renders (docs/port/shots/):** memory-card dialogs, the copyright screen, the title with the 3D jungle behind it, the main menu with the render-to-texture ring,
the Extras menu, the intro cut-scene (Tak, letterboxed) and the first level (Tak standing in the dream world).

**Not accounted for yet:** see plan.md.

## Split screen (2026-12-26)
With two players the game draws one half of the picture after the other and clears each before with a display copy of 640x240 (BP 0x49 / 0x4A). The bridge took every display copy with the clear bit as a clear of the whole
picture, which wiped the first half. It now sends the rectangle along (`GX_AURORA_LOAD_COPY_SRC` before the copy; empty = everything), and both halves count as one segment for the Look. In-between pictures are left out
(`split_frame_`): they are computed from one camera.
