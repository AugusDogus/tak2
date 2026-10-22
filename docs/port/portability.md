# Portability status (macOS / Windows / Linux / iOS / Android)

State of the runtime (`runtime/`) per platform. Everything OS-specific lives in `runtime/src/platform.h`, `platform_crash.cpp` and the window shell (`shell_aurora.cpp`, which only talks to Aurora/SDL3).

| piece | macOS | Linux | Windows | iOS | Android |
|---|---|---|---|---|---|
| guest address space (`platform::reserve_guest`) | mmap (tested) | mmap (same code, untested) | VirtualAlloc, 56 MB committed (written, untested) | mmap; ordinary VM, no JIT needed | mmap |
| interpreter, HLE OS, GX bridge, AX mixer | tested | should build as is | needs clang/clang-cl or MinGW (uses `__builtin_bswap32`, GCC-style attributes); MSVC proper is not supported | same | same |
| host overrides (decompiled code run natively) | tested | same | the generated code is C++17, no platform calls; verifier crash guard is POSIX-only (`VERIFY_SIGSAFE` off on Windows) | same, AOT only (no JIT) | same |
| crash backtrace (`TAK2_CRASHBT`) | execinfo | execinfo | SetUnhandledExceptionFilter + CaptureStackBackTrace (untested) | no-op | no-op |
| window / GPU | Aurora (Metal) tested | Aurora (Vulkan) untested | Aurora (D3D12/Vulkan) untested | needs a UIKit/SDL3 app shell | needs an SDL3 activity |
| audio out | SDL3 stream (`shell::audio_open/push`) | same | same | same | same (low-latency AAudio via SDL3) |
| input | Aurora PAD (keyboard + gamepad) | same | same | **touch overlay needed** (maps to the 12-byte PADStatus in `pad_source`) | **touch overlay needed** |
| movies (Bink) | ffmpeg pipe (`platform::pipe_open`) | same | `_popen` | **no process spawning**: link libavcodec as a library | same as iOS |
| disc image | read through `disc.cpp` (plain file) | same | same | file picker / document provider needed | Storage Access Framework needed |

## Mobile groundwork (what exists, what is missing)
* No run-time code generation anywhere: the interpreter is a plain C++ loop, overrides are compiled ahead of time (`tools/port/gen_overrides.py`), trampolines are table entries.
* Speed: measured ~12 ms/frame in-level on an Apple-silicon Mac. A phone core is 2-3x slower, so 60 fps needs the ahead-of-time translation of hot guest functions (queue item 5).
* Missing: touch controls, app packaging (Xcode project / Gradle module around `tak2`), a document picker for the disc image, lifecycle (suspend/resume must pause the emulation thread and the audio stream), and an in-process Bink decoder.

## CI
`.github/workflows/runtime.yml` builds the shell on ubuntu, windows and macos. It has never run; the first red build is expected to be Aurora's dependencies on Linux or the `-ffp-contract=off -fsigned-char` flags on clang-cl.

## Touch controls (groundwork)
`runtime/src/shell_aurora.cpp`: a virtual gamepad (left stick, A B X Y Z Start) is drawn over the 640x480 picture and driven by SDL finger events (`AURORA_SDL_EVENT` -> `touch_event`), merged into the PAD state in `pump()`.
NOTE: the overlay is drawn with ImGui over the window, so `--screenshot` (which saves the GX framebuffer) does not show it; it has not been verified visually or with real touches here. Always on when the build defines `TAK2_MOBILE`; `--touch` enables it on desktop (mouse clicks then act as touches). Layout constants are in `kTouchBtns`. Missing: multitouch tuning, haptics, a layout editor,
and drawing in the letterbox bars of 16:9 phones (the overlay lives inside the 4:3 game area).

## Cross-compile check (2026-10-04)
`tools/port/xcheck.sh` (zig's bundled clang + libc via `pip install ziglang`): the interpreter, HLE OS, GX FIFO translator, AX DSP, platform_crash, gm_glue, card_hle, 20 generated host overrides and 5 AOT files all COMPILE for `x86_64-linux-gnu` and `x86_64-windows-gnu` without errors. aarch64-linux-android fails only because zig ships no bionic libc headers (toolchain, not code; use the NDK). Not done: linking (needs Aurora + SDL3 + CMake per platform: no CMake/toolchains on this machine), running, the ImGui touch shell.
