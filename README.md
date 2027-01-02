<p align="center"><img src="assets/banner.jpg" alt="The title screen of Tak 2: The Staff of Dreams"></p>

# Tak 2: The Staff of Dreams

[![Check]][actions] [![Matching]](docs/code_map.md) [![Progress]](https://decmp.dev/AugusDogus/tak2) [![License]](LICENSE)

[Check]: https://github.com/AugusDogus/tak2/actions/workflows/check.yml/badge.svg
[actions]: https://github.com/AugusDogus/tak2/actions/workflows/check.yml
[Matching]: https://img.shields.io/badge/main.dol-100%25%20matching-brightgreen
[Progress]: https://api.decmp.dev/badge/AugusDogus/tak2.svg?label=objdiff
[License]: https://img.shields.io/badge/license-GPL--3.0-blue

The complete source code of *Tak 2: The Staff of Dreams* (GameCube, 2004), reconstructed as readable C++. It builds a `main.dol` that is identical, byte for byte, to the one on the USA disc (`G2FE78`).

To play it on your computer, get [Jibolba](https://github.com/AugusDogus/jibolba), the native port for Windows, macOS and Linux that is compiled from this source.

> [!IMPORTANT]
> The game itself is not included, and none of its models, textures, sounds or movies. You need your own copy to build this.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/progress-dark.svg">
  <img src="assets/progress.svg" width="1024" alt="Treemap of the code in main.dol: 35 units of the game and the libraries, all built from source">
</picture>

<sub>Everything in the program, by size of code. Each rectangle is one source file of the game or one library.</sub>

## Building

You need [git](https://git-scm.com), [uv](https://docs.astral.sh/uv/getting-started/installation/) and your disc image as an `.iso`. uv and the build download everything else, also Python and the compilers.

```sh
git clone https://github.com/AugusDogus/tak2.git
cd tak2
uv run tools/setup/check_disc.py /path/to/Tak2.iso
uv run configure.py
uv run ninja
```

After about half a minute you should see `build/G2FE78/main.dol: OK`. This verifies the whole executable. The [progress report](docs/contributing.md#objdiff) compares individual files before linking.

This works on Linux (x86-64). macOS and Windows are untested, see [Dependencies](docs/dependencies.md).

## Finding your way

- [Where to find what](docs/code_map.md): the folders, the 35 units, and what is certain and what is a guess
- [How the game runs](docs/how_the_game_runs.md): start, frames, sound, levels
- [Source layout](docs/source_layout.md): headers, names and the traps of the compiler
- [Contributing](docs/contributing.md): how to check a change, and how to build a modified game

Better names, clearer code and corrected comments are welcome, as long as `main.dol` stays identical. Questions and mistakes: [open an issue](https://github.com/AugusDogus/tak2/issues).

## Credits

This project started in March 2026. In December it was rebuilt on the code of [liam02k/tak2](https://github.com/liam02k/tak2), about 9,200 files with one function each, which were then completed, merged into
the original 35 units and named. It uses [dtk-template](https://github.com/encounter/dtk-template), [decomp-toolkit](https://github.com/encounter/decomp-toolkit),
[objdiff](https://github.com/encounter/objdiff) and [wibo](https://github.com/decompals/wibo), and library sources from other decompilations. [`THIRD_PARTY.md`](THIRD_PARTY.md) lists them all.

Licensed under the [GPL-3.0](LICENSE); third-party parts keep their own licences. *Tak 2: The Staff of Dreams* belongs to its rights holders, and this project is not affiliated with them.
