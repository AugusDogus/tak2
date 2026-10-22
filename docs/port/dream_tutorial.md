# Dream tutorial (ST1N1) - SOLVED by the input driver (2026-10-04, later)

**The tutorial works end to end; there was no engine bug.** Tak has to stand right at the cage (the hanging totem) and hit it: the melee hit sphere is only about 0.8 units in front of Tak, and the cage blocks Tak ~0.9 units from its centre
(-863.8, ., 15.95), so the working spot is **(-864.6, 15.35) facing the cage (heading ~45 deg)**. Earlier attempts swung from 1.5-6 units away and never reached it. When the cage dies: the cage script kills its particles, triggers `dummy_spawner`
(`TriggerEventDataToActor 0x20011`), flying "Dummy" enemies appear in the arena (`Dummy__ProcessIdleMovement/ProcessSwoop`), Tak beats them (B taps), the screen whites out and the game moves Tak into the first dream world
(position jumps to ~(-137, 124, 6)), followed by a long cutscene sequence (Tak, SrLac, light).

Run it (real clock, offscreen): `tools/port/dream_bot.sh 12000` - uses `TAK2_BOT="3800:-864.6:15.35:0.3:40"`: from frame 3800 steer Tak (analog stick, closed loop on his position read from guest memory) to the point, then tap B every 40 frames.
`TAK2_BOT` accepts several stages separated by `;` (`F0:X:Z[:TOL[:EVERY[:BUTTONS]]]`, the stage with the largest F0 <= frame is active, `nan` for X = tap in place, a target more than 400 units away idles).
Screenshots: docs/port/shots/st1n1_arena_enemies.png, st1n1_arena_victory.png, st1n1_cutscene_tak.png.

Observed afterwards: the "Press B to attack" hint stays on screen during the cutscenes (probably should have been cleared; check `Game__ShowCustomHint` usage), and the sequence runs > 4000 frames.

# Older notes (kept for the tools list)

# Dream tutorial (ST1N1) - state of the investigation (2026-10-04)

Run it: `tools/port/dream_real.sh FRAMES [args]` (REAL clock; presses held >= 4 frames). Control starts at ~3700; the cutscene "Hello" ends at ~3434.

## What is established
* The level is **ST1N1** (its DBU contains dreamstaff, blobbie + blobbiespawner, deathwatcher, mirrorimage, alchemy dream animals, pit monster). The script check `Game__IsCurrentLevel("Intro")` in earlier notes was a different, unrelated level name.
* Director script ctx 814E302C, after the cutscene: `Avatar__PlaceInWorldXYZ(-863.7, 122.9, 10.2)` (x, **y = up**, z), `Game__ShowCustomHint` ("Press B to attack"), then every ~200 frames: `Instance__ExistsByName("breakable_cage")`, `IsEnvActorFromInstanceNameAvailable("breakable_cage")`, and the voice-over DR1_450x. Both calls return 1 while the cage lives.
* The cage is the glowing **hanging totem** (with its mirror image below the floor). Two env actors (`breakable_cage` 8154F1F8, `breakable_cage1` 8154E110, vptr 80369078, hp float at +0x7C = 100.0, category bits at +0x10 incl. 0x02000000). Their scripts (ctx 8154F028 / 8154DF40) only call `RegisterEventEntryPoint(1)`, set the category and start the `JujuJarAttract` particle: they react to an EVENT.
* Tak at heading 0.785 rad (45 degrees in x/z) throws/attacks towards +x,+z; the cage is at (-863.8, 121-125, 16): about 6 units away, and after `--tele 3900 -868 122.9 11.8` it lies straight ahead. B (melee swing, swoosh) and Y (thwark throw, `Avatar__LaunchWeaponAtTarget`, `ThwarkThrowTargetCheck` returns 0) both run, and **neither ever writes the cage's hp, nor sends it an event**.
* Calling the engine's mark-for-death on both cages (`TAK2_CALL="4000:8023AF58:8154F1F8:0:0.01,4000:8023AF58:8154E110:0:0.01"`) makes the cage script receive both death events (List__Delete x2), the totem disappears, `IsEnvActorFromInstanceNameAvailable` turns 0 but `Instance__ExistsByName` stays 1 and the director then polls every 6 frames forever, nothing else happens within 2000 frames. So breaking the cage is necessary but the follow-up (enemies appearing) needs more than that death, or the instance has to disappear.
* Same behaviour with overrides and AOT off, and with the fast clock: not an override bug.

## Tools
`TAK2_NATIVELOG=1|2|3` (3 prints string args and `[ret]` values pushed by natives), `TAK2_CALL=FRAME:FN:r3:r4:f1`, `TAK2_CALLSET=F0-F1` (unique call targets with counts in a frame window; diff a run with and without a key press to find the code a button runs), `TAK2_OBJTRACE=ADDR:FRAME` (calls whose r3/r4/r5 point into an object), `TAK2_WATCH=ADDR[-ADDR2]`, `TAK2_HPWATCH=1`, `--tele FRAME x y z`.
zsh does not split `$VAR`: use `${=VAR}` for press lists (a silent no-op press cost an hour).

## Open questions / next steps
1. Where does Tak's weapon hit test live? In ST1D1 a swing runs ~120 extra functions (CALLSET diff, e.g. 80074D00, 80084CC0, 80086178, 8010F17C, 8011B8xx, 802A4F04); compare with a swing at the cage.
2. Does the cage need an `Exploder` weapon-hit response (`Simple__SetWeaponHitResponse`, `Exploder__SetMeleeBreaks` natives) that the script never sets here? Check the entry point 1 handler of ctx 8154F028 (needs a script-bytecode disassembler for the DBU `.dbl` script section).
3. Which script sends event 1 to the cage (TriggerEvent/TriggerEventDataToActor are called once at init for "Tak_mirror3")?
