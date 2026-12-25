// The collision world, CCollisionMgr: construction, the level's collision data and its sections, the collision layers.
#define OWNS_8021912C
#include "game/functions.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/files.h"
#include "game/list.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/ring.h"

struct CollisionWorld;

extern "C" {
CollisionBounds* LoadSection(int id, const char* type, DatabaseFile* file, S32* size) asm("dblFindSection");

CollisionSection* CCollisionMgr__AddSection(CollisionWorld* self, int id, int file);
void CCollisionMgr__ClearLayerCallback(CCollisionMgr* self);
}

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

static inline void SetRect(RectXZ& r, float minX, float minZ, float maxX, float maxZ)
{
    r.minX = minX;
    r.minZ = minZ;
    r.maxX = maxX;
    r.maxZ = maxZ;
}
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
// RectXZ with a constructor.
struct GroundRect : RectXZ {
    GroundRect(float x0, float z0, float x1, float z1)
    {
        minX = x0;
        minZ = z0;
        maxX = x1;
        maxZ = z1;
    }
};
static inline GroundRect GetArea(const CollisionBounds* bounds)
{
    GroundRect r(bounds->min.x, bounds->min.z, bounds->max.x, bounds->max.z);
    return r;
}

// SpatialNode with a list that does not own the entries.
struct EntityTreeRoot {
    RectXZ rect;
    List<SpatialEntry> entries;
    GP(SpatialNode) children[4];

    EntityTreeRoot() : entries(0) {}
};
// SpatialTree with its constructor and destructor.
struct EntityTree {
    EntityTreeRoot root;
    NodePool<SpatialNode> nodePool;
    NodePool<SpatialEntry> entryPool;
    RingRef<SpatialEntry> all;
    F32 minArea;
    Array<GP(CStageEntity)> results;

    // The tree covers a square with twice the side of the area. minSize: side of the smallest node that is divided.
    EntityTree(const RectXZ& area, float minSize) : nodePool(32, 32), entryPool(32, 64), all(64, 32), results(64, 64)
    {
        for (int i = 0; i < 0; i++) results.Add(0);  // like the next variable it only takes room on the stack
        RectXZ r = area;
        RectXZ unused;
        SetRect(r, area.minX, area.minZ, area.maxX, area.maxZ);
        if (r.minX > r.maxX) Exchange(r.maxX, r.minX);
        if (Self(r).minZ > Self(r).maxZ) Exchange(r.maxZ, r.minZ);
        Rect__ExpandToSquare(&r);
        Grow(r, 0.5f);
        SetRect(root.rect, r.minX, r.minZ, r.maxX, r.maxZ);
        root.children[3] = 0;
        root.children[2] = 0;
        root.children[1] = 0;
        root.children[0] = 0;
        minArea = minSize * minSize;
    }
    ~EntityTree() {}
};
SIZE_CHECK(EntityTree, sizeof(SpatialTree));

struct EntityTreeRef {
    GP(EntityTree) tree;

    EntityTreeRef() { tree = 0; }
    void Create(const RectXZ& area) { if (!tree) tree = new EntityTree(area, 1.0f); }
    void Clear()
    {
        delete tree;
        tree = 0;
    }
    ~EntityTreeRef() { Clear(); }
};

// ---- The two entities of the static world ----

// CStageEntity with a constructor that clears the layers with Clear: the ones in game/entity.h give other code here.
class StageEntityBase {
public:
    TypeId type;
    Flags category;
    Flags includeMask, includeLacking;
    Flags excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;

    StageEntityBase(const TypeId& id)
    {
        type.value = id.value;
        type.mask = id.mask;
        type.childMask = id.childMask;
        type.childShift = id.childShift;
        category.Clear();
        includeMask.Clear();
        includeLacking.Clear();
        excludeMask.Clear();
        excludeLacking.Clear();
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    // The entity has one shape for all others.
    void SetShape(CollisionShape* s)
    {
        shape = s;
        ignoreActor = 0;
        selectShape = 0;
    }
    virtual int StageEntity_v00(StageVolume* out);
    virtual CollisionInterface* StageEntity_v01(CStageEntity* other);
    virtual int StageEntity_v02(Contact* contact);
    virtual void StageEntity_v03(Contact* contact);
    virtual const char* GetTypeName();
    virtual void StageEntity_v05(char* text);
};
SIZE_CHECK(StageEntityBase, sizeof(CStageEntity));

// MeshShape, but the type is set before the members.
struct TypedShape : CollisionShape {
    TypedShape(int t) { type = t; }
};
struct TerrainShape : TypedShape {
    GP(U32) layers;                 // 0x04: CCollisionMgr::layers
    List<TerrainMesh> meshes;       // 0x08
    DrawnTriangle drawn[0x200];     // 0x18
    U32 drawnCount;                 // 0x1018

    TerrainShape(U32* l) : TypedShape(kShapeMesh), layers(l) { drawnCount = 0; }
};
SIZE_CHECK(TerrainShape, sizeof(MeshShape));

// CStageTerrain with its shape.
class TerrainEntity : public StageEntityBase {
public:
    TerrainShape mesh;              // 0x34

    TerrainEntity(U32* layers) : StageEntityBase(kClass_Terrain[0]), mesh(layers)
    {
        category |= kLayer80000000;
        SetShape(&mesh);
    }
    virtual void StageEntity_v03(Contact* contact);
    virtual const char* GetTypeName();
};

// The shape node that gives out the static boxes found for an entity.
class FoundBoxes : public CollisionInterface {
public:
    GP(MarkPool) pool;                          // 0x04
    GP(PooledArray<GP(StaticBox)>) boxes;       // 0x08
    S32 current;                                // 0x0C: -1 before the first box

    FoundBoxes() { boxes = 0; }
    void SetPool(MarkPool* p) { pool = p; }
    virtual void* CollisionInterface_v00();
    virtual CollisionInterface* CollisionInterface_v03();
};
SIZE_CHECK(FoundBoxes, 0x10);

// CStageStatic with its members.
class StaticEntity : public StageEntityBase, public CollisionInterface {
public:
    GP(U32) layers;                 // 0x38: CCollisionMgr::layers
    List<TerrainQuadtree> parts;    // 0x3C
    FoundBoxes found;               // 0x4C

    StaticEntity(U32* l) : StageEntityBase(kClass_40000000[0]), layers(l)
    {
        category |= kLayer40000000;
        found.SetPool(0);
    }
    ~StaticEntity() {}
    virtual CollisionInterface* StageEntity_v01(CStageEntity* other);
    virtual int StageEntity_v02(Contact* contact);
    virtual void StageEntity_v03(Contact* contact);
    virtual const char* GetTypeName();
    virtual void* CollisionInterface_v00();
    virtual CollisionInterface* CollisionInterface_v03();
};
SIZE_CHECK(StaticEntity, sizeof(CStageStatic));

// ---- The collision world ----

// CCollisionMgr with members that construct and destroy themselves.
struct CollisionWorld {
    GP(CollisionBounds) bounds;
    MarkPool pool;                  // 0x04
    TerrainEntity terrain;          // 0x38
    StaticEntity statics;           // 0x1088
    EntityTreeRef entities;         // 0x10E4
    List<CollisionSection> sections;    // 0x10E8
    U32 layers;                     // 0x10F8
    CCollisionMgr::LayerFunc onLayerChange; // 0x10FC
    GP(void) onLayerChangeArg;      // 0x1100

    CollisionWorld() : terrain(&layers), statics(&layers)
    {
        layers = 1;
        CCollisionMgr__ClearLayerCallback((CCollisionMgr*)this);
    }
    ~CollisionWorld() {}
    void* operator new(unsigned, void* at) { return at; }
};
SIZE_CHECK(CollisionWorld, sizeof(CCollisionMgr));
OFFSET_CHECK(CollisionWorld, statics, 0x1088);
OFFSET_CHECK(CollisionWorld, sections, 0x10E8);

// The files are little-endian.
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
static inline void SwapAt(S32& v) { v = Swap(v); }
static inline void SwapAt(Vec3f& v)
{
    v.x = Swap(v.x);
    v.y = Swap(v.y);
    v.z = Swap(v.z);
}

extern "C" {
// Only layer 0 is on at first.
CollisionWorld* CCollisionMgr__ctor(CollisionWorld* self) { return new (self) CollisionWorld; }

// Destructor of CCollisionMgr.
void CCollisionMgr__dtor(CollisionWorld* self, int flags)
{
    self->~CollisionWorld();
    if (flags & 1) delete (char*)self;
}

// Loads the bounds of the level, sets up the pool and, the first time, the quadtree, and adds the level's own section, which has
// the id 0. Returns 0 if the file has no bounds.
int CCollisionMgr__Load(CollisionWorld* self, DatabaseFile* file)
{
    S32 size;
    CollisionBounds* bounds = LoadSection(0x283, "1000", file, &size);
    self->bounds = bounds;
    if (!bounds || size == 0) return 0;
    SwapAt(bounds->version);
    SwapAt(bounds->min);
    SwapAt(bounds->max);
    SwapAt(bounds->count);
    for (int i = 0; i < bounds->count; i++) {
        CollisionBounds::Section* section = &bounds->sections[i];
        SwapAt(section->min);
        SwapAt(section->max);
        SwapAt(section->id);
    }
    self->pool.Create(0x1C000);
    self->statics.found.SetPool(&self->pool);
    self->entities.Create(GetArea(self->bounds));
    CCollisionMgr__AddSection(self, 0, (int)file);
    CCollisionMgr__ClearLayerCallback((CCollisionMgr*)self);
    return 1;
}

// Frees the collision data of the level.
void CCollisionMgr__Unload(CollisionWorld* self)
{
    self->terrain.mesh.meshes.DeleteAll();
    self->statics.parts.DeleteAll();
    self->entities.Clear();
    self->pool.Destroy();
    self->sections.DeleteAll();
}

// Loads the terrain mesh and the static boxes of a level section.
CollisionSection* CCollisionMgr__AddSection(CollisionWorld* self, int id, int file)
{
    CollisionSection* section = new CollisionSection;
    section->id = id;
    section->file = file;
    TerrainMesh* mesh = (TerrainMesh*)TerrainMesh__Load(file, (int)self->terrain.mesh.layers);
    if (mesh) self->terrain.mesh.meshes.AddTail(mesh);
    section->mesh = mesh;
    TerrainQuadtree* boxes = (TerrainQuadtree*)TerrainQuadtree__Load(file, (int)self->statics.layers);
    if (boxes) self->statics.parts.AddTail(boxes);
    section->boxes = boxes;
    self->sections.AddTail(section);
    return section;
}

// Removes a section and frees its collision data.
void CCollisionMgr__RemoveSection(CollisionWorld* self, CollisionSection* section)
{
    if (section) {
        if (section->mesh) self->terrain.mesh.meshes.Delete(section->mesh);
        if (section->boxes) self->statics.parts.Delete(section->boxes);
        self->sections.Delete(section);
    }
}

// The area of the level on the ground plane, a large square if no level is loaded.
GroundRect CCollisionMgr__GetArea(CCollisionMgr* self)
{
    if (self->bounds) return GetArea(self->bounds);
    return GroundRect(-10000.0f, -10000.0f, 10000.0f, 10000.0f);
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
