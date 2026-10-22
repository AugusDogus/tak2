#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Out { F32 f[10]; };
struct X { char pad[0xdf]; signed char b; };
extern "C" {
extern const F32 lbl_803842D0[];
extern const F32 lbl_803842E0[];
int fn_802AC260(Out*, int, int, int); // out a1=10
void fn_802ACB30(X*, int, Out*);
}
extern "C" int fn_802AD030(int in, X* x, int y, int a, int flip, V3* out)
{
    Out o;
    int r = fn_802AC260(&o, in, a, flip);
    if (x->b != 0 && o.f[1] != lbl_803842D0[0]) {
        float s = (float)(int)x->b * lbl_803842E0[0];
        V3 t(o.f[0] * s, o.f[1] * s, o.f[2] * s);
        o.f[0] = t.x;
        o.f[1] = t.y;
        o.f[2] = t.z;
    }
    if (out)
        *out = *(V3*)&o.f[3];
    Out c = o;
    fn_802ACB30(x, y, &c);
    return r;
}
