# Tak 2: The Staff of Dreams (decompilation)

Work-in-progress decompilation of **Tak 2: The Staff of Dreams** for Nintendo GameCube.

This repository does **not** contain the game. You need your own copy of the disc (or a personal backup) and must place it under `orig/` locally.

## Supported version

| ID       | Region / notes        |
| -------- | --------------------- |
| `G2FE78` | USA (NTSC-U), default |

Other regional builds use different six-character IDs; add a new entry under `config/` and in `VERSIONS` inside `configure.py` if you target them.

## Dependencies

- **Python 3** (for `configure.py`)
- **ninja** — on Arch/CachyOS: `sudo pacman -S ninja`

See [docs/dependencies.md](docs/dependencies.md) for Windows and macOS.

## Quick start

1. **Add your dump** under `orig/G2FE78/`:
   - **Recommended:** put a single disc image (GCM/ISO, RVZ, WBFS, etc.) in that folder — [decomp-toolkit](https://github.com/encounter/decomp-toolkit) can read it via `object_base`, or  
   - Extract the disc (e.g. Dolphin “Extract Entire Disc”) so `sys/main.dol` exists at `orig/G2FE78/sys/main.dol`.

2. **Set the DOL hash**:
   - If you extracted the disc and have `orig/G2FE78/sys/main.dol`, run:
     ```sh
     sha1sum orig/G2FE78/sys/main.dol
     ```
   - If you only have a disc image in `orig/G2FE78/`, extract the disc first so you can hash `sys/main.dol`, or otherwise derive the hash from the extracted DOL before editing the config.

   Copy the hash into:
   - `config/G2FE78/config.yml` → `hash:`
   - the first column of the matching line in `config/G2FE78/build.sha1` (path should stay `build/G2FE78/main.dol`).

   If the game ships **REL** files you want to build, list them under `modules:` in `config.yml`, add their symbols/splits paths, then extend `build.sha1` and run `dtk shasum` as in [docs/getting_started.md](docs/getting_started.md). The config currently targets **main DOL only** until you confirm modules on your dump.

3. **Configure and run the first analysis build:**
   ```sh
   python configure.py
   ninja
   ```

   For Tak 2 specifically, the current bootstrap matches the original DOL through a
   documented post-link workaround for a late small-data linker mismatch. See
   [Bootstrap SDA workaround](docs/bootstrap_sda_workaround.md).

4. **Optional:** If you have a linker `.map` from the disc, see “Using a `.map`” in [docs/getting_started.md](docs/getting_started.md) to speed up initial symbols/splits.

## Tooling and docs

- [decomp-toolkit](https://github.com/encounter/decomp-toolkit) — analyzer, splitter, linker integration  
- [objdiff](https://github.com/encounter/objdiff) — local diff workflow after `objdiff.json` is generated  
- [GC/Wii decomp Discord](https://discord.gg/hKx3FJJgrV) (`#dtk` for toolkit help)  
- Project template docs: [Getting started](docs/getting_started.md), [Symbols](docs/symbols.md), [Splits](docs/splits.md), [GitHub Actions](docs/github_actions.md)
- Project notes: [Bootstrap SDA workaround](docs/bootstrap_sda_workaround.md)
- AI workflow: [AI-assisted reverse-engineering pipeline](docs/ai_pipeline.md)

## License

See [LICENSE](LICENSE). Replace with your project’s license if you change terms.
