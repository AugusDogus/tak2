#include "port/types.h"
extern "C" {
int fn_80190C20(const char*, const char*);   // compare names
}
// Growable array read with an index that wraps around.
struct Ring {
    GP(GP(char)) data;
    S32 count;
    GP(char)& operator[](int k) { return data[k]; }
    int Wrap(int k) const
    {
        int n = count;
        while (k < 0) k += n;
        while (k >= n) k -= n;
        return k;
    }
    GP(char)& At(int k)
    {
        k = Wrap(k);
        return (*this)[k];
    }
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Count() const { return r->count; }
    GP(char)& Get(int k) const { return r->At(k); }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
    GP(char) line;
    S32 lineSize;
};
// Index of the element called name (-1 if there is none).
extern "C" int fn_801C34A4(Mgr* o, const char* name)
{
    for (int i = 0; i < o->ring.Count(); i++)
        if (!fn_80190C20(name, o->ring.Get(i))) return i;
    return -1;
}
