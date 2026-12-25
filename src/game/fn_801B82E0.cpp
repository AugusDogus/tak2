#include "port/types.h"
struct Rec {
    S32 type;
    S32 a;
    S32 pad8;
    S32 c;
    S32 d;
    S32 e;
};
struct Src { S32 p0, b, a; };
struct Owner { S32 flags, p4, dflt; char pad[0x14]; S32 mode; };
extern "C" Rec* FileStream__FindFreeSlot();
extern "C" Rec* fn_801B82E0(Owner* o, Src* s) {
    Rec* r = FileStream__FindFreeSlot();
    if (!r) return 0;
    r->a = s->a;
    r->e = 0;
    if (o->mode) {
        if (o->flags & 2) r->type = 0x23; else r->type = 0x22;
        r->c = 0;
        r->d = s->b;
    } else {
        if (o->flags & 2) {
            r->type = 0x13;
            r->c = o->dflt;
        } else {
            r->type = 0x12;
            r->c = o->dflt;
        }
        r->d = s->b;
    }
    return r;
}
