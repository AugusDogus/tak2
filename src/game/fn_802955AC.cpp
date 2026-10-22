#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Box { V3 lo; V3 hi; };
struct O { char pad[4]; U32 fl; S32 f8; U16 fc; char pad2[0x90 - 0xe]; F32 f90; S32 f94; char pad3[0xa8 - 0x98]; F32 fa8; };
extern "C" {
extern S32 lbl_80406058;
extern const F32 lbl_80383CC8[];
extern const F32 lbl_80383CCC[];
extern const F32 lbl_80383CD0[];
extern const F32 lbl_80383CD4[];
float fn_801CDF9C(S32*, float);
void fn_8028D870(float, float, float, float, int, int, V3*, int, int, int, int, int, int, int, int, int);
}
extern "C" float fn_802955AC(O* o, int id, Box* b, float carry)
{
    V3 d(b->hi.x - b->lo.x, b->hi.y - b->lo.y, b->hi.z - b->lo.z);
    float vol = d.x * d.y * d.z;
    if (__builtin_fabsf(vol) >= lbl_80383CC8[0]) {
        float n = vol * (lbl_80383CCC[0] / o->fa8) * lbl_80383CD0[0] + carry;
        if (n >= lbl_80383CCC[0]) {
            float one = lbl_80383CCC[0];
            do {
                n -= one;
                V3 p = b->lo;
                float rx = fn_801CDF9C(&lbl_80406058, one);
                float ry = fn_801CDF9C(&lbl_80406058, one);
                float rz = fn_801CDF9C(&lbl_80406058, one);
                p = V3(rx, ry, rz);
                V3 t(rx * d.x, ry * d.y, rz * d.z);
                p = t;
                int flags = 0x20000;
                if (o->fl & 0x10000000)
                    flags = 0x2020000;
                fn_8028D870(lbl_80383CD4[0], o->f90, one, one, o->f8, o->fc, &p, 0, 0, 0, o->f94, flags, id, 0, 0, (int)o);
            } while (n >= one);
        }
        return n;
    }
    return carry;
}
