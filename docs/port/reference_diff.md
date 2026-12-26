# Port vs the reference playthrough (private reference, not committed)

Reference: a compressed 31-minute recording (`build/port/reference/video/`, local only, never copied here). Content and feel only. Compared on 2026-10-05; port numbers are from offscreen runs.

## Fixed in this pass
| area | reference | port before | now |
|---|---|---|---|
| title music | audible from the first seconds | **none** (the DVD audio stream was not implemented) | plays (title `intro.ADP`, tutorial `ST1N1.ADP`, ...); spectrum and level in the same range as the reference (docs/port/audio.md) |
| dream-level vignette and cutscene wash | soft dark torn-edge frame over the whole picture, white-outs inside it | dropped in 16:9 (ghost) | drawn across the whole 16:9 view (EFB copy widened, docs/port/display.md) |
| noise | clean | constant noise in the first real session (device path) | ring buffer + own resampler to the device rate (not verifiable offscreen: listen) |

## Open: tutorial (ST1N1)
* **Banner "Press B to attack"** stayed up in the first dream world. **Solved 2026-12-26: the game's clock ran at 60.00 instead of 59.94 retraces a second** (`OsHle::kTicksPerFrame` was 675000, now 675675). The director script shows
  the hint while Tak is in trigger box 8 at the cage and hides it when he leaves; box 20 is where the cutscene MeetsDJ puts him down. Both events write the same script variable. At 2.034 s of the cutscene Tak still touches box 8,
  at 2.035 s (the console's step, 61 x 33.37 ms) he does not. One step later he is in box 20. With the slow clock "entered 20" and "left 8" came in the same step, the script took the second for the first and showed the hint again, with
  nothing left to hide it. Checked against Dolphin with its MemoryWatcher (cutscene time, hint, trigger boxes); afterwards 6 of 6 finished fights in the port without the banner. Repeated with 8 seeds of random input for 22,000 frames, only the clock changed: with 675000 ticks the banner stayed in 3 of 6 finished fights, with 675675 in 0 of 7. These runs have no wall-clock audio and unchanged disc timing and float modes, so those are not the cause.
* **Fight needs Tak walked to the cage**: B presses at the spawn point (-863.7, 122.9, 10.2) never move Tak (position constant to 0.01 over three swings, `TAK2_TAKPOS`), the swing shows a short upward leap in place; the cage is 5.8 units ahead and the melee hit sphere reaches ~0.8. In the reference Tak is clearly displaced between 2:24 and 2:27 (he attacks towards the teal object and the camera is much closer), and the whole fight is 3 s. Leads: (1) attack animations may carry root motion (a lunge) that the port does not apply; (2) the camera in the reference is closer than the port's arena camera (`Camera__PathActive` runs ~740 times); (3) the bone-attached weapon sphere (`fn_80086178`, bone position through `fn_8023BE98/BF5C`) may use skeleton data that is read wrongly. Verify (1) first: compare the animation root translation of Tak's attack in the DBA with the actor position change.

## Open: everything else
* **FMV**: the reference has the Bink movies (intro 0:15-2:20, village scene 10:10-12:00 ...). The port skips them by default (`--fmv` plays them through ffmpeg, centred in 16:9; not available on phones).
* **Later areas (sheets_10s 3-16)**: the levels look the same as the port's level states (ST1D1/ST1D2/ST1N2/..., checked against docs/port/shots/contact_*): jar icon, health bar + portrait (top-left), contextual hints at the bottom ("Press A to Jump", "Press A twice to Double Jump", "Press A to throw Jibolba", "Press Z to use the Jibolba flea", "Press (trigger) to drop barrel"), feather counter, item icons top-right (barrel carried). Not verified in the port: the hints themselves (the states start after the tutorial hints), the top-right item icons, the feather counter.
* Not comparable: later sections need play-through input (the bot only reaches the first dream world).
