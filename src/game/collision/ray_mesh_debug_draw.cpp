// Debug drawing of a ray that hit the terrain meshes: the outlines of all triangles on its way.
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

static inline bool HitPlaneAt(const RayShape* ray, Vec3f n, const Vec3f& p, F32* t, Vec3f* pos)
{
    if (!ray->HitPlane(n, p, t)) return false;
    *pos = ray->start + ray->dir * *t;
    return true;
}

// Draws every triangle that the ray crosses, not only the kept hit.
void RayMeshPair::DebugDraw()
{
    if (!Start(this, ray->At(ray->t0), ray->At(ray->t1))) return;
    HitEdges drawn;
    MeshShape__BeginHitEdges(mesh, pool, &drawn);
    TerrainTriangle* triangle;
    while ((triangle = walk.Next()) != 0) {
        F32 t;
        Vec3f pos;
        if (HitPlaneAt(ray, triangle->Normal(), triangle->P0(), &t, &pos) && TerrainTriangle__ContainsPoint(triangle, &pos)) {
            if (!MeshShape__SetHitTriangleEdges(mesh, triangle, &drawn)) return;
        }
    }
    MeshShape__EndHitEdges(mesh, &drawn);
}
