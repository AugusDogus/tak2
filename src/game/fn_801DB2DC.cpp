#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
void Instance__SetHolographic(void* o, int flag);
}
// Calls Instance__SetHolographic with the owner and the channel value as a flag.
extern "C" void Actor__Holographic(void* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    Instance__SetHolographic(o, flag);
}
