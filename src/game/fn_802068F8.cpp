#include "port/types.h"
extern "C" { extern const F32 lbl_8037DC24[]; extern const F32 lbl_8037DC28[]; void fn_8020679C(void* o, void* v); }
struct V { F32 x, y, z; };
extern "C" void fn_802068F8(char* o, V* src) {
    V v;
    F32* d = (F32*)(o + 0x2d0);
    F32* a = (F32*)(o + 0x2c4);
    v.x = a[0] / d[0];
    v.y = a[1] / d[1];
    v.z = a[2] / d[2];
    float one = lbl_8037DC24[0];
    float eps = lbl_8037DC28[0];
    if (__builtin_fabsf(v.x - one) < eps) v.x = one;
    if (__builtin_fabsf(v.y - one) < eps) v.y = one;
    if (__builtin_fabsf(v.z - one) < eps) v.z = one;
    *(V*)d = *src;
    fn_8020679C(o, &v);
}
