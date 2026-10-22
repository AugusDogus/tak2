#include "port/types.h"
struct V3 { F32 x, y, z; };
// Returns the ray end points: o1 = a, o2 = b.
extern "C" int fn_801C8288(F32* p, V3* a, V3* b, V3* o1, V3* o2)
{
    *o1 = *a;
    *o2 = *b;
    return 1;
}
