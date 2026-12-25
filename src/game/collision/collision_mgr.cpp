// The collision world, CCollisionMgr: construction, the level's collision data and its sections, the collision layers.
#include "game/functions.h"
#include "game/collision.h"
#include "game/byte_order.h"
#include "game/entity.h"
#include "game/files.h"
#include "game/list.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/ring.h"
#include "game/inline/placement_new.h"

CCollisionMgr* gCollision = 0;
MarkPool* gCollisionPool = 0;       // the pool of gCollision

// ---- The pool ----

inline void MarkPool::Create(int n)
{
    if (base && owns) MemFree(base);
    base = (char*)MemAlloc(n, 8);
    key = 0;
    owns = 1;
    size = n;
    limit = n;
    Rewind();
}
inline void MarkPool::Destroy()
{
    while (root.next) root.next->Release();
    if (base && owns) MemFree(base);
    base = 0;
    size = 0;
    limit = 0;
    Rewind();
}
inline MarkPool::~MarkPool()
{
    Destroy();
    root.Release();
}

// ---- The quadtree of the entities ----

static inline const RectXZ& Self(const RectXZ& r) { return r; }
static inline void Exchange(F32& a, F32& b)
{
    float t = a;
    a = b;
    b = t;
}
// Moves every side out by k times the size.
static inline void Grow(RectXZ& r, float k)
{
    float x = (r.maxX - r.minX) * k;
    float z = (r.maxZ - r.minZ) * k;
    r.minX -= x;
    r.maxX += x;
    r.minZ -= z;
    r.maxZ += z;
}
static inline RectXZ GetArea(const CollisionBounds* bounds)
{
    RectXZ r(bounds->min.x, bounds->min.z, bounds->max.x, bounds->max.z);
    return r;
}

inline SpatialTree::SpatialTree(const RectXZ& area, float minSize) : nodePool(32, 32), entryPool(32, 64), all(64, 32), results(64, 64)
{
    for (int i = 0; i < 0; i++) results.Add(0);     // like the next variable it only takes room on the stack
    RectXZ r = area;
    RectXZ unused;
    r.Set(area.minX, area.minZ, area.maxX, area.maxZ);
    if (r.minX > r.maxX) Exchange(r.maxX, r.minX);
    if (Self(r).minZ > Self(r).maxZ) Exchange(r.maxZ, r.minZ);
    Rect__ExpandToSquare(&r);
    Grow(r, 0.5f);
    rect.Set(r.minX, r.minZ, r.maxX, r.maxZ);
    children[3] = 0;
    children[2] = 0;
    children[1] = 0;
    children[0] = 0;
    minArea = minSize * minSize;
}
inline void SpatialTreeRef::Create(const RectXZ& area) { if (!tree) tree = new SpatialTree(area, 1.0f); }

inline CCollisionMgr::CCollisionMgr(U32 layersOn) : terrain(&layers), statics(&layers)
{
    layers = layersOn;
    CCollisionMgr__ClearLayerCallback(this);
}
inline CCollisionMgr::~CCollisionMgr() {}

extern "C" {
// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants and strings. What the code
// did is a guess, here and in the other files of this unit.
void CCollisionMgr__Dropped1(char* path, const char* directory, const char* name)
{
    strcpy(path, directory);
    strcat(path, "\\");
    strcat(path, name);
}

// Only layer 0 is on at first.
CCollisionMgr* CCollisionMgr__ctor(CCollisionMgr* self) { return new (self) CCollisionMgr(1); }

// Destructor of CCollisionMgr.
void CCollisionMgr__dtor(CCollisionMgr* self, int flags)
{
    self->~CCollisionMgr();
    if (flags & 1) delete (char*)self;
}

// Loads the bounds of the level, sets up the pool and, the first time, the quadtree, and adds the level's own section, which has
// the id 0. Returns 0 if the file has no bounds.
int CCollisionMgr__Load(CCollisionMgr* self, DatabaseFile* file)
{
    S32 size;
    CollisionBounds* bounds = (CollisionBounds*)dblFindSection(kDataCollisionBounds, "1000", file, &size);
    self->bounds = bounds;
    if (!bounds || size == 0) return 0;
    Swap(bounds->version);
    Swap(bounds->min);
    Swap(bounds->max);
    Swap(bounds->count);
    for (int i = 0; i < bounds->count; i++) {
        CollisionBounds::Section* section = &bounds->sections[i];
        Swap(section->min);
        Swap(section->max);
        Swap(section->id);
    }
    self->pool.Create(0x1C000);
    self->statics.found.SetPool(&self->pool);
    self->entities.Create(GetArea(self->bounds));
    CCollisionMgr__AddSection(self, 0, file);
    CCollisionMgr__ClearLayerCallback(self);
    return 1;
}

// Frees the collision data of the level.
void CCollisionMgr__Unload(CCollisionMgr* self)
{
    self->terrain.mesh.meshes.DeleteAll();
    self->statics.parts.DeleteAll();
    self->entities.Clear();
    self->pool.Destroy();
    self->sections.DeleteAll();
}

// Loads the terrain mesh and the static boxes of a level section.
CollisionSection* CCollisionMgr__AddSection(CCollisionMgr* self, int id, DatabaseFile* file)
{
    CollisionSection* section = new CollisionSection;
    section->id = id;
    section->file = file;
    TerrainMesh* mesh = TerrainMesh__Load(file, self->terrain.mesh.layers);
    if (mesh) self->terrain.mesh.meshes.AddTail(mesh);
    section->mesh = mesh;
    TerrainQuadtree* boxes = TerrainQuadtree__Load(file, self->statics.layers);
    if (boxes) self->statics.parts.AddTail(boxes);
    section->boxes = boxes;
    self->sections.AddTail(section);
    return section;
}

// Removes a section and frees its collision data.
void CCollisionMgr__RemoveSection(CCollisionMgr* self, CollisionSection* section)
{
    if (section) {
        if (section->mesh) self->terrain.mesh.meshes.Delete(section->mesh);
        if (section->boxes) self->statics.parts.Delete(section->boxes);
        self->sections.Delete(section);
    }
}

// The area of the level on the ground plane, a large square if no level is loaded.
RectXZ CCollisionMgr__GetArea(CCollisionMgr* self)
{
    if (self->bounds) return GetArea(self->bounds);
    return RectXZ(-10000.0f, -10000.0f, 10000.0f, 10000.0f);
}

// Switches the meshes and static boxes of a layer on or off; 0 if there is no such layer.
int CCollisionMgr__SetLayer(CCollisionMgr* self, unsigned layer, int on)
{
    if (layer > 31) return 0;
    unsigned bit = 1u << layer;
    if (on) self->layers |= bit;
    else self->layers &= ~bit;
    if (self->onLayerChange) self->onLayerChange(layer, on, self->onLayerChangeArg);
    return 1;
}

// Removes the callback for changes of the layers.
void CCollisionMgr__ClearLayerCallback(CCollisionMgr* self)
{
    self->onLayerChange = 0;
    self->onLayerChangeArg = 0;
}
}
