#include "port/types.h"
// Script data store: ring-indexed records of four (buffer, size) chunks.
struct Rec24 { S32 key; GP(char) buf[4]; S32 size[4]; };
struct Arr24 {
    GP(Rec24) data; S32 count;
    Rec24& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int n = count; while (k < 0) k += n; while (k >= n) k -= n; return k; }
    Rec24& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Store { GP(Arr24) arr; S32 count; };
// Total size of a record's four chunks (0 for no record).
extern "C" int fn_80088418(Store* s, int h)
{
    if (h == -1 || !s->count) return 0;
    Rec24& r = s->arr->At(h);
    int t = 0;
    for (int k = 0; k < 4; k++) t += r.size[k];
    return t;
}
