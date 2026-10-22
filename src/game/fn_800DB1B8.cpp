// ppcdiff-plain: off random unaligned body/config pointers turn the 1-ulp differences of fused multiply-adds into whole-word differences; the steered runs pin aligned objects
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
extern "C" {
extern GP(char) lbl_8040572C;
extern GP(char) lbl_80404F64;
extern F32 lbl_80405FAC;
int fn_80066B3C(void*);
char* fn_800DC4AC(char*);
void fn_800DC3A8(char*, Vec3f*, Vec3f*);                 // in a2=3 a3=3
void fn_8020F374(Vec3f* axis, F32* q, float angle);    // in a1=3f out a2=4
void fn_8020FA64(F32* q, F32* m);                    // in a1=4 out a2=16
void fn_8000FBA0(F32* d, const F32* s);              // out a1=16 in a2=16f
float fn_8018CF54(float);                                // sqrtf
}
struct Mode0C { char pad[0xc]; VS4(a) virtual int Kind(); };
struct Body30 { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); };
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline Vec3f Ld(char* p) { return Vec3f(F(F32, p, 0), F(F32, p, 4), F(F32, p, 8)); }
static inline void St(char* p, const Vec3f& v)
{
    F(F32, p, 0) = v.x;
    F(F32, p, 4) = v.y;
    F(F32, p, 8) = v.z;
}
// point through the 4x4 at m (rows of 4, translation in row 3)
static inline Vec3f Xf(char* m, const Vec3f& v)
{
    return Vec3f(v.x * F(F32, m, 0x00) + v.y * F(F32, m, 0x10) + v.z * F(F32, m, 0x20) + F(F32, m, 0x30),
                 v.x * F(F32, m, 0x04) + v.y * F(F32, m, 0x14) + v.z * F(F32, m, 0x24) + F(F32, m, 0x34),
                 v.x * F(F32, m, 0x08) + v.y * F(F32, m, 0x18) + v.z * F(F32, m, 0x28) + F(F32, m, 0x38));
}
// world point into the frame of m (subtract the translation, multiply by the transposed rotation)
static inline Vec3f Inv(char* m, const Vec3f& p)
{
    float x = p.x - F(F32, m, 0x30), y = p.y - F(F32, m, 0x34), z = p.z - F(F32, m, 0x38);
    return Vec3f(x * F(F32, m, 0x00) + y * F(F32, m, 0x04) + z * F(F32, m, 0x08),
                 x * F(F32, m, 0x10) + y * F(F32, m, 0x14) + z * F(F32, m, 0x18),
                 x * F(F32, m, 0x20) + y * F(F32, m, 0x24) + z * F(F32, m, 0x28));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    return Vec3f(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
}
static inline void Norm(Vec3f& v)
{
    float len = fn_8018CF54(v.x * v.x + v.y * v.y + v.z * v.z);
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        v = Vec3f(v.x * inv, v.y * inv, v.z * inv);
    }
}
// Floating body step (raft/boat): probe the surface under the body (fn_800DC4AC), build the surface frame, integrate
// gravity + current + buoyancy offset into the body's velocity/position, righting torque into its angular velocity and
// orientation, then the submersion factor (+0xb8) from the height over the surface.
struct Q4 { F32 f[4]; };
struct Q16 { F32 f[16]; };   // a matrix passed by address (guest temp)   // four floats passed by address (guest temp)
extern "C" void fn_800DB1B8(char* s, float dt)
{
    Mode0C* md = F(Mode0C*, lbl_8040572C, 0x80);
    int kind = md ? md->Kind() : 0;
    if (kind == 0xb)
        return;
    char* G = lbl_80404F64;
    int lv = F(S32, F(char*, G, 0x3a0), 4);
    if (lv == 0x27 || lv == 0x26) {
        if (fn_80066B3C(G) == 0)
            return;
    }
    float adt = dt;
    if (adt < 0.0f)
        adt = -adt;
    if (OLt(adt, 1e-7f))
        return;
    char* H = fn_800DC4AC(s);
    Vec3f col, nrm, pos, W, D;
    float shade;
    char* M = s + 0xc4;
    if (F(U8, H, 0x22) != 0xff) {
        col = Ld(H + 0x38);
        nrm = Ld(H + 0x14);
        shade = F(F32, H, 0x34);
        pos = Ld(H + 0x8);
        float k0 = F(F32, H, 0x34) - 1.0f;
        Vec3f t(F(F32, H, 0x38) * k0 - F(F32, s, 0x68), F(F32, H, 0x3c) * k0 - F(F32, s, 0x6c), F(F32, H, 0x40) * k0 - F(F32, s, 0x70));
        float k = F(F32, s, 0x58) * F(F32, F(char*, s, 0), 0x10);
        W = Vec3f(t.x * k, t.y * k, t.z * k);
        D = col;
        Norm(D);
        fn_800DC3A8(s, &nrm, &D);
    } else {
        nrm = Vec3f(0.0f, 1.0f, 0.0f);
        shade = 0.0f;
        col = Vec3f(0.0f, 0.0f, 0.0f);
        if (F(S32, F(char*, s, 0), 4) != 0)
            pos = Vec3f(F(F32, s, 0x5c), F(F32, s, 0x60), F(F32, s, 0x64));
        else
            pos = Vec3f(F(F32, s, 0x5c), lbl_80405FAC, F(F32, s, 0x64));
        W = Vec3f(0.0f, 0.0f, 0.0f);
        D = Vec3f(0.0f, 0.0f, 0.0f);
        for (int i = 0; i < 16; i++)
            F(F32, M, i * 4) = (i % 5 == 0) ? 1.0f : 0.0f;
    }
    char* cfg = F(char*, s, 0);
    Vec3f g(0.0f, -F(F32, cfg, 0), 0.0f);
    if (F(S32, s, 0xbc) != 0 && F(S32, s, 0xc0) == 0 && F(U8, H, 0x22) != 0xff) {
        float ng = -F(F32, cfg, 0);
        g = Vec3f(nrm.x * ng, nrm.y * ng, nrm.z * ng);
    }
    float dry = 1.0f - F(F32, s, 0xb8);
    float kf = 1.0f;
    if (!OGe(dry, 1.0f))
        kf = dry;
    g = Vec3f(g.x * kf, g.y * kf, g.z * kf);
    float wgt = F(F32, s, 0xb4);
    g = Vec3f(g.x * wgt, g.y * wgt, g.z * wgt);
    Vec3f f0(g.x + W.x, g.y + W.y, g.z + W.z);
    Vec3f a1 = Xf(M, Ld(s + 0x110));
    Vec3f force(f0.x + a1.x, f0.y + a1.y, f0.z + a1.z);
    float im = F(F32, F(char*, s, 0), 0xc);
    Vec3f acc = force * im;
    Vec3f dv = acc * dt;
    char* b = F(char*, s, 0x11c);
    Vec3f v = Ld(b + 0x64) + dv;
    St(b + 0x64, v);
    b = F(char*, s, 0x11c);
    Vec3f step = Ld(b + 0x64) * dt;
    Vec3f p1 = Ld(b + 0x34) + step;
    St(b + 0x34, p1);
    Vec3f cs = col * shade;
    b = F(char*, s, 0x11c);
    Vec3f cd = cs * dt;
    Vec3f ck = cd * F(F32, s, 0x58);
    Vec3f p2 = Ld(b + 0x34) + ck;
    St(b + 0x34, p2);
    Vec3f n2(-col.x, 0.0f, -col.z);
    Norm(n2);
    char* B = s + 0x74;
    Vec3f fwd = Ld(B + 0x20);
    Vec3f up = Ld(B + 0x10);
    Vec3f c1 = Cross(up, nrm);
    cfg = F(char*, s, 0);
    float k1 = F(F32, cfg, 0x2c);
    Vec3f t1(c1.x * k1, c1.y * k1, c1.z * k1);
    Vec3f c2 = Cross(fwd, n2);
    float k2 = F(F32, cfg, 0x28);
    Vec3f t2(c2.x * k2, c2.y * k2, c2.z * k2);
    Vec3f a2 = Xf(M, Ld(s + 0x104));
    float tk = F(F32, s, 0x58);
    Vec3f tq((t1.x + t2.x + a2.x) * tk, (t1.y + t2.y + a2.y) * tk, (t1.z + t2.z + a2.z) * tk);
    b = F(char*, s, 0x11c);
    Vec3f wB = Xf(B, Ld(b + 0x70));
    float dmp = F(F32, cfg, 0x24);
    Vec3f wd(wB.x * dmp, wB.y * dmp, wB.z * dmp);
    float ii = 1.0f / F(F32, cfg, 0x20);
    Vec3f wn(tq.x * ii * dt + wd.x, tq.y * ii * dt + wd.y, tq.z * ii * dt + wd.z);
    Vec3f rot(wn.x * dt, wn.y * dt, wn.z * dt);
    float ang = fn_8018CF54(rot.x * rot.x + rot.y * rot.y + rot.z * rot.z);
    float aang = ang;
    if (aang < 0.0f)
        aang = -aang;
    if (!OLt(aang, 1e-7f)) {
        float inv = 1.0f / ang;
        PORT_TEMP0(Vec3f, axis);
        axis = Vec3f(rot.x * inv, rot.y * inv, rot.z * inv);
        PORT_TEMP0(Q4, q);
        PORT_TEMP0(Q16, R);
        PORT_TEMP0(Q16, P);
        PORT_TEMP0(Q16, O);
        fn_8020F374(&axis, (F32*)q.f, ang);
        fn_8020FA64((F32*)q.f, (F32*)R.f);
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 3; j++) {
                float acc2 = F(F32, B, i * 16 + 4) * R.f[4 + j] + F(F32, B, i * 16) * R.f[j] + F(F32, B, i * 16 + 8) * R.f[8 + j];
                if (i == 3)
                    acc2 = acc2 + R.f[12 + j];
                P.f[i * 4 + j] = acc2;
            }
            P.f[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
        }
        char* bm = F(char*, s, 0x11c) + 0x40;
        fn_8000FBA0((F32*)O.f, (const F32*)P.f);
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                F(F32, bm, (i * 3 + j) * 4) = O.f[i * 4 + j];
    }
    Vec3f wl = Inv(B, wn);
    b = F(char*, s, 0x11c);
    St(b + 0x70, wl);
    b = F(char*, s, 0x11c);
    Vec3f bl = Inv(M, Ld(b + 0x34));
    Vec3f hl = Inv(M, pos);
    float h = bl.y - hl.y;
    cfg = F(char*, s, 0);
    if (F(S32, cfg, 4) == 0) {
        float lo = F(F32, cfg, 0x18);
        float hi = F(F32, cfg, 0x14);
        float d = lo + (h - F(F32, cfg, 0x1c));
        float r;
        if (!OGe(d, -0.0f)) {
            float span = hi - lo;
            r = (span - (span + d)) / span + 1.0f;
        } else
            r = (lo - d) / lo;
        F(F32, s, 0xb8) = r;
        if (!OGe(F(F32, s, 0xb8), 0.0f))
            F(F32, s, 0xb8) = 0.0f;
    } else {
        float dy = F(F32, b, 0x38) - pos.y;
        float lim = F(F32, cfg, 0x18);
        if (!OLe(dy, lim) && !OLe(h, lim))
            F(F32, s, 0xb8) = 0.0f;
        else {
            F(F32, s, 0xb8) = 1.0f;
            F(F32, F(char*, s, 0x11c), 0x38) = pos.y;
        }
    }
    F(Body30*, s, 0x11c)->Moved();
}
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=1
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=39,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=0  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=38,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=0  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=39,0x92500024=0x900,0x92610004=0,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=11 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1  PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=1,0x925000bc=1,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000,a1=0x92500000,f1=0.0 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_FEWVALS=3 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0x900,0x92610004=0,0x925000bc=0,0x925000c0=0
// ppcdiff-run: PPC_VRET=3 PPC_ARGS=a1=0x92500000 PPC_RET=fn_800DC4AC=0x92500004,fn_80066B3C=1 PPC_FEWVALS=3 PPC_POKE=0x9250011c=0x92600000,0x92500000=0x92610000,0x8040572C=0x92620000,0x92620080=0x92650000,0x80404F64=0x92630000,0x926303a0=0x92640000,0x92640004=5,0x92500024=0xff00,0x92610004=1,0x925000bc=0,0x925000c0=0
