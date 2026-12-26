# Third-party components

This project's own files are licensed under the GNU General Public License v3.0 (see `LICENSE`). The components below keep their own
licenses; the GPL-3.0 is compatible with each of them.

| Component | Where | License |
|---|---|---|
| decomp-toolkit project template (`configure.py`, `tools/project.py`, `tools/download_tool.py`, `tools/decompctx.py`, `tools/changes_fmt.py`, `tools/transform_dep.py`, `docs/{dependencies,getting_started,symbols,splits,common_bss,comment_section,github_actions}.md`) | repository | CC0 1.0 (https://github.com/encounter/dtk-template) |
| `tools/ninja_syntax.py` | tools/ | Apache License 2.0 (Google Inc., from the Ninja project) |
| zlib 1.1.4 sources | `src/zlib/` | zlib license (Jean-loup Gailly and Mark Adler), see the headers |
| Nintendo's Dolphin SDK, decompiled | `include/sdk/`, `src/dolphin/` | mostly from [doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004), which states **no licence**; parts from [projectPiki/pikmin2](https://github.com/projectPiki/pikmin2), [doldecomp/mkdd](https://github.com/doldecomp/mkdd), [bfbbdecomp/bfbb](https://github.com/bfbbdecomp/bfbb), [karamzov123/fzero-gx-decomp](https://github.com/karamzov123/fzero-gx-decomp) and [dbalatoni13/nfsmw](https://github.com/dbalatoni13/nfsmw) (the VM library), all CC0 1.0. The SDK itself is Nintendo's; each file names its origin |
| CodeWarrior runtime helpers | `src/Runtime/` | from [projectPiki/pikmin2](https://github.com/projectPiki/pikmin2) (CC0 1.0) |
| newlib 1.8.2 | `src/libc/`, `src/libm/`, `include/newlib/` | BSD-style licences, see `include/newlib/COPYING.NEWLIB`. SN Systems' changes to it follow [emoose/re4](https://github.com/emoose/re4) (CC0 1.0) |
| GCC support library and headers | `src/libgcc/`, `va-ppc.h` parts of `include/newlib/` and `src/libc/` | GNU GPL 2.0 or later (GCC 2.95.3, EGCS 1.1.2), `libgcc2.c` with its linking exception |
| SN Systems' runtime (libsn), decompiled | `src/libsn/` | from [emoose/re4](https://github.com/emoose/re4) and [dbalatoni13/nfsmw](https://github.com/dbalatoni13/nfsmw) (CC0 1.0); `malloc.c`, `builtin-delete.c` and `tors.c` written for this project |
| Bink video, decompiled | `src/bink/`, `include/bink/` | from [mitsevox/n100f](https://github.com/mitsevox/n100f) (CC0 1.0). Contains Takuya Ooura's FFT package and parts of the Independent JPEG Group's software (`src/bink/src/sdk/IJG-README`) |
| XML reader | `src/xml/` | written for this project, partly after [thebabyhippo303/dbzsagas-decomp](https://github.com/thebabyhippo303/dbzsagas-decomp) (CC0 1.0) |
| stb_image | `runtime/third_party/stb_image.h` | public domain / MIT (Sean Barrett) |
| Aurora | fetched by `build.sh` into `deps/aurora` (not in this repository); `patches/aurora/` changes it and contains six later commits of Aurora itself (26371ce, 0b39c95, 2bf0825, 3094e04, f77492f, e938637) | MIT (Luke Street) |
| SDL3 | downloaded by Aurora's CMake at build time | zlib license (Sam Lantinga and contributors) |
| Dawn (WebGPU) | downloaded by Aurora's CMake at build time | BSD 3-Clause (The Dawn & Tint Authors) |
| abseil, xxHash, fmt, nod | downloaded by Aurora's CMake at build time | their own licenses (abseil Apache 2.0, xxHash BSD 2-Clause, fmt MIT, nod MIT or Apache 2.0) |
| FFmpeg (optional, for the game's movies) | not in this repository: `build.sh` copies an `ffmpeg` executable you already have into your own app bundle on macOS; the Linux app calls the one of the system | LGPL 2.1 or later; a build with GPL parts enabled (e.g. Homebrew's) is GPL 2.0 or later. Its source: https://ffmpeg.org |
| Build tools downloaded by `configure.py` (decomp-toolkit, objdiff, wibo, binutils, compilers) | `build/` | their own licenses; the SN ProDG and Metrowerks compilers are proprietary and fetched from the usual decomp mirrors, not redistributed here |
