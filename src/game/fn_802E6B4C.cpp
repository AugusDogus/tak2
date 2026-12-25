#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff: vfill=3 vargs=1
#include "math/vec.h"
#include "game/vtab.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
template <class T> static inline T Max(T a, T b) { if (a > b) return a; return b; }
template <class T> static inline T Min(T a, T b) { if (a < b) return a; return b; }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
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
struct Path {
    char pad[0x14];
    virtual void p0();
    virtual Vec3f Point(float t);
    virtual void p2();
    virtual float Nearest(Vec3f v);
    VS4(f)
    virtual Vec3f Other(float t);
};
struct Segment { Vec3f a, b; };
struct Box { Vec3f lo, hi; };
struct Water;
struct Hit { Vec3f pos, nrm; GP(Water) obj; F32 dist; };
struct Inst { char pad[0x10]; Mtx44 m; };
struct Trash { S32 x; };
extern "C" {
float fn_8026BB1C(Path*);
void fn_802C0C7C(Trash*);
void fn_802C0E3C(Trash*);
int fn_802E3DA4(Water*, Segment*, int, int, Hit*);
}
struct Water {
    char pad[0x4c];
    Mtx44 inv;
    GP(Inst) inst;
    GP(void) cells;
    S32 w, h;
    char pad9c[0xac - 0x9c];
    Trash trash;
    char padb0[0x390 - 0xb0];
    GP(Box) box;
    char pad394[0x3b8 - 0x394];
    GP(Path) left;
    GP(Path) right;
};
static inline Vec3f At8(Path* p, float t) { return p->Other(t * fn_8026BB1C(p)); }
static inline Vec3f At1(Path* p, float t) { return p->Point(t * fn_8026BB1C(p)); }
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
// Segment against the water sheet between two paths: box test, then the grid cells in the range the segment covers.
extern "C" int fn_802E6B4C(Water* self, Segment* seg, Hit* hit, Vec3f* out)
{
    if (!Touches(*seg, *self->box)) return 0;
    PORT_TEMP0(Segment, s);
    s.a = self->inv.Point(seg->a);
    s.b = self->inv.Point(seg->b);
    Vec3f p0 = seg->a;
    Vec3f p1 = seg->b;
    int x0 = 0;
    int x1 = self->w - 2;
    Vec3f hi = Max(Abs(seg->a), Abs(seg->b));
    p0.y = Neg(hi).y;
    p1.y = hi.y;
    float kl = 1.0f / fn_8026BB1C(self->left);
    float kr = 1.0f / fn_8026BB1C(self->right);
    float l0 = self->left->Nearest(p0) * kl;
    float r0 = self->right->Nearest(p0) * kr;
    float l1 = self->left->Nearest(p1) * kl;
    float r1 = self->right->Nearest(p1) * kr;
    float t0 = Min(l0, r0);
    float t1 = Max(l1, r1);
    int y0 = (int)((float)(self->h - 1) * t0);
    int y1 = (int)((float)(self->h - 1) * t1);
    y0 = Max(0, y0);
    y1 = Min(self->h - 2, y1);
    hit->obj = 0;
    hit->dist = 10000.0f;
    fn_802C0C7C(&self->trash);
    for (int j = y0; j <= y1; j++) {
        for (int i = x0; i <= x1; i++) {
            if (fn_802E3DA4(self, &s, i, j, hit)) {
                hit->obj = self;
                j = y1;
                i = x1;
            }
        }
    }
    fn_802C0E3C(&self->trash);
    if (!hit->obj) return 0;
    hit->pos = self->inst->m.Point(hit->pos);
    hit->nrm = self->inst->m.Dir(hit->nrm);
    if (out) {
        float tl = (l0 + l1) * 0.5f;
        float tr = (r0 + r1) * 0.5f;
        Vec3f a = At8(self->left, tl);
        Vec3f b = At8(self->right, tr);
        Vec3f c = At1(self->left, tl);
        Vec3f d = At1(self->right, tr);
        Vec3f e = d - c;
        Vec3f n = Unit(e);
        float t = Dot(n, hit->pos - c) / Dot(n, e);
        *out = a + (b - a) * t;
    }
    return 1;
}
