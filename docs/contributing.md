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

A finished build has all that [objdiff](https://github.com/encounter/objdiff) needs: `objdiff.json`, and for each of the 264 objects the original (`build/G2FE78/obj/`) and ours (`build/G2FE78/src/`).
We tried it only with the command line version that the build downloads, not with the window.

**Libraries** work as in other projects:

```sh
build/tools/objdiff-cli diff -u main/dolphin/os/OS OSInit
```

**The game's units** work only in part. objdiff pairs functions by name, and the compiler names a method `Begin__14AvatarDeadMode` where `symbols.txt` has `AvatarDeadMode__Begin`. That leaves 3,724 of the
9,241 functions without a partner. The link step translates the names, so compare its objects in `build/G2FE78/sda/` instead; there only 27 have no partner:

```sh
uv run ninja build/G2FE78/sda/src/game/units/dead_mode.o
build/tools/objdiff-cli diff -c functionRelocDiffs=none \
    -1 build/G2FE78/obj/game/units/dead_mode.o \
    -2 build/G2FE78/sda/src/game/units/dead_mode.o AvatarDeadMode__Begin
```

This shows instructions only. A wrong constant does not show; `unit.py` finds it.

**The report** at the end of `ninja` is not a measure of this project. It says that 99.76% of the code and 37.06% of the data match, although the program is identical, because the names and the layout
of the objects differ before they are linked. In the other direction, it counts functions without a partner as matched, because their unit is marked as complete. What counts is the SHA-1 and `unit.py`.

## Before you publish

Never commit files from the disc or made from them. Check your copy with

```sh
uv run tools/setup/audit.py /path/to/Tak2.iso
```

It compares every tracked file with your disc and looks for personal paths and secrets. It ends with an error because of 37 known problems: number tables in the library code (`src/bink`, `src/dolphin`, `src/libm`).
It also lists two large text files and the banner to review. Any other line needs a look.
