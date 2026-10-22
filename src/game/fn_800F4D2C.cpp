// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
struct M44 { F32 m[16]; };
// Controller manager (vptr at 0): slot 6 = port connected, slot 10 = pad record of a port.
struct PadMgr { VS6(a) virtual int Connected(int); VS3(b) virtual char* Get(int); };
// Object at actor+0x3bc (vptr at +4): slot 1 reports the "attached" state.
struct Rider { char pad[4]; VS1(a) virtual void Query(S32*); };
extern "C" {
extern GP(PadMgr) lbl_804055C4;
extern GP(char) lbl_8040572C;            // active camera
extern F32 lbl_803D5278[];               // frame time
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 * pi
extern F32 lbl_80406F88;                 // degrees -> radians
extern F32 lbl_80406F8C;                 // radians -> degrees
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
void fn_8000FBA0(M44*, M44*);            // matrix copy  in a2=16 out a1=16
void fn_800FA600(char*, Vec3f*, int, float);            // out a2=3
void fn_800F6634(char*, Vec3f*, F32*, float, float);    // in a2=3 out a3=1
void fn_800F6C7C(char*, Vec3f*, Vec3f*, int, float, float, float, float);   // in a2=3 out a3=3
void fn_800FC83C(char*, Vec3f*, Vec3f*, float, float);  // in a2=3 a3=3 out a2=3
void fn_800FF4B0(char*, Vec3f*, float);                 // in a2=3 out a2=3
void fn_800FC7D0(Vec3f*);                               // in a1=3 out a1=3
void fn_800F7288(char*, Vec3f*);                        // in a2=3 out a2=3
void fn_800FCD7C(char*, Vec3f*, Vec3f*, int, float);    // in a2=3 a3=3 out a3=3
int fn_800F74F0(char*, Vec3f*, Vec3f*, Vec3f*, S32*);   // in a2=3 a3=3 out a4=3 a5=1
void fn_800F647C(Vec3f*, F32*, float, float);           // in a1=3 out a2=1
void fn_800FED0C(char*, int);
void fn_800FED44(char*, float);
void fn_800FC294(char*, Vec3f*, Vec3f*, float);         // in a2=3 a3=3 out a3=3
void fn_800FF068(char*, Vec3f*, Vec3f*);                // in a2=3 out a3=3
int fn_800F905C(char*, Vec3f*, Vec3f*, float, float);   // in a2=3 out a3=3
void fn_800FED5C(char*, int, Vec3f*, Vec3f*, float);    // in a3=3 a4=3
void fn_80215160(Vec3f*, char*, Vec3f*);                // in a3=3 out a1=3
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);        // in a1=3 a2=3 a3=3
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


// Angle (radians) made safe (out of +-1000 -> 0) and wrapped into [-pi, pi].
static inline float Norm(float a) {
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    float pi = lbl_80406F68;
    float npi = -pi;
    if (!OGe(a, npi)) { do { a = a + lbl_80406F6C; } while (OLt(a, npi)); }
    if (!OLe(a, pi)) { do { a = a - lbl_80406F6C; } while (OGt(a, pi)); }
    return a;
}

// Per-frame update of the glider/board camera rig `p` (owner actor at +0x10). The frame time is split into
// sub-steps (1/30 s when the rig is far from its target). Each step: eye position E (fn_800FA600), then
//  - mode bit 1 (p+0x16c): chase logic - heading, target T, obstacle handling (fn_800FCD7C), the "path" state
//    (flags 0x80000 / 0x100000 in p+0x14, timer p+0xbc, anchor p+0x54, last cell p+0xac / p+0x88 / p+0x94),
//    ground contact (fn_800F905C) and the resulting look-at point (p+0x30) and yaw (p+0x28);
//  - mode bit 2: free look driven by the right stick (angles p+0x170, distance p+0x188);
//  - mode bit 4: keep the stored free-look point (p+0x17c).
// Finally the camera matrix is written to `out`.
extern "C" void fn_800F4D2C(char* p, void* out) {
    char* g = F(GP(char), p, 0x10);
    if (g == 0) return;
    if (!lbl_804055C4->Connected(F(S32, g, 0x60fc))) return;
    char* pad = lbl_804055C4->Get(F(S32, F(GP(char), p, 0x10), 0x60fc));
    ((Rider*)(char*)F(GP(char), F(GP(char), p, 0x10), 0x3bc))->Query(&F(S32, p, 0x13c));
    if (F(S32, F(GP(char), p, 0x10), 0x32c) == 0xa) F(S32, p, 0x13c) = 1;
    if (F(S32, p, 0x13c) != 0) F(S32, p, 0x14) = F(S32, p, 0x14) | 0x200000;
    float frame = lbl_803D5278[0];
    PORT_TEMP0(Vec3f, up);
    up.x = 0.0f; up.y = 1.0f; up.z = 0.0f;
    PORT_TEMP0(Vec3f, E);
    PORT_TEMP0(Vec3f, T);
    PORT_TEMP0(Vec3f, look);
    PORT_TEMP0(Vec3f, c8);
    PORT_TEMP0(Vec3f, v98);
    PORT_TEMP0(Vec3f, cell);
    PORT_TEMP0(Vec3f, push);
    PORT_TEMP0(F32, yaw);
    PORT_TEMP0(S32, idx);
    PORT_TEMP0(F32, tA);
    PORT_TEMP0(F32, tB);
    PORT_TEMP0(F32, tC);
    PORT_TEMP0(F32, tD);
    PORT_TEMP0(M44, R);
    fn_800FA600(p, &E, 0, frame);
    if (F(S32, F(GP(char), p, 0x10), 0x32c) == 5) E.y = E.y + 1.5f;
    float a0 = Norm(F(F32, F(GP(char), p, 0x10), 0x36c));
    fn_800F6634(p, &E, &yaw, a0 * lbl_80406F8C, frame);
    float b0 = Norm(yaw * lbl_80406F88);
    yaw = b0 * lbl_80406F8C;
    fn_800F6C7C(p, &E, &T, 1, F(F32, p, 0xfc), yaw, F(F32, p, 0x104), frame);
    fn_800FC83C(p, &T, &E, frame, 1.0f);
    float step = frame;
    {
        Vec3f d = T - F(Vec3f, p, 0x30);
        float r = F(F32, p, 0x150);
        float lim = r * (r * 0.25f);
        if (!OGe(lim, (d * d).Ref().Sum())) {
            if (!OLe(frame, (1.0f / 30.0f))) step = (1.0f / 30.0f);
        }
    }
    float done = 0.0f;
    F(F32, p, 0xe8) = F(Vec3f, F(GP(char), p, 0x10), 0x64).Length();
    do {
        float nx = done + step;
        if (!OLe(nx, frame)) { step = frame - done; done = frame; }
        else done = nx;
        if (F(S32, p, 0x13c) != 0) F(Vec3f, p, 0xa0) = F(Vec3f, F(GP(char), p, 0x10), 0x34);
        F(F32, p, 0xd0) = F(F32, p, 0xcc);
        float hdg = Norm(F(F32, F(GP(char), p, 0x10), 0x36c)) * lbl_80406F8C;
        int moving = 0;
        fn_800FA600(p, &E, 0, step);
        fn_800FF4B0(p, &E, step);
        v98 = F(Vec3f, F(GP(char), p, 0x10), 0x64);
        fn_800FC7D0(&v98);
        if (v98.x != 0.0f || v98.z != 0.0f || v98.y != 0.0f) moving = 1;
        if (F(S32, p, 0x16c) & 1) {
            fn_800F7288(p, &E);
            fn_800F6634(p, &E, &yaw, hdg, step);
            float y2 = Norm(yaw * lbl_80406F88);
            yaw = y2 * lbl_80406F8C;
            if (F(S32, p, 0x138) != 0) {
                float dv = F(F32, p, 0x12c) * step;
                float want = F(F32, p, 0xfc);
                float cur = F(F32, p, 0x130);
                float df = want - cur;
                if (!OLe(df, dv)) F(F32, p, 0x130) = cur + dv;
                else if (!OGe(df, -dv)) F(F32, p, 0x130) = cur - dv;
                else { F(F32, p, 0x130) = want; F(S32, p, 0x138) = 0; }
                fn_800F6C7C(p, &E, &T, 0, F(F32, p, 0x130), yaw, F(F32, p, 0x104), step);
            } else {
                fn_800F6C7C(p, &E, &T, 0, F(F32, p, 0xfc), yaw, F(F32, p, 0x104), step);
            }
            c8 = F(Vec3f, F(GP(char), p, 0x10), 0x34);
            c8.y = c8.y + F(F32, p, 0x14c);
            fn_800FCD7C(p, &c8, &T, 0x20000, step);
            int fl = F(S32, p, 0x14);
            if ((fl & 0x1a0000) || ((fl & 0x400000) && !OGe(F(F32, p, 0xe8), 2.0f))) fn_800FC83C(p, &T, &E, step, 0.55f);
            else if (F(S32, p, 0x14) & 0x40) fn_800FC83C(p, &T, &E, step, 0.75f);
            else fn_800FC83C(p, &T, &E, step, 1.0f);
            if (!(F(S32, p, 0x14) & 0x80000) || moving != 0) fn_800FCD7C(p, &c8, &T, 0x40000, step);
            if (F(S32, p, 0x14) & 0x100000) {
                Vec3f d = E - F(Vec3f, p, 0x54);
                float dist = d.Length();
                float tn = Norm((hdg - F(F32, p, 0x60)) * lbl_80406F88);
                fl = F(S32, p, 0x14);
                float turn = tn * lbl_80406F8C;
                if (!(fl & 0x60000)) {
                    int clr;
                    if (!OLe(dist, 0.2f) && OLt(F(F32, p, 0xd0), F(F32, p, 0xfc))) clr = 1;
                    else {
                        float at = turn;
                        *(U32*)&at &= 0x7fffffff;
                        clr = !OLe(at, 5.0f);
                    }
                    if (clr) F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x100000;
                }
            }
            if (F(S32, p, 0x14) & 0x40) {
                float sp = F(F32, p, 0xcc);
                *(U32*)&sp &= 0x7fffffff;
                if (!OLe(sp, F(F32, p, 0x25c) + 2.5f)) F(F32, p, 0xbc) = 4.5f;
            }
            float tm = F(F32, p, 0xbc);
            if (!OLe(tm, 0.33f) && !(F(S32, p, 0x14) & 0x200) && F(F32, p, 0xe0) == 0.0f) {
                int found = 0;
                if (!OGe(tm, 3.5f)) {
                    if (fn_800F74F0(p, &c8, &F(Vec3f, p, 0x30), &cell, &idx) == 1) {
                        found = 1;
                        F(S32, p, 0x14) = F(S32, p, 0x14) | 0x80000;
                        F(Vec3f, p, 0x54) = E;
                        F(F32, p, 0x60) = hdg;
                        F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x4000000;
                        if (idx != F(S32, p, 0xac)) F(F32, p, 0xbc) = 1.0f;
                        F(S32, p, 0xac) = idx;
                        int same = 0;
                        if (cell.x == F(F32, p, 0x94)) if (cell.y == F(F32, p, 0x98)) same = cell.z == F(F32, p, 0x9c);
                        if (same) cell = F(Vec3f, p, 0x88);
                        else { F(Vec3f, p, 0x88) = cell; F(Vec3f, p, 0x94) = F(Vec3f, p, 0x88); }
                        T = cell;
                        fn_800F647C(&T, &yaw, E.x, E.z);
                        F(F32, p, 0xb0) = yaw;
                        F(F32, p, 0x28) = yaw;
                        fn_800FED0C(p, 1);
                        float sp2 = F(F32, p, 0xe8);
                        if (!OGe(sp2, 2.0f)) sp2 = 2.0f;
                        fn_800FED44(p, sp2 * 1.1f);
                        fn_800FC83C(p, &T, &E, step, 1.0f);
                        fn_800FC294(p, &E, &T, step);
                        Vec3f dd = T - cell;
                        if (!OGe(dd.Length(), 0.1f)) {
                            F(S32, p, 0x14) = (F(S32, p, 0x14) & ~0x80000) | 0x100000;
                            F(F32, p, 0x94) = 0.0f; F(F32, p, 0x9c) = 0.0f; F(F32, p, 0x98) = 0.0f;
                            fn_800FCD7C(p, &E, &T, 0x20, step);
                            if (!(F(S32, p, 0x14) & 0x20)) F(F32, p, 0xbc) = 0.0f;
                        }
                    }
                }
                if (!found) {
                    if (!OLe(F(F32, p, 0xbc), 3.5f)) {
                        fn_800FF068(p, &E, &T);
                        F(Vec3f, p, 0x30) = T;
                        F(F32, p, 0xbc) = 0.0f;
                        F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x180000;
                        tA = F(F32, p, 0x28);
                        fn_800F647C(&T, &tA, E.x, E.z);
                        yaw = tA;
                        F(F32, p, 0x28) = tA;
                    }
                }
            } else if (!OLe(tm, 3.5f)) {
                fn_800FF068(p, &E, &T);
                F(Vec3f, p, 0x30) = T;
                F(F32, p, 0xbc) = 0.0f;
                tB = F(F32, p, 0x28);
                fn_800F647C(&T, &tB, E.x, E.z);
                F(F32, p, 0x28) = tB;
                yaw = tB;
                F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x180000;
            } else {
                fl = F(S32, p, 0x14);
                if (fl & 0x200) F(S32, p, 0x14) = fl & ~0x180000;
                else if (fl & 0x180000) {
                    if (fl & 0x160000) {
                        T = F(Vec3f, p, 0x30);
                        yaw = F(F32, p, 0x28);
                        fn_800FC294(p, &E, &F(Vec3f, p, 0x30), step);
                        if (!OGe(F(F32, p, 0xcc), F(F32, p, 0xfc))) {
                            fl = F(S32, p, 0x14);
                            if (fl & 0x100000) F(S32, p, 0x14) = fl & ~0x100000;
                        }
                    } else if (fl & 0x80000) {
                        F(S32, p, 0x14) = (fl | 0x100000) & ~0x80000;
                    }
                } else {
                    if (fl & 0x80000) F(S32, p, 0x14) = fl | 0x100000;
                    F(S32, p, 0x14) = F(S32, p, 0x14) & ~0x80000;
                }
            }
            int nf;
            if (fn_800F905C(p, &T, &push, F(F32, p, 0x150), 5.0f) == 1) {
                T = T + push;
                if (F(S32, p, 0x14) & 0x80000) F(Vec3f, p, 0x88) = F(Vec3f, p, 0x88) + push;
                if (F(S32, p, 0x258) != 0) fn_800FED5C(p, 1, &T, &E, step);
                fn_800FED0C(p, 1);
                fn_800FED44(p, 4.0f);
                fn_800FC83C(p, &T, &E, step, 1.0f);
                look = T;
                fn_800F647C(&look, &tC, E.x, E.z);
                nf = F(S32, p, 0x14);
                F(F32, p, 0xe0) = 0.0f;
                nf = (nf | 0x40) & ~0x4000000;
            } else {
                look = T;
                nf = F(S32, p, 0x14) & ~0xc & ~0x40;
                tC = yaw;
            }
            F(S32, p, 0x14) = nf;
            F(Vec3f, p, 0x30) = look;
            F(F32, p, 0xd0) = F(F32, p, 0xcc);
            float ny;
            if (F(S32, p, 0x14) & 0x200) {
                tD = F(F32, p, 0x28);
                fn_800F647C(&look, &tD, E.x, E.z);
                ny = tD;
            } else ny = tC;
            F(F32, p, 0x28) = ny;
            F(F32, p, 0xe0) = 0.0f;
            if (!(F(S32, p, 0x14) & 0x80000)) fn_800FC294(p, &E, &look, step);
        }
        if (F(S32, p, 0x16c) & 2) {
            Vec3f st;
            st.y = F(S32, pad, 0xdc) != 0 ? (float)F(F32, pad, 0x9c) : 0.0f;
            st.x = F(S32, pad, 0xdc) != 0 ? (float)F(F32, pad, 0xa0) : 0.0f;
            st.z = 0.0f;
            st = st * 0.08f;
            float zm = F(S32, pad, 0xdc) != 0 ? (float)F(F32, pad, 0xa8) : 0.0f;
            float dist = -zm * 0.2f + F(F32, p, 0x188);
            F(F32, p, 0x188) = dist;
            Vec3f arm(0.0f, 0.0f, -dist);
            F(Vec3f, p, 0x170) = F(Vec3f, p, 0x170) + st;
            Vec3f e;
            e.x = F(F32, p, 0x170); e.y = F(F32, p, 0x174); e.z = F(F32, p, 0x178);
            Euler(&R, &e);
            float left = frame - done;
            Xform(&arm, &R);
            look = E + arm;
            F(Vec3f, p, 0x17c) = look;
            if (!OGe(left, step)) step = left;
        }
        if (F(S32, p, 0x16c) & 4) look = F(Vec3f, p, 0x17c);
        fn_800F647C(&look, &F(F32, p, 0xd8), E.x, E.z);
        F(Vec3f, p, 0x3c) = E;
    } while (OLt(done, frame));
    E.y = E.y + F(F32, p, 0xe4);
    if (look.x == E.x && look.z == E.z) {
        look.z = look.z + 0.001f;
        look.x = look.x + 0.001f;
    }
    fn_80215160(&c8, lbl_8040572C, &look);
    fn_8021428C(&look, &E, &up, out);
}
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x3f800000,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=3,a1+0x14=0x80000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x40,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x160000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x400000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x20000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x100000,a1+0xbc=0x3e4ccccd,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x20000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=3,a1+0x14=0x4000000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x160000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x200,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=5,a1+0x14=0x20000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x40,a1+0xbc=0x3e4ccccd,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x100040,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x80000,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x180000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x20000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=3,a1+0x14=0x20000,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=7,a1+0x14=0x200,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x80040,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x1a0000,a1+0xbc=0x3e4ccccd,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0,a1+0xbc=0x3f800000,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x200,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x400000,a1+0xbc=0x40800000,a1+0xe0=0x3f800000,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x180000,a1+0xbc=0x3f800000,a1+0xe0=0x3f800000,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=5,a1+0x14=0x100000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=7,a1+0x14=0x4000000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=0 PPC_POKE=a1+0x16c=3,a1+0x14=0x40,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=1 PPC_POKE=a1+0x16c=5,a1+0x14=0x40,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=5,a1+0x14=0x400000,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=1,fn_800F905C=0 PPC_POKE=a1+0x16c=1,a1+0x14=0x200,a1+0xbc=0x40800000,a1+0xe0=0,a1+0x138=1,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_RET=fn_800F74F0=0,fn_800F905C=1 PPC_POKE=a1+0x16c=1,a1+0x14=0x40,a1+0xbc=0x3f800000,a1+0xe0=0,a1+0x138=0,0x803D5278=0x3dcccccd,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=a1+0x16c=2,0x803D5278=0x3ca3d70a,0x913000dc=1
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=a1+0x16c=6,0x803D5278=0x3dcccccd,0x913000dc=0
// ppcdiff-run: PPC_VRET=0x91300000 PPC_POKE=a1+0x16c=0,0x803D5278=0x3dcccccd
// ppcdiff-run: PPC_VRET=0
// ppcdiff-run: PPC_POKE=a1+0x10=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
