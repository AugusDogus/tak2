#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038381C[];
extern const F32 lbl_80383820[];
}
static inline Vec3f Xf(const Vec3f& v, const F32* m)
{
    return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                 v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                 v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
extern "C" int fn_80280BD0(char* o, Vec3f* v, int flag)
{
    if (flag) {
        float mn = lbl_8038381C[0];
        GP(char)* tbl = F(GP(char)*, o, 8);
        for (int i = 0; i < F(int, o, 4); i++) {
            char* m = tbl[i];
            if (!m)
                continue;
            Vec3f w = Xf(*v, (F32*)m);
            Vec3f c = w;
            float d = Len2(c);
            if (!(d >= mn))
                mn = d;
        }
        for (int k = 0; k < 3; k++)
            if (mn < F(float, o, 0xc + k * 4))
                return k;
        return 3;
    }
    for (int i = 0; i < F(int, o, 4); i++) {
        char* m = F(GP(char)*, o, 8)[i];
        if (!m)
            continue;
        Vec3f w0 = Xf(*v, (F32*)m);
        Vec3f w = w0;
        float d = Len2(w);
        if (d < F(float, o, 0x18))
            return 4;
        if (!(d >= F(float, o, 0x1c))) {
            if (w.z > lbl_80383820[0]) {
                float r = w.z * w.z / d;
                if (r > F(float, o, 0x20))
                    return 4;
            }
        }
    }
    return 5;
}
