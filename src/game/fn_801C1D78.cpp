#include "port/types.h"
extern "C" {
int fn_801C34A4(void*, const char*);
void fn_801C6074(void*, int);            // element dtor
void memmove(void*, const void*, int);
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
    S32* GetP(int i) const {
        int n = r->count;
        S32* d = r->data;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return d + i;
    }
    int Remove(int idx) {
        Ring* q = r;
        if (idx < 0) idx = q->count - 1;
        else if (idx >= q->count) return 0;
        S32* at = q->data + idx;
        int m = q->count - (idx + 1);
        if (m > 0) memmove(at, at + 1, m * 4);
        int c = q->count - 1;
        q->count = c;
        if (q->clear) memset(q->data + c, 0, 4);
        return 1;
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
};

// Remove (and delete, when owned) the element called name; the default element 0 stays.
extern "C" int fn_801C1D78(Mgr* o, const char* name)
{
    int i = fn_801C34A4(o, name);
    if (i < 0) return 0;
    if (i == 0) return 0;
    RingRef* rr = &o->ring;
    if (rr->owns) {
        S32* p = rr->GetP(i);
        if (p && *p) fn_801C6074((void*)*p, 3);
    }
    return rr->Remove(i);
}
