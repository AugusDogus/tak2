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

Prefer a patched GameCube Ghidra loader for headless DOL work instead of falling back to the rebuilt ELF when possible. A patched loader can support headless import of `orig/G2FE78/sys/main.dol` and explicit non-interactive loader options for workflows that upstream handled with GUI prompts.

Patched loader fork:

- `https://github.com/AugusDogus/Ghidra-GameCube-Loader`

Supported headless loader options:

- `-loader-manualMapPaths /abs/path/file.map` for DOLs and RAM dumps
- `-loader-manualMapPaths "main=/abs/path/main.map;module1=/abs/path/module1.map"` for REL workflows
- `-loader-relBaseAddrs "module1=0x80500000;module2=0x80600000"`
- `-loader-relBssAddrs "module1=0x80700000;module2=0x80800000"`

Important CLI note: `analyzeHeadless` expects loader option values as separate argv tokens, not `-option=value`.

Example:

```bash
/path/to/ghidra/support/analyzeHeadless /tmp/ghidra tak2 \
  -import orig/G2FE78/sys/main.dol \
  -loader-manualMapPaths /abs/path/main.map \
  -scriptPath tools/ghidra \
  -postScript InspectTak2Bootstrap.java
```
