#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8026DE20(void* o, float);
// Returns the current key and the next one (clamped to the last).
extern "C" void SplinePath__GetSegmentBounds(char* o, S32* a, S32* b, float pf1)
{
    int i = fn_8026DE20(o, pf1);
    *a = i;
    if (i < PORT_F(S32, o, 0x18) - 1) *b = i + 1;
    else *b = i;
}
