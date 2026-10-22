#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/rayquery.h"
extern "C" {
extern char* lbl_80404F64;
extern F32 lbl_803D5278[];           // frame time
extern F32 lbl_803D3C4C[3];          // gravity
extern const U8 lbl_80406467;        // runner "on ground" bit
void fn_801AF0B8(char*);
void fn_800EBB84(char*);
void fn_800E5EB8(char*, char*, float);
int fn_80066B3C(void*);
void fn_80004020(void* query, int flags);   // query destructor
float fn_8018CF54(float);            // sqrtf
}
static inline float Fabs(float x)
{
    unsigned b = *(unsigned*)&x & 0x7fffffffu;
    return *(float*)&b;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline float Row3(float x, float a, float y, float b, float z, float c)
{
    volatile float t = y * b;
    float r = x * a + t;
    return z * c + r;
}
// r = M * v (rows of the 3x3 at m dotted with v)
static inline void MV(float* r, char* m, float x, float y, float z)
{
    r[0] = Row3(x, F(F32, m, 0x00), y, F(F32, m, 0x04), z, F(F32, m, 0x08));
    r[1] = Row3(x, F(F32, m, 0x0c), y, F(F32, m, 0x10), z, F(F32, m, 0x14));
    r[2] = Row3(x, F(F32, m, 0x18), y, F(F32, m, 0x1c), z, F(F32, m, 0x20));
}
static inline void Acc(char* p, const float* r)
{
    float x = F(F32, p, 0) + r[0], y = F(F32, p, 4) + r[1], z = F(F32, p, 8) + r[2];
    F(F32, p, 0) = x;
    F(F32, p, 4) = y;
    F(F32, p, 8) = z;
}
static inline char* Runner(char* o, int side, int j) { return o + 0x5cc + side * 0x1160 + j * 0x8ac; }
// Glider force accumulation for the frame: parked (+0x2bc8) -> ground probe, lift impulse and all four runners; flying ->
// runner contacts, impulses, rider thrust, gravity, a pending collision impulse with its torque, drag, runner forces.
extern "C" void fn_800E45F4(char* o)
{
    fn_801AF0B8(o);
    char* R = o + 0x1f8;
    char* J = o + 0x2ae8;
    float r[3];
    if (F(S32, o, 0x2bc8) != 0) {
        PORT_TEMP0(RayQuery, q);
        RayQueryInit(&q, Vec3f(F(F32, o, 0x34), F(F32, o, 0x38) + 0.25f, F(F32, o, 0x3c)), -1.0f, 0.0f);
        if (RayQueryCast(&q))
            F(F32, o, 0x268) = F(F32, &q, 0x94);
        float jk = Mulf(lbl_803D5278[0], -150000.0f);
        float jy = F(F32, o, 0x25c) * jk + F(F32, J, 4);
        F(F32, J, 4) = jy;
        if (!OLe(Fabs(jy), 1.0f)) {
            MV(r, R, F(F32, J, 0), jy, F(F32, J, 8));
            Acc(o + 0x318, r);
        }
        F(F32, J, 4) = 0.0f;
        for (int side = 0; side < 2; side++) {
            for (int j = 0; j < 2; j++) {
                char* e = Runner(o, side, j);
                fn_800EBB84(e);
                fn_800E5EB8(o, e, 0.0f);
            }
        }
        fn_80004020(&q, 2);
        return;
    }
    U8 mask = lbl_80406467;
    int any = 0;
    for (int side = 0; side < 2; side++) {
        for (int j = 0; j < 2; j++) {
            char* e = Runner(o, side, j);
            fn_800EBB84(e);
            if (!(mask & F(U8, e, 0x44)))
                any = 1;
        }
    }
    if (F(F32, J, 4) != 0.0f) {
        MV(r, R, F(F32, J, 0), F(F32, J, 4), F(F32, J, 8));
        Acc(o + 0x318, r);
        F(F32, J, 4) = 0.0f;
    }
    if (!any && F(S32, o, 0x430) != 0 && fn_80066B3C(lbl_80404F64) != 0 && !OLe(F(F32, o, 0x584), F(F32, o, 0x4a8))) {
        float t = F(F32, F(char*, o, 0x42c), 8);
        if (t != 0.0f) {
            float k = Mulf(t, Mulf(lbl_803D5278[0], 50000.0f));
            r[0] = Mulf(k, F(F32, R, 0x00));
            r[1] = Mulf(k, F(F32, R, 0x0c));
            r[2] = Mulf(k, F(F32, R, 0x18));
            Acc(o + 0x318, r);
        }
    }
    {
        float s = F(F32, o, 0x19c);
        float gx = Mulf(lbl_803D3C4C[0], s), gy = Mulf(lbl_803D3C4C[1], s), gz = Mulf(lbl_803D3C4C[2], s);
        float a[3];
        MV(a, o + 0x40, gx, gy, gz);
        MV(r, R, a[0], a[1], a[2]);
        Acc(o + 0x30c, r);
    }
    if (F(F32, o, 0x2b1c) != 0.0f) {
        char* K = o + 0x2b1c;
        float c[3], e[3];
        MV(c, R, F(F32, K, 0), F(F32, K, 4), F(F32, K, 8));
        Acc(o + 0x30c, c);
        float dx = F(F32, o, 0x2b34) - F(F32, o, 0x1ec), dy = F(F32, o, 0x2b38) - F(F32, o, 0x1f0), dz = F(F32, o, 0x2b3c) - F(F32, o, 0x1f4);
        MV(e, R, dx, dy, dz);
        r[0] = e[1] * c[2] - Mulf(c[1], e[2]);
        r[1] = c[0] * e[2] - Mulf(e[0], c[2]);
        r[2] = e[0] * c[1] - Mulf(c[0], e[1]);
        Acc(o + 0x318, r);
        MV(r, R, F(F32, o, 0x2b28), F(F32, o, 0x2b2c), F(F32, o, 0x2b30));
        Acc(o + 0x318, r);
        F(F32, K, 0) = 0.0f;
        F(F32, K, 8) = 0.0f;
        F(F32, K, 4) = 0.0f;
    }
    {
        float lv[3];
        MV(lv, o + 0x40, F(F32, o, 0x64), F(F32, o, 0x68), F(F32, o, 0x6c));
        float k = Mulf(-F(F32, o, 0x4a4), F(F32, o, 0x578));
        MV(r, R, Mulf(lv[0], k), Mulf(lv[1], k), Mulf(lv[2], k));
        Acc(o + 0x30c, r);
    }
    if (any) {
        U8 m2 = lbl_80406467;
        for (int side = 0; side < 2; side++) {
            for (int j = 0; j < 2; j++) {
                char* e = Runner(o, side, j);
                if (!(m2 & F(U8, e, 0x44)))
                    fn_800E5EB8(o, e, 0.0f);
            }
        }
        F(F32, o, 0x584) = 0.0f;
    }
    float vx = F(F32, o, 0x64), vy = F(F32, o, 0x68), vz = F(F32, o, 0x6c);
    F(F32, o, 0x2b18) = fn_8018CF54(Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz));
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1,a1+0x2aec=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x2bc8=1,a1+0x2aec=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=0 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=0,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0,a1+0xebc=0,a1+0x1770=0,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,a1+0x584=0x41200000,a1+0x4a8=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80066B3C=1 PPC_POKE=a1+0x2bc8=0,a1+0x610=0xff000000,a1+0xebc=0xff000000,a1+0x1770=0xff000000,a1+0x201c=0xff000000,a1+0x430=1,a1+0x42c=0x92600000,0x92600008=0,a1+0x2b1c=0,a1+0x2aec=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1
