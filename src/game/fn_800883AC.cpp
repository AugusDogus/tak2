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
// Index of the record with this key, or -1.
extern "C" int fn_800883AC(Store* s, int key)
{
    Arr24* a = s->arr;
    for (int i = 0; i < a->count; i++)
        if (a->At(i).key == key) return i;
    return -1;
}
