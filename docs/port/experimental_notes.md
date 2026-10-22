> **Saves are kept separate from your real game (2026-10-06).** With `--overrides` this build uses its own memory card and save-state folders,
> `~/Library/Application Support/Tak2/card-experimental` and `.../Tak2/states-experimental`, never your real `.../Tak2/card` and `.../Tak2/states`.
> Reason: a save written with overrides ON was corrupt (its description was blank and loading it stopped the game with a library error, even
> with overrides off). Until that is fixed, do not copy saves from the experimental card to your real one. (`--card-dir` still overrides the folder.)

> **Flicker fixed (2026-10-06).** The heavy flicker windowed was a port bug, not the decompiled code: since 13:40 every visible frame was followed
> by a second present of an old placeholder frame (a clear in a colour cycling navy -> purple), visible whenever that second present got a
> swapchain image - more often with overrides ON. Measured in a 640x480 window, same route, overrides ON: old binary 66 and 16 one-frame tints
> per 1500 frames, fixed binary 0 and 0. The release gate now has a blocking windowed flicker check.
