#include "port/types.h"
extern "C" {
extern char lbl_80405F88[4];   // random number generator object
int ts_PopInt(void* o, int ch);
int Rand__RangeInt(void* rng, int a, int b);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to a random integer from Rand__RangeInt between two channel integers.
extern "C" void GetRandomInt(char* o, int ch)
{
    int a = ts_PopInt(o, ch);
    int b = ts_PopInt(o, ch);
    ts_PushInt(o, ch, Rand__RangeInt(lbl_80405F88, b, a));
}
