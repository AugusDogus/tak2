// Debug drawing of a ray that hit the terrain meshes: the outlines of all triangles on its way.
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

static inline bool Start(RayMeshPair* pair, const Vec3f& a, const Vec3f& b)
{
    pair->walk.SetSegment(a, b);
    return pair->walk.First(pair->mesh);
}
static inline bool HitPlane(const RayShape* ray, Vec3f n, const Vec3f& p, F32* t, Vec3f* pos)
{
    if (!ray->HitPlane(n, p, t)) return false;
    *pos = ray->start + ray->dir * *t;
    return true;
}

// Draws every triangle that the ray crosses, not only the kept hit.
extern "C" void RayMeshPair__DebugDraw(RayMeshPair* self)
{
    if (!Start(self, self->ray->At(self->ray->t0), self->ray->At(self->ray->t1))) return;
    HitEdges drawn;
    MeshShape__BeginHitEdges(self->mesh, self->pool, &drawn);
    TerrainTriangle* triangle;
    while ((triangle = self->walk.Next()) != 0) {
        F32 t;
        Vec3f pos;
        if (HitPlane(self->ray, triangle->Normal(), triangle->P0(), &t, &pos) && TerrainTriangle__ContainsPoint(triangle, &pos)) {
            if (!MeshShape__SetHitTriangleEdges(self->mesh, triangle, &drawn)) return;
        }
    }
    MeshShape__EndHitEdges(self->mesh, &drawn);
}
