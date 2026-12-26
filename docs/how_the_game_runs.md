# How the game runs

A short map for readers of the source. It was checked against the code; what is marked "seen" comes from watching the program run.

## Start

`main` (`src/game/engine/main.cpp`) calls `EngineBase__InitializeSystem`: OS, disc, video, controllers, memory card, and 12 MB of virtual memory at 0x7E000000
whose pages lie in the auxiliary RAM. Then `CGameMgr::Init` (`game_startup.cpp` beside it) loads what stays in memory, and `main` runs frames until `quit` is set.
`CGameMgr::SetMode` in the same file replaces the current state: title, check of the memory card, movies, or a level (`CWorld`).
Movies are entries of the level table too, with the flag `LEVEL_IS_MOVIE`.

## Threads

| Thread | Priority | Work |
|---|---:|---|
| main | | the game and all drawing |
| `EngineBase__SystemThread` | 1 | once per retrace: controllers, state of the disc drive, reset |
| `DiscErrorThread__Main` | 3 | message about the disc while the first data loads |
| `LoadingScreen__ThreadMain` | 14 | the picture while a level loads |
| `MoviePlayer__ThreadMain` | 20 | movies (Bink) |

## A frame

- `CEngine::RunFrame` reads the input, updates the sound and calls the game. `Gfx__EndFrame` (`src/game/graphics/video.cpp`) ends the picture.
- `gRenderSettings.frameRetraces` is 2: a picture lasts at least two retraces, which gives 30 a second on NTSC.
- The processor works one frame ahead of the graphics chip. `Gfx__EndFrame` waits with `GXReadDrawSync` until the frame before is drawn, and only then frees its memory (`FrameMemory`).
- `Clock::Tick` (`game/inline/clock.h`) measures the length of a frame in milliseconds, at most `maxDelta`.
- Vertices are not sent through functions of the library: they are inline stores to the graphics FIFO at 0xCC008000 (`GXWGFifo`).
- Most textures of the levels have a palette (C4, C8), and few have mipmaps (seen in `ST1D1`).

## Sound

- Music: `.adp` files under `data_gcn\stream\`. The disc drive decodes them by itself and the audio hardware mixes them in (`src/game/sound/dvd_stream.cpp`); they never pass through the sound library. One at a time.
- Voices: `.dsp` files, ADPCM with 22,050 samples a second (seen). `AxStream` reads them in pieces of 0x4000 bytes into two buffers in the auxiliary RAM at 0xF00000, from which a hardware voice plays (`ax_stream.cpp`, `ax_stream_2.cpp`).
- Effects: sound banks in the auxiliary RAM, behind the virtual memory. The compressor of the mixer is off (`AXSetCompressor(0)`), so loud places reach full scale.

## Memory card

`MemoryCard` (`src/game/files/memory_card.cpp`) uses the functions of the CARD library that wait for the result, no callbacks. It accepts only cards with sectors of 0x2000 bytes.

## Levels

`gLevels` in `src/game/world/game_mgr.cpp` has the internal name, the title and the successor of each level: `ST1N1` "Tak's Dream" is the first, `FINAL` "Tlaloc's Sanctuary" the last;
names that begin with `d_` are the Dinky games for one or two players.
