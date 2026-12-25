#include "port/types.h"
struct Ring {
    GP(S32) data;
    S32 count;
    int& Get(int i) {
        Ring* q = this;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
};
struct O { char pad[0x188]; GP(Ring) r1; S32 padx; GP(Ring) r2; };
extern "C" {
const char* fn_80268EC0(int);
const char* fn_80268D30(int);
int fn_80268D34(int);
int fn_80190C20(const char*, const char*);
}
static inline Ring* Inline1(O* o) { return o->r2; }
extern "C" int fn_8025D7B4(O* o, const char* name)
{
    int i = 0;
    if (i < o->r1->count) do {
        if (!fn_80190C20(fn_80268EC0(o->r1->Get(i)), name)) return o->r1->Get(i);
        i++;
    } while (i < o->r1->count);
    i = 0;
    for (; i < Inline1(o)->count;) {
        if (!fn_80190C20(fn_80268D30(o->r2->Get(i)), name)) return fn_80268D34(o->r2->Get(i));
        i++;
    }
    return 0;
}
