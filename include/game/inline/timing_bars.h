#ifndef GAME_INLINE_TIMING_BARS_H
#define GAME_INLINE_TIMING_BARS_H
#include "port/types.h"

// Bar of a display of the times that parts of the frame take. The release version has the tables of two such displays, but nothing
// that uses them; what the numbers mean is a guess.
struct TimingBar {
    const char* name;
    S32 shown;
    S32 color;
    S32 detail;                 // 0x0C
};

#endif
