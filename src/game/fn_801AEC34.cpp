#include "port/types.h"
struct O { char pad[8]; S32 a[4]; };
extern "C" int CInputMgr_GetController(O* o, unsigned i)
{
    if (i > 3) return 0;
    return o->a[i];
}
