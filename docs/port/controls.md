# Controls

Input goes through Aurora's PAD module (SDL3). `shell::read_pad` copies the port-0 state into the game's 12-byte PADStatus.

**Keyboard** (set in `runtime/src/shell_aurora.cpp`): Return = A, Backspace = B, X = X, C = Y, Space = Start, V = Z, Q/E = L/R, arrow keys = D-pad, WASD = left stick, IJKL = C-stick.

**Gamepad** (Aurora `lib/dolphin/pad/pad.cpp`, chosen per controller type from SDL's gamepad type; verified against that source on 2026-10-04, but not with a physical pad here):

| GameCube | Xbox 360 / One pad | PlayStation 3/4/5, generic "standard" pad | Nintendo Switch Pro / NSO GameCube pad | Aurora GC adapter pad |
|---|---|---|---|---|
| A | A (bottom) | Cross (bottom) | A on the physical-position match: south | south |
| B | **X (left)** | **Circle (right)** | west | west |
| X | **B (right)** | **Square (left)** | east | east |
| Y | Y (top) | Triangle (top) | north | north |
| Start | Menu/Start | Options/Start | + | Start |
| Z | right bumper | right bumper | Back/ZL-ish (Back button) | right shoulder |
| L / R | analog triggers LT / RT (+ **left bumper = digital L**, added by `shell_aurora.cpp`) | analog L2 / R2 (+ left bumper = L) | left / right shoulder | MISC3 / MISC4 |
| Control stick / C-stick | left stick / right stick | same | same | same |
| D-pad | D-pad | D-pad | D-pad | D-pad |

So with an Xbox pad the game's B (attack) is the **left face button (X)**, and on a PlayStation pad it is **Circle**: Xbox pads are laid out to match the physical GameCube positions, the others follow the south=A, east=B pattern.
The shell prints `[pad] port 0: <name>` when a controller connects. Custom mappings: `SDL_GAMECONTROLLERCONFIG` (SDL3 mapping strings); Aurora can persist its own mapping file (`PADSerializeMappings`); a rebinding UI is not implemented.
With a pad connected the keyboard stays active on the same port (both work).

**Save states** (any windowed session): **F5** saves the current slot, **F8** loads it, **F6 / F7** select the previous / next slot (8 slots); a message in the corner confirms ("State saved: slot 3"). The macOS app keeps them in `~/Library/Application Support/Tak2 Port/states`, the Linux app in `~/.local/share/tak2/states` (`TAK2_STATE_DIR` overrides). Scripted form for tests: `--state-at FRAME:save|load:SLOT`.

**Recording / replay**: `--record FILE.t2rec` (any run, windowed or not) saves the controller state of every frame; `--replay FILE.t2rec` feeds it back (see docs/port/record_howto.md).

**Scripted input** (offscreen tests): `--press FRAME:BUTTONS[:HOLD]` with names A B X Y START Z L R UP DOWN LEFT RIGHT and SUP/SDOWN/SLEFT/SRIGHT for the left stick, joined with `+`.
Tip: a hold of 2 frames on a D-pad direction registers twice on menus (use `:1`).

**Other keys**: Esc, or a tap of the pad's Back button, opens the pause menu (save states, settings, Quit). **F9** (Cmd+G / Ctrl+G) switches between the original and the enhanced picture, **F11** full screen on and off.

Not tested with a physical pad in this environment; the mapping tables are Aurora's.
