// Sphere against an oriented box and against the terrain meshes.
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

extern "C" {
extern const U32 kSphereObbTested;
const U32 kSphereObbSpheres = SphereObbPair::kDoneSpheres;
const U32 kSphereObbTested = SphereObbPair::kDoneBox;
const U32 kSphereMeshTested = CollisionPair::kDoneTest;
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

// Tests the sphere with the box once and sets point, the point of the box nearest to the centre. If they do not touch it stays in the frame
// of the box, without its signs.
int SphereObbPair::Test()
{
    if (!(done & SphereObbPair::kDoneBox)) {
        done |= SphereObbPair::kDoneBox;
        ObbShape* box = this->box;
        SphereShape* sphere = this->sphere;
        Vec3f center = ToLocal(box, sphere->center);
        inside = 0;
        Vec3f a = Abs(center);
        const Vec3f& half = box->box.hi;
        if (!(a.x <= half.x)) {
            if (!(a.y <= half.y)) {
                if (!(a.z <= half.z)) point = half;
                else point.Set(half.x, half.y, a.z);
            } else {
                if (!(a.z <= half.z)) point.Set(half.x, a.y, half.z);
                else point.Set(half.x, a.y, a.z);
            }
        } else {
            if (!(a.y <= half.y)) {
                if (!(a.z <= half.z)) point.Set(a.x, half.y, half.z);
                else point.Set(a.x, half.y, a.z);
            } else {
                if (!(a.z <= half.z)) point.Set(a.x, a.y, half.z);
                else {
                    point = a;
                    inside = 1;
                }
            }
        }
        hit = LenSq(a - point) <= this->sphere->radius * this->sphere->radius;
        if (hit) {
            CopySigns(point, center);
            point = point * *this->box->rot + *this->box->pos;
        }
    }
    return hit;
}

SphereMeshPair::~SphereMeshPair()
{
    walk.parts.walk.found.Release();
    Delete(touching);
}

// Collects the triangles of the meshes that the sphere touches.
void SphereMeshPair::Test()
{
    done |= CollisionPair::kDoneTest;
    SetBounds(sphere, walk.parts.walk, kSqrt2);
    if (BeginFaces(touching, pool)) {
        if (walk.First(mesh)) {
            TerrainTriangle* t;
            while ((t = walk.Next())) {
                if (TouchesTriangle(sphere, t->Normal(), t->P0(), t->P1(), t->P2())) {
                    MeshFace* face = AddFace(touching);
                    if (face) face->triangle = t;
                }
            }
        }
    }
    EndFaces(touching);
    hit = touching.Count() > 0;
}
