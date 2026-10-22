#include "port/types.h"
extern "C" int fn_80238A84(void* p);
// Forwards the pointer when non-null, else 0.
extern "C" int fn_80238A54(void* p)
{
    int r;
    if (p) r = fn_80238A84(p);
    else r = 0;
    return r;
}
