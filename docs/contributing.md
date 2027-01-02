# Contributing

`main.dol` must stay byte-identical. Everything else can get better: names, comments, types, clearer code.

## Steps

1. Build once as the [README](../README.md#building) says. The tools below use what the first `ninja` downloads.
2. Read [Source layout](source_layout.md), at least "Working on a unit" and "Traps".
3. Change a part in `src/game/FOLDER/`, a header, or a unit in `src/game/units/`.
4. Compare the unit. Everything in it depends on what stands before it, so look at all of the output, not only at the function you changed:

   ```sh
   uv run tools/match/unit.py NAME                  # functions, then each data section
   uv run tools/match/unit.py NAME --diff FUNCTION  # the instructions of one function
   uv run tools/match/unit.py --all                 # all 35 units, about 15 seconds
   ```

5. Run `uv run ninja`. A header can change every unit that includes it. The build must end with `build/G2FE78/main.dol: OK`.
6. After a change to the tools, run their tests: `uv run python -m unittest discover -s tests`.

GitHub Actions runs the tests and compiles the 35 units. It has no `main.dol`, so it cannot link or compare: a green check does not mean that the build still matches. Say in a pull request that yours did.

If a unit was renamed or its borders changed, draw the picture of the README again: `uv run assets/progress.py`.

## Building a modified game

The code can also be changed freely: functions and data may grow, because the linker places everything anew. Turn off the comparison with the original first:

```sh
uv run configure.py --non-matching
uv run ninja
```

The result is `build/G2FE78/main.dol`. We have checked that a longer program links, not yet that it runs. `uv run configure.py` without the option turns the comparison on again.

## Names

A new name goes into `config/G2FE78/symbols.txt`, the sources and `docs/names.tsv`, which says where each name comes from. For a method, `config/G2FE78/cxx_names.tsv` needs the name that the compiler
gives it. A name can change the order in which addresses are loaded, so build after each few. How names are formed: [Source layout](source_layout.md#names).

If you find evidence for an original name, note it in `docs/names.tsv`. Please do not present a guess as original.

## Tools in `tools/match/`

| Tool | Use |
|---|---|
| `unit.py NAME` | Compares a unit with the game. `--uses START END` lists who uses a stretch of data |
| `strict.py FILE --quiet --flags="-O2 -ffast-math -I include"` | Compares a single file, compiled alone |
| `cstr.py ADDRESS` | Prints the string at an address |
| `fconst.py ADDRESS` | Prints the float at an address |
| `ab_str.py START END` | Prints all strings of a range |
| `litcheck.py FILE` | Lists float constants of a source file that do not occur in the game's data |

Addresses are hexadecimal, for example `80344CB8`.

## objdiff

[objdiff](https://github.com/encounter/objdiff) compares each object split from the disc (`build/G2FE78/obj/`) with the compiled object passed to the linker
(`build/G2FE78/sda/src/`). After a build, you can compare a single function.

```sh
build/tools/objdiff-cli diff -u main/game/units/dead_mode AvatarDeadMode__Begin
build/tools/objdiff-cli diff -u main/dolphin/os/OS OSInit
```

The compiler gives several local functions the same name in different files. Use `unit:name` in `cxx_names.tsv` or `library_names.tsv` for a name specific to one file,
such as `dolphin/os/OSAlarm:OnReset`. The assembler resolves local branches inside a section. The corresponding entries in `block_relocations` keep those displacements
in the original instructions. objdiff can miss a change of destination outside the current function, so the local branch test checks the bytes against the disc.

The report measures code by function and data by whole section. ProDG leaves some constant pools unnamed and writes pointer offsets both in the data and in the
relocation records. Before linking, `tools/sn_sda.py` labels those pools from the compiled object and keeps each offset in the relocation record alone.
In `symbols.txt`, variable sizes exclude linker padding. The embedded files listed under `extract` are raw bytes, so `noreloc` keeps their contents from being
mistaken for pointers. These files still come from your own disc.

The data test compares the entire initialized sections, including bytes beyond the last symbol, allowing only zero padding added by the linker.
Use `tools/match/unit.py` to check the game's constants and references, and the final SHA-1 to verify the complete executable.

GitHub runs without a disc. To update [decmp.dev](https://decmp.dev/AugusDogus/tak2) after a verified local build, copy
`build/G2FE78/report.json` unchanged to `assets/progress.json`. A change to that report on `main` triggers the upload.

## Before you publish

Never commit files from the disc or made from them. Check your copy with

```sh
uv run tools/setup/audit.py /path/to/Tak2.iso
```

It compares every tracked file with your disc and looks for personal paths and secrets. It ends with an error because of 37 known problems: number tables in the library code (`src/bink`, `src/dolphin`, `src/libm`).
It also lists the large text files (including the progress report) and the banner to review. Any other line needs a look.
