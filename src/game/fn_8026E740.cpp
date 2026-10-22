#include "port/types.h"
struct V { S32 a, b, c; V() {} };
struct S { char pad[0xc]; V v0c; V v18; char pad2[0x24 - 0x24]; };
struct O {
    char pad[0xc];
    U32 i0c;
    char pad1[0x14 - 0x10];
    GP(void) vp14;
    char pad2[0x54 - 0x18];
    S32 i54;
    GP(V) p58;
    S32 i5c;
    F32 f60, f64;
    S32 i68, i6c, i70, i74;
};
extern "C" {
extern char lbl_80382E80[];
extern F32 lbl_80382D68[];
extern F32 lbl_80382D6C[];
void fn_8026C97C(O*, int, char*, int, int, int);
}
extern "C" O* fn_8026E740(O* o, int a, char* b, int c, int d) {
    fn_8026C97C(o, a, b, c, 3, d);
    int cnt = ((c - 1) / 3) * 2;
    o->vp14 = lbl_80382E80;
    o->i54 = cnt;
    V* arr = new V[cnt];
    o->p58 = arr;
    o->i0c = o->i0c | 0x10;
    for (int i = 0; i < o->i54; i += 2) {
        char* s = (char*)((i / 2) * 0x24 + (int)b);
        o->p58[i] = *(V*)(s + 0xc);
        o->p58[i + 1] = *(V*)(s + 0x18);
    }
    float f1 = lbl_80382D68[0];
    float f2 = lbl_80382D6C[0];
    o->f60 = f1;
    o->f64 = f2;
    o->i5c = 0;
    o->i68 = 0;
    o->i6c = 0;
    o->i70 = 0;
    o->i74 = 0;
    return o;
}
