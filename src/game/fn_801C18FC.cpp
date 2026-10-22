#include "port/types.h"
extern "C" {
void fn_801C6074(void*, int);            // element dtor
void memset(void*, int, int);
}
struct Ring {
    GP(S32) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 b;
};
struct RingRef {
    GP(Ring) r;
    S32 owns;
    int Get(int i) const {
        int n = r->count;
        S32* d = r->data;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return d[i];
    }
    void Free() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) {
                void* e = (void*)Get(i);
                if (e) fn_801C6074(e, 3);
            }
        }
        Ring* q = r;
        if (q->clear && q->data) memset(q->data, 0, q->cap * 4);
        q->count = 0;
        q = r;
        if (q) {
            if (q->data) operator delete(q->data);
            operator delete(q);
        }
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
    GP(S32) a14;
    S32 s18;
    GP(S32) table;
    S32 tableCount;
    GP(S32) a24;
};
// Manager dtor: free the arrays, delete the elements (when owned), clear and free the ring.
extern "C" void fn_801C18FC(Mgr* o, int flags)
{
    if (o->a14) delete[] o->a14;
    if (o->table) delete[] o->table;
    if (o->a24) delete[] o->a24;
    o->ring.Free();
    if (flags & 1) operator delete(o);
}
