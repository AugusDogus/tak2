#include "port/types.h"
extern "C" { void fn_8026924C(void* p); int StreamQueue__SetPaused(void* o, int a); }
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
// Resumes every entry of the ring, the second channel, and the first when a is set.
extern "C" void fn_8025B5C0(O* o, int a) {
    if (o->paused) {
        o->paused = 0;
        for (int i = 0; i < o->ring.Count(); i++) fn_8026924C(o->ring.Get(i));
        StreamQueue__SetPaused(o->sub, 0);
        if (a) StreamQueue__SetPaused(o, 0);
    }
}
