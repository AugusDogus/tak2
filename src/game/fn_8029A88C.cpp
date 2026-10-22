#include "port/types.h"
#include "game/vtab.h"
struct Obj { char a[0xc]; char b[4]; F32 f10; char c[0x2cc]; S32 cc[5]; S32 aa[5]; F32 bb[5]; };
struct S { char a[0x74]; S32 tab[5]; S32 on; };
extern "C" {
extern S lbl_803D6A08;
extern F32 lbl_80383E00[], lbl_80383E04[];
Obj* fn_8029ABE0(unsigned h);
void fn_8029A9C0(S32* c);
}
extern "C" void fn_8029A88C(unsigned h)
{
    Obj* o = fn_8029ABE0(h);
    if (!o) return;
    float k1 = lbl_80383E04[0];
    float k0 = lbl_80383E00[0];
    S* s = &lbl_803D6A08;
    for (int i = 0; i < 5; i++) {
        o->aa[i] = 0;
        o->bb[i] = k0;
        switch (i) {
        case 0: o->cc[i] = 7; break;
        case 1: o->cc[i] = i; break;
        case 2: o->cc[i] = 1; break;
        case 3: o->cc[i] = (int)(o->f10 * k1); break;
        case 4: o->aa[4] = 1; o->cc[i] = 7; break;
        default: o->cc[i] = 1; break;
        }
        if (s->on) o->cc[i] = s->tab[i];
    }
    fn_8029A9C0(o->cc);
}
