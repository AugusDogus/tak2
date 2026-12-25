#include "port/types.h"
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
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
};
extern "C" {
extern char lbl_8037A3D8[];              // name of the default element
int fn_801C1E9C(Mgr*, const char*);
int strcasecmp(const char*, const char*);
void memcpy(void*, const void*, ...);    // called without a prototype (crclr)
void memset(void*, int, int);
void memmove(void*, const void*, int);
void fn_801C3548(Mgr*);
}
// Add element e (its name comes first) unless one with that name exists; the first element must
// be the default one. Appends to the ring, growing it by `grow`.
extern "C" int CmdCon__AddContext(Mgr* o, const char* e)
{
    if (fn_801C1E9C(o, e)) return 1;
    if (o->ring.r->count > 0 && !strcasecmp(e, lbl_8037A3D8)) return 0;
    Ring* r = o->ring.r;
    int v = (int)e;
    S32* pv = &v;
    int idx = r->count;
    int ok;
    if (idx == r->cap) {
        int old = idx * 4;
        int bytes = (idx + r->grow) * 4;
        S32* nd = (S32*)operator new[](bytes);
        if (!nd) {
            ok = 0;
            goto done;
        }
        if (r->data) {
            memcpy(nd, r->data, old);
            if (r->data) operator delete(r->data);
        }
        r->data = nd;
        r->cap += r->grow;
        if (r->clear) memset((char*)nd + old, 0, bytes - old);
    }
    {
        S32* d = r->data;
        S32* at = d + idx;
        int m = r->count - idx;
        if (m) memmove(at + 1, at, m * 4);
        ok = 1;
        d[idx] = *pv;
        r->count++;
    }
done:
    fn_801C3548(o);
    return ok;
}
