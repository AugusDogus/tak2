#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct E { char pad[0x8c]; F32 f8c; char pad2[0xf0 - 0x90]; F32 ff0; char pad3[4]; GP(E) next;
    void Fade(float dt) {
        if (f8c > 0.0f) {
            f8c -= dt;
            if (!(f8c >= 0.0f)) f8c = 0.0f;
        }
    }
};
struct O;
extern "C" void fn_802EB890(O*, E*);
struct O {
    char pad[4]; F32 f4, f8, fc; char pad2[0x28 - 0x10]; U16 h28; char pad3[2]; U32 f2c; U16 h30; char pad4[2]; GP(E) list;
};
struct Gl { char pad[0x1c]; F32 f1c; char pad2[4]; F32 f24; };
extern "C" Gl lbl_803D525C;
extern "C" void fn_802EAD10(O* o)
{
    E* e = o->list;
    int n = o->h30 - o->h28;
    if (e && o->h30 > o->h28) {
        for (int i = 0; i < n; i++) {
            e->Fade(lbl_803D525C.f1c);
            if (e->f8c == 0.0f) {
                E* c = e;
                e = e->next;
                fn_802EB890(o, c);
                o->h30--;
            } else
                e = e->next;
        }
    }
    if (o->f2c & 1) {
        e = o->list;
        while (e) {
            float d = lbl_803D525C.f24 - e->ff0;
            if (d > o->f8 && d < o->f8 + o->f4) e->f8c = o->fc * (1.0f - (d - o->f8) / o->f4);
            if (!(d < o->f8 + o->f4)) {
                E* c = e;
                e = e->next;
                fn_802EB890(o, c);
                o->h30--;
            } else
                e = e->next;
        }
    }
}
