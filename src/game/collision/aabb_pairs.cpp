// Axis-aligned box against an oriented box and against the terrain meshes.
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

extern "C" {
extern char AabbMeshPair__vtable[];             // vtable of AabbMeshPair
}

// Half size h of the first box plus the reach of the half sizes e of the second along one axis.
static inline float Reach(float h, const Vec3f& e, float a, float b, float c) { return h + e.x * a + e.y * b + e.z * c; }

// Whether the projections p and q of a triangle lie on opposite sides of the interval -r..r.
#define APART(p, q, r) (((p) > (r) && (q) < -(r)) || ((p) < -(r) && (q) > (r)))
// Separating axis test of the box and the triangle with the normal n: the axes of the box, the normal, then the cross
// products of the axes with each edge.
static inline bool TouchesTriangle(const Aabb& box, const Vec3f& p0, const Vec3f& p1, const Vec3f& p2, const Vec3f& n)
{
    if (p0.x > box.Hi().x && p1.x > box.Hi().x && p2.x > box.Hi().x) return false;
    if (p0.x < box.Lo().x && p1.x < box.Lo().x && p2.x < box.Lo().x) return false;
    if (p0.y > box.Hi().y && p1.y > box.Hi().y && p2.y > box.Hi().y) return false;
    if (p0.y < box.Lo().y && p1.y < box.Lo().y && p2.y < box.Lo().y) return false;
    if (p0.z > box.Hi().z && p1.z > box.Hi().z && p2.z > box.Hi().z) return false;
    if (p0.z < box.Lo().z && p1.z < box.Lo().z && p2.z < box.Lo().z) return false;
    Vec3f center = (box.Lo() + box.Hi()) * 0.5f;
    Vec3f half = (box.Hi() - box.Lo()) * 0.5f;
    Vec3f v0 = p0 - center.Ref();
    Vec3f v1 = p1 - center.Ref();
    Vec3f v2 = p2 - center.Ref();
    if (__builtin_fabsf(Dot(n, v0)) > Dot(half, Abs(n))) return false;
    Vec3f c0 = EdgeCross(v1, v0);
    Vec3f c1 = EdgeCross(v2, v1);
    Vec3f c2 = EdgeCross(v0, v2);
    Vec3f edge = Abs(v1 - v0);
    Vec3f other = c1 + c2;
    float r = half.y * edge.z + half.z * edge.y + 1e-4f;
    if (APART(c0.x, other.x, r)) return false;
    r = half.x * edge.z + half.z * edge.x + 1e-4f;
    if (APART(c0.y, other.y, r)) return false;
    r = half.x * edge.y + half.y * edge.x + 1e-4f;
    if (APART(c0.z, other.z, r)) return false;
    edge = Abs(v2 - v1);
    other = c0 + c2;
    r = half.y * edge.z + half.z * edge.y + 1e-4f;
    if (APART(c1.x, other.x, r)) return false;
    r = half.x * edge.z + half.z * edge.x + 1e-4f;
    if (APART(c1.y, other.y, r)) return false;
    r = half.x * edge.y + half.y * edge.x + 1e-4f;
    if (APART(c1.z, other.z, r)) return false;
    edge = Abs(v0 - v2);
    other = c0 + c1;
    r = half.y * edge.z + half.z * edge.y + 1e-4f;
    if (APART(c2.x, other.x, r)) return false;
    r = half.x * edge.z + half.z * edge.x + 1e-4f;
    if (APART(c2.y, other.y, r)) return false;
    r = half.x * edge.y + half.y * edge.x + 1e-4f;
    if (APART(c2.z, other.z, r)) return false;
    return true;
}

extern "C" {
// Separating axis test of the two boxes, done once: the axes of the first box, of the second, then their cross products.
int AabbObbPair__Test(AabbObbPair* self)
{
    if (self->done & CollisionPair::kDoneTest) return self->hit;
    self->done |= CollisionPair::kDoneTest;
    self->hit = 0;
    const Aabb* box = &self->aabb->box;
    Vec3f half = (box->hi - box->Lo()) * 0.5f;
    const ObbShape* obb = self->obb;
    const Mtx33& R = *obb->rot;
    Vec3f t = *obb->pos - (box->hi + box->lo) * 0.5f;
    const Vec3f& a = half;  // the code needs both names
    const Vec3f& e = obb->Half();
    Mtx33 A;                // the absolute values of R
    A.m[0] = __builtin_fabsf(R.m[0]);
    A.m[3] = __builtin_fabsf(R.m[3]);
    A.m[6] = __builtin_fabsf(R.m[6]);
    if (Reach(a.x, e, A.m[0], A.m[3], A.m[6]) < __builtin_fabsf(t.x)) return 0;
    A.m[1] = __builtin_fabsf(R.m[1]);
    A.m[4] = __builtin_fabsf(R.m[4]);
    A.m[7] = __builtin_fabsf(R.m[7]);
    if (Reach(a.y, e, A.m[1], A.m[4], A.m[7]) < __builtin_fabsf(t.y)) return 0;
    A.m[2] = __builtin_fabsf(R.m[2]);
    A.m[5] = __builtin_fabsf(R.m[5]);
    A.m[8] = __builtin_fabsf(R.m[8]);
    if (Reach(a.z, e, A.m[2], A.m[5], A.m[8]) < __builtin_fabsf(t.z)) return 0;
    if (half.x * A.m[0] + a.y * A.m[1] + a.z * A.m[2] + e.x < __builtin_fabsf(t.x * R.m[0] + t.y * R.m[1] + t.z * R.m[2])) return 0;
    if (half.x * A.m[3] + a.y * A.m[4] + a.z * A.m[5] + e.y < __builtin_fabsf(t.x * R.m[3] + t.y * R.m[4] + t.z * R.m[5])) return 0;
    if (half.x * A.m[6] + a.y * A.m[7] + a.z * A.m[8] + e.z < __builtin_fabsf(t.x * R.m[6] + t.y * R.m[7] + t.z * R.m[8])) return 0;
    if (a.y * A.m[2] + a.z * A.m[1] + e.y * A.m[6] + e.z * A.m[3] < __builtin_fabsf(t.z * R.m[1] - t.y * R.m[2])) return 0;
    if (a.y * A.m[5] + a.z * A.m[4] + e.x * A.m[6] + e.z * A.m[0] < __builtin_fabsf(t.z * R.m[4] - t.y * R.m[5])) return 0;
    if (a.y * A.m[8] + a.z * A.m[7] + e.x * A.m[3] + e.y * A.m[0] < __builtin_fabsf(t.z * R.m[7] - t.y * R.m[8])) return 0;
    if (half.x * A.m[2] + a.z * A.m[0] + e.y * A.m[7] + e.z * A.m[4] < __builtin_fabsf(t.x * R.m[2] - t.z * R.m[0])) return 0;
    if (half.x * A.m[5] + a.z * A.m[3] + e.x * A.m[7] + e.z * A.m[1] < __builtin_fabsf(t.x * R.m[5] - t.z * R.m[3])) return 0;
    if (half.x * A.m[8] + a.z * A.m[6] + e.x * A.m[4] + e.y * A.m[1] < __builtin_fabsf(t.x * R.m[8] - t.z * R.m[6])) return 0;
    if (half.x * A.m[1] + a.y * A.m[0] + e.y * A.m[8] + e.z * A.m[5] < __builtin_fabsf(t.y * R.m[0] - t.x * R.m[1])) return 0;
    if (half.x * A.m[4] + a.y * A.m[3] + e.x * A.m[8] + e.z * A.m[2] < __builtin_fabsf(t.y * R.m[3] - t.x * R.m[4])) return 0;
    if (half.x * A.m[7] + a.y * A.m[6] + e.x * A.m[5] + e.y * A.m[2] < __builtin_fabsf(t.y * R.m[6] - t.x * R.m[7])) return 0;
    self->hit = 1;
    return 1;
}

// Destructor of AabbMeshPair. It is not written as ~AabbMeshPair because an inline ~PooledObject, which it needs, would leave a
// second copy of that destructor in this file.
void AabbMeshPair__dtor(AabbMeshPair* self, int flags)
{
    OFF(void*, self, 0x10) = AabbMeshPair__vtable;
    self->walk.parts.walk.found.Release();
    MeshFaces& touching = self->touching;
    Delete(touching.edges);
    Delete(touching.vertices);
    Delete(touching.faces);
    OFF(void*, self, 0x10) = PooledObject__vtable;
    if (flags & 1) delete (char*)self;
}

// Collects the triangles of the meshes that touch the box.
void AabbMeshPair__Test(AabbMeshPair* self)
{
    self->done |= CollisionPair::kDoneTest;
    self->walk.parts.walk.box.Set(self->box->box.lo, self->box->box.hi);
    if (BeginFaces(self->touching, self->pool)) {
        if (self->walk.First(self->mesh)) {
            while (TerrainTriangle* t = self->walk.Next()) {
                Vec3f n = t->Normal();
                if (TouchesTriangle(self->box->box, t->P0(), t->P1(), t->P2(), n)) {
                    MeshFace* face = AddFace(self->touching);
                    if (face) face->triangle = t;
                }
            }
        }
    }
    EndFaces(self->touching);
    self->hit = self->touching.Count() > 0;
}

// Debug display: tests the box if that has not been done and draws the edges of the triangles it touches.
void AabbMeshPair__DebugDraw(AabbMeshPair* self)
{
    if (self->done & CollisionPair::kDoneTest) {  // the inverted test gives other code
    } else {
        AabbMeshPair__Test(self);
    }
    MeshFaces__DebugDrawEdges(&self->touching, 1);
}
}
