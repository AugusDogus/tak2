#include "port/types.h"
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 b;
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
};
extern "C" int fn_801C1E9C(Mgr*, const char*);
// Select the element called name.
extern "C" int fn_801C1F04(Mgr* o, const char* name)
{
    int e = fn_801C1E9C(o, name);
    if (!e) return 0;
    o->sel = e;
    return 1;
}
