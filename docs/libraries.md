# Library code

The game links the Nintendo SDK, newlib, libgcc, SN's runtime, Bink and zlib. Unlike the game code, these are kept as their
original multi-function source files. zlib has no entry of its own: `src/game/units/resources.cpp` includes it.

- **Declaration:** one file per library in `config/G2FE78/libs/`, defining `LIBS` (see `dolphin_base.py`). Available names:
  `Object`, `Matching`, `NonMatching`, `cflags_prodg`, `cflags_mwcc`, `config`.
- **Splits:** each source file has an entry in `config/G2FE78/splits.txt` with its range in every section it owns.
- **Names:** sources use real names. `symbols.txt` still lists most library functions by address; the link step translates
  through `config/G2FE78/library_names.tsv` (real name, tab, symbols.txt name). Add missing names there. Static functions
  need no entry.
- **Compilers:** the SDK is `GC/1.2.5n` with the flags in `dolphin_base.py`; the VM library a 2.x compiler; newlib, libgcc,
  Bink and libsn are ProDG (GCC). The exact flags differ from the game's and by file.
- **Unused functions:** SN's linker removed unreferenced functions one by one but kept each object's data whole. Leave
  removed functions out with `#if 0 // not in retail`, and keep the data they used (strings, tables) so that offsets agree.
- **Data:** a library file owns all of its data; nothing of it is taken from main.dol except Bink's logo movie (`extract` in
  `config.yml`). A file of which only data is left is still declared, with its functions unused or in `#if 0`
  (`dolphin/mtx/vec.c`, `dolphin/card/CARDNet.c`, `libc/ctype_.c`). mwld drops such a file if nothing refers to it: name one of its
  variables under `FORCEACTIVE` in `ldscript.lcf` (not needed for CodeWarrior objects, `tools/sn_sda.py` marks their data).
- **Alignment:** comes from the types. A range in `splits.txt` that starts at a multiple of 32 after a gap says `align:32`, or dtk cuts
  the gap out of main.dol. SN's linker filled each section to a multiple of 32 bytes: the last file of a section has the zeros in its range.
- **Origin:** start each file with a comment naming the project and licence it was adapted from. `include/sdk` comes from
  doldecomp/dolsdk2004, which has no licence file: check before publishing.
