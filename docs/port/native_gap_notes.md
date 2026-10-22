
## Reading the table
* **scan: ok** = the portable-source transformer + clang accept the unit (a host version can be generated). Everything else is a *tooling rejection*: the reasons are the second table (largest first). They are port-side limits (typed memory that is not portified, locals whose address goes to a callee in shapes `stack_locals.py` does not handle, by-value structs, virtual classes with data, ...), not decompilation problems.
* **verify: never-called** = the function was never reached by the verification routes (boot route, 20 level warps, 22 save states + random input, the first 500 frames of the reference session tape). These can only be verified by reaching them: more routes (cutscenes, minigames, the later levels, menus, the save/load screens) or by calling the original with synthetic arguments (not done: would not be a real-use check).
* **verify: partial** = reached but fewer than 12 matching calls (the enable threshold). Same remedy: more play.
* **verify: FAILED** = the host version differs from the original on a real call (RAM bytes, return value, callee calls) or crashed/hung; see the last table and docs/port/bad_overrides.md. Failed functions are not retried until their source changes.
* **disabled by hand / smoke test** = passed verification but breaks the real run (hang, crash, or gameplay divergence from the overrides-off run on the reference session tape / level warps); listed with the reason in bad_overrides.md.
* Careful mode: nothing is enabled without live verification (12 matching calls against the original on the running game, in a verify run that never lets the host version drive the run), and the final list must also pass the smoke test (boot, tape replay, level warps, tape end position equal to the overrides-off run).

## History
* 2026-10-05: 1,660 -> 1,764 enabled (+104) -> 1,763 after the tape end-position check found fn_8025F088 changing gameplay.
* The generator used to drop every unit whose callee had been declared with a different signature by an earlier unit (1,475 of 5,973 candidates). Fixed: one stub per (callee, signature) (`fn_X`, `fn_X_s1`, ...), all calling the same guest address.
* The verifier used to run enabled functions live inside the verify run, so one bad function wrecked the rest of the run (crash/halt after "passing" twice): now `TAK2_VERIFY_NOLIVE` keeps verification passive.
