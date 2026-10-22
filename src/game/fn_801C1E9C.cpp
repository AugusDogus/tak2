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
    int Get(int i) const {
        int n = r->count;
        S32* d = r->data;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return d[i];
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
};
extern "C" int fn_801C34A4(Mgr*, const char*);   // index by name
// Element by name (0 if there is none).
extern "C" int fn_801C1E9C(Mgr* o, const char* name)
{
    int i = fn_801C34A4(o, name);
    if (i < 0) return 0;
    return o->ring.Get(i);
}
