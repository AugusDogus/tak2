# Texture dump and replacement

The runtime sees every texture the game binds to a texture unit (the GX `LOAD_TEXOBJ` path in `runtime/src/gx_fifo.cpp::flush_textures`). Two options hook that point (code: `runtime/src/gx_tex.cpp`).

## Dump: `--dump-textures [DIR]`
Writes every distinct texture the game uses as `DIR/<hash>.png` (default `DIR = textures/dump`) plus `DIR/index.tsv` (`hash  gx_format  WxH  first frame`). It decodes I4 I8 IA4 IA8 RGB565 RGB5A3 RGBA8 CMPR and the palette formats C4 C8 C14X2 (with the TLUT that is bound at that moment).
```sh
build/port/rt/tak2 --dol orig/G2FE78/sys/main.dol --env build/port/env --iso "<disc>.iso" --overrides --dump-textures textures/dump --frames 20000 ...
```
Combine with `--replay` (docs/port/record_howto.md) to dump a whole session offscreen: `... --card --replay tape.t2rec --dump-textures textures/dump`.

## Replace: `--textures DIR` (or env `TAK2_TEXTURES=DIR`)
When a texture is bound the runtime hashes it; if `DIR/<hash>.png` exists the game gets that image instead. The file name is the hash printed in `index.tsv`/the dump file name, so the workflow is: dump, edit the PNG (any size, RGBA, 8 bit, non-interlaced), save it into a replacement folder under the same name.
* Replacements are uploaded as GX RGBA8 (full quality, no mipmaps), any resolution (texture coordinates are normalised, so a 4x larger texture just looks sharper).
* Missing files are looked up once and cached; to reload a changed file restart the run.

## The hash
`FNV-1a-64` over the base mip level exactly as it sits in guest memory (GX tiled layout, `base_size(format, w, h)` bytes, at most 8 MB), seeded with format, width and height. It does not include the palette, so a palettised texture keeps one hash for all its palette variants (a replacement then replaces every variant). The lookup is cached per (address, size, format, content-version) so rebinding is cheap.

## Limits
* Render-to-texture targets (the dream blur, mirrors, shadows) are rewritten every frame: their dump shows whatever was in memory when first bound (often noise) and their hash is not stable; do not replace those.
* Mip chains of the original are ignored when replaced; the sampler still uses the game's min-filter setting.
* The PNG decoder is stb_image (public domain, `runtime/third_party/stb_image.h`, PNG only); the writer is built in (uncompressed deflate), so dumps are large (~4 bytes/pixel); recompress them with your tool of choice.

## What the game loads (measured with --dump-textures, 2026-10-04)
### ST1D1 (first 600 frames after the level warp state, random input): 401 distinct textures, 4.09 M texels

| format | count | texels |
|---|---|---|
| I8 | 23 | 98304 |
| IA8 | 2 | 32 |
| RGB565 | 2 | 32768 |
| RGBA8 | 1 | 1024 |
| C4 | 88 | 306832 |
| C8 | 268 | 3544832 |
| CMPR | 17 | 102400 |

Most common sizes: 32x32 (65), 64x64 (61), 64x32 (50), 128x64 (50), 16x16 (31), 128x32 (28), 128x128 (27), 256x256 (22)

### dream arena (frames 3700-4300 of the tutorial): 43 distinct textures, 0.64 M texels

| format | count | texels |
|---|---|---|
| IA8 | 1 | 16 |
| RGB565 | 2 | 323584 |
| C4 | 14 | 32128 |
| C8 | 26 | 284672 |

Most common sizes: 128x64 (8), 64x64 (7), 64x32 (7), 32x32 (5), 128x128 (3), 256x256 (2), 16x16 (2), 8x8 (2)

Palette formats (C4/C8) dominate the world textures; the PNGs of palettised textures are decoded with the palette bound at the time of the first use. A full-game inventory needs the whole level list; run `--dump-textures` once per level warp state (`tools/port/make_states.sh`) into one folder (names are content hashes, so duplicates collapse).

## Upscale trial (2026-10-05): Real-ESRGAN 4x on ST1D1 + HUD
Tool: `realesrgan-ncnn-vulkan` (Real-ESRGAN, BSD-3, Vulkan/MoltenVK, runs on Apple silicon; release `realesrgan-ncnn-vulkan-20220424-macos.zip` from github.com/xinntao/Real-ESRGAN, model `realesrgan-x4plus`). Not part of the repo (downloaded to a scratch dir).
Pipeline: `--dump-textures D` over L_ST1D1 (4300 frames, fuzz input so the HUD is on screen) -> 296 textures; keep those with both sides >= 16 and format != RGB565 (see below) = 284; `realesrgan-ncnn-vulkan -i in -o out -n realesrgan-x4plus -s 4 -f png -m models` (284 images in ~45 s); `--textures out`. 251 of the textures bound in the first 260 frames were replaced.
Pair (same view, HUD visible, `--aspect 16:9 --scale 2`): `docs/port/shots/textures_st1d1_before.png`, `textures_st1d1_after_4x_esrgan.png`, crop `textures_st1d1_before_after_crop.png`. Result: foliage, rock and the HUD frame/portrait are visibly cleaner (less blocky, cleaner outlines); alpha is kept (the upscaler keeps the alpha channel; 19 of the textures had real alpha, all came back with the same alpha range).
What looked wrong, and the fixes:
1. **Paletted textures (C4/C8: the bulk of the game, including the HUD) broke when the replacement was keyed by the index data alone**: the same indices are used with different palettes (tints, intensity masks), so one baked decode showed up everywhere: black boxes behind the portrait and the health-bar fill, huge opaque white polygons where additive flare textures were. Fix (in `gx_tex.cpp`): the palette bytes and format are part of the texture identity (hash and cache key). Dump names changed for paletted textures; re-dump after updating.
2. **Render-to-texture targets (here a 128x128 RGB565 texture)**: the dump is whatever was in memory, a replacement of it is static garbage and produced black ground patches. Exclude them (they are not worth upscaling; rule of thumb: a texture whose dump looks like noise).
3. The 4x4 / 8x8 flat-colour textures are skipped (nothing to gain).
4. The ESRGAN model smooths painted detail a little and hallucinates thin dark outlines on the HUD frame; photo/anime models both do; fine for a trial, an art pass would need a model trained on this style or hand work.
Not tried: mip chains (replacements are uploaded without mips; distant ground still shimmers), per-level full-game pass (about 5-6 thousand textures; the loop above scales linearly, ~0.15 s per texture).
