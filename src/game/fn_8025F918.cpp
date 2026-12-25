#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { int fn_8025E3EC(void* e, int j); int fn_8025E3E0(void* e); void fn_80262BB4(int x); }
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
struct O { RingRef ring; };
// Calls fn_80262BB4 on every non-null item of every entry of the ring.
extern "C" void fn_8025F918(O* o)
{
    for (int i = 0; i < o->ring.Count(); i++) {
        void* e = o->ring.Get(i);
        for (int j = 0; j < fn_8025E3E0(e); j++) {
            int x = fn_8025E3EC(e, j);
            if (x) fn_80262BB4(x);
        }
    }
}
