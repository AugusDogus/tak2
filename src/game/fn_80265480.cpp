#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802656A0(void* m);
int fn_802656A8(void* m);
int fn_8020CB54(int a, int b);
}
// Adds the argument to a random value in the range of the member (+0x38).
extern "C" int AmbientMixer__ComputeNextTriggerTime(char* o, int a)
{
    char* m = o + 0x38;
    int x = fn_802656A0(m);
    int y = fn_802656A8(m);
    return a + fn_8020CB54(x, y);
}
