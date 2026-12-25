// Debug drawing of a ray that hit the terrain meshes: the outlines of all triangles on its way.
#define OWNS_80228C34
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"

// The edges drawn so far, so that none is drawn twice.
struct DrawnEdges {
    GP(MarkPool) pool;
    GP(void) edges;
};

// LineTerrainWalk seen from partMesh: the triangles of one mesh, part after part.
struct LinePartWalk {
    GP(MarkPool) pool;
    GP(TerrainMesh) mesh;
    S32 part;
    LineToTerrain walk;

    static int Stamp(const TerrainMeshPart& p) { return p.stamp.current; }
    bool First(TerrainMesh* m)
    {
        mesh = m;
        part = 0;
        while (part < mesh->count) {
            TerrainMeshPart* p = &mesh->parts[part];
            if (mesh->Active(*p) && LineToTerrain__Begin(&walk, p, (int)pool)) return true;
            part++;
        }
        return false;
    }
    TerrainTriangle* Next()
    {
        TerrainTriangle* t = (TerrainTriangle*)LineToTerrain__Next(&walk, Stamp(mesh->parts[part]));
        if (t) return t;
        while (++part < mesh->count) {
            TerrainMeshPart* p = &mesh->parts[part];
            if (mesh->Active(*p) && LineToTerrain__Begin(&walk, p, (int)pool)) {
                t = (TerrainTriangle*)LineToTerrain__Next(&walk, p->stamp.current);
                if (t) return t;
            }
        }
        return 0;
    }
};
// All meshes, one after the other.
struct LineMeshWalk {
    GP(TerrainMesh) mesh;
    LinePartWalk parts;

    bool Valid() const { return mesh != 0; }
    void SetSegment(const Vec3f& a, const Vec3f& b) { ((Segment*)&parts.walk.from)->Set(a, b); }
    bool First(MeshShape* shape)
    {
        mesh = shape->meshes.head;
        while (mesh) {
            if (parts.First(mesh)) break;
            mesh = mesh->next;
        }
        return Valid();
    }
    TerrainTriangle* Next()
    {
        TerrainTriangle* t = parts.Next();
        while (!t) {
            mesh = mesh->next;
            if (!mesh) break;
            if (parts.First(mesh)) t = parts.Next();
        }
        return t;
    }
};
SIZE_CHECK(LineMeshWalk, sizeof(LineTerrainWalk));
static inline LineMeshWalk* Walk(RayMeshPair* pair) { return (LineMeshWalk*)&pair->walk; }

static inline bool Start(RayMeshPair* pair, const Vec3f& a, const Vec3f& b)
{
    Walk(pair)->SetSegment(a, b);
    return Walk(pair)->First(pair->mesh);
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
    DrawnEdges drawn;
    MeshShape__BeginHitEdges(self->mesh, self->pool, &drawn);
    TerrainTriangle* triangle;
    while ((triangle = Walk(self)->Next()) != 0) {
        F32 t;
        Vec3f pos;
        if (HitPlane(self->ray, triangle->Normal(), triangle->P0(), &t, &pos) && TerrainTriangle__ContainsPoint(triangle, &pos)) {
            if (!MeshShape__SetHitTriangleEdges(self->mesh, triangle, &drawn)) return;
        }
    }
    MeshShape__EndHitEdges(self->mesh, &drawn);
}
