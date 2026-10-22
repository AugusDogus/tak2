#include "port/types.h"
// Script data store: ring-indexed records of four (buffer, size) chunks.
struct Rec24 { S32 key; GP(char) buf[4]; S32 size[4]; };
struct Arr24 {
    GP(Rec24) data; S32 count;
    Rec24& At(int i) {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data[i];
    }
};
struct Store { GP(Arr24) arr; S32 count; };
extern "C" void* memcpy(void*, const void*, unsigned long);
// Copy a record's chunks to dst back to back; returns the total size.
extern "C" int fn_80088498(Store* s, int h, char* dst)
{
    if (h == -1 || !s->count) return 0;
    Rec24& r = s->arr->At(h);
    int t = 0;
    for (int k = 0; k < 4; k++) {
        if (r.size[k]) {
            memcpy(dst, r.buf[k], r.size[k]);
            dst += r.size[k];
        }
        t += r.size[k];
    }
    return t;
}
