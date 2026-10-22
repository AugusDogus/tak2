#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
struct M44 { F32 m[16]; };
struct M33 { F32 m[9]; };
// Collision shape set of an attached object (vptr at 0): slot 3 refreshes it.
struct Shape { VS3(a) virtual void Refresh(char*); };
// Attached scene object (vptr at +0x30): slots 17 and 20 are called after its transform changed.
struct Ob { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); VS2(d) virtual void Changed(); };
extern "C" {
extern GP(char) lbl_803D61F4[];          // list of attachments
extern F32 lbl_803D5278[];               // frame time
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 * pi
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
void fn_8000FBA0(M44*, M44*);            // matrix copy  in a2=16 out a1=16
void fn_8028734C(char*);                 // remove an expired attachment
void fn_8020D0D8(M33*, Vec3f*);          // matrix -> Euler angles  in a1=9 out a2=3
Vec3f fn_8023BF5C(char*, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)    // node world position  out a1=3
}
// Affine 4x4 product T = A * B.
static inline void Mul(M44* T, const M44* A, const M44* B) {
    int i;
    for (i = 0; i < 3; i++) {
        T->m[i * 4 + 0] = A->m[i * 4 + 0] * B->m[0] + A->m[i * 4 + 1] * B->m[4] + A->m[i * 4 + 2] * B->m[8];
        T->m[i * 4 + 1] = A->m[i * 4 + 0] * B->m[1] + A->m[i * 4 + 1] * B->m[5] + A->m[i * 4 + 2] * B->m[9];
        T->m[i * 4 + 2] = A->m[i * 4 + 0] * B->m[2] + A->m[i * 4 + 1] * B->m[6] + A->m[i * 4 + 2] * B->m[10];
        T->m[i * 4 + 3] = 0.0f;
    }
    T->m[12] = A->m[12] * B->m[0] + A->m[13] * B->m[4] + A->m[14] * B->m[8] + B->m[12];
    T->m[13] = A->m[12] * B->m[1] + A->m[13] * B->m[5] + A->m[14] * B->m[9] + B->m[13];
    T->m[14] = A->m[12] * B->m[2] + A->m[13] * B->m[6] + A->m[14] * B->m[10] + B->m[14];
    T->m[15] = 1.0f;
}
static inline void Mul3(M33* T, const M33* A, const M33* B) {
    int i;
    for (i = 0; i < 3; i++) {
        T->m[i * 3 + 0] = A->m[i * 3 + 0] * B->m[0] + A->m[i * 3 + 1] * B->m[3] + A->m[i * 3 + 2] * B->m[6];
        T->m[i * 3 + 1] = A->m[i * 3 + 0] * B->m[1] + A->m[i * 3 + 1] * B->m[4] + A->m[i * 3 + 2] * B->m[7];
        T->m[i * 3 + 2] = A->m[i * 3 + 0] * B->m[2] + A->m[i * 3 + 1] * B->m[5] + A->m[i * 3 + 2] * B->m[8];
    }
}
static inline void Ident(M44* m) {
    int i;
    for (i = 0; i < 16; i++) m->m[i] = 0.0f;
    m->m[0] = 1.0f; m->m[5] = 1.0f; m->m[10] = 1.0f; m->m[15] = 1.0f;
}
static inline Vec3f Xf(const Vec3f& v, const M44* m) {
    return Vec3f(v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8] + m->m[12],
                 v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9] + m->m[13],
                 v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10] + m->m[14]);
}
// Angle made safe (out of +-1000 -> 0) and wrapped into [-pi, pi].
static inline float Norm(float a) {
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    float pi = lbl_80406F68;
    float npi = -pi;
    if (!OGe(a, npi)) { do { a = a + lbl_80406F6C; } while (OLt(a, npi)); }
    if (!OLe(a, pi)) { do { a = a - lbl_80406F6C; } while (OGt(a, pi)); }
    return a;
}

// One attachment `a`: +0xc lifetime, +0x8 owner actor, +0x34 bone matrix, +0x38 flags (low nibble = kind),
// +0x1c local offset, +0x28 local Euler angles, +0x10 world position, +0x3c/+0x48 direction and length,
// +0x4c the attached object.
static inline void Update(char* a, float dt) {
    float life = F(F32, a, 0xc);
    if (life != 0.0f) {
        life = life - dt;
        F(F32, a, 0xc) = life;
        if (!OGt(life, 0.0f)) { fn_8028734C(a); return; }
    }
    if (F(U16, a, 0x38) & 0x10) return;
    PORT_TEMP0(M44, Pc);
    PORT_TEMP0(M44, P2);
    Mul(&P2, (M44*)(char*)F(GP(char), a, 0x34), (M44*)((char*)F(GP(char), F(GP(char), a, 8), 0x80) + 0x10));
    fn_8000FBA0(&Pc, &P2);
    F(Vec3f, a, 0x10) = Xf(F(Vec3f, a, 0x1c), &Pc);
    if (F(U16, a, 0x38) & 0x20) {
        F(Vec3f, a, 0x3c) = Vec3f(Pc.m[8], Pc.m[9], Pc.m[10]);
        F(Vec3f, a, 0x3c).Normalize();
        F(Vec3f, a, 0x3c) = F(Vec3f, a, 0x3c) * F(F32, a, 0x48);
    }
    int kind = F(U16, a, 0x38) & 0xf;
    if (kind == 1) {
        M44 Ax;
        M44 By;
        M44 Cz;
        PORT_TEMP0(M44, T);
        PORT_TEMP0(M44, D);
        PORT_TEMP0(M44, R);
        PORT_TEMP0(M44, U);
        float ex = F(F32, a, 0x28);
        float sx = fn_8018D424(ex), cx = fn_8018D25C(ex);
        Ident(&Ax);
        Ax.m[9] = -sx; Ax.m[10] = cx; Ax.m[5] = cx; Ax.m[6] = sx;
        float ey = F(F32, a, 0x2c);
        float sy = fn_8018D424(ey), cy = fn_8018D25C(ey);
        Ident(&By);
        By.m[8] = sy; By.m[10] = cy; By.m[2] = -sy; By.m[0] = cy;
        float ez = F(F32, a, 0x30);
        float sz = fn_8018D424(ez), cz = fn_8018D25C(ez);
        Ident(&Cz);
        Cz.m[1] = sz; Cz.m[5] = cz; Cz.m[4] = -sz; Cz.m[0] = cz;
        Mul(&T, &Ax, &By);
        fn_8000FBA0(&D, &T);
        Mul(&T, &Cz, &D);
        fn_8000FBA0(&R, &T);
        M44 Tm;
        Ident(&Tm);
        Tm.m[12] = F(F32, a, 0x1c); Tm.m[14] = F(F32, a, 0x24); Tm.m[13] = F(F32, a, 0x20);
        PORT_TEMP0(M44, T3);
        Mul(&T3, &R, &Tm);
        fn_8000FBA0(&R, &T3);
        PORT_TEMP0(M44, T4);
        Mul(&T4, &R, &Pc);
        fn_8000FBA0(&U, &T4);
        Tm = U;
        char* obj = F(GP(char), a, 0x4c);
        int i;
        for (i = 0; i < 16; i++) F(F32, obj, 0x18 + i * 4) = Tm.m[i];
        char* q = (char*)F(GP(char), a, 0x4c) + 8;
        if (F(U8, q, 1) & 0x20) {
            ((Shape*)(char*)F(GP(char), q, 0x78))->Refresh(q);
            return;
        }
        char* s;
        if (!(F(U16, q, 2) & 4)) s = F(GP(char), q, 0x78);
        else {
            char* t = F(GP(char), q, 0x78);
            if (!OGe(0.0f, F(F32, t, 8))) s = F(GP(char), t, 0);
            else if (!OGe(0.0f, F(F32, t, 0xc))) s = F(GP(char), t, 4);
            else s = F(GP(char), t, 8);
        }
        if (s == 0) return;
        F(Vec3f, q, 0x50) = Xf(F(Vec3f, s, 4), (M44*)(q + 0x10));
        float r = F(F32, q, 0x5c);
        F(Vec3f, q, 0x60) = F(Vec3f, q, 0x50) - Vec3f(r, r, r);
        r = F(F32, q, 0x5c);
        F(Vec3f, q, 0x6c) = F(Vec3f, q, 0x50) + Vec3f(r, r, r);
        return;
    }
    if (kind != 8) return;
    PORT_TEMP0(M33, N);
    N.m[0] = Pc.m[0]; N.m[1] = Pc.m[1]; N.m[2] = Pc.m[2];
    N.m[3] = Pc.m[4]; N.m[4] = Pc.m[5]; N.m[5] = Pc.m[6];
    N.m[6] = Pc.m[8]; N.m[7] = Pc.m[9]; N.m[8] = Pc.m[10];
    if (F(U16, a, 0x38) & 0x80) {
        PORT_TEMP0(Vec3f, ang);
        fn_8020D0D8(&N, &ang);
        float ax = Norm(ang.x);
        float ay = Norm(ang.y);
        float az = Norm(ang.z);
        ang.y = ay; ang.z = az; ang.x = ax;
        M33* m = (M33*)((char*)F(GP(char), a, 0x4c) + 0x40);
        float s = fn_8018D424(ax), c = fn_8018D25C(ax);
        m->m[0] = 1.0f; m->m[7] = -s; m->m[8] = c; m->m[4] = c;
        m->m[1] = 0.0f; m->m[2] = 0.0f; m->m[3] = 0.0f; m->m[5] = s; m->m[6] = 0.0f;
        M33 Y;
        PORT_TEMP0(M33, T);   // goes to fn_8000FBA0 inside the inline Update: guest memory on the host
        m = (M33*)((char*)F(GP(char), a, 0x4c) + 0x40);
        s = fn_8018D424(ang.y); c = fn_8018D25C(ang.y);
        Y.m[0] = c; Y.m[8] = c; Y.m[2] = -s; Y.m[1] = 0.0f; Y.m[4] = 1.0f; Y.m[7] = 0.0f; Y.m[6] = s;
        Y.m[3] = 0.0f; Y.m[5] = 0.0f;
        Mul3(&T, m, &Y);
        *m = T;
        m = (M33*)((char*)F(GP(char), a, 0x4c) + 0x40);
        s = fn_8018D424(ang.z); c = fn_8018D25C(ang.z);
        Y.m[0] = c; Y.m[4] = c; Y.m[1] = s; Y.m[7] = 0.0f; Y.m[2] = 0.0f; Y.m[3] = -s; Y.m[5] = 0.0f;
        Y.m[6] = 0.0f; Y.m[8] = 1.0f;
        Mul3(&T, m, &Y);
        *m = T;
    } else {
        M33* m = (M33*)((char*)F(GP(char), a, 0x4c) + 0x40);
        *m = N;
    }
    PORT_TEMP0(Vec3f, wp);
    char* obj = F(GP(char), a, 0x4c);
    wp = fn_8023BF5C(F(GP(char), a, 8), F(U8, F(GP(char), a, 0x34), 0xde));
    F(Vec3f, obj, 0x34) = wp;
    if (F(U16, a, 0x38) & 0x40) {
        ((Ob*)(char*)F(GP(char), a, 0x4c))->Changed();
        ((Ob*)(char*)F(GP(char), a, 0x4c))->Moved();
    }
}

// Per-frame update of every attachment (objects parented to a bone of an actor): expires timed ones, computes
// the bone's world matrix and the attachment position; kind 1 composes local Euler rotation and offset into the
// object's matrix and refreshes its bounds, kind 8 copies (or re-normalises through Euler angles) the bone
// rotation into the object and repositions it.
extern "C" void fn_80284508(void) {
    char* n = lbl_803D61F4[0];
    if (n == 0) return;
    float dt = lbl_803D5278[0];
    do {
        char* a = n;
        n = F(GP(char), a, 4);
        Update(a, dt);
    } while (n != 0);
}
// ppcdiff-run: PPC_POKE=0x803D61F4=0
// ppcdiff-plain: off random list links never terminate; the steered runs use a two-node list
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=2162688,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=524288,0x91100138=8912896,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=13107200,0x91100138=4718592,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=1048576,0x91100138=131072,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=11010048,0x91100138=8454144,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=524288,0x9110000c=0x3f800000,0x9110010c=0x3c23d70a,0x803D5278=0x3ca3d70a
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=524288,0x9110000c=0x3c23d70a,0x9110010c=0x3f800000,0x803D5278=0x3ca3d70a
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=0x00200000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=0,0x91200080=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=0,0x91200080=0x91300000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0x3f800000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0xbf800000,0x9130000c=0x3f800000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0xbf800000,0x9130000c=0xbf800000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0xbf800000,0x9130000c=0xbf800000,0x91300008=0
