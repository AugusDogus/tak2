#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff: vfill=3 vargs=1
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8038A118[], lbl_8038A11C[], lbl_8038A128[];
float fn_8026BB1C(char*);               // size of the shape
float fn_8018CF54(float);               // sqrt
void fn_802C0C7C(char*);                // begin traversal
void fn_802C0E3C(char*);                // end traversal
int fn_802E3DA4(char*, F32*, int, int, F32*);   // in a2=6
}
struct V3 { F32 x, y, z; };
// Collision shape with the vptr at +0x14: slot 1 / slot 8 return a point scaled by k, slot 3 projects a point.
struct Shp {
    char pad[0x14];
    virtual void v0(); virtual Vec3f P1(float k); virtual void v2(); virtual float Proj(Vec3f* v);
    VS4(f) virtual Vec3f P8(float k);
};

// Sweep test of the box a (two corners) against the mesh built from self: quick box rejection against self[0x390],
// then SAT on the cross axes, then each cell of the self[0x98] x self[0x94] grid that the projected range hits;
// fills hit (position, normal, object, distance) and the optional out point on the first contact.
extern "C" int fn_802E6B4C(char* self, F32* a, F32* hit, F32* out) {
    PORT_TEMP0(V3, s);
    s.x = a[0] + a[3]; s.y = a[1] + a[4]; s.z = a[2] + a[5];
    float K = lbl_8038A118[0];
    V3 c;
    c.x = s.x * K; c.y = s.y * K; c.z = s.z * K;
    PORT_TEMP0(V3, e);
    e.x = a[3] - c.x; e.y = a[4] - c.y; e.z = a[5] - c.z;
    V3 ae;
    ae.x = __builtin_fabsf(e.x); ae.y = __builtin_fabsf(e.y); ae.z = __builtin_fabsf(e.z);
    char* B = F(char*, self, 0x390);
    F32* b0 = (F32*)B;
    F32* b1 = (F32*)(B + 0xc);
    PORT_TEMP0(V3, sb);
    sb.x = b1[0] + b0[0]; sb.y = b1[1] + b0[1]; sb.z = b1[2] + b0[2];
    V3 cb;
    cb.x = sb.x * K; cb.y = sb.y * K; cb.z = sb.z * K;
    PORT_TEMP0(V3, d);
    d.x = c.x - cb.x; d.y = c.y - cb.y; d.z = c.z - cb.z;
    V3 eb;
    eb.x = b1[0] - cb.x; eb.y = b1[1] - cb.y; eb.z = b1[2] - cb.z;
    V3 ad;
    ad.x = __builtin_fabsf(d.x); ad.y = __builtin_fabsf(d.y); ad.z = __builtin_fabsf(d.z);
    PORT_TEMP0(V3, sm);
    sm.x = ae.x + eb.x; sm.y = ae.y + eb.y; sm.z = ae.z + eb.z;
    if (OGt(ad.x, sm.x)) return 0;
    if (OGt(ad.y, sm.y)) return 0;
    if (OGt(ad.z, sm.z)) return 0;
    PORT_TEMP0(V3, cp);
    cp.x = d.y * e.z - e.y * d.z;
    cp.z = d.x * e.y - e.x * d.y;
    cp.y = e.x * d.z - d.x * e.z;
    V3 acp;
    acp.x = __builtin_fabsf(cp.x); acp.y = __builtin_fabsf(cp.y); acp.z = __builtin_fabsf(cp.z);
    if (OGt(acp.x, eb.z * ae.y + eb.y * ae.z)) return 0;
    if (!OLe(acp.y, eb.z * ae.x + eb.x * ae.z)) return 0;
    if (!OLe(acp.z, eb.y * ae.x + eb.x * ae.y)) return 0;

    F32* M = (F32*)(self + 0x4c);
    float seg[6];
    {
        float x = a[0], y = a[1], z = a[2];
        seg[0] = (z * M[8] + (x * M[0] + y * M[4])) + M[12];
        seg[1] = (z * M[9] + (x * M[1] + y * M[5])) + M[13];
        seg[2] = (z * M[10] + (x * M[2] + y * M[6])) + M[14];
    }
    {
        float x = a[3], y = a[4], z = a[5];
        seg[3] = (z * M[8] + (x * M[0] + y * M[4])) + M[12];
        seg[4] = (z * M[9] + (x * M[1] + y * M[5])) + M[13];
        seg[5] = (z * M[10] + (x * M[2] + y * M[6])) + M[14];
    }
    V3 m0;
    V3 m1;
    m0.x = __builtin_fabsf(a[0]); m0.y = __builtin_fabsf(a[1]); m0.z = __builtin_fabsf(a[2]);
    m1.x = __builtin_fabsf(a[3]); m1.y = __builtin_fabsf(a[4]); m1.z = __builtin_fabsf(a[5]);
    V3 m;
    m.x = OLe(m0.x, m1.x) ? m1.x : m0.x;
    m.y = OLe(m0.y, m1.y) ? m1.y : m0.y;
    m.z = OLe(m0.z, m1.z) ? m1.z : m0.z;
    int n = F(int, self, 0x98);
    Vec3f v1(a[0], -m.y, a[2]);
    Vec3f v2(a[3], m.y, a[5]);
    Shp* o1 = (Shp*)F(char*, self, 0x3b8);
    Shp* o2 = (Shp*)F(char*, self, 0x3bc);
    float one = lbl_8038A11C[0];
    float sA = fn_8026BB1C((char*)o1);
    float ra = one / sA;
    float sB = fn_8026BB1C((char*)o2);
    float rb = one / sB;
    float p1a = o1->Proj(&v1) * ra;
    float p1b = o2->Proj(&v1) * rb;
    float p2a = o1->Proj(&v2) * ra;
    float p2b = o2->Proj(&v2) * rb;
    float lo = OGe(p1a, p1b) ? p1b : p1a;
    float hi = OLe(p2a, p2b) ? p2b : p2a;
    float nf = (float)(n - 1);
    int i0 = (int)(nf * lo);
    int i1 = (int)(nf * hi);
    if (0 > i0) i0 = 0;
    int last = n - 2;
    if (last < i1) i1 = last;
    int jmax = F(int, self, 0x94) - 2;
    F(int, hit, 0x18) = 0;
    F(float, hit, 0x1c) = lbl_8038A128[0];
    char* scope = self + 0xac;
    fn_802C0C7C(scope);
    for (int i = i0; i <= i1; i++) {
        for (int j = 0; j <= jmax; j++) {
            if (fn_802E3DA4(self, seg, j, i, hit)) {
                F(char*, hit, 0x18) = self;
                i = i1;
                j = jmax;
            }
        }
    }
    fn_802C0E3C(scope);
    if (F(int, hit, 0x18) == 0) return 0;
    F32* T = (F32*)(F(char*, self, 0x8c) + 0x10);
    {
        float x = hit[0], y = hit[1], z = hit[2];
        PORT_TEMP0(V3, r);
        r.x = (z * T[8] + (x * T[0] + y * T[4])) + T[12];
        r.y = (z * T[9] + (x * T[1] + y * T[5])) + T[13];
        r.z = (z * T[10] + (x * T[2] + y * T[6])) + T[14];
        F(V3, hit, 0) = r;
    }
    {
        T = (F32*)(F(char*, self, 0x8c) + 0x10);
        float x = hit[3], y = hit[4], z = hit[5];
        PORT_TEMP0(V3, r);
        r.x = z * T[8] + (x * T[0] + y * T[4]);
        r.y = z * T[9] + (x * T[1] + y * T[5]);
        r.z = z * T[10] + (x * T[2] + y * T[6]);
        F(V3, hit, 0xc) = r;
    }
    if (out) {
        float mid1 = (p1a + p2a) * K;
        float mid2 = (p1b + p2b) * K;
        Vec3f q50 = o1->P8(mid1 * fn_8026BB1C((char*)o1));
        Vec3f q60 = o2->P8(mid2 * fn_8026BB1C((char*)o2));
        Vec3f q70 = o1->P1(mid1 * fn_8026BB1C((char*)o1));
        Vec3f q80 = o2->P1(mid2 * fn_8026BB1C((char*)o2));
        PORT_TEMP0(V3, q);
        q.x = q80.x - q70.x; q.y = q80.y - q70.y; q.z = q80.z - q70.z;
        PORT_TEMP0(V3, sq);
        sq.x = q.x * q.x; sq.y = q.y * q.y; sq.z = q.z * q.z;
        float len = fn_8018CF54(sq.x + sq.y + sq.z);
        float inv = lbl_8038A11C[0] / len;
        V3 nn;
        nn.x = q.x * inv; nn.y = q.y * inv; nn.z = q.z * inv;
        V3 w;
        w.x = hit[0] - q70.x; w.y = hit[1] - q70.y; w.z = hit[2] - q70.z;
        PORT_TEMP0(V3, tw);
        tw.x = nn.x * w.x; tw.y = nn.y * w.y; tw.z = nn.z * w.z;
        PORT_TEMP0(V3, tq);
        tq.x = nn.x * q.x; tq.y = nn.y * q.y; tq.z = nn.z * q.z;
        float t = (tw.x + tw.y + tw.z) / (tq.x + tq.y + tq.z);
        V3 r;
        r.x = q60.x - q50.x; r.y = q60.y - q50.y; r.z = q60.z - q50.z;
        PORT_TEMP0(V3, rt);
        rt.x = r.x * t; rt.y = r.y * t; rt.z = r.z * t;
        out[0] = q50.x + rt.x; out[1] = q50.y + rt.y; out[2] = q50.z + rt.z;
    }
    return 1;
}
