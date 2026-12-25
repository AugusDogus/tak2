#include "port/types.h"
extern "C" { void* SoundBank__FindSound(void* e, char* name); }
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
// Looks name up in every entry of the ring; returns what the first match gives and stores the entry in out.
extern "C" void* fn_8025FE88(O* o, char* name, GP(void)* out)
{
    if (name && *name) {
        for (int i = 0; i < o->ring.Count(); i++) {
            void* e = o->ring.Get(i);
            void* x = SoundBank__FindSound(e, name);
            if (x) {
                if (out) *out = e;
                return x;
            }
        }
    }
    if (out) *out = 0;
    return 0;
}
