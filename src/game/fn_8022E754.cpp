#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern U8 lbl_80407010, lbl_80407011, lbl_80407012, lbl_80407013, lbl_80407014, lbl_80407015;   // vertex bits 1, 2, 4, 8, 0x10, 0x20
int fn_80237A84(float);
int fn_80237AB8(int, int, int);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
// Oriented box
struct Obb {
    char p0[0x10];
    Vec3f half;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    const Vec3f& Half() const { return half; }
};
// Triangle in box space
struct Rec {
    S32 tri;
    Vec3f n, p[3];
    S32 p34[6];
};
struct RecArray {
    char p0[0x18];
    S32 count, cap;
    GP(Rec) data;
    int Count() const { return count; }
};
struct Contacts {
    S32 p0, p4, p8;
    GP(RecArray) recs;
    int Count() const
    {
        if (recs) return recs->Count();
        return 0;
    }
    Rec* At(int i) const { return &recs->data[i]; }
};
struct Pair {
    char p0[0x18];
    GP(Obb) a;
    char p1c[0xc];
    Contacts con;
};
// True if n is zero, or so small relative to v that v / n is not usable (compares float exponents)
static inline bool TooSmall(float v, float n)
{
    unsigned e = (*(unsigned*)&n >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&v >> 23) & 0xff) >= e + 127;
    return true;
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetX(Vec3f& v, float k) { v.x = k; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
static inline Vec3f& Self(Vec3f& v) { return v; }
// Cut of a plane with a box: up to six vertices
// The float comparisons are written negated so that NaN takes the same branch as in retail.
struct Poly {
    Vec3f v[6];
    U8 valid, fresh;
    void Mark(U8 b)
    {
        valid |= b;
        fresh |= b;
    }
    // Vertex i on a box edge: one coordinate comes from the plane equation (k / n), the others from the box
    void SolveX(int i, U8 b, float x, float y, float z, const Vec3f& n)
    {
        Self(v[i]).Set(x, y, z);
        if (!TooSmall(X(v[i]), n.x)) SetX(v[i], X(v[i]) / n.x);
        else SetX(v[i], 0.0f);
        Mark(b);
    }
    void SolveY(int i, U8 b, float y, float x, float z, const Vec3f& n)
    {
        Self(v[i]).Set(x, y, z);
        if (!TooSmall(Y(v[i]), n.y)) SetY(v[i], Y(v[i]) / n.y);
        else SetY(v[i], 0.0f);
        Mark(b);
    }
    void SolveZ(int i, U8 b, float z, float x, float y, const Vec3f& n)
    {
        Self(v[i]).Set(x, y, z);
        if (!TooSmall(Z(v[i]), n.z)) SetZ(v[i], Z(v[i]) / n.z);
        else SetZ(v[i], 0.0f);
        Mark(b);
    }
    int Cut(const Obb* box, const Vec3f& n, const Vec3f& p)
    {
        valid = 0;
        fresh = 0;
        Vec3f h = box->half;
        if (!(n.x >= 0.0f)) h.x = -h.x;
        if (!(n.y >= 0.0f)) h.y = -h.y;
        if (!(n.z >= 0.0f)) h.z = -h.z;
        Vec3f e = h.Ref() * n;
        float r = e.x + e.y + e.z;
        float d = Dot(n, p);
        if (d > r || !(d >= -r)) return 0;
        r = e.y + e.z - e.x;
        if (!(d <= r)) {
            SolveX(5, lbl_80407015, d - e.y - e.z, h.y, h.z, n);
            v[0] = v[5];
            valid |= lbl_80407010;
        }
        if (!(d >= -r)) {
            SolveX(2, lbl_80407012, d + e.y + e.z, -h.y, -h.z, n);
            v[3] = v[2];
            valid |= lbl_80407013;
        }
        if (!(valid & (lbl_80407011 | lbl_80407012)) || !(valid & (lbl_80407014 | lbl_80407015))) {
            r = e.x - e.y + e.z;
            if (!(d <= r)) {
                SolveY(1, lbl_80407011, d - e.x - e.z, h.x, h.z, n);
                v[2] = v[1];
                valid |= lbl_80407012;
            }
            if (!(d >= -r)) {
                SolveY(4, lbl_80407014, d + e.x + e.z, -h.x, -h.z, n);
                v[5] = v[4];
                valid |= lbl_80407015;
            }
        }
        if (!(valid & (lbl_80407013 | lbl_80407014)) || !(valid & (lbl_80407010 | lbl_80407011))) {
            r = e.x + e.y - e.z;
            if (!(d <= r)) {
                SolveZ(3, lbl_80407013, d - e.x - e.y, h.x, h.y, n);
                v[4] = v[3];
                valid |= lbl_80407014;
            }
            if (!(d >= -r)) {
                SolveZ(0, lbl_80407010, d + e.x + e.y, -h.x, -h.y, n);
                v[1] = v[0];
                valid |= lbl_80407011;
            }
        }
        if (!(valid & lbl_80407010)) {
            SolveY(0, lbl_80407010, d + e.x - e.z, -h.x, h.z, n);
        }
        if (!(valid & lbl_80407011)) {
            SolveX(1, lbl_80407011, d + e.y - e.z, -h.y, h.z, n);
        }
        if (!(valid & lbl_80407012)) {
            SolveZ(2, lbl_80407012, d - e.x + e.y, h.x, -h.y, n);
        }
        if (!(valid & lbl_80407013)) {
            SolveY(3, lbl_80407013, d - e.x + e.z, h.x, -h.z, n);
        }
        if (!(valid & lbl_80407014)) {
            SolveX(4, lbl_80407014, d - e.y + e.z, h.y, -h.z, n);
        }
        if (!(valid & lbl_80407015)) {
            SolveZ(5, lbl_80407015, d + e.x - e.y, -h.x, h.y, n);
        }
        return 1;
    }
};
// Side of the line a-b on which the 2D point (x, y) lies
static inline int Side(float bx, float by, float x, float y, float ax, float ay)
{
    float ex = bx - ax, ey = by - ay, dx = x - bx, dy = y - by;
    return fn_80237A84(ex * dy - ey * dx);
}
static inline int InYZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& v)
{
    int s0 = Side(b.y, b.z, v.y, v.z, a.y, a.z);
    int s1 = Side(c.y, c.z, v.y, v.z, b.y, b.z);
    int s2 = Side(a.y, a.z, v.y, v.z, c.y, c.z);
    return fn_80237AB8(s0, s1, s2);
}
static inline int InXZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& v)
{
    int s0 = Side(b.x, b.z, v.x, v.z, a.x, a.z);
    int s1 = Side(c.x, c.z, v.x, v.z, b.x, b.z);
    int s2 = Side(a.x, a.z, v.x, v.z, c.x, c.z);
    return fn_80237AB8(s0, s1, s2);
}
static inline int InXY(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& v)
{
    int s0 = Side(b.x, b.y, v.x, v.y, a.x, a.y);
    int s1 = Side(c.x, c.y, v.x, v.y, b.x, b.y);
    int s2 = Side(a.x, a.y, v.x, v.y, c.x, c.y);
    return fn_80237AB8(s0, s1, s2);
}
struct Iter {
    S32 tri;
    Poly poly;
    S32 axis;
    S32 idx;
    void SetAxis(const Vec3f& n)
    {
        const Vec3f& a = Abs(n);
        if (!(X(a) <= Y(a))) {
            if (!(X(a) <= Z(a))) axis = 0;
            else axis = 2;
        } else {
            if (!(Y(a) <= Z(a))) axis = 1;
            else axis = 2;
        }
    }
    int Inside(const Rec* t)
    {
        switch (axis) {
        case 0: return InYZ(t->p[0], t->p[1], t->p[2], poly.v[idx]);
        case 1: return InXZ(t->p[0], t->p[1], t->p[2], poly.v[idx]);
        case 2:
        default: return InXY(t->p[0], t->p[1], t->p[2], poly.v[idx]);
        }
    }
};
// Box (o) against the triangles of a mesh: resumable iterator. For each triangle whose plane cuts the box, every new polygon
// vertex inside the triangle is reported (triangle id, world position); returns 1 per contact, 0 when the mesh is exhausted.
extern "C" int fn_8022E754(Pair* o, Iter* c, S32* outId, Vec3f* outPos)
{
    for (; c->tri < o->con.Count(); c->tri++) {
        Rec* t = o->con.At(c->tri);
        if (c->idx == 0) {
            if (c->poly.Cut(o->a, t->n, t->p[0])) c->SetAxis(t->n);
            else c->idx = 6;
        }
        for (; c->idx <= 5; c->idx++) {
            if ((c->poly.fresh >> c->idx) & 1) {
                if (c->Inside(t)) {
                    *outId = t->tri;
                    *outPos = c->poly.v[c->idx] * *o->a->rot + *o->a->pos;
                    c->idx++;
                    return 1;
                }
            }
        }
        c->idx = 0;
    }
    return 0;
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
