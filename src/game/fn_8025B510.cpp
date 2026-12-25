#include "port/types.h"
// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
extern "C" void fn_8026063C(void* o, int a);
extern "C" void fn_80269208(void* p);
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
struct O { char pad[0xcc]; char sub[0xb8]; S32 paused; RingRef ring; };
// Pauses the second channel (and the first when a is set) and every entry of the ring.
extern "C" void fn_8025B510(O* o, int a) {
    o->paused = 1;
    if (a) fn_8026063C(o, 1);
    fn_8026063C(o->sub, 1);
    for (int i = 0; i < o->ring.Count(); i++) fn_80269208(o->ring.Get(i));
}
