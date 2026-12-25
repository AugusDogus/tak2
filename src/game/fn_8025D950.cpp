#include "port/types.h"
// ppcdiff-coverage: the 10 uncovered instructions are the ring-index wraps, dead here (k runs over [0, n), m is that same n; the comparison callee is strcmp)
extern "C" { char* fn_80268D30(void* e); int fn_80190C20(const char* a, const char* b); }
// Growable array read with an index that wraps around.
struct Ring {
    GP(GP(void)) data;
    S32 count;
    GP(void)& operator[](int k) { return data[k]; }
    int Wrap(int k) const
    {
        int n = count;
        while (k < 0) k += n;
        while (k >= n) k -= n;
        return k;
    }
    GP(void)& At(int k)
    {
        k = Wrap(k);
        return (*this)[k];
    }
};
struct RingRef {
    GP(Ring) r;
    int Count() const { return r->count; }
    GP(void)& Get(int k) const { return r->At(k); }
};
struct O { char pad[0x190]; RingRef ring; };
// The ring entry with the given name, or 0.
extern "C" void* fn_8025D950(O* o, char* name)
{
    for (int i = 0; i < o->ring.Count(); i++) {
        if (fn_80190C20(fn_80268D30(o->ring.Get(i)), name) == 0) return o->ring.Get(i);
    }
    return 0;
}
