#include "port/types.h"
extern "C" int ts_PopInt(void* o, int ch);
// Stores a channel integer through the pointer in the channel (when it is not 0).
extern "C" void StoreIntPointer(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    S32* p = (S32*)ts_PopInt(o, ch);
    if (p) *p = v;
}
