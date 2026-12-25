#include "port/types.h"
extern "C" void* memset(void*, int, unsigned);
struct Elem;
extern "C" void fn_801C6074(Elem*, int);         // element destructor
struct Ring {
    GP(GP(Elem)) data;
    S32 count, cap, grow, clear, f14;
    ~Ring() { if (data) delete data; }
    void Clear() {
        if (clear && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
inline void Destroy(Elem* x) { if (x) fn_801C6074(x, 3); }
struct RingRef {
    GP(Ring) r;
    S32 owns;
    GP(Elem)& Get(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data[i];
    }
    ~RingRef() {
        if (owns) {
            unsigned n = r->count;
            for (unsigned i = 0; i < n; i++) Destroy(Get(i));
        }
        r->Clear();
        delete r;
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
    ~Mgr() {
        if (a14) delete[] a14;
        if (table) delete[] table;
        if (a24) delete[] a24;
    }
};
// Manager destructor: free the arrays, delete the elements (when owned), clear and free the ring.
extern "C" void fn_801C18FC(Mgr* o, int flags)
{
    o->~Mgr();
    if (flags & 1) delete (char*)o;
}
