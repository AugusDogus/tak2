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

// Static object that nothing but its constructor and destructor uses.
struct UnusedStatic {
    struct Buffer {
        GP(char) data;
        ~Buffer() { if (data) delete data; }
    };
    S32 unk_00, unk_04, unk_08, unk_0C;
    S32 flags;                          // 0x10
    S32 unk_14[2];
    S32 unk_1C, unk_20;
    S32 unk_24;
    S32 unk_28, unk_2C;
    S32 unk_30, unk_34;
    GP(char) data;                      // 0x38
    S32 unk_3C, unk_40, unk_44, unk_48, unk_4C, unk_50, unk_54, unk_58;
    S32 unk_5C[5];
    S32 unk_70[18];
    S32 unk_B8, unk_BC;
    GP(Buffer) buffer;                  // 0xC0
    char unk_C4[0x84];

    UnusedStatic();
    ~UnusedStatic();
};
SIZE_CHECK(UnusedStatic, 0x148);
OFFSET_CHECK(UnusedStatic, buffer, 0xC0);

static UnusedStatic unusedStatic;

UnusedStatic::UnusedStatic()
{
    flags = 0x20000;
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0C = 0;
    unk_1C = 0;
    unk_20 = 0;
    unk_28 = 0;
    unk_2C = 0;
    unk_34 = 0;
    data = 0;
    unk_3C = 0;
    unk_40 = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_4C = 0;
    unk_50 = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_B8 = 0;
    unk_BC = 0;
    buffer = 0;
    for (int i = 4; i >= 0; i--) unk_5C[i] = 0;
}

UnusedStatic::~UnusedStatic()
{
    if (data) delete[] data;
    delete buffer;
    data = 0;
    buffer = 0;
    unk_3C = 0;
    unk_44 = 0;
    unk_40 = 0;
    unk_4C = 0;
    unk_48 = 0;
    unk_00 = 0;
    unk_04 = 0;
    unk_1C = 0;
    unk_28 = 0;
    unk_54 = 0;
    unk_BC = 0;
    for (int i = 4; i >= 0; i--) unk_5C[i] = 0;
}
