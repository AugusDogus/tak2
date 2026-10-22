# iOS and Android: what exists and what is missing

Nothing here has been built or run on a phone. This lists the groundwork in the code and the steps still needed.

## Already in place
* No run-time code generation. Hot guest code is translated at build time (docs/port/aot.md); decompiled game code runs as ordinary C++ (docs/port/hybrid.md). Both work under iOS' no-JIT rule.
* `runtime/src/platform.h`: guest memory (mmap) and process helpers behind one header; the movie path that spawns `ffmpeg` is the only code that needs a process (see "Movies").
* Touch controls: virtual stick + A B X Y Z Start drawn with ImGui over the picture, driven by SDL finger events (`--touch`; always on when `TAK2_MOBILE` is defined). docs/port/portability.md.
* Lifecycle: Aurora's `AURORA_PAUSED` / `AURORA_UNPAUSED` events set `shell::paused()`; the main loop then stops releasing frames (the emulation thread blocks) and pauses the audio stream.
* Memory card saves live in `--card-dir` (pass the app's private data directory).
* Performance: 7.6 ms/frame in a heavy level on an Apple-silicon Mac with the 800 hottest functions translated (docs/port/aot.md). Phone cores are expected to be 2-3x slower; translate more functions (`tools/port/aot_build.sh 1500`) and build the game library with `-O2`/`-Os` as size allows.

## To do for iOS
1. Xcode project: `cmake -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DTAK2_AURORA=ON runtime`; link SDL3 as an xcframework; Aurora has an iOS device layer (`lib/device_ios.mm`).
2. Define `TAK2_MOBILE=1`; keep `runtime/aot` out of the repo (it embeds game code) and generate it on the build machine from your own DOL.
3. The disc image: UIDocumentPicker (Files app) -> copy or security-scoped bookmark -> path passed to `--iso`. The DOL is read from the image (`sys/main.dol`); today `--dol` and `--env` are separate arguments: add a loader that extracts `main.dol` from the ISO and generates the `env` tables on first run (tools/port/export_env.py logic in C++, or ship the env files).
4. Audio session category (playback), interruption handling (pause).
5. Orientation: landscape; letterbox to 4:3 is done by the shell, the touch overlay lives inside the 4:3 area (draw it in the side bars on 16:9 phones).

## To do for Android
1. Gradle module with the NDK CMake build (`-DANDROID_ABI=arm64-v8a`), SDL3's Java activity, `AAudio` through SDL.
2. Storage: Storage Access Framework for the disc image (a content URI must be opened with a file descriptor; the disc reader currently takes a path: add an fd-based `Disc` constructor), `getFilesDir()` for saves.
3. Vulkan via Aurora/Dawn; shader and pipeline caches (`pipeline_cache.db`, `dawn_cache.db`) go to the app cache directory. If they ever get corrupted the symptom is `[FATAL: aurora::gfx::gx;unhandled tcg src N]` at start: delete them.

## Movies
Bink videos are skipped by default. `--fmv` pipes them through an external `ffmpeg`, which is impossible on both phones: link libavcodec/libavformat (LGPL, dynamic) into the app and decode in-process (the interface in `runtime/src/shell_aurora.cpp` `play_movie` is one function).
