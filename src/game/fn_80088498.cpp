#include "port/types.h"
struct Rec24 { S32 key; GP(char) buf[4]; S32 size[4]; };
struct Arr24 {
    GP(Rec24) data; S32 count;
    Rec24& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int n = count; while (k < 0) k += n; while (k >= n) k -= n; return k; }
    Rec24& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct Store { GP(Arr24) arr; S32 count; };
extern "C" void* CopyBytes(void*, const void*, unsigned int) asm("memcpy");
extern "C" int fn_80088498(Store* s, int h, char* dst)
{
    if (h == -1 || !s->count) return 0;
    Rec24& r = s->arr->At(h);
    int t = 0;
    for (int k = 0; k < 4; k++) {
        if (r.size[k]) {
            CopyBytes(dst, r.buf[k], r.size[k]);
            dst += r.size[k];
        }
        t += r.size[k];
    }
    return t;
}
