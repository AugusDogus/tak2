# runtime/ - C++ runtime core of the port (step 2 of docs/port/plan.md)

What exists (all verified, see docs/port/runtime.md):
- `guest_mem` : one 56 MB lazily-committed reservation for guest 0x7E000000-0x81800000, big-endian accessors, MMIO/locked-cache hooks
- `ppc`       : Gekko interpreter (integer, FP, paired singles, cr, SPR); ~200 MIPS in a Release build
- `dol`, `disc`: DOL loader; read-only disc image (FST) reader with case-insensitive paths
- `os_hle`    : OS/SDK stubs: guest OS threads as host threads with strict hand-off, mutexes, message queues, tick clock, VI retrace
                + post-retrace callback, GX draw-sync token, DVD over the disc image with deferred callbacks
- `gm_glue` + `generated/` : decompiled functions built for the host (guest-memory shim `tools/port/gmtest/gm.h`) registered as
                overrides at their guest addresses; they call back into guest code through `gm_call`
- `main_trace`: runs the DOL; `--calls` call trace, `--stop-at ADDR N` / `--stop-vblank N`, `--overrides [--only A,B]`,
                `--selftest` (differential test of an override on live game state), `--dump` (MEM1 image)

Build and run (from the repo root; needs the same `orig/G2FE78/sys/main.dol` as the rest of the repo):
```
.venv/bin/pip install ninja cmake                      # once
python3 tools/port/export_env.py                       # function table + stub list shared with the Python reference
python3 tools/port/gen_overrides.py                    # optional: host-built decompiled functions (runtime/generated/)
cmake -S runtime -B build/port/rt -G Ninja && cmake --build build/port/rt
build/port/rt/trace --dol orig/G2FE78/sys/main.dol --env build/port/env --iso <disc.iso> --steps 80000000 --calls /tmp/cpp.tsv
python3 tools/port/boot_trace.py --steps 80000000 --all /tmp/py.tsv && python3 tools/port/tracediff.py /tmp/py.tsv /tmp/cpp.tsv
```

Windowed shell (plan steps 3-4, docs/port/shell.md): configure with `-DTAK2_AURORA=ON` (see shell.md for flags) and build target `tak2`;
`tak2 --dol ... --env ... --iso ... [--headless] [--overrides] [--seconds S]`.

Options of the Linux app (docs/port/portability.md): `--config FILE` (settings file, runtime/src/settings.h), `--disc ISO` (like `--iso`, and the settings file remembers it),
`--window-size WxH`, `--fullscreen`, `--sound stereo|mono`, `--keyboard-player N`. An unknown option, or one without its value, ends the program. Test aids for a run that nobody sees: `AURORA_OFFSCREEN=1` (no window: the picture goes into a texture, drawn by a software Vulkan driver such as SwiftShader or lavapipe; a graphics card is refused, `VK_DRIVER_FILES` names the driver), `--screenshot`/`--shot-frames`, `--press`, `--wav FILE`, `TAK2_DEVICE_WAV=FILE` (what the sound device gets),
`TAK2_AUDIO_CLOCK=1` (an exact clock instead of a device), `TAK2_WINDOW_SHOTS=DIR` with `--key-after MS:SHOT_NAME` (the window with its overlays), `TAK2_FRAMESTATS=1`, `TAK2_PACELOG=FILE` (the times of every retrace), `TAK2_STALLS=1` (waits for pipelines).
