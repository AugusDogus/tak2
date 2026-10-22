#include "port/types.h"
struct O { char pad[0x1dc]; S32 a; S32 pad1; S32 b; };
extern "C" int fn_802D21D4(O*);
extern "C" int fn_802D8918(O* o)
{
    int r = 0;
    if (fn_802D21D4(o) && !o->a) r = !o->b;
    return r;
}
