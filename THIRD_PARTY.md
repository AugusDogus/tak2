# Third-party components

| Component | Where | License |
|---|---|---|
| decomp-toolkit project template (`configure.py`, `tools/project.py`, `tools/download_tool.py`, `tools/decompctx.py`, `tools/changes_fmt.py`, `tools/transform_dep.py`, `docs/{dependencies,getting_started,symbols,splits,common_bss,comment_section,github_actions}.md`) | repository | CC0 1.0 (https://github.com/encounter/dtk-template) |
| `tools/ninja_syntax.py` | tools/ | Apache License 2.0 (Google Inc., from the Ninja project) |
| zlib 1.1.4 sources | `src/zlib/` | zlib license (Jean-loup Gailly and Mark Adler), see the headers |
| stb_image | `runtime/third_party/stb_image.h` | public domain / MIT (Sean Barrett) |
| Aurora | fetched by `build.sh` into `deps/aurora` (not in this repository); `patches/aurora/` changes it | MIT (Luke Street) |
| Dawn, SDL3, abseil, xxHash, fmt, nod | downloaded by Aurora's CMake at build time | their own licenses |
| Build tools downloaded by `configure.py` (decomp-toolkit, objdiff, wibo, binutils, compilers) | `build/` | their own licenses; the SN ProDG and Metrowerks compilers are proprietary and fetched from the usual decomp mirrors, not redistributed here |
