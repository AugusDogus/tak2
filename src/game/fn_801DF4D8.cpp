#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int ts_PopInt(void* o, int ch);
}
// Stores a channel float through the pointer in the channel (when it is not 0).
extern "C" void StoreFloatPointer(char* o, int ch)
{
    float v = ts_PopFloat(o, ch);
    F32* p = (F32*)ts_PopInt(o, ch);
    if (p) *p = v;
}
