# Portability status (macOS / Windows / Linux / iOS / Android)

State of the runtime (`runtime/`) per platform. Everything OS-specific lives in `runtime/src/platform.h`, `platform_crash.cpp` and the window shell (`shell_aurora.cpp`, which only talks to Aurora/SDL3).

| piece | macOS | Linux | Windows | iOS | Android |
|---|---|---|---|---|---|
| guest address space (`platform::reserve_guest`) | mmap (tested) | mmap (tested) | VirtualAlloc, 56 MB committed (written, untested) | mmap; ordinary VM, no JIT needed | mmap |
| interpreter, HLE OS, GX bridge, AX mixer | tested | tested (x86_64, clang 23; gcc 16 needs up to 12 GB and 6 minutes for one file of the translated code) | needs clang/clang-cl or MinGW (uses `__builtin_bswap32`, GCC-style attributes); MSVC proper is not supported | same | same |
| host overrides (decompiled code run natively; branch `matching` only, the app has none) | tested | builds, not verified | the generated code is C++17, no platform calls; verifier crash guard is POSIX-only (`VERIFY_SIGSAFE` off on Windows) | same, AOT only (no JIT) | same |
| crash backtrace (`TAK2_CRASHBT`) | execinfo | execinfo | SetUnhandledExceptionFilter + CaptureStackBackTrace (untested) | no-op | no-op |
| window / GPU | Aurora (Metal) tested | Aurora (Vulkan) tested: X11 and Wayland windows, NVIDIA | Aurora (D3D12/Vulkan) untested | needs a UIKit/SDL3 app shell | needs an SDL3 activity |
| audio out | SDL3 stream (`shell::audio_open/push`) | same (tested with SDL's dummy driver and into files, not through speakers) | same | same | same (low-latency AAudio via SDL3) |
| input | Aurora PAD (keyboard + gamepad) | same (keyboard, and a virtual SDL gamepad; no physical pad tried) | same | **touch overlay needed** (maps to the 12-byte PADStatus in `pad_source`) | **touch overlay needed** |
| movies (Bink) | ffmpeg pipe (`platform::pipe_open`), ffmpeg inside the app | same, the system's ffmpeg | `_popen` | **no process spawning**: link libavcodec as a library | same as iOS |
| disc image | read through `disc.cpp` (plain file) | same | same | file picker / document provider needed | Storage Access Framework needed |

## The Linux app
`build.sh` puts it into `build/port/linux/`; `tools/port/linux/` has its parts.
* **`tak2`** (`tak2.sh`) is the command: it finds the app's files beside itself, makes the folders for saves and settings, refuses a second game on the same memory card (`flock`), looks for
  an ffmpeg with the Bink decoder and writes the game's output to `tak2.log`. `tak2-game` is the runtime (cmake target `tak2_aot`), `main.dol` and `env/` its data, `game.iso` a link to the disc image.
* **Settings** (`runtime/src/settings.h`): `--config FILE` reads `~/.config/tak2/tak2.conf`, turns each line into a game option and writes back what the player changes in the menu (Esc).
  The macOS launcher does the same job with its own file.
* **Disc image**: `Disc::problem` checks the game ID and compares main.dol with the app's and the length of the image with the disc's file table before a window opens. If the image goes away during the game, the game ends with a message instead of waiting for its data. The message goes to the terminal, or to a message window without one.
* **Folders** follow the XDG variables (`platform::xdg_dir`). Aurora's controller and keyboard bindings go with the settings, its pipeline cache to `~/.cache/tak2`.
* **Libraries**: SDL3, freetype, libpng, sqlite, zstd and zlib come from the system. abseil and fmt are always built in, because their library names change with almost every release and a system
  update would break the app. Dawn is Aurora's prebuilt static package (x86_64 and aarch64).
* **Wayland**: without vsync, on purpose (`shell::init`): with it the game would hang while the window is out of sight.
* **Pacing**: the emulation works up to two retraces ahead of the renderer, and the render thread hands each picture to the screen at its time (`aurora_set_present_time`), not when it is ready; `display.md` ("Who works when") has the details.
  Measured between the calls of `vkQueuePresentKHR` in a virtual KWin, the last 60 s with random input, share of the gaps within 14 to 19 ms: 99.3 % in ST1D1 (at a load of 13) and 99.5 % in ST2RAA, 99th percentile 16.9 ms.
  Four games at once in the heaviest levels (ST2RAA, ST2RR3, ST2RAB, ST1RR2): 58 to 60 pictures a second each, 94 to 98 % even, full game speed. How much other programs take from the shared cache and the memory still matters: under
  heavier load pictures in between are left out first, and the game keeps its speed.
* **First start**: the renderer compiles its pipelines when something is drawn for the first time, and waits for them: stops of 80 to 290 ms at the title and at the start of a level. They stay in `~/.cache/tak2`; with them there are none.
  What remains are the game's own loading steps, up to 200 ms while the loading screen shows.
* **Reset**: X + B + START held (or the memory card menu's way to the console's own menu) starts the game again, as on the console (`Game::reset`): threads, memory and registers as after power-on, the clock goes on.
* **Exit**: `_Exit` after everything is closed. The renderer's last references are static objects and go after the Vulkan layers have put away theirs, which crashed in gamescope's layer. A window destroyed from outside or a display
  server that died ends the game with a message and code 1 (Xlib calls `exit`; on Wayland the graphics driver may wait for the dead server for ever). Closing takes at most 3 seconds, whatever hangs.
* **SDK list**: `tools/port/data/sdk_stubs.txt` says which SDK functions the runtime replaces. It used to follow `config/G2FE78/symbols.txt`; the SDK functions named there since then
  (OSGetCurrentContext, VIGetRetraceCount, the real VISetPostRetraceCallback ...) would have become stubs.

**Checked** without a window on a desktop: headless gamescope (X11) and a virtual KWin (Wayland), SDL's dummy audio driver, `--wav` and `TAK2_DEVICE_WAV` files. Boot, the logo and intro movies, title, menus, the
first dream level and a warp into each of the 20 levels; saving on the memory card (games 1 and 2) in one run and loading it in the next; two players in three of the Dinky Games; save states; window sizes, full screen, both ways to quit, also in the middle of a movie.

**Speed**: the game draws 30 pictures a second, as on the console; with `framerate = 60` a picture in between is computed for each. On a Ryzen 9 5950X with a GeForce RTX 3070 Ti a tick of the game (33 ms) takes the emulation thread 8 ms and
the window thread 5 to 7 ms, at the same time.

## Mobile groundwork (what exists, what is missing)
* No run-time code generation anywhere: the interpreter is a plain C++ loop, overrides are compiled ahead of time (`tools/port/gen_overrides.py`), trampolines are table entries.
* Speed: measured ~12 ms/frame in-level on an Apple-silicon Mac. A phone core is 2-3x slower, so 60 fps needs the ahead-of-time translation of hot guest functions (queue item 5).
* Missing: touch controls, app packaging (Xcode project / Gradle module around `tak2`), a document picker for the disc image, lifecycle (suspend/resume must pause the emulation thread and the audio stream), and an in-process Bink decoder.

## CI
`.github/workflows/runtime.yml` builds the shell on macOS without game data. It has never run.

## Touch controls (groundwork)
`runtime/src/shell_aurora.cpp`: a virtual gamepad (left stick, A B X Y Z Start) is drawn over the 640x480 picture and driven by SDL finger events (`AURORA_SDL_EVENT` -> `touch_event`), merged into the PAD state in `pump()`.
NOTE: the overlay is drawn with ImGui over the window, so `--screenshot` (which saves the GX framebuffer) does not show it; it has not been verified visually or with real touches here. Always on when the build defines `TAK2_MOBILE`; `--touch` enables it on desktop (mouse clicks then act as touches). Layout constants are in `kTouchBtns`. Missing: multitouch tuning, haptics, a layout editor,
and drawing in the letterbox bars of 16:9 phones (the overlay lives inside the 4:3 game area).

## Cross-compile check (2026-10-04)
`tools/port/xcheck.sh` (zig's bundled clang + libc via `pip install ziglang`): the interpreter, HLE OS, GX FIFO translator, AX DSP, platform_crash, gm_glue, card_hle, 20 generated host overrides and 5 AOT files all COMPILE for `x86_64-linux-gnu` and `x86_64-windows-gnu` without errors. aarch64-linux-android fails only because zig ships no bionic libc headers (toolchain, not code; use the NDK). Not done: linking (needs Aurora + SDL3 + CMake per platform: no CMake/toolchains on this machine), running, the ImGui touch shell.
