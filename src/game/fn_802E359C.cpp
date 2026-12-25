#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline Vec3f& Self(Vec3f& v) { return v; }
struct Mtx44 {
    F32 m[16];
    Vec3f Point(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8] + m[12],
                     v.x * m[1] + v.y * m[5] + v.z * m[9] + m[13],
                     v.x * m[2] + v.y * m[6] + v.z * m[10] + m[14]);
    }
    Vec3f Dir(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[4] + v.z * m[8],
                     v.x * m[1] + v.y * m[5] + v.z * m[9],
                     v.x * m[2] + v.y * m[6] + v.z * m[10]);
    }
};
struct Segment { Vec3f a, b; };
struct Box { Vec3f lo, hi; };
struct Water;
struct Hit { Vec3f pos, nrm; GP(Water) obj; F32 dist; };
struct Inst { char pad[0x10]; Mtx44 m; };
struct Trash { S32 x; };
extern "C" {
void fn_802C0C7C(Trash*);
void fn_802C0E3C(Trash*);
int WaterMesh__IsPointInCell(Water*, Segment*, int, int, Hit*);
}
static inline bool Touches(const Segment& s, const Box& b)
{
    Vec3f c = (s.a + s.b) * 0.5f;
    Vec3f e = s.b - c.Ref();
    Vec3f ae = Abs(e);
    Vec3f bc = (b.hi + b.lo).Ref() * 0.5f;
    Vec3f d = c.Ref() - bc;
    Vec3f be = b.hi - bc;
    Vec3f ad = Abs(d);
    Vec3f sum = ae + be;
    if (ad.x > sum.x || ad.y > sum.y || ad.z > sum.z) return false;
    Vec3f n = Abs(Cross(d, e));
    if (n.x > be.y * ae.z + be.z * ae.y || n.y > be.x * ae.z + be.z * ae.x) return false;
    return n.z <= be.x * ae.y + be.y * ae.x;
}
// Rectangle in x and z that cuts segments: one handler per pair of end point regions.
struct Rect {
    F32 x0, z0, x1, z1;
#ifndef TAK2_HOST
    typedef int (Rect::*Cut)(const Vec3f*, const Vec3f*, Vec3f*, Vec3f*);
#define CUT_CALL(r, m, a, b, c, d) ((r)->*m)(a, b, c, d)
#else
    struct Cut {    // the same pointer to member as it lies in guest memory
        S16 delta, index;
        GFN(int, fn, (char*, const Vec3f*, const Vec3f*, Vec3f*, Vec3f*));
        bool operator!() const { return index == 0; }
    };
#define CUT_CALL(r, m, a, b, c, d) (m).fn((char*)(r) + (m).delta, a, b, c, d)
#endif
    int Region(const Vec3f& p) const
    {
        int r = 0;
        if (p.x > x1) r = 2;
        else if (p.x > x0) r = 1;
        if (p.z > z1) r += 6;
        else if (p.z > z0) r += 3;
        return r;
    }
    int Clip(const Vec3f* p, const Vec3f* q, Vec3f* o1, Vec3f* o2);
};
extern Rect::Cut lbl_803A6C10[9][9];
inline int Rect::Clip(const Vec3f* p, const Vec3f* q, Vec3f* o1, Vec3f* o2)
{
    int a = Region(*p);
    int b = Region(*q);
    Cut m = lbl_803A6C10[a][b];
    if (!m) return 0;
    if (a < b) return CUT_CALL(this, m, p, q, o1, o2);
    return CUT_CALL(this, m, q, p, o2, o1);
}
struct Water {
    char pad[0x4c];
    Mtx44 inv;                  // +0x4c
    GP(Inst) inst;              // +0x8c
    GP(void) cells;
    S32 w, h;                   // +0x94
    F32 dx, dy, idx, idy;       // +0x9c
    Trash trash;                // +0xac
    char padb0[0x380 - 0xb0];
    Rect rect;                  // +0x380
    GP(Box) box;                // +0x390
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Segment against a flat water grid: box test, clip to the grid rectangle, then the cells the segment covers.
extern "C" int fn_802E359C(Water* self, Segment* seg, Hit* hit, Vec3f* flow)
{
    if (!Touches(*seg, *self->box)) return 0;
    PORT_TEMP0(Segment, s);
    s.a = self->inv.Point(seg->a);
    s.b = self->inv.Point(seg->b);
    float t;
    t = Self(s.a).y; Self(s.a).y = Self(s.a).z; Self(s.a).z = t;    // the grid lies in x and y
    t = s.b.y; s.b.y = s.b.z; s.b.z = t;
    PORT_TEMP0(Segment, c);
    if (!self->rect.Clip(&s.a, &s.b, &c.a, &c.b)) return 0;
    t = c.a.y; c.a.y = c.a.z; c.a.z = t;
    t = c.b.y; c.b.y = c.b.z; c.b.z = t;
    if (c.a.x > c.b.x) { t = c.a.x; c.a.x = c.b.x; c.b.x = t; }
    if (c.a.y > c.b.y) { t = c.a.y; c.a.y = c.b.y; c.b.y = t; }
    int x0 = (int)(c.a.x * self->idx);
    int x1 = (int)(c.b.x * self->idx);
    int y0 = (int)(c.a.y * self->idy);
    int y1 = (int)(c.b.y * self->idy);
    if (x0 > 0) x0--;
    if (x1 < self->w - 2) x1++;
    if (y0 > 0) y0--;
    if (y1 < self->h - 2) y1++;
    hit->obj = 0;
    hit->dist = 10000.0f;
    fn_802C0C7C(&self->trash);
    for (int j = y0; j <= y1; j++)
        for (int i = x0; i <= x1; i++)
            if (WaterMesh__IsPointInCell(self, &c, i, j, hit)) hit->obj = self;
    fn_802C0E3C(&self->trash);
    if (!hit->obj) return 0;
    hit->pos = self->inst->m.Point(hit->pos);
    hit->nrm = self->inst->m.Dir(hit->nrm);
    if (flow) Zero(*flow);
    return 1;
}
