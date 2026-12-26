# Dependencies

You install git, Python and ninja. `configure.py` and `ninja` download the rest into `build/`: the compilers, binutils,
[decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff) and [wibo](https://github.com/decompals/wibo), which runs the Windows compilers.

- **Python:** 3.12 or newer. The build itself also ran with 3.10, but `tools/match/unit.py` does not.
- **ninja:** from your package manager, or without installing it system-wide:

  ```sh
  python3 -m venv .venv
  .venv/bin/pip install ninja
  export PATH="$PWD/.venv/bin:$PATH"
  ```

## Linux

On x86-64 everything works; this is where the project was made.

On ARM the build stops at the download of wibo: version 1.0.3 has no ARM build. `configure.py --wrapper` takes another program that runs Windows programs, but nobody has tried that here, and
`unit.py` and `strict.py` always use wibo.

## macOS

Untested. Every tool that the build downloads exists for macOS. wibo is a program for Intel processors, so a Mac with Apple silicon needs Rosetta 2. ninja is available as `brew install ninja`.

## Windows

Untested. In WSL 2 the build should be the same as on Linux. Without WSL, expect these problems:

- `tools/setup/check_disc.py` and `tools/prodg_cc.py`, which starts the game's compiler, create symbolic links. Windows allows that only with Developer Mode or as administrator.
- If the compiler hangs, `prodg_cc.py` stops it with functions that Python does not have on Windows, so the script fails instead of trying again.
- `tools/match/unit.py` starts the compiler with wibo, which is not downloaded on Windows, and `strict.py` needs a Python module that exists only on Unix.
