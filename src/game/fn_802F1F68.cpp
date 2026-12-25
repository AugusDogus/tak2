#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct List {
    GP(S32) data; S32 count, cap, grow, clearOnFree, f14;
    List(int c, int g, int clr = 0) { data = PORT_NEW_ARR(S32, c); count = 0; cap = c; grow = g; clearOnFree = clr; f14 = 0; }
};
struct V3 { F32 x, y, z; void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
extern "C" { extern char lbl_8038B1E0[]; extern F32 lbl_803D5280[]; }
struct O {
    char pad[8]; GP(char) vt; S32 fc, f10; char pad2[0xc]; F32 f20, f24; S32 f28, f2c, f30, f34; F32 f38; S32 f3c, f40; F32 f44, f48, f4c;
    V3 v; F32 f5c; char l[0x18];
};
extern "C" O* fn_802F1F68(O* o) {
    o->vt = lbl_8038B1E0;
    new (o->l) List(1, 1);
    o->fc = 0; o->f10 = 0;
    o->f28 = 0; o->f2c = 0; o->f30 = 1; o->f34 = 0; o->f20 = 1.1f; o->f24 = 1.1f; o->f38 = 0.97f; o->f3c = 0; o->f40 = 0; o->f44 = 25.0f; o->f48 = 4.0f; o->f4c = 25.0f;
    o->v.Zero();
    o->f5c = lbl_803D5280[0];
    return o;
}
