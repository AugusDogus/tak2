# Dependencies

You install [git](https://git-scm.com) and [uv](https://docs.astral.sh/uv/getting-started/installation/). uv puts ninja, and Python 3.12 or newer if you do not have it, into place for this project alone; `pyproject.toml` names them.
`configure.py` and `ninja` download the rest into `build/`: the compilers, binutils, [decomp-toolkit](https://github.com/encounter/decomp-toolkit), [objdiff](https://github.com/encounter/objdiff) and
[wibo](https://github.com/decompals/wibo), which runs the Windows compilers. All together takes about 350 MB.

Without uv, install Python 3.12 or newer and [ninja](https://ninja-build.org), and leave out `uv run` (`python3 configure.py`, `ninja`).

The disc image has to be an `.iso` (NKit `.iso` works too). Convert `.rvz`, `.ciso` or `.gcz` first, for example with *Convert File…* in [Dolphin](https://dolphin-emu.org).
`check_disc.py` copies `main.dol`, the only file the build needs, to `orig/G2FE78/sys/`, and links `orig/G2FE78/game.iso` to your image. If you move or delete the image later, delete that link or run the command again.

## Linux

On x86-64 everything works; this is where the project was made.

On ARM the build stops at the download of wibo: version 1.0.3 has no ARM build. `configure.py --wrapper` takes another program that runs Windows programs, but nobody has tried that here, and
`unit.py` and `strict.py` always use wibo.

## macOS

Untested. Every tool that the build downloads exists for macOS. wibo is a program for Intel processors, so a Mac with Apple silicon needs Rosetta 2.

## Windows

Untested. In WSL 2 the build should be the same as on Linux. Without WSL, expect these problems:

- `tools/setup/check_disc.py` and `tools/prodg_cc.py`, which starts the game's compiler, create symbolic links. Windows allows that only with Developer Mode or as administrator.
- If the compiler hangs, `prodg_cc.py` stops it with functions that Python does not have on Windows, so the script fails instead of trying again.
- `tools/match/unit.py` starts the compiler with wibo, which is not downloaded on Windows, and `strict.py` needs a Python module that exists only on Unix.
