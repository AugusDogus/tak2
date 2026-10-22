#include "port/types.h"
extern "C" int fn_802389AC(void* p);
// Forwards the pointer when non-null, else 0.
extern "C" int fn_8023897C(void* p)
{
    int r;
    if (p) r = fn_802389AC(p);
    else r = 0;
    return r;
}
