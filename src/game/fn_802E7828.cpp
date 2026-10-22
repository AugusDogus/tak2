#include "port/types.h"
#include "game/vtab.h"
struct C {
    VS3(a)
    virtual void Do(int a, int b, int c, int d, int e, int f, float x, float y);
};
struct R { GP(GP(C)) data; S32 count; };
struct O { S32 pad; GP(R) r; };
extern "C" void fn_802E7828(O* o, int a, int b, int c, int d, int e, int f, float x, float y) {
    unsigned n = o->r->count;
    for (unsigned i = 0; i < n; i++) {
        R* r = o->r;
        int k = i;
        int cnt = r->count;
        while (k < 0) k += cnt;
        while (k >= cnt) k -= cnt;
        C* c2 = *(GP(C)*)((char*)(int)r->data + (k << 2));
        c2->Do(a, b, c, d, e, f, x, y);
    }
}
