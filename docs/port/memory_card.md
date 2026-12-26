# Memory card (save / load)

The game never talks to the card hardware itself: it calls the Nintendo SDK CARD functions that are linked into the DOL, and those talk to the EXI chip. The port replaces
the SDK entry points with host handlers (`runtime/src/card_hle.cpp`) that use Aurora's Dolphin-API CARD module (kabufuda: raw card images or `.gci` folders) through
`runtime/src/card_shell.cpp`. All calls the game makes are the synchronous SDK variants, so no callbacks have to be scheduled.

Entry points (found by call-site analysis from the game's card manager, fn_801AD048 / fn_801AA0xx; the SDK has no symbols in the USA DOL except CARDInit/CARDUnmount):

| address | SDK function | evidence |
|---|---|---|
| 8031756C | CARDInit | named by dtk signature match |
| 80317774 | CARDFreeBlocks(chan, s32* bytes, s32* files) | walks the FAT free count and counts free directory entries |
| 803178C4 | CARDGetMemSize(chan, u16*) | stores card->size |
| 80318FAC | CARDCheck(chan) | called when CARDMount returns -6 (BROKEN) |
| 803190CC | CARDProbe(chan) | tests the OS "no card" flag then EXIProbe |
| 80319104 | CARDProbeEx(chan, s32* memSize, s32* sectorSize) | game then requires sectorSize == 0x2000 |
| 80319968 | CARDMount(chan, workArea, detachCb) | |
| 80319A4C | CARDUnmount | named |
| 8031A294 | CARDFormat(chan) | __CARDFormatRegion(chan, encoding) + sync |
| 8031A75C | CARDOpen(chan, name, fileInfo) | sets fileInfo->chan = -1 first, scans 127 directory entries |
| 8031A878 | CARDClose(fileInfo) | |
| 8031AC24 | CARDCreate(chan, name, size, fileInfo) | |
| 8031B098 | CARDRead(fileInfo, buf, len, off) | async part calls DCInvalidateRange |
| 8031B414 | CARDWrite(fileInfo, buf, len, off) | async part calls DCStoreRange |
| 8031B610 | CARDDelete(chan, name) | |
| 8031B850 | CARDGetStatus(chan, fileNo, stat) | |
| 8031BAD8 | CARDSetStatus(chan, fileNo, stat) | |

Not identified: fn_8031D2B0 (called from fn_802B2708, 0x798 bytes).

Save data location: `--card-dir DIR` (the Linux app passes `~/.local/share/tak2/card`, the macOS app `~/Library/Application Support/Tak2 Port/card`; the app must pass its private data directory on iOS/Android). The card is active in windowed runs (`--card` enables it offscreen too, `--no-card` disables it); offscreen test runs default to NO card so the scripted routes see the "No Memory Card" prompt and the live verifier (which runs each function twice) never repeats a side effect. `--no-card` leaves the slot empty (the game then shows its
"No Memory Card found" prompt, which the scripted test routes answer with "Continue Without Save").

Dates: the game's own clock is the time since its start (`OsHle::now`), on purpose, because replays and save states depend on it. Only the date of a save comes from the computer: `OSTicksToCalendarTime`, which nothing
else calls, is replaced and answers with the local time (until 2026-12-26 every save was dated 01/01/2000).

A card file with damaged contents makes the game offer to format it. One that cannot be opened looks to the game like an empty slot ("No Memory Card found"); the app names the file and the reason before it starts.
