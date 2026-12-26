# Display options: widescreen and internal resolution

* `--scale N`: internal resolution = N x 640x480 (e.g. `--scale 3` renders 1920x1440, scaled to the window). Default (0) renders at the window's pixel size. Pure Aurora (`VISetFrameBufferScale`).
* `--aspect 16:9` (also `16:10`, `21:9`, ...; default `4:3`): the window opens with that aspect and the game is widened:
  * the logical frame buffer becomes 854x480 (`VIConfigure`), so Aurora stops letterboxing;
  * `runtime/src/gx_fifo.cpp` patches what reaches the renderer: XF viewport (x and width), scissor box, EFB copy rectangle (x, width) by k = 854/640;
    perspective projections get their x scale divided by k (same vertical field of view, wider horizontal view = Hor+); orthographic projections (HUD, menus, text) are divided by k too, which keeps them a centred 4:3 block with 3D/backdrop content visible on both sides.
  * Result (docs/port/shots/widescreen_st1d1_16x9.png, widescreen_menu_16x9.png): levels render properly wide; the menu keeps its 4:3 layout over an extended backdrop.
* HUD and 2D overlays (jar icon, health bar, hint bar, menus, subtitles) are drawn by the game with orthographic projections; they are squeezed to the centred 4:3 block, so their positions relative to the picture are the same as in 4:3 (checked on ST1D1, ST1N2, the dream arena/world, the front end). The hint's dark band spans only the 4:3 block, not the extra side areas.
* Full-screen composites of an EFB copy (the dream levels' after-image/blur and vignette): the copy is now widened too, but the after-image does not line up with the wider view (a displaced ghost of the scene), so by default these draws are dropped in widescreen (`--wide-effects` keeps them). Dream levels look crisper and without the soft glow.
* Known issues: (1) the game culls objects with its own 4:3 frustum, so things at the extreme left/right edges can pop in; (2) full-width 2D backgrounds that the game draws as an ortho quad remain 4:3 (the side areas then show the 3D backdrop); (3) the game's FOV/aspect inside its camera code (MTXPerspective callers) is not touched.
* Screenshots: docs/port/shots/widescreen_*.png.

## Filtering quality: `--msaa N`, `--aniso N`
* `--msaa 2|4|8`: multisampled anti-aliasing of the 3D pass (Aurora `msaa`), `--aniso 2..16`: anisotropic filtering forced on every **mip-mapped** texture (local Aurora patch `aurora_set_force_anisotropy`, docs/port/aurora-local.patch). Both are window-creation options.
* Measured on ST1D1 at 16:9 (`--msaa 4 --aniso 16` vs default): only 0.4% of the pixels change (mainly silhouette edges). The distant ground smear is not a filtering problem: most of the game's textures have no mip chain (the min-filter is plain linear), so there is nothing for anisotropy to work on; fixing it would need generated mipmaps in the renderer (not done).

## HUD / 2D overlays in 16:9 (checked)
Health bar, portrait icon, hint band and subtitles draw inside the centred 4:3 block (shots `widescreen_st1d1_16x9_hud.png`, `..._fade_hud.png`). Full-screen untextured quads (fades, flashes: direct or indexed positions, pixel space or a clip-space unit quad) are detected by `GxFifo::full_width_quad` and drawn unsqueezed so they cover the side areas; only EFB-copy composites are dropped (`--wide-effects` keeps them).
- Defaults: a windowed run (`--window`) uses `--msaa 4 --aniso 16` unless given; offscreen runs keep 1x/the game's filtering (pass the options to override either).

## Frame pacing: the game's native update rate (checked 2026-10-05)
* The game renders and updates at **30 Hz**: the frame-end function (`fn_802B328C`) waits `do VIWaitForRetrace(); while (retraces < vsyncs)` and the byte `vsyncs` (guest 0x803D6C40, `lbl_803D6BE0 + 0x60`) is 2 (NTSC 60 Hz retrace / 2). The retrace callback `fn_802B3BD8` only counts retraces and presents the queued frame buffer.
* Game logic does **not** use wall-clock or `OSGetTime` (no game code between 0x800034A0 and 0x80188000 reads the time base): every update advances a fixed step per frame. Experiment (`TAK2_VSYNCS=1` pokes the byte after frame 600, L_ST1D1, stick held up): Tak covers the same distance in half as many retraces, i.e. **60 fps by lowering `vsyncs` makes the game run at twice the speed.**
* So 60 fps output at the original speed is only possible by interpolating between two logic frames in the renderer (object transforms/animation poses are not available in the GX stream in a reusable form: every draw carries its own matrices) or by scaling every per-frame constant in the game logic. Neither is done; the output stays 30 Hz game frames presented on the 60 Hz retrace (each frame shown twice, which is what the console does).

* Since then the in-between pictures exist (`--fps60`, `runtime/src/interp.h`): the game keeps its 30 Hz, and a picture halfway between two frames is computed from the command stream.

## Who works when (2026-12-26)
* The emulation thread runs the game; at every retrace it queues what the game drew (`Retrace` in `main_aurora.cpp`). The window thread records the pictures: for a new frame of the game the one in between and the real one at once,
  with the times at which the render thread shall show them (`aurora_set_present_time`).
* **The emulation works ahead**, as the console's processor works ahead of its graphics chip: it starts on a retrace when that one is due and does not wait for the window thread, up to two retraces. The renderer reads vertices and textures
  from the game's memory while it records. The game itself protects them: it frees a frame's memory only after `GXReadDrawSync` said that the chip has drawn it, and that call now returns when the last frame has been recorded.
* `lead`: how much earlier the emulation starts than the retrace before its picture, from the measured times, at most 33 ms. The controller is read at that start.
* Unpaced runs (`--fast`, no window) go in lockstep and give the same pictures every time.
* `TAK2_PACELOG=FILE` writes the times of every retrace, `TAK2_STALLS=1` logs every wait for a pipeline.

## Widescreen audit (2026-10-05)
Checked at `--aspect 16:9` against 4:3 (contact sheets `contact_4x3_vs_16x9_six_levels.png`, `..._twelve_more_levels.png`, `widescreen_boot_screens_16x9.png`, `widescreen_first_world_dream_16x9.png`):
* **Levels** (18 level states, 4:3 left / 16:9 right): the 3D view is Hor+ widened, the HUD jar stays at the left edge of the 4:3 block, hints/subtitles/"Press B to attack" stay in the centred block. Nothing stretched or cropped.
* **Menus / memory-card dialogs / title / loading text**: centred 4:3 block over the wide backdrop (title and menu backdrops are 3D scenes, so they fill the width).
* **Controller tutorial screens** (ST1N4, ST1RR1/2, ST2RR3): the dark dim was drawn only over the centred block (visible bands at the sides). Fixed: full-width quads that use a flat-colour texture (at most 16x16 texels) are detected and drawn unsqueezed (`GxFifo::tiny_tex0`, `widescreen_dim_overlay_fixed.png`).
* **Dream arena**: the 4:3 version has a dark vignette from an EFB-copy composite; it is dropped in 16:9 (see above, `--wide-effects`).
* **FMV** (`--fmv`): the movie player drew a 640-wide viewport into the widened frame buffer (it would have sat left-aligned); it now uses the logical frame-buffer width and keeps the picture a centred 4:3 box (tested: `docs/port/shots/fmv_centred_16x9.png`, BinkLogo and the intro are a centred box with black side bars). ffmpeg is the imageio wheel binary `.venv/lib/python3.14/site-packages/imageio_ffmpeg/binaries/ffmpeg-macos-aarch64-v7.1` (set `TAK2_FFMPEG` to it; the "not found" report came from globbing README.md in that directory, nothing had changed). `TAK2_PLAYMOVIE=file.bik` plays one movie through the same path without the game asking. By default movies are skipped; with `--fmv` a boot run of 1500 frames did not queue a movie at all (legal screen -> title -> menu), so the game's own trigger for the logos/intro is not reached in that flow (not investigated further).
* Dream levels DRMFORT / DRMTWR audited too (`contact_4x3_vs_16x9_dream_levels.png`): HUD and 3D fine. The earlier "hang on load" of their save states was the partial enabled-override list (fn_80273668) that verify_all had written, not the states.
* Cutscenes that use the 3D engine are drawn like levels (same path).

## Sharpness at `--scale N`
HUD, fonts and menus are GX geometry, so at `--scale 3` they are rasterised at 3x the logical resolution (`hud_scale3_crop.png`): outlines and text edges are as sharp as the source textures allow. The game's HUD textures are already linearly filtered (`mode0` 0x190: mag/min linear); the stair-stepping that remains in the portrait icon is the 64x64 source texture magnified. Sharper UI needs replacement art (`--textures DIR`, docs/port/textures.md); there is nothing more the renderer can do without it.

## Projected shadow (not done)
The blob shadow is an ordinary textured, blended 3D quad drawn by the game. Replacing it with a projected shadow in the graphics layer means finding the caster's draws among thousands (no object identity in the GX stream), re-submitting them flattened onto the ground plane (plane from the quad's own vertices) with a stencil/blend pass to avoid double darkening, and Aurora's GX layer exposes no stencil. Not attempted; the viable design is: detect the shadow quad (small tex, ground-aligned, blended), re-draw the draws recorded since the last `GXCopy`/character matrix load with a planar-projection matrix and constant alpha, with depth test and depth write off.

## Full-screen EFB composites (vignette, after-image, cutscene wash) now fit 16:9 (2026-10-05)
They were dropped because the widened EFB copy did not line up. Cause: the texture-copy command was handed the *unpatched* 640-wide source rectangle (so the copy held only the left 640 columns of the wide scene), and the texture the game then binds for the copy still said 640 wide. Fixed in `gx_fifo.cpp`: the copy rectangle is widened like the other EFB rectangles, and a texture bound at a copy destination reports the widened width; the composite quad is drawn with the unsqueezed projection (full width). Result: the dream levels' soft vignette / torn-edge frame and the cutscene wash frame the whole wide picture (`shots/widescreen_vignette_fixed.png`). Default now; `--no-wide-effects` drops them again (`--wide-effects` is accepted and a no-op).

## Windows of another shape
The picture keeps its shape in any window and in full screen, with black bars beside or above it (`AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT)` in `shell::init`). Aurora documents this as its default, but
before that call it stretched a 4:3 picture over a 16:9 screen.
