#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" int fn_80268F20(void*);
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
struct O { char pad[0x188]; RingRef ring; };
// Sum of fn_80268F20 over the ring.
extern "C" int fn_8025D08C(O* o)
{
    int sum = 0;
    for (int i = 0; i < o->ring.Count(); i++) sum += fn_80268F20(o->ring.Get(i));
    return sum;
}
