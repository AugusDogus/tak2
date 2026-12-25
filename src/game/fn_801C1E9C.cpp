#include "port/types.h"
struct Ring {
    GP(S32) data;
    S32 count;
    int Wrap(int i) const {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return i;
    }
    S32& At(int i) { i = Wrap(i); return data[i]; }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    S32& Get(int i) const { return r->At(i); }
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
