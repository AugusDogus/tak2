# Bootstrap SDA Workaround

## Summary

The current Tak 2 bootstrap build matches the original `main.dol`, but it requires a
small post-link patch step.

The root issue is a late data range at `0x80406460..0x804074E0`. In the original DOL,
code accesses that range through the `r13` small-data base. In the raw rebuild, the
same absolute targets are mostly reached through the `r2` small-data base instead.

This means the rebuild is usually semantically correct, but the machine code bytes do
not match the original binary until those encodings are rewritten.

## What Was Proven

- The mismatch is not broad codegen drift. It is overwhelmingly one family of
  small-data relocations.
- The affected instructions are emitted as `R_PPC_EMB_SDA21` placeholders in the
  object files, with `ra=0` before final link.
- `mwldeppc` chooses `r2` vs `r13` during final relocation based on the target section
  family.
- If the late object is temporarily turned into real `.sdata`, the linker emits `r13`
  encodings for those references.
- The GameCube-era linker in use cannot express a second late `r13`-backed small-data
  island after `.sbss` with the LCF features available to us.
- A deterministic rewrite of the affected instructions produces a byte-identical DOL.

## Why The Patch Exists

The project uses the historical linker directly, but the linker is rigid about small-data
 layout:

- `.sdata` and `.sbss` must be contiguous and in that order.
- Explicit `.sdata` input selection inside a custom output section is rejected.
- Newer documented `REGISTER(...)` support for user-defined small-data sections does
  not exist in the older linker versions used here.

So the clean conceptual model is understood, but the toolchain cannot describe Tak 2's
layout directly in the current bootstrap configuration.

## Current Build Behavior

`configure.py` registers a `post-link` build step that runs `tools/patch_sda_base.py`
on `build/G2FE78/main.elf` before `elf2dol`.

The patcher does three things:

1. Scans `.init` and `.text` for `r2`-based late small-data references.
2. Rewrites those instructions to use `r13` with the correct displacement.
3. Restores the startup `_SDA2_BASE_` immediate to the original constant.

Safety checks:

- It only touches the late range `0x80406460..0x804074E0`.
- It only rewrites load/store SDA forms plus `addi`.
- It expects exactly `3271` rewritten instructions, or `0` if rerun on an already
  patched ELF.

## Maintenance Notes

- Treat this as a documented bootstrap workaround, not as the final ideal solution.
- If future work changes the split layout or the number of affected instructions, update
  the patcher intentionally rather than weakening its guards.
- If a cleaner source/config/toolchain solution is discovered later, prefer that over
  this post-link rewrite.
- When debugging linker behavior, remember that `main.elf` in the normal build is
  post-processed after link completion.

## Useful Scripts

- `tools/sda_audit.py`: audits the original and rebuilt DOLs to quantify the `r13` vs
  `r2` mismatch.
- `tools/mwldeppc_probe.py`: fast local probe harness for testing LCF syntax and
  linker behavior without rebuilding the whole project.
