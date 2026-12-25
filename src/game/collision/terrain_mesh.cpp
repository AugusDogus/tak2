// Terrain meshes: loading, the table of the registered corner arrays, a point in a triangle, and the debug drawing of hit triangles.
#define OWNS_802355B8
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"

// Vtable 0x8037FBC8, see game/collision.h for the other arrays of this kind.
extern template struct PooledArray<Segment>;

// The edges of the triangles that a ray hit, each edge once (descriptive name).
struct HitEdges {
    GP(MarkPool) pool;
    GP(PooledArray<Segment>) edges;
};

extern "C" {
extern const S32 lbl_803A81D4[];        // debug colours of the normals
extern const S32 lbl_803A81E4[];        // debug colours of the edges

void DebugDraw__Line(const Vec3f* a, const Vec3f* b, int color) asm("DebugDraw__Line_801BDA74");

void TerrainMeshPart__Init(TerrainMeshPart* self, int layer, TerrainPartHeader* header);
TerrainMesh* TerrainMesh__Construct(TerrainMesh* self, U32* layers, U32* sizes, char* data, void* level);
int MeshShape__AddHitEdge(MeshShape* mesh, const Vec3f* a, const Vec3f* b, HitEdges* out);
unsigned char TerrainMesh__RegisterPart(Vec3f* corners, Vec3f* colors);
int TerrainMesh__UnregisterPart(unsigned char slot);
void* fn_802378C0(void* list);
void fn_802378D4(void* list, TerrainTriangle* triangles, int count);
void TerrainTriangle__SetPart(TerrainTriangle* self, unsigned char part);
}

// The files are little-endian.
static inline F32 Swap(F32 in)
{
    F32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline S32 Swap(S32 in)
{
    S32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline U32 Swap(U32 in)
{
    U32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline U16 Swap(U16 in)
{
    U16 out;
    char* i = (char*)&in + 1;
    char* o = Bytes(out);
    o[0] = *i;
    o[1] = *(char*)&in;
    return out;
}
static inline void Swap(Vec3f& v)
{
    v.x = Swap(v.x);
    v.y = Swap(v.y);
    v.z = Swap(v.z);
}
static inline void Load(TerrainTriangle& t, unsigned char part)
{
    t.corner0 = Swap(t.corner0);
    t.corner1 = Swap(t.corner1);
    Swap(t.normal);
    t.material = Swap(t.material);
    TerrainTriangle__SetPart(&t, part);
}
static inline void SetTriangles(TriangleStamp& stamp, TerrainTriangle* triangles, int count)
{
    stamp.current = 0;
    stamp.triangles = triangles;
    stamp.count = count;
}

static inline PooledArray<Segment>* NewArray(MarkPool* pool)
{
    if (pool) return new (pool) PooledArray<Segment>(pool);
    return new PooledArray<Segment>(5);
}
static inline void Delete(PooledArray<Segment>* array)
{
    if (array) PoolDelete(array);
}
static inline int Same(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

extern "C" {
TerrainMeshPart* TerrainMeshPart__Construct(TerrainMeshPart* self)
{
    SetTriangles(self->stamp, 0, 0);
    fn_802378C0(&self->allTriangles);
    self->layer = 0;
    self->header = 0;
    self->corners = 0;
    self->slot = 0;
    self->triangles = 0;
    self->root = 0;
    return self;
}

// Initialises the part of one layer: converts the data in place and points the part at it: header, corners, colours, triangles, octree.
void TerrainMeshPart__Init(TerrainMeshPart* self, int layer, TerrainPartHeader* header)
{
    self->layer = layer;
    self->header = header;
    header->version = Swap(header->version);
    Swap(header->min);
    Swap(header->max);
    Swap(header->cube.center);
    header->cube.half = Swap(header->cube.half);
    header->triangleCount = Swap(header->triangleCount);
    header->depth = Swap(header->depth);
    header->cornerCount = Swap(header->cornerCount);
    header->colorCount = Swap(header->colorCount);
    self->corners = self->header->Corners();
    self->colors = self->corners + self->header->cornerCount;
    self->triangles = (TerrainTriangle*)(self->colors + self->header->colorCount);
    for (unsigned i = 0; i < self->header->cornerCount; i++) Swap(self->corners[i]);
    for (unsigned i = 0; i < self->header->colorCount; i++) Swap(self->colors[i]);
    self->slot = TerrainMesh__RegisterPart(self->corners, self->colors);
    for (int i = 0; i < self->header->triangleCount; i++) Load(self->triangles[i], self->slot);
    self->root = (OctreeNode*)(self->triangles + self->header->triangleCount);
    OctreeNode__Load(self->root, (unsigned)header);
    SetTriangles(self->stamp, self->triangles, self->header->triangleCount);
    fn_802378D4(&self->allTriangles, self->triangles, self->header->triangleCount);
}

// Destructor of a part.
int TerrainMeshPart__Destroy(TerrainMeshPart* self) { return TerrainMesh__UnregisterPart(self->slot); }

// Loads the collision mesh of a level file; 0 if it has none. The data starts with the sizes of the 32 layers.
TerrainMesh* TerrainMesh__Load(void* level, U32* layers)
{
    int size;
    U32* sizes = (U32*)dblFindSection(640, "1000", level, (int)&size);
    if (!sizes || !size) return 0;
    for (int i = 0; i < 32; i++) sizes[i] = Swap(sizes[i]);
    return TerrainMesh__Construct((TerrainMesh*)operator new(sizeof(TerrainMesh)), layers, sizes, (char*)(sizes + 32), level);
}

// Makes a part for every layer that has data.
TerrainMesh* TerrainMesh__Construct(TerrainMesh* self, U32* layers, U32* sizes, char* data, void* level)
{
    self->layers = layers;
    TerrainMeshPart* part = self->parts;
    for (int left = 31; left != -1; left--) TerrainMeshPart__Construct(part++);
    self->count = 0;
    for (int i = 0; i < 32; i++) {
        if (sizes[i] != 0) {
            TerrainMeshPart__Init(&self->parts[self->count], 1 << i, (TerrainPartHeader*)data);
            data += sizes[i];
            self->count++;
        }
    }
    return self;
}
}

TerrainMesh::~TerrainMesh()
{
    for (int i = 0; i < count; i++) TerrainMeshPart__Destroy(&parts[i]);
}

extern "C" {
// Starts an empty list of edges.
void MeshShape__BeginHitEdges(MeshShape* mesh, MarkPool* pool, HitEdges* out)
{
    out->pool = pool;
    out->edges = 0;
}

// Makes the list new with the three edges of the triangle, which are also drawn; 0 if there is no memory.
int MeshShape__SetHitTriangleEdges(MeshShape* mesh, TerrainTriangle* triangle, HitEdges* out)
{
    Delete(out->edges);
    out->edges = NewArray(out->pool);
    if (!out->edges) return 0;
    out->edges->count = 0;
    if (!MeshShape__AddHitEdge(mesh, &triangle->P0(), &triangle->P1(), out) || !MeshShape__AddHitEdge(mesh, &triangle->P1(), &triangle->P2(), out) ||
        !MeshShape__AddHitEdge(mesh, &triangle->P2(), &triangle->P0(), out)) {
        Delete(out->edges);
        out->edges = 0;
        return 0;
    }
    return 1;
}

// Deletes the list of edges.
void MeshShape__EndHitEdges(MeshShape* mesh, HitEdges* out) { Delete(out->edges); }

// Adds the edge a-b and draws it, unless it is in the list in either direction; 0 if there is no memory.
int MeshShape__AddHitEdge(MeshShape* mesh, const Vec3f* a, const Vec3f* b, HitEdges* out)
{
    for (int i = 0; i < out->edges->Count(); i++) {
        if (Same(*a, (*out->edges)[i].a) && Same(*b, (*out->edges)[i].b)) return 1;
        if (Same(*b, (*out->edges)[i].a) && Same(*a, (*out->edges)[i].b)) return 1;
    }
    Segment* edge = out->edges->Alloc(1);
    if (!edge) return 0;
    edge->a = *a;
    edge->b = *b;
    DebugDraw__Line(a, b, 1);
    return 1;
}

// Draws the recorded triangles: the edges, and the normal at the centre.
void MeshShape__DebugDrawTriangles(MeshShape* mesh)
{
    for (unsigned i = 0; i < mesh->drawnCount; i++) {
        TerrainTriangle* t = mesh->drawn[i].triangle;
        unsigned colors = mesh->drawn[i].colors;
        DebugDraw__Line(&t->P0(), &t->P1(), lbl_803A81E4[(colors >> 2) & 3]);
        DebugDraw__Line(&t->P1(), &t->P2(), lbl_803A81E4[(colors >> 4) & 3]);
        DebugDraw__Line(&t->P2(), &t->P0(), lbl_803A81E4[(colors >> 6) & 3]);
        Vec3f center = (t->P0() + t->P1() + t->P2()) * (1.0f / 3.0f);
        Vec3f normal = t->Normal();
        DebugDraw__Vector(&center, &normal, lbl_803A81D4[colors & 3], 0.75f);
    }
}

// Whether p, a point in the plane of the triangle, is inside it: compares the signed areas of the parts.
int TerrainTriangle__ContainsPoint(TerrainTriangle* self, const Vec3f* p)
{
    Vec3f& a = self->P0();
    Vec3f& b = self->P1();
    Vec3f& c = self->P2();
    Vec3f ap = *p - a;
    Vec3f ab = b - a;
    Vec3f n = self->Normal();
    float d1 = Dot(n, Cross(ab, ap));
    if (d1 < 0.0f) return 0;
    Vec3f ac = c - a;
    float d2 = Dot(n, Cross(ap, ac));
    return d2 >= 0.0f && d1 + d2 <= Dot(n, Cross(ab, ac));
}

// Puts the arrays of a part into the first free slot; returns its number, also 0 if all are taken.
unsigned char TerrainMesh__RegisterPart(Vec3f* corners, Vec3f* colors)
{
    for (int i = 0; i < 256; i++) {
        if (lbl_803A81F4[i] == 0) {
            lbl_803A81F4[i] = corners;
            lbl_803A85F4[i] = colors;
            unsigned char slot = i;
            return slot;
        }
    }
    return 0;
}

// Frees the slot; 0 if it was free.
int TerrainMesh__UnregisterPart(unsigned char slot)
{
    if (!lbl_803A81F4[slot]) return 0;
    lbl_803A81F4[slot] = 0;
    lbl_803A85F4[slot] = 0;
    return 1;
}
}
