# Aurora on this Mac: build, sample, and what it covers for Tak 2's boot path

## Build (done 2026-10-03, macOS 14.4 arm64, Apple clang 15 / Command Line Tools, no Xcode)

Aurora (https://github.com/encounter/aurora @ 77997d4) is cloned outside every repo at `deps/aurora` (not committed anywhere).
Dawn, SDL3 and nod come as prebuilt packages for macOS arm64, so a full build is about 3 minutes.

```
python3 -m venv .venv && .venv/bin/pip install ninja cmake     # no cmake on the machine
cd deps/aurora && git apply ../../patches/aurora/aurora-local.patch
mkdir build && cd build
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release -DAURORA_ENABLE_DVD=ON \
      -DCMAKE_CXX_FLAGS=-fexperimental-library -DCMAKE_EXE_LINKER_FLAGS=-Wl,-undefined,dynamic_lookup
ninja            # libraries + examples/simple
```

Four things did not build out of the box on Command Line Tools 15; `docs/port/aurora-local.patch` carries the source fixes (Aurora source only, 3 files):
1. `lib/system_info.cpp`: `TARGET_OS_MAC` used without `#include <TargetConditionals.h>`, and a bare `#elif` (upstream bug, fails with CLT).
2. `lib/thread.hpp`: needs `std::jthread`, which this libc++ (LLVM 16 era) does not ship (it has `<stop_token>` only). Replaced by a 25-line `JThread`. A newer Xcode/LLVM would not need this.
3. `lib/dolphin/dvd/fst.cpp`: `emplace_back(a, b, c...)` on aggregates needs C++20 parenthesised aggregate init, which this clang lacks; changed to `push_back(T{...})` (2 sites + 1).
4. Link: the prebuilt Dawn references the macOS 15 Metal class `MTLLogStateDescriptor`, absent from this SDK (macOS 14.4). `-Wl,-undefined,dynamic_lookup` lets it link; it is only reached behind an OS-version check, so it is dead on 14.x.
   (A cleaner fix is a current Xcode.) This flag must not stay in a shipping build.

### Pipelines and picture slots (2026-12-26)
* GX pipelines are created with `CreateRenderPipelineAsync`: Dawn compiles them on its own two threads while the pipeline thread prepares the next. More callers would need Dawn's implicit synchronization, and the prebuilt package lacks the header for a
  larger thread pool. With an empty cache the longest stop fell from 647 to 290 ms; with a filled one there is no wait at all.
* `FrameSlotCount` 3 instead of 2: two pictures can wait for their time while the next is recorded.
* The caches (`dawn_cache.db`, `pipeline_cache.db`) sync to disk only before the first picture and at the end. SQLite's automatic checkpoint did it on Dawn's compile thread, and with a busy disk the picture stopped until it was done
  (with every sync delayed by 0.7 s: 1.5 s; now nothing). The write-ahead log grows during a run (8 MB for the first two levels with an empty cache) and is moved into the database at the end, or at the next start after a crash.
* A damaged cache is made anew; single entries have a checksum and are skipped, because the graphics driver crashes on garbage.

### Later fixes of Aurora in the patch (2026-12-26)
The pin stays at 77997d4; six small commits of upstream are part of `patches/aurora/aurora-local.patch`:

| commit | fixes | in this game |
|---|---|---|
| 26371ce | minification filter codes 2 and 5 were swapped | code 5 occurs in ST2RAB; seen only without forced anisotropy |
| f77492f | draws with 0 or an incomplete number of vertices | the game sends quad draws with 0 vertices |
| 0b39c95 | length of a light's direction | lights have such directions, but attenuation that ignores them: no change |
| 2bf0825, e938637 | texture coordinates from lit colours | not used in the 20 levels. With lighting per pixel the vertex colour stays the source: the lit one exists in the fragment shader only |
| 3094e04 | packed alpha compare | not used in the 20 levels |

Own additions of the same day: the render thread waits for a pipeline that is still being compiled (it used to leave its draws out, so levels started without their waterfalls the first time), and a screenshot
belongs to the frame that asked for it.

## Sample

`build/examples/simple` (Aurora's own example: opens a window, clears to blue each frame via `GXSetCopyClear`/`aurora_end_frame`).
Launched from a shell, it stayed up for the minute or so I left it running and logged nothing (no errors), and CoreGraphics lists a 1280x883 on-screen window
owned by the process (`CGWindowListCopyWindowInfo`: `owner=simple 1280x883 at (0,38) onscreen=1`). I could not capture its pixels:
`screencapture` from this session shows only the wallpaper (no Screen Recording permission), so I did not see the blue clear colour myself.
Open it once by hand to confirm (`deps/aurora/build/examples/simple`).

## Which boot-path SDK calls Aurora provides

Basis: the 133 SDK entry points the original game calls on the boot path and beyond, up to 80M emulated instructions into the front-end main loop
(docs/port/boot_sdk_calls.tsv, from the trace; these are the ones that had to be replaced), against the 687 C symbols exported by the Aurora libraries
built above (`docs/port/aurora_symbols.txt`). Full per-function table with call counts: `docs/port/aurora_coverage.tsv`.

| result | functions | notes |
|---|---:|---|
| Aurora provides (same name, or the `C_`/`PS` form of an MTX macro) | 79 | OS arena/time/init, DVD (7), VI init/configure/flush/tv-format, PAD init/read, CARD/AR/ARQ init, ARGetSize, DCInvalidate/StoreRange(+NoSync), 47 GX (state setters, copy, viewport, projection, vertex descriptors, matrices, display lists, GXInit, GXDrawDone, GXFlush...), 18 GD display-list builders, MTXOrtho |
| identified, **Aurora does not provide: need writing** | 35 | see below |
| not yet identified (unnamed `fn_xxxxxxxx`) | 19 | 8 small GX/FIFO helpers, 5 audio (AX), 2 CARD, 2 OS, 2 VM library (the 12 MB virtual-memory heap) |

(Was 29 / 32 / 72 before plan step 1; the naming method is in `gx_naming.md`.)

**Need writing (identified):**
- OS threading, which Aurora has none of: `OSCreateThread`, `OSResumeThread`, `OSCancelThread`, `OSDisable/EnableScheduler`, `OSInitMutex`, `OSLockMutex`, `OSUnlockMutex`
  (3,468 lock/unlock pairs in the traced run), `OSGetCurrentThread`, `OSInitMessageQueue`, `OSReceiveMessage` (plus `OSSendMessage`, `OSSleepThread`, `OSWakeupThread` through the Aurora-less
  path), `OSDisable/RestoreInterrupts` (182 each). `tools/port/hle.py` is a working cooperative implementation of all of these (single host thread, priority preemption on wake-up);
  it is the starting point. The game's streaming thread relies on preemption by priority, so plain host threads without a global lock are not a drop-in.
- Video timing: `VIWaitForRetrace` (2,054 calls), `VISetNextFrameBuffer`, `VISetBlack`, `VISetPostRetraceCallback`. Aurora presents through SDL/WebGPU and has no retrace model.
  The game blocks on retrace and bumps a counter in the post-retrace callback (a loop in `fn_802B328C` waits for it); map "retrace" to the Aurora frame boundary and call the callback there.
- GX synchronisation: `GXSetDrawSync` / `GXReadDrawSync` (346 calls; the game polls the token with a timeout; see hle.py for the one-read-lag model that satisfies it).
- Audio: `AIInit`, `AXInit`, `AISetStreamVolLeft/Right`, `AISetStreamPlayState`, `AISetDSPSampleRate` (+5 unnamed AX/DSP functions): Aurora has no audio. For the first screen these can return immediately (the boot trace ran with them as no-ops).
- ARAM: `ARStartDMA`, `ARGetDMAStatus` (the game's DMA wrapper `fn_801B9F00`/`fn_801BA518` and its 12 MB VM heap use them): a 16 MB host buffer and memcpy, completion callback via the same deferral as DVD.
- Boot-only SDK internals the game links but a port will not run: `__OSPSInit`, `__OSFPRInit`, `__OSCacheInit`, `DBInit`; `OSPanic` (route to Aurora's logger + abort), `OSGetResetButtonState` (polled 690 times; return 0).
- Aurora does not provide `GXSetGPMetric`, `GXSetCopyClamp`, `ARGetBaseAddress`: trivial to write (the first can be a no-op).
- Aurora's `OSInit` and arena code (`AuroraInitArena`) set up its own memory; the game's own heap code takes `OSGetArenaLo/Hi` and carves a 19 MB main heap plus a 12 MB heap in a VM
  region at 0x7E000000 (see boot_path.md); both must come out of the same guest-memory reservation (memory-model.md).

**Not yet identified (19):** `fn_8031E88C` and `fn_8031E968` (346 calls each: FIFO/GP pointer bookkeeping that reads the CP/PI registers), `fn_8031EC80`, `fn_8031EC88`,
`fn_803206FC` (a tiny interrupt-masking pair around a global), `fn_80322D50`, `fn_80326B10`, `fn_8032717C` (GD texture helpers), 5 AX functions, `fn_803190CC`/`fn_80319104` (CARD),
`fn_8019BFBC`/`fn_8019C03C` (OS scheduler-control-block helpers), and the VM library `fn_803279A8`/`fn_80327F9C`. None of these is in the draw path; the first four are
FIFO plumbing that a host GX layer replaces wholesale. Vertex data does not go through GX functions at all: it is inline FIFO stores in game code (see `gx_naming.md`).
Naming attempts: order alignment with the 2004 SDK sources named 2 of 198 (this SDK build has fewer functions), differential execution against those sources named 124 of 180 (`gx_naming.md`).

## Other notes
- Aurora needs a GPU with Metal; WebGPU adapter selection happens at `aurora_initialize`. The Mac used here has one.
- Aurora's DVD layer (nod) opens disc images. The game's disc here is an `.nkit.iso`. The FST of this file parses as a plain ISO FST (that is what `hle.Disc` reads), but I did not test whether nod opens it;
  if it does not, convert to a plain ISO first. For the first milestone the port can also use its own file VFS (as the boot trace does), which sidesteps the question.
