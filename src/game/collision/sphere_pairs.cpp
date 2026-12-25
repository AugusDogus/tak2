// Sphere against an oriented box and against the terrain meshes.
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

extern "C" {
extern char SphereMeshPair__vtable[];             // vtable of SphereMeshPair
}

static inline void CopySigns(Vec3f& p, const Vec3f& s)
{
    if (!(s.x >= 0.0f)) p.x = -p.x;
    if (!(s.y >= 0.0f)) p.y = -p.y;
    if (!(s.z >= 0.0f)) p.z = -p.z;
}
static inline Vec3f ToLocal(const ObbShape* box, const Vec3f& p) { return ObbShape::Rows(p - *box->pos, *box->rot); }

static inline void SetBounds(const SphereShape* s, BoxToTerrain& b, float scale)
{
    float r = s->radius * scale;
    b.box.lo = s->center - r;
    b.box.hi = s->center + r;
}
// Whether the sphere touches the triangle with the normal n: first the distance of the plane, then edge by edge.
static inline int TouchesTriangle(const SphereShape* s, const Vec3f& n, const Vec3f& p0, const Vec3f& p1, const Vec3f& p2)
{
    Vec3f av = p0 - s->center;
    const Vec3f& a = av.Ref();
    float d = __builtin_fabsf(Dot(n, a));
    if (d > s->radius) return 0;
    Vec3f b = p1 - s->center;
    Vec3f e = b - a;
    float k = Dot(a, EdgeCross(n, e));
    if (!(k <= 0.0f)) {
        float rr = s->radius * s->radius;
        if ((!(Dot(a, e) < 0.0f) && Dot(a, a) > rr) || (!(Dot(b, e) > 0.0f) && Dot(b, b) > rr) || k * k > Dot(e, e) * (rr - d * d)) return 0;
        return 1;
    }
    Vec3f c = p2 - s->center;
    e = c - b;
    k = Dot(b, EdgeCross(n, e));
    if (!(k <= 0.0f)) {
        float rr = s->radius * s->radius;
        if ((!(Dot(b, e) < 0.0f) && Dot(b, b) > rr) || (!(Dot(c, e) > 0.0f) && Dot(c, c) > rr) || k * k > Dot(e, e) * (rr - d * d)) return 0;
        return 1;
    }
    e = a - c;
    k = Dot(c, EdgeCross(n, e));
    if (!(k <= 0.0f)) {
        float rr = s->radius * s->radius;
        if ((!(Dot(c, e) < 0.0f) && Dot(c, c) > rr) || (!(Dot(a, e) > 0.0f) && Dot(a, a) > rr) || k * k > Dot(e, e) * (rr - d * d)) return 0;
    }
    return 1;
}

extern "C" {
// Tests the sphere with the box once and sets point, the point of the box nearest to the centre.
int SphereObbPair__Test(SphereObbPair* self)
{
    if (!(self->done & SphereObbPair::kDoneBox)) {
        self->done |= SphereObbPair::kDoneBox;
        ObbShape* box = self->box;
        SphereShape* sphere = self->sphere;
        Vec3f center = ToLocal(box, sphere->center);
        self->inside = 0;
        Vec3f a = Abs(center);
        const Vec3f& half = box->box.hi;
        if (!(a.x <= half.x)) {
            if (!(a.y <= half.y)) {
                if (!(a.z <= half.z)) self->point = half;
                else self->point.Set(half.x, half.y, a.z);
            } else {
                if (!(a.z <= half.z)) self->point.Set(half.x, a.y, half.z);
                else self->point.Set(half.x, a.y, a.z);
            }
        } else {
            if (!(a.y <= half.y)) {
                if (!(a.z <= half.z)) self->point.Set(a.x, half.y, half.z);
                else self->point.Set(a.x, half.y, a.z);
            } else {
                if (!(a.z <= half.z)) self->point.Set(a.x, a.y, half.z);
                else {
                    self->point = a;
                    self->inside = 1;
                }
            }
        }
        self->hit = LenSq(a - self->point) <= self->sphere->radius * self->sphere->radius;
        if (self->hit) {
            CopySigns(self->point, center);
            self->point = self->point * *self->box->rot + *self->box->pos;
        }
    }
    return self->hit;
}

// Destructor of SphereMeshPair. It is not written as ~SphereMeshPair because an inline ~PooledObject, which it needs, would leave a
// second copy of that destructor in this file.
void SphereMeshPair__dtor(SphereMeshPair* self, int flags)
{
    OFF(void*, self, 0x10) = SphereMeshPair__vtable;
    self->walk.parts.walk.found.Release();
    MeshFaces& touching = self->touching;
    Delete(touching.edges);
    Delete(touching.vertices);
    Delete(touching.faces);
    OFF(void*, self, 0x10) = PooledObject__vtable;
    if (flags & 1) delete (char*)self;
}

// Collects the triangles of the meshes that the sphere touches.
void SphereMeshPair__Test(SphereMeshPair* self)
{
    self->done |= CollisionPair::kDoneTest;
    SetBounds(self->sphere, self->walk.parts.walk, kSqrt2);
    if (BeginFaces(self->touching, self->pool)) {
        if (self->walk.First(self->mesh)) {
            TerrainTriangle* t;
            while ((t = self->walk.Next())) {
                if (TouchesTriangle(self->sphere, t->Normal(), t->P0(), t->P1(), t->P2())) {
                    MeshFace* face = AddFace(self->touching);
                    if (face) face->triangle = t;
                }
            }
        }
    }
    EndFaces(self->touching);
    self->hit = self->touching.Count() > 0;
}
}
