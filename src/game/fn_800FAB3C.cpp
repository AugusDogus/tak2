// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
struct M44 { F32 m[16]; };
// Controller manager (vptr at 0): slot 10 returns the pad record of a port.
struct PadMgr { VS8(a) VS2(b) virtual char* Get(int); };
// Body object at actor+0x408 (vptr at +4): slot 23 = "is airborne/held" test.
struct Body { char pad[4]; VS8(a) VS8(b) VS7(c) virtual int Test(); };
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern GP(char) lbl_80404F64;            // game globals (+0x3a0 level, +0x3dc players, +0x3e4 count)
extern GP(char) lbl_80404EDC;
extern F32 lbl_80406F88;                 // degrees -> radians
extern F32 lbl_80406F8C;                 // radians -> degrees
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
void fn_8000FBA0(M44*, M44*);            // out a1=16 in a2=16
void fn_800FC7D0(Vec3f*);                // in a1=3 out a1=3
void fn_800F63B0(char*, Vec3f*, float, float);
void fn_800F647C(Vec3f*, float*, float, float);   // in a1=3 out a2=1
void fn_800FED44(char*, float);
void fn_800FED5C(char*, int, Vec3f*, Vec3f*, float);
}

// Rotation matrix of the Euler angles e (radians): R = RotY(e.y) * (RotX(e.x) * RotZ(e.z)), affine 4x4.
static inline void Euler(M44* R, const Vec3f* e) {
    M44 A, B, C;
    PORT_TEMP0(M44, T);
    PORT_TEMP0(M44, D);
    float z = 0.0f, one = 1.0f;
    float ax = e->x;
    float sx = fn_8018D424(ax);
    float cx = fn_8018D25C(ax);
    A.m[0] = one; A.m[9] = -sx; A.m[10] = cx; A.m[5] = cx; A.m[6] = sx;
    A.m[1] = z; A.m[2] = z; A.m[3] = z; A.m[4] = z; A.m[7] = z; A.m[8] = z;
    A.m[11] = z; A.m[12] = z; A.m[13] = z; A.m[14] = z; A.m[15] = one;
    float ay = e->y;
    float sy = fn_8018D424(ay);
    float cy = fn_8018D25C(ay);
    float az = e->z;
    B.m[8] = sy; B.m[2] = -sy; B.m[10] = cy; B.m[0] = cy;
    B.m[1] = z; B.m[3] = z; B.m[4] = z; B.m[5] = one; B.m[6] = z; B.m[7] = z; B.m[9] = z;
    B.m[11] = z; B.m[12] = z; B.m[13] = z; B.m[14] = z; B.m[15] = one;
    float sz = fn_8018D424(az);
    float cz = fn_8018D25C(az);
    float nsz = -sz;
    C.m[1] = sz; C.m[0] = cz; C.m[4] = nsz; C.m[5] = cz;
    int i;
    for (i = 0; i < 4; i++) {
        T.m[i * 4 + 0] = A.m[i * 4 + 0] * cz + A.m[i * 4 + 1] * nsz;
        T.m[i * 4 + 1] = A.m[i * 4 + 0] * sz + A.m[i * 4 + 1] * cz;
        T.m[i * 4 + 2] = A.m[i * 4 + 2];
        T.m[i * 4 + 3] = z;
    }
    T.m[15] = one;
    fn_8000FBA0(&D, &T);
    for (i = 0; i < 3; i++) {
        T.m[i * 4 + 0] = B.m[i * 4 + 0] * D.m[0] + B.m[i * 4 + 1] * D.m[4] + B.m[i * 4 + 2] * D.m[8];
        T.m[i * 4 + 1] = B.m[i * 4 + 0] * D.m[1] + B.m[i * 4 + 1] * D.m[5] + B.m[i * 4 + 2] * D.m[9];
        T.m[i * 4 + 2] = B.m[i * 4 + 0] * D.m[2] + B.m[i * 4 + 1] * D.m[6] + B.m[i * 4 + 2] * D.m[10];
        T.m[i * 4 + 3] = z;
    }
    T.m[12] = B.m[12] * D.m[0] + B.m[13] * D.m[4] + B.m[14] * D.m[8] + D.m[12];
    T.m[13] = B.m[12] * D.m[1] + B.m[13] * D.m[5] + B.m[14] * D.m[9] + D.m[13];
    T.m[14] = B.m[12] * D.m[2] + B.m[13] * D.m[6] + B.m[14] * D.m[10] + D.m[14];
    T.m[15] = one;
    fn_8000FBA0(R, &T);
}
// Point v transformed by the affine matrix R (row vector convention).
static inline void Xform(Vec3f* v, const M44* R) {
    float x = v->x * R->m[0] + v->y * R->m[4] + v->z * R->m[8] + R->m[12];
    float y = v->x * R->m[1] + v->y * R->m[5] + v->z * R->m[9] + R->m[13];
    float w = v->x * R->m[2] + v->y * R->m[6] + v->z * R->m[10] + R->m[14];
    v->x = x; v->y = y; v->z = w;
}

// Stick steering of the glider/board camera rig `p`: reads the pad of the owning player (stick x/y at
// pad+0xa4/0xa8), applies the turn impulse (fn_800F63B0), quantises the stick into a bank step (p+0x194),
// eases the bank angle p+0xdc toward it (clamped to +-35 degrees, p+0xe4 = lift factor), then rotates the
// offset B - A by heading, bearing and bank and stores the resulting displacement in p+0x64. Flag word p+0x14:
// 0x200 banking, 0x01000000/0x04000000 boost latch, 0x40 enables the follow-up move (fn_800FED5C).
extern "C" void fn_800FAB3C(char* p, Vec3f* A, float dt, Vec3f* B) {
    F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x200;
    F(F32, p, 0x64) = 0.0f; F(F32, p, 0x6c) = 0.0f; F(F32, p, 0x68) = 0.0f;
    char* g = F(GP(char), p, 0x10);
    if (F(S32, g, 0x32c) == 6) return;
    char* pad = lbl_804055C4->Get(F(S32, g, 0x60fc));
    float sx = 0.0f, sy;
    if (F(S32, pad, 0xdc) != 0) sx = F(F32, pad, 0xa4);
    if (F(S32, pad, 0xdc) != 0) sy = F(F32, pad, 0xa8); else sy = 0.0f;
    char* G = lbl_80404F64;
    if (F(S32, F(GP(char), G, 0x3a0), 4) == 0x28) {
        char* pl = 0;
        if (F(U32, G, 0x3e4) != 0) pl = F(GP(char), G, 0x3dc);
        if (F(S32, pl, 0x5bdc) != 0) { sy = 0.0f; sx = 0.0f; }
    }
    char* c = F(GP(char), lbl_80404EDC, 0x54a0);
    if ((F(S32, c, 0x4c) & 0x800) || F(S32, c, 0x50) != 0) { sy = 0.0f; sx = 0.0f; }
    float gain;
    if (F(S32, p, 0xb4) & 4) gain = 90.0f; else gain = 100.0f;
    g = F(GP(char), p, 0x10);
    PORT_TEMP0(Vec3f, v);
    v.x = F(F32, g, 0x64); v.y = F(F32, g, 0x68); v.z = F(F32, g, 0x6c);
    int ok = 1;
    fn_800FC7D0(&v);
    if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) ok = 0;
    if (!OLe(F(F32, p, 0x104) - F(F32, p, 0x164), 1.0f)) ok = 0;
    if (((Body*)(char*)F(GP(char), F(GP(char), p, 0x10), 0x408))->Test()) ok = 1;
    if (!ok) sy = 0.0f;
    float cube = sx * sx * sx;
    *(unsigned*)&cube &= 0x7fffffff;
    float mag = cube;
    if (!OLe(mag, 1.0f)) mag = 1.0f;
    float turn = gain * mag;
    int fl = 0;
    int go;
    if (OLt(sx, -0.3f)) { turn = -turn; go = 1; }
    else {
        fl = F(S32, p, 0x14);
        if (fl & 0x2000) { turn = -turn; go = 1; }
        else if (OGt(sx, 0.3f)) go = 1;
        else if (fl & 0x4000) go = 1;
        else go = 0;
    }
    if (go) fn_800F63B0(p, A, turn, dt);
    else if (v.x != 0.0f || v.z != 0.0f || (fl & 0xc)) fn_800F63B0(p, A, 0.0f, dt);

    PORT_TEMP0(Vec3f, t);
    t.x = B->x - A->x; t.y = B->y - A->y; t.z = B->z - A->z;
    Vec3f e;
    e.y = F(F32, p, 0xe0) * lbl_80406F88; e.x = 0.0f; e.z = 0.0f;
    int step = 0;
    PORT_TEMP0(M44, R);
    float ang;
    Euler(&R, &e);
    Xform(&t, &R);
    fn_800F647C(&t, &ang, 0.0f, 0.0f);
    ang = ang * lbl_80406F88;
    e.x = 0.0f; e.y = -ang; e.z = 0.0f;
    Euler(&R, &e);
    Xform(&t, &R);

    float a = sy;
    *(unsigned*)&a &= 0x7fffffff;
    if (!OLt(a, 0.2f)) {
        for (;;) {
            step++;
            if (step > 0x14) break;
            if (!OGe(a, (float)step * 0.04f + 0.2f)) break;
        }
    }
    if (step > 0x12) step = 0x19;
    if (!OGe(sy, 0.0f)) step = -step;
    int cur = 0;
    float b0 = F(F32, p, 0xdc);
    *(unsigned*)&b0 &= 0x7fffffff;
    for (;; cur++) {
        if (cur > 0x14) break;
        if (!OGe(b0 * lbl_80406F8C, (float)cur * 1.75f)) break;
    }
    float bank = F(F32, p, 0xdc);
    if (!OGe(bank, 0.0f)) cur = -cur;
    int diff = step - cur;
    F(S32, p, 0x194) = step;
    int n = diff < 0 ? -diff : diff;
    if (n > 1) {
        if (!OLe(a, 0.2f)) {
            F(S32, p, 0x14) = F(S32, p, 0x14) | 0x200;
            float k = (float)diff * 0.07f;
            F(F32, p, 0xdc) = dt * k + bank;
        } else {
            float k = (float)n * 0.07f;
            float d = dt * k;
            float ab = bank;
            *(unsigned*)&ab &= 0x7fffffff;
            if (!OGe(ab, d)) F(F32, p, 0xdc) = 0.0f;
            else if (!OLe(bank, 0.0f)) F(F32, p, 0xdc) = bank - d;
            else if (!OGe(bank, 0.0f)) F(F32, p, 0xdc) = bank + d;
        }
    }
    float lim = lbl_80406F88 * 35.0f;
    if (!OLe(F(F32, p, 0xdc), lim)) F(F32, p, 0xdc) = lim;
    float bk = F(F32, p, 0xdc);
    if (!OGe(bk, 0.0f)) {
        float lo = lbl_80406F88 * -35.0f;
        if (!OGe(bk, lo)) F(F32, p, 0xdc) = lo;
        float q = F(F32, p, 0xdc) / (lbl_80406F88 * -60.0f);
        F(F32, p, 0xe4) = q * 1.5f;
    }
    e.x = F(F32, p, 0xdc); e.y = 0.0f; e.z = 0.0f;
    Euler(&R, &e);
    Xform(&t, &R);
    e.x = 0.0f; e.y = ang; e.z = 0.0f;
    Euler(&R, &e);
    Xform(&t, &R);
    t.x = t.x + A->x; t.y = t.y + A->y; t.z = t.z + A->z;
    F(F32, p, 0x64) = t.x - B->x;
    F(F32, p, 0x68) = t.y - B->y;
    F(F32, p, 0x6c) = t.z - B->z;

    int w = F(S32, p, 0x14);
    if (!(w & 0x4000000)) F(S32, p, 0x14) = w & ~0x1000000;
    if ((F(S32, p, 0xb4) & 8) && F(S32, F(GP(char), p, 0x10), 0x32c) != 4)
        F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x4000000;
    w = F(S32, p, 0x14);
    if (!(w & 0x200)) {
        if (F(S32, pad, 0x84) != 0 || (w & 0x4000000)) {
            w = w | 0x5000000;
            F(S32, p, 0x14) = w;
            if (!(w & 1)) fn_800FED44(p, 20.0f);
        }
    } else {
        if (!(w & 1)) fn_800FED44(p, 20.0f);
    }
    w = F(S32, p, 0x14);
    int as = step < 0 ? -step : step;
    if ((w & 0x40) && as <= 0x18) {
        if ((w & 0x1000200) || F(S32, p, 0x258) != 0) { fn_800FED5C(p, 1, B, A, dt); return; }
        if (!OLe(F(F32, p, 0xcc), F(F32, p, 0x144))) fn_800FED5C(p, 0, B, A, dt);
        return;
    }
    if (!OLe(F(F32, p, 0xcc), F(F32, p, 0x144))) fn_800FED5C(p, 0, B, A, dt);
}
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3f800000,0x913000a4=0x40000000
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0xbf000000,0x913000a4=0xbf000000,a1+0xdc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0x3f000000,a1+0x14=0x40,a1+0x258=0 PPC_ARGS=f1=0.01
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0xbf000000,a1+0x14=0x40,a1+0x258=1 PPC_ARGS=f1=0.01
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0x3f000000,a1+0x14=0x1000240 PPC_ARGS=f1=10.0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0x3f800000,a1+0x14=0x200
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000a8=0x3dcccccd,a1+0xdc=0xbf800000,a1+0x14=0x201
// ppcdiff-run: PPC_VRET=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0 PPC_POKE=a1+0x14=0
// ppcdiff-run: PPC_VRET=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0 PPC_POKE=a1+0x14=4
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x80404F64=0x91400000,0x914003a0=0x91400800,0x91400804=0x28,0x914003e4=1,0x914003dc=0x91410000,0x91415bdc=1,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x80404F64=0x91400000,0x914003a0=0x91400800,0x91400804=0x28,0x914003e4=0,0x00005bdc=0,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x3f800000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x3f800000,0x9231004c=4 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x3f800000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0x3f800000;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0x40000000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=0x913000dc=1,0x913000e0=0,0x913000a4=0x40000000,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x92310050=0,0x913000a8=0xc0000000,0x9231004c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+4=0;fn_800FC7D0:a1+8=0
