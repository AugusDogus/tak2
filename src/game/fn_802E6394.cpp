#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x94=3,a1+0x98=3
// ppcdiff-run: PPC_POKE=a1+0x94=4,a1+0x98=2 PPC_SEEDSTUB=1
// ppcdiff: vfill=3 vargs=1
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
float fn_8026BB1C(void*);   // path length
void fn_802E1AA0(char*, F32*);          // in a2=16
void fn_8020E6CC(F32*, F32*);         // in a1=16 out a2=16
void fn_802E1610(char*, int, int, S32*);  // in a4=5 ign a4=1
void fn_802E17A0(char*);
void fn_802C0C7C(char*);
void fn_802C0E3C(char*);
extern F32 lbl_8038A100[], lbl_8038A104[], lbl_8038A108[];
}
// Path object: vptr at +0x14.
struct Path {
    char pad[0x14];
    virtual void p0();
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
};
struct V3 { F32 x, y, z; };
struct M44 { F32 m[16]; };
struct S8w { S32 w[8]; };

static inline void Norm(V3& v) {
    PORT_TEMP0(V3, sq);
    sq.x = v.x * v.x; sq.y = v.y * v.y; sq.z = v.z * v.z;
    float inv = lbl_8038A104[0] / fn_8018CF54(sq.x + sq.y + sq.z);
    V3 n;
    n.x = v.x * inv; n.z = v.z * inv; n.y = v.y * inv;
    v = n;
}
static inline V3 Cross(const V3& a, const V3& b) {
    V3 c;
    c.x = a.y * b.z - b.y * a.z;
    c.z = a.x * b.y - b.x * a.y;
    c.y = b.x * a.z - a.x * b.z;
    return c;
}

// Samples the surface strip between two paths a and b (grid object g, size g[0x94] x g[0x98]): builds the frame of the strip at
// the middle (tangent sum, chord, their cross products) as a 4x4 matrix, then for every grid vertex interpolates between
// a(t_j) and b(t_j) and reports the point in the strip frame through fn_802E1610.
extern "C" int fn_802E6394(char* g, Path* a, Path* b) {
    F(Path*, g, 0x3b8) = a;
    F(Path*, g, 0x3bc) = b;
    float half = lbl_8038A100[0];
    float la = fn_8026BB1C(a);
    Vec3f pa = a->Point(la * half);
    float lb = fn_8026BB1C(b);
    Vec3f pb = b->Point(lb * half);
    V3 sum;
    sum.x = pa.x + pb.x; sum.y = pa.y + pb.y; sum.z = pa.z + pb.z;
    PORT_TEMP0(V3, mid);
    mid.x = sum.x * half; mid.y = sum.y * half; mid.z = sum.z * half;
    la = fn_8026BB1C(a);
    Vec3f ta = a->Tangent(la * half);
    lb = fn_8026BB1C(b);
    Vec3f tb = b->Tangent(lb * half);
    V3 ts;
    ts.x = ta.x + tb.x; ts.y = ta.y + tb.y; ts.z = ta.z + tb.z;
    Norm(ts);
    V3 n1 = ts;
    la = fn_8026BB1C(a);
    Vec3f pa2 = a->Point(la * half);
    lb = fn_8026BB1C(b);
    Vec3f pb2 = b->Point(lb * half);
    V3 ch;
    ch.x = pa2.x - pb2.x; ch.y = pa2.y - pb2.y; ch.z = pa2.z - pb2.z;
    Norm(ch);
    V3 n2 = ch;
    V3 c1 = Cross(n1, n2);
    Norm(c1);
    V3 c2 = Cross(n1, c1);
    float zero = lbl_8038A108[0];
    PORT_TEMP0(M44, M);
    M.m[0] = c2.x; M.m[1] = c2.y; M.m[2] = c2.z; M.m[3] = zero;
    M.m[4] = n1.x; M.m[5] = n1.y; M.m[6] = n1.z; M.m[7] = zero;
    M.m[8] = c1.x; M.m[9] = c1.y; M.m[10] = c1.z; M.m[11] = zero;
    M.m[12] = mid.x; M.m[13] = mid.y; M.m[14] = mid.z; M.m[15] = lbl_8038A104[0];
    fn_802E1AA0(g, M.m);
    PORT_TEMP0(M44, N);
    fn_8020E6CC(M.m, N.m);
    PORT_TEMP0(S8w, info);
    info.w[0] = 2;
    fn_802C0C7C(g + 0xac);
    float sx = lbl_8038A104[0] / ((float)F(int, g, 0x94) - lbl_8038A104[0]);
    float sy = lbl_8038A104[0] / ((float)F(int, g, 0x98) - lbl_8038A104[0]);
    float tj = zero;
    for (int j = 0; j < F(int, g, 0x98); ) {
        float tnext = tj + sy;
        int jn = j + 1;
        la = fn_8026BB1C(a);
        Vec3f q0 = a->Point(tj * la);
        lb = fn_8026BB1C(b);
        Vec3f q1 = b->Point(tj * lb);
        V3 d;
        d.x = q1.x - q0.x; d.y = q1.y - q0.y; d.z = q1.z - q0.z;
        float ti = lbl_8038A108[0];
        for (int i = 0; i < F(int, g, 0x94); i++) {
            float dy = d.y * ti, dx = d.x * ti, dz = d.z * ti;
            float py = q0.y + dy, px = q0.x + dx, pz = q0.z + dz;
            V3 r;
            r.x = pz * N.m[8] + (px * N.m[0] + py * N.m[4]) + N.m[12];
            r.y = pz * N.m[9] + (px * N.m[1] + py * N.m[5]) + N.m[13];
            r.z = pz * N.m[10] + (px * N.m[2] + py * N.m[6]) + N.m[14];
            F(float, &info, 8) = r.x; F(float, &info, 12) = r.y; F(float, &info, 16) = r.z;
            ti = ti + sx;
            fn_802E1610(g, i, j, info.w);
        }
        j = jn;
        tj = tnext;
    }
    fn_802E17A0(g);
    fn_802C0E3C(g + 0xac);
    return 1;
}
