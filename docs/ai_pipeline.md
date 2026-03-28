# AI-Assisted Reverse-Engineering Pipeline

This repository now includes an opinionated automation entrypoint for reverse-engineering
work:

```sh
python tools/re_pipeline.py
```

The pipeline is designed to do useful work even when only the local dump and the current
decomp build are available. If headless Ghidra is installed, it upgrades automatically.

## What It Does

1. Verifies the expected game inputs exist under `orig/<GAMEID>/`.
2. Runs `configure.py` and `ninja` unless `--skip-build` is passed.
3. Reads the generated decomp metadata from:
   - `build/<GAMEID>/config.json`
   - `build/<GAMEID>/report.json`
   - `config/<GAMEID>/symbols.txt`
4. Builds a prioritized work queue of unnamed contiguous function clusters.
5. Runs the existing Ghidra bootstrap script headlessly when `analyzeHeadless` is available.

Outputs are written under `build/<GAMEID>/ai_pipeline/`.

## Generated Files

- `inventory.json`
  Detects the main DOL and disc images for the target version.
- `work_queue.json`
  Prioritized RE targets derived from the current generated symbol table.
- `ghidra_status.json`
  Result of the optional headless Ghidra stage.
- `summary.md`
  Human-readable summary of the current automation run.

## Headless Ghidra

If Ghidra is installed, set one of:

```sh
export GHIDRA_HEADLESS=/path/to/support/analyzeHeadless
```

or:

```sh
export GHIDRA_INSTALL_DIR=/path/to/ghidra
```

The pipeline will then import `orig/<GAMEID>/sys/main.dol` and run
`tools/ghidra/inspect_tak2_bootstrap.py`, writing the log to
`build/<GAMEID>/ai_pipeline/ghidra_bootstrap.log`.

## Intended Usage

The point of this pipeline is to make AI-driven work targetable:

- Run `python tools/re_pipeline.py`.
- Read `build/<GAMEID>/ai_pipeline/work_queue.json`.
- Let the agent take the top cluster, inspect relevant generated assembly and Ghidra
  outputs, then promote the chosen cluster into a real split/source unit.

That keeps the reverse-engineering loop machine-generated and repeatable instead of relying
on ad hoc manual Ghidra sessions.
