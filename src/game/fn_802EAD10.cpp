#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct E { char pad[0x8c]; F32 f8c; char pad2[0xf0 - 0x90]; F32 ff0; char pad3[4]; GP(E) next; };
struct O { char pad[4]; F32 f4, f8, fc; char pad2[0x28 - 0x10]; U16 h28; char pad3[2]; U32 f2c; U16 h30; char pad4[2]; GP(E) list; };
struct Gl { char pad[0x1c]; F32 f1c; char pad2[4]; F32 f24; };
extern "C" {
extern Gl lbl_803D525C;
extern const F32 lbl_8038A1E4[];
extern const F32 lbl_8038A1E8[];
void fn_802EB890(O*, E*);
}
extern "C" void fn_802EAD10(O* o)
{
    unsigned a = o->h30;
    unsigned b = o->h28;
    E* e = o->list;
    int n = a - b;
    if (e && a > b && n > 0) {
        float k = lbl_8038A1E4[0];
        Gl* g = &lbl_803D525C;
        int c = n;
        do {
            if (e->f8c > k) {
                e->f8c = e->f8c - g->f1c;
                if (!(e->f8c > k))
                    e->f8c = k;
            }
            if (e->f8c == k) {
                E* nx = e->next;
                fn_802EB890(o, e);
                o->h30 = o->h30 - 1;
                e = nx;
            } else
                e = e->next;
        } while (--c);
    }
    if (o->f2c & 1) {
        e = o->list;
        if (e) {
            float k2 = lbl_8038A1E8[0];
            Gl* g = &lbl_803D525C;
            do {
                float d = g->f24 - e->ff0;
                int remove = 1;
                if (d > o->f8) {
                    if (!(d >= o->f8 + o->f4)) {
                        e->f8c = o->fc * (k2 - (d - o->f8) / o->f4);
                        remove = !(d < o->f8 + o->f4);
                    }
                } else
                    remove = !(d < o->f8 + o->f4);
                if (remove) {
                    E* nx = e->next;
                    fn_802EB890(o, e);
                    o->h30 = o->h30 - 1;
                    e = nx;
                } else
                    e = e->next;
            } while (e);
        }
    }
}
