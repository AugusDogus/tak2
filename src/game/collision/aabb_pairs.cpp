// Axis-aligned box against an oriented box and against the terrain meshes.
#define OWNS_8021912C
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/pool.h"

extern "C" {
extern char lbl_8037FE90[];             // vtable of AabbMeshPair
extern char lbl_80344EA0[];             // vtable of PooledObject
}

// The triangles found by a walk, see game/collision.h.
static inline int Count(const TriangleCells& found) { return found.count; }
static inline void Release(TriangleCells& found)
{
    if (found.pool && found.lock) found.pool->Unlock(found.lock);
    found.lock = 0;
}
// The next triangle without this stamp, 0 at the end.
static inline TerrainTriangle* NextTriangle(TriangleCells& found, int stamp)
{
    while (found.cell != Count(found)) {
        if (found.triangle == found.At(found.cell).count) {
            found.cell++;
            if (found.cell == found.count) {
                Release(found);
                return 0;
            }
            found.triangle = 0;
        }
        TerrainTriangle* t = found.At(found.cell).triangles[found.triangle++];
        if (t->stamp != stamp) {
            t->stamp = stamp;
            return t;
        }
    }
    Release(found);
    return 0;
}

// The parts of one mesh, then the meshes one after the other. BoxTerrainWalk seen from partMesh.
struct PartWalk {
    GP(TerrainMesh) mesh;
    GP(MarkPool) pool;
    S32 part;
    BoxToTerrain walk;

    static int Active(TerrainMesh* mesh, TerrainMeshPart* p)
    {
        int r = 1;
        if (!(p->layer & *mesh->layers)) r = 0;
        return r;
    }
    // mesh->parts[i].stamp.current; the code only comes out right with one offset from the mesh.
    static int Stamp(TerrainMesh* mesh, int i) { return OFF(S32, (TerrainMeshPart*)mesh + i, 0x20); }
    int First(TerrainMesh* m)
    {
        mesh = m;
        for (part = 0; part < mesh->count; part++) {
            TerrainMeshPart* p = &mesh->parts[part];
            if (Active(mesh, p) && BoxToTerrain__Begin(&walk, p, pool)) return 1;
        }
        return 0;
    }
    TerrainTriangle* Get(int stamp) { return NextTriangle(walk.found, stamp); }
    TerrainTriangle* Next()
    {
        TerrainTriangle* t = Get(Stamp(mesh, part));
        if (t) return t;
        for (part++; part < mesh->count; part++) {
            TerrainMeshPart* p = &mesh->parts[part];
            if (Active(mesh, p) && BoxToTerrain__Begin(&walk, p, pool) && (t = Get(p->stamp.current))) return t;
        }
        return 0;
    }
};
struct MeshWalk {
    GP(TerrainMesh) mesh;
    PartWalk parts;

    int First(MeshShape* shape)
    {
        for (mesh = shape->meshes.head; mesh; mesh = mesh->next)
            if (parts.First(mesh)) break;
        return mesh != 0;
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
SIZE_CHECK(MeshWalk, sizeof(BoxTerrainWalk));
static inline MeshWalk* Walk(AabbMeshPair* pair) { return (MeshWalk*)&pair->walk; }

template <class T> static inline PooledArray<T>* NewArray(PooledArray<T>*, MarkPool* pool)
{
    if (pool) return new (pool) PooledArray<T>(pool);
    return new PooledArray<T>(5);
}
template <class T> static inline void Delete(PooledArray<T>* array)
{
    if (array) PoolDelete(array);
}
// Starts a list of faces; 0 if there is no memory.
static inline int Begin(MeshFaces& m, MarkPool* pool)
{
    Delete(m.edges);
    Delete(m.vertices);
    Delete(m.faces);
    m.pool = pool;
    m.vertices = 0;
    m.edges = 0;
    m.faces = NewArray((PooledArray<MeshFace>*)0, pool);
    if (!m.faces) return 0;
    m.open = 1;
    return 1;
}
static inline MeshFace* AddFace(MeshFaces& m) { return m.faces->Alloc(1); }
// Ends the list and makes room for the vertices and edges, three for each face.
static inline void End(MeshFaces& m)
{
    if (m.open) {
        int n = m.faces->count;
        if (n <= 0) {
            Delete(m.faces);
            m.faces = 0;
        } else {
            n = n * 3;
            m.vertices = NewArray((PooledArray<MeshVertex>*)0, m.pool);
            if (m.vertices && !m.vertices->Reserve(n)) {
                Delete(m.vertices);
                m.vertices = 0;
            }
            m.edges = NewArray((PooledArray<MeshEdge>*)0, m.pool);
            if (m.edges && !m.edges->Reserve(n)) {
                Delete(m.edges);
                m.edges = 0;
            }
        }
        m.open = 0;
    }
}

// Half size h of the first box plus the reach of the half sizes e of the second along one axis.
static inline float Reach(float h, const Vec3f& e, float a, float b, float c) { return h + e.x * a + e.y * b + e.z * c; }

// Cross of math/geom.h with the products in local variables: the shared one gives other code in AabbMeshPair__Test.
static inline Vec3f EdgeCross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = Y(a) * Z(b) - Y(b) * Z(a);
    float y = -(X(a) * Z(b) - X(b) * Z(a));
    float z = X(a) * Y(b) - X(b) * Y(a);
    Self(r).Set(x, y, z);
    return r;
}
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
    if (self->done & 1) return self->hit;
    self->done |= 1;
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
    OFF(void*, self, 0x10) = lbl_8037FE90;
    Release(self->walk.walk.found);
    MeshFaces& touching = self->touching;
    Delete(touching.edges);
    Delete(touching.vertices);
    Delete(touching.faces);
    OFF(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) delete (char*)self;
}

// Collects the triangles of the meshes that touch the box.
void AabbMeshPair__Test(AabbMeshPair* self)
{
    self->done |= 1;
    ((Aabb*)&self->walk.walk.min)->Set(self->box->box.lo, self->box->box.hi);
    if (Begin(self->touching, self->pool)) {
        if (Walk(self)->First(self->mesh)) {
            while (TerrainTriangle* t = Walk(self)->Next()) {
                Vec3f n = t->Normal();
                if (TouchesTriangle(self->box->box, t->P0(), t->P1(), t->P2(), n)) {
                    MeshFace* face = AddFace(self->touching);
                    if (face) face->triangle = t;
                }
            }
        }
    }
    End(self->touching);
    self->hit = self->touching.Count() > 0;
}

// Debug display: tests the box if that has not been done and draws the edges of the triangles it touches.
void AabbMeshPair__DebugDraw(AabbMeshPair* self)
{
    if (self->done & 1) {  // the inverted test gives other code
    } else {
        AabbMeshPair__Test(self);
    }
    MeshFaces__DebugDrawEdges(&self->touching, 1);
}
}
