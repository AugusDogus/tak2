#include "port/types.h"
struct Cam {
    char a[4]; F32 f4; char c[0x2cc];
    // The guard is inferred: a branch inside this inline is needed for the retail code, its exact form is unknown.
    int Scaled(float k) const { if (k <= 0.0f) return 0; return (int)(f4 * k); }
};
struct Obj { char a[0xc]; Cam cam; S32 count[5]; S32 flag[5]; F32 scale[5]; };
struct S { char a[0x74]; S32 count[5]; S32 on; };
extern "C" {
extern S lbl_803D6A08;
Obj* fn_8029ABE0(unsigned h);
void fn_8029A9C0(S32* c);
}
extern "C" void fn_8029A88C(unsigned h)
{
    Obj* o = fn_8029ABE0(h);
    if (!o) return;
    for (int i = 0; i < 5; i++) {
        o->flag[i] = 0;
        o->scale[i] = 1.0f;
        switch (i) {
        case 0: o->count[i] = 7; break;
        case 4: o->flag[i] = 1; o->count[i] = 7; break;
        case 1: o->count[i] = 1; break;
        case 2: o->count[i] = 1; break;
        case 3: o->count[i] = o->cam.Scaled(1.1f); break;
        default: o->count[i] = 1; break;
        }
        if (lbl_803D6A08.on) o->count[i] = lbl_803D6A08.count[i];
    }
    fn_8029A9C0(o->count);
}
