#include "port/types.h"
struct N;
struct H { char pad[2]; U16 h2; };
struct N {
    GP(H) p0;
    GP(N) c4;
    GP(N) c8;
    GP(N) cc;
    char pad[4];
    U32 f14;
};
extern "C" {
extern S32 lbl_80406080;
extern GP(void) lbl_80406084;
H* fn_80275B34(void*, H*);
void fn_8028216C(N*);
}
static inline N* Fix(int v) { N* r = 0; if (v != -1) r = (N*)(lbl_80406080 + v); return r; }
extern "C" void fn_8028216C(N* o) {
    o->cc = Fix((int)o->cc);
    o->c4 = Fix((int)o->c4);
    o->c8 = Fix((int)o->c8);
    switch (o->f14 & 3) {
    case 0:
        if (lbl_80406084) {
            o->p0 = fn_80275B34(lbl_80406084, o->p0);
            if (o->p0->h2 & 0x200) {
                for (N* q = o; q; q = q->cc) q->f14 |= 0x20000000;
            }
        } else {
            o->p0 = (H*)lbl_80406084;
        }
        break;
    case 1:
        o->p0 = (H*)((char*)o + 0x18);
        break;
    default:
        break;
    }
    for (N* c = o->c4; c; c = c->c8) fn_8028216C(c);
}
