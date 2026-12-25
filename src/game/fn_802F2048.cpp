#include "port/types.h"
extern "C" { extern char lbl_8038B1E0[]; extern char lbl_8038B220[]; void fn_8029FA4C(int a); void fn_802F1B64(void* p, int a); int EffectHandle__Release(void* p); }
struct E { char d[0x98]; ~E() { fn_802F1B64(this, 0); } };
struct O { char pad[8]; GP(char) vt; S32 c0c; char pad2[0x18]; GP(E) p28; char pad3[8]; GP(void) p34; char pad4[0x28]; GP(void) p60; };
extern "C" void LensFlare__Destroy(O* o, int a) {
    o->vt = lbl_8038B1E0;
    if (o->c0c) fn_8029FA4C(0x44);
    delete[] o->p28;
    if (o->p34) EffectHandle__Release(o->p34);
    if (o->p60) delete (char*)o->p60;
    o->vt = lbl_8038B220;
    if (a & 1) delete o;
}
