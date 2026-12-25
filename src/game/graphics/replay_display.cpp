// Remains of a display of recorded input: a table of the sticks and buttons of a controller at the lower right of the screen, and the
// constants of functions that the linker dropped. Nothing uses the table; its field names and the code of the functions are guesses.
#include "game/functions.h"

struct ReplayPadSprite {
    F32 x, y;                       // pixels of a screen of 512 x 448
    F32 range;                      // the farthest that a stick moves its sprite
    F32 width, height;
    S32 sprite;
    S32 input;                      // which stick
    S16 kind;
    S16 unk_1E;
};
SIZE_CHECK(ReplayPadSprite, 0x20);

static ReplayPadSprite replayPadSprites[] = {
    { 350.0f, 400.0f, 28.0f, 10.0f, 10.0f, 0, 1, 1, 0 },
    { 413.0f, 400.0f, 28.0f, 10.0f, 10.0f, 0, 2, 1, 0 },
    { 470.0f, 380.0f, 1.0f, 16.0f, 16.0f, 0, 0, 2, 0 },
    { 485.0f, 390.0f, 1.0f, 16.0f, 16.0f, 0, 0, 2, 0 },
    { 470.0f, 400.0f, 1.0f, 16.0f, 16.0f, 0, 0, 2, 0 },
    { 455.0f, 390.0f, 1.0f, 16.0f, 16.0f, 0, 0, 2, 0 },
    { 350.0f, 400.0f, 28.0f, 6.0f, 6.0f, 0, 0, 3, 0 },
    { 413.0f, 400.0f, 28.0f, 6.0f, 6.0f, 0, 0, 3, 0 },
    { 350.0f, 400.0f, 1.0f, 4.0f, 4.0f, 2, 0, 4, 0 },
    { 413.0f, 400.0f, 1.0f, 4.0f, 4.0f, 2, 0, 4, 0 },
    { 350.0f, 400.0f, 1.0f, 64.0f, 64.0f, 3, 0, 0, 0 },
    { 413.0f, 400.0f, 1.0f, 64.0f, 64.0f, 3, 0, 0, 0 }
};
