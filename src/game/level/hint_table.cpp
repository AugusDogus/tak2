// HintTable: the hints that can be on screen, and how often each may be shown.
#define OWNS_80052EAC
#include "game/functions.h"
#include "game/level.h"

HintTable::HintTable()
{
    memset(hints, 0, sizeof(hints));
    hints[1].maxCount = 4;
    hints[10].maxCount = 6;
    hints[5].maxCount = 30;
    hints[6].maxCount = 30;
    hints[21].maxCount = 6;
    hints[23].maxCount = 6;
    hints[51].maxCount = 20;
    hints[52].maxCount = 6;
    hints[63].maxCount = 3;
    hints[64].maxCount = 3;
    hints[65].maxCount = 3;
    hints[66].maxCount = 3;
    locked = 0;
    timeLeft = 0.0f;
    current = 0;
}
