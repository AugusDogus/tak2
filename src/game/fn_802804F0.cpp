#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_803D6A08[]; int fn_80279C40(int a, int b, float f); }
struct Vb { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); VS3(f0) };
struct X { S32 p0; char pad[0x20]; };
struct Vc; struct Hd; struct E { char pad[0x78]; GP(Vc) p78; char pad2[0x1c]; GP(Hd) p94; };
struct Hd { char pad[0xc]; S32 c0c; };
struct Vc { virtual void v0(); virtual void v1(); virtual void v2(); virtual void s3(); };
struct O { char pad[4]; S32 n; char pad2[4]; GP(char) p0c; S32 c10; };
extern "C" void fn_802804F0(O* o, float f) {
    int i = 0;
    o->c10 = 0;
    char* g = lbl_803D6A08;
    char* base = 0;
    while (i < o->n) {
        int r = 0;
        char* e = o->p0c + i * 0xb0;
        if (o->c10 == 0) {
            int w = *(S32*)(e + 0x78);
            int a = *(S32*)(*(GP(char)*)(e + 0x94) + 0xc) ^ *(S32*)(g + 0x8c);
            if (fn_80279C40(w, a == 0, f)) r = 1;
        }
        else r = 1;
        i++;
        o->c10 = r;
        (*(GP(Vc)*)(o->p0c + (i - 1) * 0xb0 + 0x78))->s3();
    }
}
