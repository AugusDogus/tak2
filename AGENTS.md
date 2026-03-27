# AGENTS.md

Instructions for AI coding agents working with this codebase.

<!-- opensrc:start -->

## Source Code Reference

Source code for dependencies is available in `opensrc/` for deeper understanding of implementation details.

See `opensrc/sources.json` for the list of available packages and their versions.

Use this source code when you need to understand how a package works internally, not just its types/interface.

### Fetching Additional Source Code

To fetch source code for a package or repository you need to understand, run:

```bash
npx opensrc <package>           # npm package (e.g., npx opensrc zod)
npx opensrc pypi:<package>      # Python package (e.g., npx opensrc pypi:requests)
npx opensrc crates:<package>    # Rust crate (e.g., npx opensrc crates:serde)
npx opensrc <owner>/<repo>      # GitHub repo (e.g., npx opensrc vercel/ai)
```

<!-- opensrc:end -->

## Ghidra Headless Workflow

This repo has a local patched GameCube Ghidra loader fork at `/home/augie/dev/Ghidra-GameCube-Loader`.

The active local Ghidra user extension install is under:

`~/.config/ghidra/ghidra_12.0.4_DEV/Extensions/GameCubeLoader`

Prefer the patched GameCube loader for headless DOL work instead of falling back to the rebuilt ELF when possible. The patched loader supports headless import of `orig/G2FE78/sys/main.dol` and accepts explicit non-interactive loader options for workflows that upstream handled with GUI prompts.

Supported headless loader options:

- `-loader-manualMapPaths /abs/path/file.map` for DOLs and RAM dumps
- `-loader-manualMapPaths "main=/abs/path/main.map;module1=/abs/path/module1.map"` for REL workflows
- `-loader-relBaseAddrs "module1=0x80500000;module2=0x80600000"`
- `-loader-relBssAddrs "module1=0x80700000;module2=0x80800000"`

Important CLI note: `analyzeHeadless` expects loader option values as separate argv tokens, not `-option=value`.
