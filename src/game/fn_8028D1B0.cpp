#include "port/types.h"
extern "C" { int fn_80190C20(const char* a, const char* b); }
struct Ent { GP(const char) name; U16 id; U16 b; };
struct Ring {
    GP(Ent) data;
    S32 count;
    Ent& operator[](int k) { return data[k]; }
    int Wrap(int k) const
    {
        int n = count;
        while (k < 0) k += n;
        while (k >= n) k -= n;
        return k;
    }
    Ent& At(int k)
    {
        k = Wrap(k);
        return (*this)[k];
    }
};
inline int Cmp(const char* name, Ring* r, int i)
{
    if (i >= r->count) return -1;
    return fn_80190C20(name, r->At(i).name);
}
extern "C" int fn_8028D1B0(const char* name, S32* o1, S32* o2, Ring* r, int n)
{
    if (r->count == 0) return 0;
    int step = n >> 1;
    int mid = n / 2 - 1;
    while (step > 0) {
        int c = Cmp(name, r, mid);
        if (c == 0) {
            *o1 = r->At(mid).id;
            *o2 = r->At(mid).b;
            return 1;
        }
        step >>= 1;
        if (c < 0) mid -= step;
        else mid += step;
    }
    return 0;
}
