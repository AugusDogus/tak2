// Sphere against an oriented box and against the terrain meshes.
#define OWNS_802304E4
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/pool.h"

extern "C" {
extern const F32 lbl_80406F90;          // sqrt(2)
extern char lbl_8037FDA0[];             // vtable of SphereMeshPair
extern char lbl_80344EA0[];             // vtable of PooledObject
int BoxToTerrain__Begin(BoxToTerrain* walk, TerrainMeshPart* part, MarkPool* pool);
}

static inline void CopySigns(Vec3f& p, const Vec3f& s)
{
    if (!(s.x >= 0.0f)) p.x = -p.x;
    if (!(s.y >= 0.0f)) p.y = -p.y;
    if (!(s.z >= 0.0f)) p.z = -p.z;
}
static inline Vec3f ToLocal(const ObbShape* box, const Vec3f& p) { return ObbShape::Rows(p - *box->pos, *box->rot); }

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
static inline MeshWalk* Walk(SphereMeshPair* pair) { return (MeshWalk*)&pair->walk; }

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

// Cross of math/geom.h with the products in local variables: the shared one gives other code in SphereMeshPair__Test.
static inline Vec3f EdgeCross(const Vec3f& a, const Vec3f& b)
{
    float x = a.y * b.z - b.y * a.z;
    float y = -(a.x * b.z - b.x * a.z);
    float z = a.x * b.y - b.x * a.y;
    Vec3f r;
    Self(r).Set(x, y, z);
    return r;
}
static inline void SetBounds(const SphereShape* s, BoxToTerrain& b, float scale)
{
    float r = s->radius * scale;
    b.min = s->center - r;
    b.max = s->center + r;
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
    if (!(self->done & 2)) {
        self->done |= 2;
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
    OFF(void*, self, 0x10) = lbl_8037FDA0;
    Release(self->walk.walk.found);
    MeshFaces& touching = self->touching;
    Delete(touching.edges);
    Delete(touching.vertices);
    Delete(touching.faces);
    OFF(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) delete (char*)self;
}

// Collects the triangles of the meshes that the sphere touches.
void SphereMeshPair__Test(SphereMeshPair* self)
{
    self->done |= 1;
    SetBounds(self->sphere, self->walk.walk, lbl_80406F90);
    if (Begin(self->touching, self->pool)) {
        if (Walk(self)->First(self->mesh)) {
            TerrainTriangle* t;
            while ((t = Walk(self)->Next())) {
                if (TouchesTriangle(self->sphere, t->Normal(), t->P0(), t->P1(), t->P2())) {
                    MeshFace* face = AddFace(self->touching);
                    if (face) face->triangle = t;
                }
            }
        }
    }
    End(self->touching);
    self->hit = self->touching.Count() > 0;
}
}
