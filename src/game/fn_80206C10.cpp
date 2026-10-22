#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { char pad[0x30]; VS8(a) VS3(b) virtual void S11(); VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual int S52(); };
extern "C" {
extern const F32 lbl_8037DC38[];
extern const F32 lbl_8037DC3C[];
extern const F32 lbl_8037DC40[];
extern const F32 lbl_8037DC44[];
extern F32 lbl_80406F68, lbl_80406F6C;
extern S32 lbl_803C5D1C[];
int fn_8020C650(void* o, float a, float b, float c);
int fn_80208334(void* o, float a, float b, float c);
char* fn_80250C08(void* o);
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
}
static inline float Wrap(float a)
{
    float pi = lbl_80406F68;
    while (a < -pi)
        a += lbl_80406F6C;
    while (a > pi)
        a -= lbl_80406F6C;
    return a;
}
static inline float Ang(float a)
{
    if (a > lbl_8037DC40[0] || !(a >= lbl_8037DC44[0]))
        a = lbl_8037DC38[0];
    return Wrap(a);
}
// Counts a timer down by dt (clamped at 0).
static inline void Decay(F32* p, float dt)
{
    float zero = lbl_8037DC38[0];
    if (!(*p <= zero)) {
        float v = *p - dt;
        *p = v;
        if (!(v >= zero))
            *p = zero;
    }
}
extern "C" void fn_80206C10(char* o, float dt)
{
    if (F(int, o, 0x250) == 0)
        return;
    F(Vec3f, o, 0x2c4) = F(Vec3f, o, 0x350);
    F32* acc = (F32*)(o + 0x2c4);
    if (F(int, o, 0x224) != 0) {
        F(Vec3f, o, 0x2f4) = F(Vec3f, o, 0x35c);
        F32* tm = (F32*)(o + 0x2f4);
        if (F(int, o, 0x228) != 0) {
            Decay(&tm[0], dt);
            Decay(&tm[1], dt);
            Decay(&tm[2], dt);
        }
        float zero = lbl_8037DC38[0];
        F32* rate = (F32*)(o + 0x2e8);
        if (rate[0] != zero && tm[0] == zero) {
            float t = rate[0] * dt + acc[0];
            acc[0] = t;
            if (fn_8020C650(o, F(float, o, 0x2dc), F(float, o, 0x350), t))
                acc[0] = F(float, o, 0x2dc);
        }
        if (rate[1] != zero && tm[1] == zero) {
            float t = rate[1] * dt + acc[1];
            acc[1] = t;
            if (fn_8020C650(o, F(float, o, 0x2e0), F(float, o, 0x354), t))
                acc[1] = F(float, o, 0x2e0);
        }
        if (rate[2] != zero && tm[2] == zero) {
            float t = rate[2] * dt + acc[2];
            acc[2] = t;
            if (fn_8020C650(o, F(float, o, 0x2e4), F(float, o, 0x358), t))
                acc[2] = F(float, o, 0x2e4);
        }
        float one = lbl_8037DC3C[0];
        int f1 = 0;
        if (acc[0] != one || acc[1] != one || acc[2] != one)
            f1 = 1;
        F(int, o, 0x21c) = f1;
        int f2 = 0;
        if (acc[0] == zero || acc[1] == zero || acc[2] == zero)
            f2 = 1;
        F(int, o, 0x220) = f2;
        ((Ent*)o)->S11();
    }
    {
        char* body = F(char*, o, 0x80);
        F(float, body, 0x8c) = F(float, o, 0x368);
        float rate = F(float, o, 0x304);
        if (rate != lbl_8037DC38[0]) {
            char* b2 = F(char*, o, 0x80);
            F(float, b2, 0x8c) = rate * dt + F(float, b2, 0x8c);
            float lim = F(float, o, 0x300);
            float base = F(float, o, 0x368);
            if (lim > base) {
                if (!(lim > F(float, F(char*, o, 0x80), 0x8c)))
                    F(float, F(char*, o, 0x80), 0x8c) = F(float, o, 0x300);
            } else if (lim > F(float, F(char*, o, 0x80), 0x8c) || lim == F(float, F(char*, o, 0x80), 0x8c))
                F(float, F(char*, o, 0x80), 0x8c) = F(float, o, 0x300);
            else if (!(lim < base)) {
                if (!(lim > F(float, F(char*, o, 0x80), 0x8c)))
                    F(float, F(char*, o, 0x80), 0x8c) = F(float, o, 0x300);
            }
        }
    }
    int active = 0;
    if (((Ent*)o)->S52() == 0)
        active = (F(int, o, 0x3b8) == 0);
    if (active) {
        float zero = lbl_8037DC38[0];
        F32* in = (F32*)(o + 0x70);
        int mov = 0;
        if (in[0] != zero || in[1] != zero || in[2] != zero)
            mov = 1;
        Vec3f tmp = F(Vec3f, o, 0x70);
        F32* cnt = (F32*)(o + 0x2b8);
        F(Vec3f, o, 0x2b8) = F(Vec3f, o, 0x344);
        F32* ang = (F32*)(o + 0x2a0);
        if (mov) {
            if (F(int, o, 0x218) != 0) {
                if (!(cnt[0] <= zero)) {
                    float v = cnt[0] - dt;
                    cnt[0] = v;
                    if (v >= zero) tmp.x = zero; else cnt[0] = zero;
                }
                if (!(cnt[1] <= zero)) {
                    float v = cnt[1] - dt;
                    cnt[1] = v;
                    if (v >= zero) tmp.y = zero; else cnt[1] = zero;
                }
                if (!(cnt[2] <= zero)) {
                    float v = cnt[2] - dt;
                    cnt[2] = v;
                    if (v >= zero) tmp.z = zero; else cnt[2] = zero;
                }
                mov = 0;
                if (tmp.x != zero || tmp.y != zero || tmp.z != zero)
                    mov = 1;
            }
        }
        if (mov) {
            Vec3f s(tmp.x * dt, tmp.y * dt, tmp.z * dt);
            F32* base = (F32*)(o + 0x338);
            Vec3f g(base[0] + s.x, base[1] + s.y, base[2] + s.z);
            F(Vec3f, o, 0x2a0) = g;
            F(int, o, 0x208) = 1;
            float a0 = Ang(ang[0]);
            float a1 = Ang(ang[1]);
            float a2 = Ang(ang[2]);
            ang[0] = a0;
            ang[1] = a1;
            ang[2] = a2;
            if (F(int, o, 0x20c) != 0) {
                if (fn_80208334(o, F(float, o, 0x2ac), F(float, o, 0x338), ang[0]))
                    ang[0] = F(float, o, 0x2ac);
            }
            if (F(int, o, 0x210) != 0) {
                if (fn_80208334(o, F(float, o, 0x2b0), base[1], ang[1]))
                    ang[1] = F(float, o, 0x2b0);
            }
            if (F(int, o, 0x214) != 0) {
                if (fn_80208334(o, F(float, o, 0x2b4), base[2], ang[2]))
                    ang[2] = F(float, o, 0x2b4);
            }
        } else
            F(Vec3f, o, 0x2a0) = F(Vec3f, o, 0x338);
        if (F(int, o, 0x210) == 0 && F(int, o, 0x3a4) != 0) {
            char* x = fn_80250C08(o);
            if ((int)x == F(int, o, 0x3a4)) {
                float f;
                if ((F(int, x, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0])
                    f = F(float, x, 0x2a4) - F(float, o, 0x3b4);
                else
                    f = F(float, o, 0x3b4) * dt;
                if (f != zero) {
                    float v = Ang(ang[1] + f);
                    ang[1] = v;
                    F(int, o, 0x208) = 1;
                }
            }
        }
        F32* M = (F32*)(o + 0x40);
        if (F(int, o, 0x208) != 0) {
            float zero2 = lbl_8037DC38[0], one = lbl_8037DC3C[0];
            float s0 = fn_8018D424(ang[0]);
            float c0 = fn_8018D25C(ang[0]);
            M[0] = one; M[1] = zero2; M[2] = zero2; M[3] = zero2;
            M[4] = c0; M[5] = s0; M[6] = zero2; M[7] = -s0; M[8] = c0;
            float s2 = fn_8018D424(ang[2]);
            float c2 = fn_8018D25C(ang[2]);
            float B[9];
            B[0] = c2; B[1] = s2; B[2] = zero2; B[3] = -s2; B[4] = c2; B[5] = zero2; B[6] = zero2; B[7] = zero2; B[8] = one;
            float A0 = M[0], A1 = M[1], A2 = M[2], A3 = M[3], A4 = M[4], A5 = M[5], A6 = M[6], A7 = M[7], A8 = M[8];
            float P[9];
            volatile float m;
            float t;
            m = A1 * B[3]; t = m; P[0] = A0 * B[0] + t;
            m = A1 * B[4]; t = m; t = A0 * B[1] + t; P[1] = A2 * B[7] + t;
            m = A1 * B[5]; t = m; t = A0 * B[2] + t; P[2] = A2 * B[8] + t;
            m = A4 * B[3]; t = m; t = A3 * B[0] + t; P[3] = A5 * B[6] + t;
            m = A4 * B[4]; t = m; t = A3 * B[1] + t; P[4] = A5 * B[7] + t;
            m = A4 * B[5]; t = m; t = A3 * B[2] + t; P[5] = A5 * B[8] + t;
            m = A7 * B[3]; t = m; t = A6 * B[0] + t; P[6] = A8 * B[6] + t;
            m = A7 * B[4]; t = m; t = A6 * B[1] + t; P[7] = A8 * B[7] + t;
            m = A7 * B[5]; t = m; t = A6 * B[2] + t; P[8] = A8 * B[8] + t;
            for (int i = 0; i < 9; i++)
                M[i] = P[i];
            float s1 = fn_8018D424(ang[1]);
            float c1 = fn_8018D25C(ang[1]);
            float C[9];
            C[0] = c1; C[1] = zero2; C[2] = -s1; C[3] = zero2; C[4] = one; C[5] = zero2; C[6] = s1; C[7] = zero2; C[8] = c1;
            float Q[9];
            m = P[1] * C[3]; t = m; Q[0] = P[0] * C[0] + t;
            m = P[1] * C[4]; t = m; t = P[0] * C[1] + t; Q[1] = P[2] * C[7] + t;
            m = P[1] * C[5]; t = m; t = P[0] * C[2] + t; Q[2] = P[2] * C[8] + t;
            m = P[4] * C[3]; t = m; t = P[3] * C[0] + t; Q[3] = P[5] * C[6] + t;
            m = P[4] * C[4]; t = m; t = P[3] * C[1] + t; Q[4] = P[5] * C[7] + t;
            m = P[4] * C[5]; t = m; t = P[3] * C[2] + t; Q[5] = P[5] * C[8] + t;
            m = P[7] * C[3]; t = m; t = P[6] * C[0] + t; Q[6] = P[8] * C[6] + t;
            m = P[7] * C[4]; t = m; t = P[6] * C[1] + t; Q[7] = P[8] * C[7] + t;
            m = P[7] * C[5]; t = m; t = P[6] * C[2] + t; Q[8] = P[8] * C[8] + t;
            for (int i = 0; i < 9; i++)
                M[i] = Q[i];
        } else {
            const F32* S = (const F32*)(o + 0x314);
            for (int i = 0; i < 9; i++)
                M[i] = S[i];
        }
    }
    if (F(int, o, 0x3b8) != 0) {
        float t = F(float, o, 0x3d4);
        float zero = lbl_8037DC38[0];
        if (t != zero) {
            float k = lbl_8037DC3C[0] - dt / t;
            float f = zero;
            if (!(k <= zero))
                f = k;
            F(float, o, 0x3d0) = F(float, o, 0x3d0) * f;
            float a = t - dt;
            F(float, o, 0x3d4) = a;
            float n = zero;
            if (!(a <= zero))
                n = a;
            F(float, o, 0x3d4) = n;
        }
    }
}
