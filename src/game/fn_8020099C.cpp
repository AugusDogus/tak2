#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801B751C=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_80201A74=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/alloc.h"
extern "C" {
float fn_8018CF54(float);                // sqrtf
float fn_8018C46C(float);                // exp
float fn_8030BA8C(float);                // log
void fn_80201A4C(F32* out);
int fn_80201A74(F32* st, float total, float horiz, float dy);
int fn_801B751C(F32* st, F32* scale, int iters, float tol1, float tol2);
void fn_80200E94(char* o);
}

// Rope/cable points: o+0x40c is the list of anchor nodes (count +8, data +0xc, 0x34-byte nodes with
// the position at +0x28, per-segment squared length table at +0x3c with 0x6c stride); o+0x5f0 is the
// segment count and o+0x5f4 the output points. Builds a catenary from the first node to `t` when the
// solver succeeds, else a straight chain, then lets fn_80200E94 post-process.
extern "C" void fn_8020099C(char* o, Vec3f* t) {
    char* L = o + 0x40c;
    float total = 0.0f;
    for (int i = 1; i <= F(int, o, 0x5f0); i++) total += fn_8018CF54(F(F32*, L, 0x3c)[i * 0x6c / 4]);
    char* data = F(char*, L, 0xc);
    Vec3f d(t->x - F(float, data, 0x28), t->y - F(float, data, 0x2c), t->z - F(float, data, 0x30));
    float st[4];
    fn_80201A4C(st);
    float len = fn_8018CF54(d.x * d.x + d.z * d.z);
    float scale = 1.0f;
    if (fn_80201A74(st, total, len, d.y) == 0 || fn_801B751C(st, &scale, 100, 0.01f, 0.005f) == 0) {
        if (F(Vec3f*, o, 0x5f4) == 0) F(Vec3f*, o, 0x5f4) = new Vec3f[F(int, L, 8)];
        for (int i = 0; i < F(int, L, 8); i++) {
            char* nd = F(char*, L, 0xc) + i * 0x34;
            F(Vec3f*, o, 0x5f4)[i].x = F(float, nd, 0x28);
            F(Vec3f*, o, 0x5f4)[i].y = F(float, nd, 0x2c);
            F(Vec3f*, o, 0x5f4)[i].z = F(float, nd, 0x30);
        }
        F(Vec3f*, o, 0x5f4)[F(int, o, 0x5f0)] = *t;
        fn_80200E94(o);
        return;
    }
    if (IsZero(len, 1.0f)) {
        d.x = 0.0f;
        d.z = 0.0f;
    } else {
        float inv = 1.0f / len;
        d.x = d.x * inv;
        d.z = d.z * inv;
    }
    float half = (len * 0.5f) / scale - st[3];
    float ex = fn_8018C46C(half), en = fn_8018C46C(-half);
    float c0 = scale * ((ex + en) * 0.5f);
    ex = fn_8018C46C(half);
    en = fn_8018C46C(-half);
    float s0 = scale * ((ex - en) * 0.5f);
    if (F(Vec3f*, o, 0x5f4) == 0) F(Vec3f*, o, 0x5f4) = new Vec3f[F(int, L, 8)];
    {
        char* nd = F(char*, L, 0xc);
        Vec3f* out = F(Vec3f*, o, 0x5f4);
        out[0].x = F(float, nd, 0x28);
        out[0].y = F(float, nd, 0x2c);
        out[0].z = F(float, nd, 0x30);
    }
    float acc = 0.0f;
    for (int i = 1; i < F(int, o, 0x5f0); i++) {
        acc += fn_8018CF54(F(F32*, L, 0x3c)[i * 0x6c / 4]);
        float s = (acc - s0) / scale;
        float u = fn_8030BA8C(s + fn_8018CF54(s * s + 1.0f));
        Vec3f* out = F(Vec3f*, o, 0x5f4);
        float y0 = out[0].y;
        float cu = fn_8018C46C(u) + fn_8018C46C(-u);
        out[i].y = scale * (cu * 0.5f) + y0 - c0;
        float w = scale * (u + half);
        out = F(Vec3f*, o, 0x5f4);
        out[i].x = w * d.x + out[0].x;
        out[i].z = w * d.z + out[0].z;
    }
    F(Vec3f*, o, 0x5f4)[F(int, o, 0x5f0)] = *t;
    acc = 0.0f;
    for (int i = F(int, o, 0x5f0) + 1; i < F(int, L, 8); i++) {
        acc += fn_8018CF54(F(F32*, L, 0x3c)[i * 0x6c / 4]);
        Vec3f* out = F(Vec3f*, o, 0x5f4);
        out[i].x = t->x;
        out[i].z = t->z;
        out[i].y = t->y - acc;
    }
    fn_80200E94(o);
}
