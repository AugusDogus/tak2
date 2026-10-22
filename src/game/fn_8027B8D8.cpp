#include "port/types.h"
#include "math/vec.h"
struct Bx { Vec3f mn, mx; };
struct B { char pad[0x28]; Bx bx; };
struct O { char pad[0x50]; Vec3f c; F32 r; Bx bx; };
extern "C" float lbl_803833D4[];
extern "C" void fn_8027B8D8(B* b, O* o) {
    Vec3f s = b->bx.mn + b->bx.mx;
    Vec3f h = s * lbl_803833D4[0];
    o->c = h;
    Vec3f d = b->bx.mx - o->c;
    o->r = d.Length();
    o->bx = b->bx;
}
