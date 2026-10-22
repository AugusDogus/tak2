#include "port/types.h"
#include "math/vec.h"
struct T { char pad[0x14]; S32 i14, i18; unsigned char b1c, b1d, b1e, b1f; };
struct M { char pad[0x20]; GP(char) tris; };
struct O { char pad[0xc]; GP(M) m; };
extern "C" Vec3f* lbl_803A81F4[];
extern "C" float lbl_8037FB74[];
extern "C" void fn_802377A8(Vec3f* out, O* o, int idx) {
    T* t = *(GP(T)*)(o->m->tris + idx * 0x4c);
    Vec3f s = lbl_803A81F4[t->b1f][t->i14] + lbl_803A81F4[t->b1f][t->i18];
    int k = t->b1c | (t->b1d << 8) | (t->b1e << 16);
    Vec3f s2 = s + lbl_803A81F4[t->b1f][k];
    *out = s2 * lbl_8037FB74[0];
}
