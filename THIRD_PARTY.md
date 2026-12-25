# Third-party components

This project's own files are licensed under the GNU General Public License v3.0 (see `LICENSE`). The components below keep their own
licenses; the GPL-3.0 is compatible with each of them.

| Component | Where | License |
|---|---|---|
| decomp-toolkit project template (`configure.py`, `tools/project.py`, `tools/download_tool.py`, `tools/decompctx.py`, `tools/changes_fmt.py`, `tools/transform_dep.py`, `docs/{dependencies,getting_started,symbols,splits,common_bss,comment_section,github_actions}.md`) | repository | CC0 1.0 (https://github.com/encounter/dtk-template) |
| `tools/ninja_syntax.py` | tools/ | Apache License 2.0 (Google Inc., from the Ninja project) |
| zlib 1.1.4 sources | `src/zlib/` | zlib license (Jean-loup Gailly and Mark Adler), see the headers |
| Dolphin SDK headers and sources, decompiled | `include/sdk/`, `src/dolphin/` | from doldecomp/dolsdk2004 (**no licence stated**), projectPiki/pikmin2 and doldecomp/mkdd (CC0); each file names its origin |
| stb_image | `runtime/third_party/stb_image.h` | public domain / MIT (Sean Barrett) |
| Aurora | fetched by `build.sh` into `deps/aurora` (not in this repository); `patches/aurora/` changes it | MIT (Luke Street) |
| SDL3 | downloaded by Aurora's CMake at build time | zlib license (Sam Lantinga and contributors) |
| Dawn (WebGPU) | downloaded by Aurora's CMake at build time | BSD 3-Clause (The Dawn & Tint Authors) |
| abseil, xxHash, fmt, nod | downloaded by Aurora's CMake at build time | their own licenses (abseil Apache 2.0, xxHash BSD 2-Clause, fmt MIT, nod MIT or Apache 2.0) |
| FFmpeg (optional, for the game's movies) | not in this repository: `build.sh` copies an `ffmpeg` executable you already have into your own app bundle | LGPL 2.1 or later; a build with GPL parts enabled (e.g. Homebrew's) is GPL 2.0 or later. Its source: https://ffmpeg.org |
| Build tools downloaded by `configure.py` (decomp-toolkit, objdiff, wibo, binutils, compilers) | `build/` | their own licenses; the SN ProDG and Metrowerks compilers are proprietary and fetched from the usual decomp mirrors, not redistributed here |
