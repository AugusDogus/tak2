# Library code

The game links the Nintendo SDK, newlib, libgcc, SN's runtime, Bink and zlib. Unlike the game code, these are kept as their
original multi-function source files.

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
- **Origin:** start each file with a comment naming the project and licence it was adapted from. `include/sdk` comes from
  doldecomp/dolsdk2004, which has no licence file: check before publishing.
