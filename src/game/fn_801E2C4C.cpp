#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;       // pi
extern const F32 lbl_8037CB28[];     // 3.39e38 "unset"
void fn_8020FA64(F32* q, F32* m);          // in a1=4 out a2=16
void fn_8020D0D8(void* m33, void* euler);      // in a1=9 out a2=3
void fn_8020F814(F32* m44, F32* q);        // in a1=16 out a2=4
void fn_801E2870(void*, int);
char* fn_80250C08(void*);
float fn_8018CF54(float);          // sqrtf
float fn_8018C24C(float, float);   // atan2f
float fn_8018D424(float);          // sinf
float fn_8018D25C(float);          // cosf
}
struct Ob { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS3(g) virtual int Linked(); VS2(h) virtual int Frozen(); };
struct Drv { char pad[0xa0]; VS3(a) virtual void Step(float); };
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
struct M3 { F32 m[9]; };
// m = m * t (3x3)
static inline void MulTo(char* m, const M3& t)
{
    M3 p;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            p.m[i * 3 + j] = F(F32, m, (i * 3 + 1) * 4) * t.m[3 + j] + F(F32, m, (i * 3) * 4) * t.m[j] + F(F32, m, (i * 3 + 2) * 4) * t.m[6 + j];
    for (int k = 0; k < 9; k++)
        F(F32, m, k * 4) = p.m[k];
}
// Mover update: driven (path driver at +0x40c: position, Euler or quaternion orientation, angular velocity relative to the
// rest frame +0x314, linear velocity), timed move to a target (+0x4d8: linear or Hermite per axis), or free (velocity
// overrides +0x4e0.., integrate, follow the parent at +0x3a4).
struct TmpF4 { F32 f[4]; };   // named: an unnamed struct cannot be a PORT_TEMP0 type on the host
struct TmpF16 { F32 f[16]; };   // named: an unnamed struct cannot be a PORT_TEMP0 type on the host
extern "C" void fn_801E2C4C(char* o, float dt)
{
    int run = 0;
    if (((Ob*)o)->Frozen() == 0)
        run = F(S32, o, 0x3b8) == 0;
    if (!run)
        return;
    if (F(S32, o, 0x4b0) != 0) {
        F(F32, o, 0x450) = F(F32, o, 0x4c0);
        F(F32, o, 0x454) = F(F32, o, 0x4c4);
        F(F32, o, 0x458) = F(F32, o, 0x4c8);
        ((Drv*)(o + 0x40c))->Step(dt);
        F(F32, o, 0x34) = F(F32, o, 0x450);
        F(F32, o, 0x38) = F(F32, o, 0x454);
        F(F32, o, 0x3c) = F(F32, o, 0x458);
        if (((Ob*)o)->Linked() != 0) {
            char* M = o + 0x40;
            if (F(S32, o, 0x4a4) != 0) {
                F(F32, o, 0x2a4) = F(F32, o, 0x46c);
                float a = F(F32, o, 0x2a0);
                float s = fn_8018D424(a), c = fn_8018D25C(a);
                F(F32, M, 0x00) = 1.0f;
                F(F32, M, 0x1c) = -s;
                F(F32, M, 0x20) = c;
                F(F32, M, 0x10) = c;
                F(F32, M, 0x14) = s;
                F(F32, M, 0x04) = 0.0f;
                F(F32, M, 0x08) = 0.0f;
                F(F32, M, 0x0c) = 0.0f;
                F(F32, M, 0x18) = 0.0f;
                a = F(F32, o, 0x2a8);
                s = fn_8018D424(a);
                c = fn_8018D25C(a);
                M3 t;
                t.m[0] = c; t.m[1] = s; t.m[2] = 0.0f;
                t.m[3] = -s; t.m[4] = c; t.m[5] = 0.0f;
                t.m[6] = 0.0f; t.m[7] = 0.0f; t.m[8] = 1.0f;
                MulTo(M, t);
                a = F(F32, o, 0x2a4);
                s = fn_8018D424(a);
                c = fn_8018D25C(a);
                t.m[0] = c; t.m[1] = 0.0f; t.m[2] = -s;
                t.m[3] = 0.0f; t.m[4] = 1.0f; t.m[5] = 0.0f;
                t.m[6] = s; t.m[7] = 0.0f; t.m[8] = c;
                MulTo(M, t);
            } else {
                PORT_TEMP0(TmpF4, q);
                PORT_TEMP0(TmpF16, R);
                for (int i = 0; i < 4; i++)
                    q.f[i] = F(F32, o, 0x45c + i * 4);
                fn_8020FA64((F32*)q.f, (F32*)R.f);
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++)
                        F(F32, M, (i * 3 + j) * 4) = R.f[i * 4 + j];
                fn_8020D0D8(M, o + 0x2a0);
            }
            char* N = o + 0x314;
            PORT_TEMP0(TmpF16, m4);
            PORT_TEMP0(TmpF4, qr);
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++)
                    m4.f[i * 4 + j] = F(F32, M, (i * 3 + 1) * 4) * F(F32, N, (j * 3 + 1) * 4) + F(F32, M, (i * 3) * 4) * F(F32, N, (j * 3) * 4)
                                      + F(F32, M, (i * 3 + 2) * 4) * F(F32, N, (j * 3 + 2) * 4);
                m4.f[i * 4 + 3] = 0.0f;
            }
            m4.f[12] = 0.0f;
            m4.f[13] = 0.0f;
            m4.f[14] = 0.0f;
            m4.f[15] = 1.0f;
            fn_8020F814((F32*)m4.f, (F32*)qr.f);
            float x = qr.f[0], y = qr.f[1], z = qr.f[2];
            F(F32, o, 0x70) = x;
            F(F32, o, 0x74) = y;
            F(F32, o, 0x78) = z;
            float len = fn_8018CF54(x * x + y * y + z * z);
            if (Tiny(len, 1.0f)) {
                F(F32, o, 0x70) = 0.0f;
                F(F32, o, 0x74) = 1.0f;
                F(F32, o, 0x78) = 0.0f;
            } else {
                float inv = 1.0f / len;
                F(F32, o, 0x70) = x * inv;
                F(F32, o, 0x74) = y * inv;
                F(F32, o, 0x78) = z * inv;
            }
            float w = qr.f[3];
            float half;
            if (w == 0.0f) {
                if (len == 0.0f)
                    half = 0.0f;
                else if (OLe(len, 0.0f))
                    half = -lbl_80406F68 * 0.5f;
                else
                    half = lbl_80406F68 * 0.5f;
            } else
                half = fn_8018C24C(len, w);
            float ang = half + half;
            if (Tiny(dt, ang)) {
                F(F32, o, 0x70) = 0.0f;
                F(F32, o, 0x78) = 0.0f;
                F(F32, o, 0x74) = 0.0f;
            } else {
                float k = ang / dt;
                float ax = F(F32, o, 0x70) * k, ay = F(F32, o, 0x74) * k, az = F(F32, o, 0x78) * k;
                F(F32, o, 0x70) = ax;
                F(F32, o, 0x74) = ay;
                F(F32, o, 0x78) = az;
            }
        }
        float dx = F(F32, o, 0x34) - F(F32, o, 0x4c0), dy = F(F32, o, 0x38) - F(F32, o, 0x4c4), dz = F(F32, o, 0x3c) - F(F32, o, 0x4c8);
        F(F32, o, 0x64) = dx;
        F(F32, o, 0x68) = dy;
        F(F32, o, 0x6c) = dz;
        if (dt == 0.0f)
            return;
        float inv = 1.0f / dt;
        float vx = F(F32, o, 0x64) * inv, vy = F(F32, o, 0x68) * inv, vz = F(F32, o, 0x6c) * inv;
        F(F32, o, 0x64) = vx;
        F(F32, o, 0x68) = vy;
        F(F32, o, 0x6c) = vz;
        return;
    }
    if (F(S32, o, 0x4bc) != 0) {
        char* t = F(char*, o, 0x4d8);
        F(F32, t, 0x38) = F(F32, t, 0x3c) + dt;
        t = F(char*, o, 0x4d8);
        float r = F(F32, t, 0x38) / F(F32, t, 0x40);
        float u;
        if (!OGe(r, 0.0f))
            u = 0.0f;
        else {
            u = r;
            if (!OLe(r, 1.0f))
                u = 1.0f;
        }
        t = F(char*, o, 0x4d8);
        int mode = F(S32, t, 0x34);
        if (mode == 0) {
            for (int i = 0; i < 3; i++) {
                t = F(char*, o, 0x4d8);
                if (F(S32, t, 0x30) & (1 << i)) {
                    float p0 = F(F32, t, i * 4);
                    F(F32, o, 0x34 + i * 4) = (F(F32, t, 0xc + i * 4) - p0) * u + p0;
                }
            }
        } else if (mode == 1) {
            for (int i = 0; i < 3; i++) {
                t = F(char*, o, 0x4d8);
                if (F(S32, t, 0x30) & (1 << i)) {
                    float v0 = F(F32, t, 0x18 + i * 4), v1 = F(F32, t, 0x24 + i * 4), p0 = F(F32, t, i * 4);
                    float d = F(F32, t, 0xc + i * 4) - p0;
                    float c2 = d * 3.0f + (v0 * -2.0f - v1);
                    float c3 = d * -2.0f + (v0 + v1);
                    float p = ((c3 * u + c2) * u + v0) * u + p0;
                    F(F32, o, 0x34 + i * 4) = p;
                    float adt = dt;
                    if (adt < 0.0f)
                        adt = -adt;
                    if (!OLt(adt, 1e-7f))
                        F(F32, o, 0x64 + i * 4) = (p - F(F32, o, 0x4c0 + i * 4)) / dt;
                }
            }
        }
        float nx = F(F32, o, 0x4c0) + F(F32, o, 0x64) * dt;
        float ny = F(F32, o, 0x4c4) + F(F32, o, 0x68) * dt;
        float nz = F(F32, o, 0x4c8) + F(F32, o, 0x6c) * dt;
        if (!(F(S32, F(char*, o, 0x4d8), 0x30) & 1))
            F(F32, o, 0x34) = nx;
        if (!(F(S32, F(char*, o, 0x4d8), 0x30) & 2))
            F(F32, o, 0x38) = ny;
        if (!(F(S32, F(char*, o, 0x4d8), 0x30) & 4))
            F(F32, o, 0x3c) = nz;
        t = F(char*, o, 0x4d8);
        if (OLt(F(F32, t, 0x38), F(F32, t, 0x40)))
            return;
        fn_801E2870(o, 0);
        for (int i = 0; i < 3; i++) {
            t = F(char*, o, 0x4d8);
            if (F(S32, t, 0x30) & (1 << i)) {
                F(F32, o, 0x64 + i * 4) = F(F32, t, 0x24 + i * 4);
                t = F(char*, o, 0x4d8);
                F(F32, o, 0x34 + i * 4) = F(F32, t, 0xc + i * 4);
            }
        }
        return;
    }
    float big = lbl_8037CB28[0];
    for (int i = 0; i < 3; i++) {
        float ov = F(F32, o, 0x4e0 + i * 4);
        if (!(ov == big)) {
            F(F32, o, 0x64 + i * 4) = ov;
            F(F32, o, 0x4e0 + i * 4) = big;
        }
    }
    float sx = F(F32, o, 0x64) * dt, sy = F(F32, o, 0x68) * dt, sz = F(F32, o, 0x6c) * dt;
    float px = F(F32, o, 0x4c0) + sx, py = F(F32, o, 0x4c4) + sy, pz = F(F32, o, 0x4c8) + sz;
    F(F32, o, 0x34) = px;
    F(F32, o, 0x38) = py;
    F(F32, o, 0x3c) = pz;
    if (F(S32, o, 0x3a4) == 0)
        return;
    char* par = fn_80250C08(o);
    if (par != F(char*, o, 0x3a4))
        return;
    char* pm = par + 0x40;
    float lx = F(F32, o, 0x3a8), ly = F(F32, o, 0x3ac), lz = F(F32, o, 0x3b0);
    float wx = lx * F(F32, pm, 0x00) + ly * F(F32, pm, 0x0c) + lz * F(F32, pm, 0x18);
    float wy = lx * F(F32, pm, 0x04) + ly * F(F32, pm, 0x10) + lz * F(F32, pm, 0x1c);
    float wz = lx * F(F32, pm, 0x08) + ly * F(F32, pm, 0x14) + lz * F(F32, pm, 0x20);
    float ex = wx + F(F32, par, 0x34) - F(F32, o, 0x4c0);
    float ey = wy + F(F32, par, 0x38) - F(F32, o, 0x4c4);
    float ez = wz + F(F32, par, 0x3c) - F(F32, o, 0x4c8);
    float fx = F(F32, o, 0x34) + ex, fy = F(F32, o, 0x38) + ey, fz = F(F32, o, 0x3c) + ez;
    F(F32, o, 0x34) = fx;
    F(F32, o, 0x38) = fy;
    F(F32, o, 0x3c) = fz;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=1,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=1 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=1,a1+0x4a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=4
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=4
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=2
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=3
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=4
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=5
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=6
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=2,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7,0x9271003c=0x3f000000,0x92710040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=0,0x92710030=5,0x9271003c=0x3f000000,0x92710040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.016 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=1,a1+0x4d8=0x92710000,0x92710034=1,0x92710030=7,0x9271003c=0x40000000,0x92710040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0,a1+0x4e0=0x7f7f0906,a1+0x4e8=0x7f7f0906
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0,fn_80250C08=0x92720000 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0x92720000,a1+0x4e4=0x7f7f0906
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=V@00001111=0,V@00002222=0,fn_80250C08=0x92730000 PPC_POKE=a1+0x30=0x92700000,0x927001b8=0,0x927001bc=0x1111,0x927001a0=0,0x927001a4=0x2222,a1+0x3b8=0,a1+0x4b0=0,a1+0x4bc=0,a1+0x3a4=0x92720000
