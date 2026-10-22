#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
extern const U8 lbl_80407010, lbl_80407011, lbl_80407012, lbl_80407013, lbl_80407014, lbl_80407015;   // vertex bits 1,2,4,8,0x10,0x20
int fn_80237A84(float);
int fn_80237AB8(int, int, int);
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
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
// a*b - c*d with c*d rounded first
static inline float Cr(float a, float b, float c, float d)
{
    volatile float t = c * d;
    return a * b - t;
}
#define SETV(k, X, Y, Z) { float x_ = (X), y_ = (Y), z_ = (Z); F(F32, P, (k) * 12) = x_; F(F32, P, (k) * 12 + 4) = y_; F(F32, P, (k) * 12 + 8) = z_; }
#define DIVC(k, comp) { float v_ = F(F32, P, (k) * 12 + (comp) * 4); F(F32, P, (k) * 12 + (comp) * 4) = Tiny(F(F32, n, (comp) * 4), v_) ? 0.0f : v_ / F(F32, n, (comp) * 4); }
#define MARK(b) { U8 b_ = (b); F(U8, P, 0x48) = F(U8, P, 0x48) | b_; F(U8, P, 0x49) = F(U8, P, 0x49) | b_; }
#define ALSO(b) F(U8, P, 0x48) = F(U8, P, 0x48) | (b);
#define COPYV(d, s) { float x_ = F(F32, P, (s) * 12), y_ = F(F32, P, (s) * 12 + 4), z_ = F(F32, P, (s) * 12 + 8); F(F32, P, (d) * 12) = x_; F(F32, P, (d) * 12 + 4) = y_; F(F32, P, (d) * 12 + 8) = z_; }
// Intersection polygon of the triangle's plane with the box (up to six vertices at P, valid bits at P+0x48, "new" bits +0x49).
static inline int PlaneBox(char* o, char* c, char* tri)
{
    char* P = c + 4;
    F(U8, P, 0x49) = 0;
    F(U8, P, 0x48) = 0;
    char* n = tri + 4;
    char* q = tri + 0x10;
    char* he = F(char*, o, 0x18) + 0x10;
    float hx = F(F32, he, 0), hy = F(F32, he, 4), hz = F(F32, he, 8);
    if (!OGe(F(F32, n, 0), 0.0f))
        hx = -hx;
    if (!OGe(F(F32, n, 4), 0.0f))
        hy = -hy;
    if (!OGe(F(F32, n, 8), 0.0f))
        hz = -hz;
    float ex = Mulf(hx, F(F32, n, 0)), ey = Mulf(hy, F(F32, n, 4)), ez = Mulf(hz, F(F32, n, 8));
    float R = ex + ey + ez;
    float d = Mulf(F(F32, n, 0), F(F32, q, 0)) + Mulf(F(F32, n, 4), F(F32, q, 4)) + Mulf(F(F32, n, 8), F(F32, q, 8));
    if (OGt(d, R))
        return 0;
    if (!OGe(d, -R))
        return 0;
    U8 b0 = lbl_80407010;
    U8 b1 = lbl_80407011;
    U8 b2 = lbl_80407012;
    U8 b3 = lbl_80407013;
    U8 b4 = lbl_80407014;
    U8 b5 = lbl_80407015;
    float lim = (ey + ez) - ex;
    if (!OLe(d, lim)) {
        SETV(5, d - ey - ez, hy, hz)
        DIVC(5, 0)
        MARK(b5)
        COPYV(0, 5)
        ALSO(b0)
    }
    if (!OGe(d, -lim)) {
        SETV(2, d + ey + ez, -hy, -hz)
        DIVC(2, 0)
        MARK(b2)
        COPYV(3, 2)
        ALSO(b3)
    }
    if (!((F(U8, P, 0x48) & (b1 | b2)) != 0 && (F(U8, P, 0x48) & (b5 | b4)) != 0)) {
        lim = (ex - ey) + ez;
        if (!OLe(d, lim)) {
            SETV(1, hx, d - ex - ez, hz)
            DIVC(1, 1)
            MARK(b1)
            COPYV(2, 1)
            ALSO(b2)
        }
        if (!OGe(d, -lim)) {
            SETV(4, -hx, d + ex + ez, -hz)
            DIVC(4, 1)
            MARK(b4)
            COPYV(5, 4)
            ALSO(b5)
        }
    }
    if (!((F(U8, P, 0x48) & (b3 | b4)) != 0 && (F(U8, P, 0x48) & (b1 | b0)) != 0)) {
        lim = (ex + ey) - ez;
        if (!OLe(d, lim)) {
            SETV(3, hx, hy, d - ex - ey)
            DIVC(3, 2)
            MARK(b3)
            COPYV(4, 3)
            ALSO(b4)
        }
        if (!OGe(d, -lim)) {
            SETV(0, -hx, -hy, d + ex + ey)
            DIVC(0, 2)
            MARK(b0)
            COPYV(1, 0)
            ALSO(b1)
        }
    }
    if (!(F(U8, P, 0x48) & b0)) {
        SETV(0, -hx, d + ex - ez, hz)
        DIVC(0, 1)
        MARK(b0)
    }
    if (!(F(U8, P, 0x48) & b1)) {
        SETV(1, d + ey - ez, -hy, hz)
        DIVC(1, 0)
        MARK(b1)
    }
    if (!(F(U8, P, 0x48) & b2)) {
        SETV(2, hx, -hy, d - ex + ey)
        DIVC(2, 2)
        MARK(b2)
    }
    if (!(F(U8, P, 0x48) & b3)) {
        SETV(3, hx, d - ex + ez, -hz)
        DIVC(3, 1)
        MARK(b3)
    }
    if (!(F(U8, P, 0x48) & b4)) {
        SETV(4, d - ey + ez, hy, -hz)
        DIVC(4, 0)
        MARK(b4)
    }
    if (!(F(U8, P, 0x48) & b5)) {
        SETV(5, -hx, hy, d + ex - ey)
        DIVC(5, 2)
        MARK(b5)
    }
    return 1;
}
// 2D point-in-triangle test of v against (A, B, C) using the components at offsets u and w
static inline int Inside(char* A, char* B, char* C, char* v, int u, int w)
{
    int s1 = fn_80237A84(Cr(F(F32, B, u) - F(F32, A, u), F(F32, v, w) - F(F32, B, w), F(F32, B, w) - F(F32, A, w), F(F32, v, u) - F(F32, B, u)));
    int s2 = fn_80237A84(Cr(F(F32, C, u) - F(F32, B, u), F(F32, v, w) - F(F32, C, w), F(F32, C, w) - F(F32, B, w), F(F32, v, u) - F(F32, C, u)));
    int s3 = fn_80237A84(Cr(F(F32, A, u) - F(F32, C, u), F(F32, v, w) - F(F32, A, w), F(F32, A, w) - F(F32, C, w), F(F32, v, u) - F(F32, A, u)));
    return fn_80237AB8(s1, s2, s3);
}
// Box (o) against the triangles of a mesh: resumable iterator (c: triangle index +0, polygon +4, axis +0x50, vertex +0x54).
// For each triangle whose plane cuts the box, every new polygon vertex inside the triangle is reported (triangle id, world
// position); returns 1 per contact, 0 when the mesh is exhausted.
extern "C" int fn_8022E754(char* o, char* c, S32* outId, F32* outPos)
{
    for (;;) {
        char* mesh = F(char*, o, 0x34);
        int cnt = mesh ? F(S32, mesh, 0x18) : 0;
        if (!(F(S32, c, 0) < cnt))
            return 0;
        char* tri = F(char*, mesh, 0x20) + F(S32, c, 0) * 0x4c;
        if (F(S32, c, 0x54) == 0) {
            if (PlaneBox(o, c, tri)) {
                float ax = Fabs(F(F32, tri, 4)), ay = Fabs(F(F32, tri, 8)), az = Fabs(F(F32, tri, 0xc));
                if (!OLe(ax, ay)) {
                    if (!OLe(ax, az))
                        F(S32, c, 0x50) = 0;
                    else
                        F(S32, c, 0x50) = 2;
                } else if (!OLe(ay, az))
                    F(S32, c, 0x50) = 1;
                else
                    F(S32, c, 0x50) = 2;
            } else
                F(S32, c, 0x54) = 6;
        }
        int i = F(S32, c, 0x54);
        if (i <= 5) {
            char* A = tri + 0x10;
            char* B = tri + 0x1c;
            char* C = tri + 0x28;
            do {
                if ((F(U8, c, 0x4d) >> i) & 1) {
                    int axis = F(S32, c, 0x50);
                    int r;
                    if (axis == 0)
                        r = Inside(A, B, C, c + 4 + i * 0xc, 4, 8);
                    else if (axis == 1)
                        r = Inside(A, B, C, c + 4 + i * 0xc, 0, 8);
                    else
                        r = Inside(A, B, C, c + 4 + F(S32, c, 0x54) * 0xc, 0, 4);
                    if (r != 0) {
                        *outId = F(S32, tri, 0);
                        char* v = c + 4 + F(S32, c, 0x54) * 0xc;
                        char* bx = F(char*, o, 0x18);
                        char* m = F(char*, bx, 0x20);
                        float vx = F(F32, v, 0), vy = F(F32, v, 4), vz = F(F32, v, 8);
                        float wx = vx * F(F32, m, 0x00) + vy * F(F32, m, 0x0c) + vz * F(F32, m, 0x18);
                        float wy = vx * F(F32, m, 0x04) + vy * F(F32, m, 0x10) + vz * F(F32, m, 0x1c);
                        float wz = vx * F(F32, m, 0x08) + vy * F(F32, m, 0x14) + vz * F(F32, m, 0x20);
                        char* ctr = F(char*, bx, 0x24);
                        float px = wx + F(F32, ctr, 0), py = wy + F(F32, ctr, 4), pz = wz + F(F32, ctr, 8);
                        outPos[0] = px;
                        outPos[1] = py;
                        outPos[2] = pz;
                        F(S32, c, 0x54) = F(S32, c, 0x54) + 1;
                        return 1;
                    }
                }
                i = F(S32, c, 0x54) + 1;
                F(S32, c, 0x54) = i;
            } while (i <= 5);
        }
        int t = F(S32, c, 0);
        F(S32, c, 0x54) = 0;
        F(S32, c, 0) = t + 1;
    }
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=0 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=0,a2+0x50=0,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=0 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=0,a2+0x50=1,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=0 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=0,a2+0x50=2,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=1,a2+0x50=0,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=1,a2+0x50=1,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=1,a2+0x50=2,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=3,a2+0x50=0,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=3,a2+0x50=1,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=3,a2+0x50=2,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=0 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=6,a2+0x50=0,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=0 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=6,a2+0x50=1,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_RET=fn_80237AB8=0 PPC_POKE=a1+0x34=0x92600000,0x92600018=2,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=6,a2+0x50=2,a2+0x4c=0x003f0000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_SEEDSTUB=1 PPC_POKE=a1+0x34=0x92600000,0x92600018=3,0x92600020=0x92610000,a1+0x18=0x92620000,0x92620020=0x92630000,0x92620024=0x92640000,a2+0=0,a2+0x54=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_POKE=a1+0x34=0
