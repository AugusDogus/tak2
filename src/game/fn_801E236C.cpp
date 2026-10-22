#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=7,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=7,f1=1.5 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x0,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=1,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=1,f1=1.5 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x0,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=2,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=2,f1=1.5 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x0,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=4,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=4,f1=1.5 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x0,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0,f1=1.5 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x0,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=5,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=5,f1=1.5 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x0,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x40800000,0x92100004=0x40a00000,0x92100008=0x40c00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=7,f1=0.0 PPC_RET=__builtin_new=0x92800000,fn_801BB8D8=0x92800000 PPC_POKE=0x920004d8=0x92700000,0x920004dc=0x40000000,0x92000034=0x3f800000,0x92000038=0x3f800000,0x9200003c=0x3f800000,0x92100000=0x3f800000,0x92100004=0x3f800000,0x92100008=0x3f800000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037CAE8[], lbl_8037CAEC[], lbl_8037CAF0[], lbl_8037CAF4[];
float fn_8018CF54(float);
void fn_801E2870(void*, int);
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
extern "C" void fn_801E236C(char* o, Vec3f* tg, unsigned mask, float t)
{
    if (F(int, o, 0x4d8) == 0)
        F(void*, o, 0x4d8) = operator new(0x44);
    F(int, F(char*, o, 0x4d8), 0x34) = 0;
    F(unsigned, F(char*, o, 0x4d8), 0x30) = mask;
    if (__builtin_fabs(t) < lbl_8037CAE8[0]) {
        Vec3f v(lbl_8037CAEC[0], lbl_8037CAEC[0], lbl_8037CAEC[0]);
        Vec3f d(tg->x - F(float, o, 0x34), tg->y - F(float, o, 0x38), tg->z - F(float, o, 0x3c));
        if (mask & 1)
            v.x = d.x;
        if (mask & 2)
            v.y = d.y;
        if (mask & 4)
            v.z = d.z;
        t = fn_8018CF54(Len2(v)) / F(float, o, 0x4dc);
    }
    float z = lbl_8037CAEC[0];
    Vec3f v(z, z, z);
    if (mask & 1)
        v.x = F(float, o, 0x34) - tg->x;
    if (mask & 2)
        v.y = F(float, o, 0x38) - tg->y;
    if (mask & 4)
        v.z = F(float, o, 0x3c) - tg->z;
    float len = fn_8018CF54(Len2(v));
    if (!(len >= lbl_8037CAF0[0])) {
        if (mask & 1)
            F(float, o, 0x34) = tg->x;
        if (mask & 2)
            F(float, o, 0x38) = tg->y;
        if (mask & 4)
            F(float, o, 0x3c) = tg->z;
        fn_801E2870(o, 0);
        return;
    }
    char* G = F(char*, o, 0x4d8);
    F(Vec3f, G, 0) = F(Vec3f, o, 0x34);
    F(Vec3f, F(char*, o, 0x4d8), 0xc) = *tg;
    F(float, F(char*, o, 0x4d8), 0x38) = z;
    F(float, F(char*, o, 0x4d8), 0x40) = t;
    F(Vec3f, F(char*, o, 0x4d8), 0x18) = Vec3f(z, z, z);
    F(Vec3f, F(char*, o, 0x4d8), 0x24) = Vec3f(z, z, z);
    char* G2 = F(char*, o, 0x4d8);
    Vec3f d(F(float, G2, 0xc) - F(float, G2, 0), F(float, G2, 0x10) - F(float, G2, 4), F(float, G2, 0x14) - F(float, G2, 8));
    float k = lbl_8037CAF4[0] / t;
    Vec3f vel(d.x * k, d.y * k, d.z * k);
    if (mask & 1)
        F(float, o, 0x64) = vel.x;
    if (mask & 2)
        F(float, o, 0x68) = vel.y;
    if (mask & 4)
        F(float, o, 0x6c) = vel.z;
    fn_801E2870(o, 1);
}
