#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H
// The pairs of shapes that are tested, contacts, the static world, zones, surfaces. The units have the vtables of the classes in the opposite
// order of their definitions.
#include "game/collision_shapes.h"

// ---- Contacts ----

struct PooledListChunk;

// Two entities that touch, with their touching shapes, vtable 0x8037FE78.
struct Contact : PooledObject {
    GP(CStageEntity) a;         // 0x14: the entity that asked
    GP(CStageEntity) b;         // 0x18
    GP(Touch) touches;          // 0x1C
    GP(PooledListChunk) list;   // 0x20
    GP(Contact) prev;           // 0x24
    GP(Contact) next;           // 0x28
    GP(Contact) chain;          // 0x2C: next contact of the same two entities (ProtagonistSubgroup__ChainPairContacts)
    S32 owned;                  // 0x30: deleted with the list

    Contact(MarkPool* p) : PooledObject(p)
    {
        a = 0;
        b = 0;
        touches = 0;
        list = 0;
        prev = 0;
        next = 0;
        owned = 0;
    }
    void Add(Touch* t, int own);
    void SetChain(Contact* c) { chain = c; }
    Contact* Chain() const { return chain; }
    virtual ~Contact();         // 0x80237ED8

    // The first contact of a query result.
    static Contact* First(const PooledListChunk* list);
};
SIZE_CHECK(Contact, 0x34);
OFFSET_CHECK(Contact, touches, 0x1C);
OFFSET_CHECK(Contact, next, 0x28);
OFFSET_CHECK(Contact, owned, 0x30);

// Two shapes that touch, vtable 0x8037FE60. Holds the pair.
struct Touch : PooledObject {
    GP(CollisionShape) a;       // 0x14
    GP(CollisionShape) b;       // 0x18: of the static boxes a StaticBox
    GP(CollisionPair) pair;     // 0x1C
    GP(Contact) contact;        // 0x20
    GP(Touch) prev;             // 0x24
    GP(Touch) next;             // 0x28
    S32 ownsPair;               // 0x2C
    S32 owned;                  // 0x30: deleted with the contact

    Touch(MarkPool* p, CollisionShape* x, CollisionShape* y, CollisionPair* q, int own) : PooledObject(p)
    {
        a = x;
        b = y;
        pair = q;
        contact = 0;
        prev = 0;
        next = 0;
        ownsPair = own;
        owned = 0;
    }
    bool Is(const CollisionPair* p) const { return pair == p; }
    virtual ~Touch();           // 0x80237DAC
};
SIZE_CHECK(Touch, 0x34);
OFFSET_CHECK(Touch, pair, 0x1C);
OFFSET_CHECK(Touch, owned, 0x30);

inline void Contact::Add(Touch* t, int own)
{
    Touch* h = touches;
    t->contact = this;
    t->prev = 0;
    t->next = h;
    t->owned = own;
    touches = t;
}
// One of the two points where a ray crosses a surface.
struct RayCrossing {
    S32 face;                   // face of the box: axis * 2 + side
    F32 t;
};

// Ray with the terrain meshes, vtable 0x8037A2E0.
struct RayMeshPair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(MeshShape) mesh;         // 0x1C
    TriangleHit current;        // 0x20
    TriangleHit best;           // 0x34: the kept hit, no triangle if there is none
    GP(PooledArray<TriangleHit>) hits;  // 0x48: all hits, only with kRayAll
    LineTerrainWalk walk;       // 0x4C
    GP(CollisionPair) prevHit;  // 0x7E8: RayShape::hit before this pair
    F32 prevLimit;              // 0x7EC: limit of the ray before this pair

    RayMeshPair(MarkPool* p, RayShape* r, MeshShape* m) : CollisionPair(p, kPairRayMesh), ray(r), mesh(m)
    {
        walk.parts.pool = p;
        best.triangle = 0;
        hits = 0;
    }
    int Test();
    TriangleHit* Best() { if (!best.triangle) return 0; return &best; }
    const TriangleHit* Best() const { if (!best.triangle) return 0; return &best; }
    void DebugDraw();
    virtual ~RayMeshPair();     // 0x801C1554
};
SIZE_CHECK(RayMeshPair, 0x7F0);
OFFSET_CHECK(RayMeshPair, best, 0x34);
OFFSET_CHECK(RayMeshPair, walk, 0x4C);
OFFSET_CHECK(RayMeshPair, prevHit, 0x7E8);

typedef PooledArray<TriangleHit> TriangleHitArray;
SIZE_CHECK(TriangleHitArray, 0x24);

// Ray with oriented box, vtable 0x8037FE18.
struct RayObbPair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(ObbShape) box;           // 0x1C
    U32 done;                   // 0x20: kDone
    S32 hit;                    // 0x24
    S32 entered, left;          // 0x28: the entry and the exit count for this ray
    RayCrossing entry, exit;    // 0x30
    Vec3f entryPos, entryNormal;    // 0x40
    Vec3f exitPos, exitNormal;  // 0x58
    S32 linked;                 // 0x70: this pair is or was RayShape::hit
    GP(CollisionPair) prevHit;  // 0x74
    F32 prevLimit;              // 0x78
    Vec3f pos, normal;          // 0x7C

    enum { kDoneEntryPos = 2, kDoneEntryNormal = 4, kDoneExitPos = 8, kDoneExitNormal = 0x10 };

    // Takes the pair out of the ray, if it is the kept hit: the ray gets back the hit and the limit from before it.
    static void Unlink(RayShape* ray, void* pair, CollisionPair* prev, float limit)
    {
        if (ray->active && pair == ray->hit) {
            ray->hit = prev;
            ray->SetLimit(limit);
        }
    }
    void Unlink() { if (linked) Unlink(ray, this, prevHit, prevLimit); }
    RayObbPair() : CollisionPair(0, kPairRayObb) { ray = 0; box = 0; linked = 0; done = 0; }
    RayObbPair(MarkPool* p, RayShape* r, ObbShape* b) : CollisionPair(p, kPairRayObb), ray(r), box(b) { linked = 0; done = 0; }
    void Set(RayShape* r, ObbShape* b) { Unlink(); box = b; linked = 0; done = 0; ray = r; }
    void Test();
    virtual ~RayObbPair();      // 0x80237B44
};
SIZE_CHECK(RayObbPair, 0x94);
OFFSET_CHECK(RayObbPair, linked, 0x70);
OFFSET_CHECK(RayObbPair, pos, 0x7C);

// Ray with axis-aligned box, vtable 0x8037FE00.
struct RayAabbPair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(AabbShape) box;          // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    S32 entered, left;          // 0x28
    RayCrossing entry, exit;    // 0x30
    Vec3f entryPos, exitPos;    // 0x40
    S32 linked;                 // 0x58
    GP(CollisionPair) prevHit;  // 0x5C
    F32 prevLimit;              // 0x60
    Vec3f pos, normal;          // 0x64

    RayAabbPair(MarkPool* p, RayShape* r, AabbShape* b) : CollisionPair(p, kPairRayAabb), ray(r), box(b) { linked = 0; done = 0; }
    void Test();
    virtual ~RayAabbPair();     // 0x80237C00
};
SIZE_CHECK(RayAabbPair, 0x7C);
OFFSET_CHECK(RayAabbPair, linked, 0x58);
OFFSET_CHECK(RayAabbPair, pos, 0x64);

// Ray with sphere, vtable 0x8037FDE8.
struct RaySpherePair : CollisionPair {
    GP(RayShape) ray;           // 0x18
    GP(SphereShape) sphere;     // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    S32 farCounts, nearCounts;  // 0x28
    F32 farT, nearT;            // 0x30
    char unk_38[0x30];
    S32 linked;                 // 0x68
    GP(CollisionPair) prevHit;  // 0x6C
    F32 prevLimit;              // 0x70
    Vec3f pos, normal;          // 0x74

    RaySpherePair(MarkPool* p, RayShape* r, SphereShape* s) : CollisionPair(p, kPairRaySphere), ray(r), sphere(s) { linked = 0; done = 0; }
    void Test();
    virtual ~RaySpherePair();   // 0x80237CBC
};
SIZE_CHECK(RaySpherePair, 0x8C);
OFFSET_CHECK(RaySpherePair, linked, 0x68);
OFFSET_CHECK(RaySpherePair, pos, 0x74);

#include "game/aabb_pairs.h"

// Polygon in which a plane cuts a box. It always has six corners; where the cut has fewer, two of them are at the same place.
struct PlaneCut {
    Vec3f v[6];
    U8 valid;                   // 0x48: one bit for each corner that is set
    U8 fresh;                   // 0x49: the same without the copies of a neighbour

    // Inline in collision/obb_mesh_pair.cpp
    void Mark(U8 b);
    void SolveX(int i, U8 b, float x, float y, float z, const Vec3f& n);
    void SolveY(int i, U8 b, float y, float x, float z, const Vec3f& n);
    void SolveZ(int i, U8 b, float z, float x, float y, const Vec3f& n);
    int Cut(const ObbShape* box, const Vec3f& n, const Vec3f& p);
};
SIZE_CHECK(PlaneCut, 0x4C);

// Cursor over the contact points of an ObbMeshPair: triangle by triangle, corner by corner of the cut (for ObbMeshPair__FirstContactPoint
// and ObbMeshPair__NextContactPoint).
struct ContactCursor {
    S32 face;
    PlaneCut cut;               // 0x04
    S32 axis;                   // 0x50: largest component of the normal; the test in the triangle leaves it out
    S32 corner;                 // 0x54: 0: the cut of this face is not made yet

    // Inline in collision/obb_mesh_pair.cpp
    void SetAxis(const Vec3f& normal);
    int InTriangle(const MeshFace* f);
};
SIZE_CHECK(ContactCursor, 0x58);
OFFSET_CHECK(ContactCursor, corner, 0x54);

// Oriented box with the terrain meshes, vtable 0x8037FDD0.
struct ObbMeshPair : CollisionPair {
    GP(ObbShape) box;           // 0x18
    GP(MeshShape) mesh;         // 0x1C
    U32 done;                   // 0x20: kDone
    S32 hit;                    // 0x24
    MeshFaces touching;         // 0x28
    BoxTerrainWalk walk;        // 0x40
    Vec3f normalSum;            // 0x80
    char unk_8C[0x1C];
    GP(PooledArray<Vec3f>) crossings;   // 0xA8: edges of the mesh with faces of the box
    GP(PooledArray<Vec3f>) inner;       // 0xAC: vertices of the mesh in the box

    enum { kDoneNormalSum = 2, kDoneCrossings = 8, kDoneInner = 0x10 };

    ObbMeshPair(MarkPool* p, ObbShape* b, MeshShape* m) : CollisionPair(p, kPairObbMesh), box(b), mesh(m)
    {
        walk.parts.pool = p;
        crossings = 0;
        inner = 0;
        done = 0;
    }
    int Test();
    void DebugDraw();
    virtual ~ObbMeshPair();     // 0x8022B6A4
};
SIZE_CHECK(ObbMeshPair, 0xB0);
OFFSET_CHECK(ObbMeshPair, normalSum, 0x80);
OFFSET_CHECK(ObbMeshPair, crossings, 0xA8);

// Two oriented boxes, vtable 0x803736A8.
struct ObbObbPair : CollisionPair {
    GP(ObbShape) a;             // 0x18
    GP(ObbShape) b;             // 0x1C
    U32 done;                   // 0x20: kDone
    S32 spheresHit;             // 0x24: the bounding spheres touch
    S32 hit;                    // 0x28
    F32 depth[15];              // 0x2C: overlap on the axes of a, of b and on their cross products
    Vec3f axis;                 // 0x68
    Mtx44 relative;             // 0x74: frame of a in the frame of b
    S32 count;                  // 0xB4
    S32 keys[48];               // 0xB8: axis * 2 + side of the face that cut the edge, | kFaceOfB
    Vec3f points[48];           // 0x178
    Vec3f pushAxis;             // 0x3B8: from the faces that were cut
    S32 fit;                    // 0x3C4
    Vec3f pos;                  // 0x3C8
    Vec3f normal;               // 0x3D4

    enum { kFaceOfB = 8 };      // bit of a key
    enum { kDoneSpheres = 1, kDoneBoxes = 2, kDoneRelative = 8, kDonePoints = 0x10, kDoneAxis = 0x20, kDoneNormal = 0x40 };

    ObbObbPair(MarkPool* p, ObbShape* x, ObbShape* y) : CollisionPair(p, kPairObbObb), a(x), b(y) { done = 0; }
    ObbObbPair(ObbShape* x, ObbShape* y) : CollisionPair(kPairObbObb), a(x), b(y) { done = 0; }
    int Test();
    // the destructor that the compiler makes: 0x80181448
};
SIZE_CHECK(ObbObbPair, 0x3E0);
OFFSET_CHECK(ObbObbPair, relative, 0x74);
OFFSET_CHECK(ObbObbPair, points, 0x178);
OFFSET_CHECK(ObbObbPair, fit, 0x3C4);

// Sphere with the terrain meshes, vtable 0x8037FDA0.
struct SphereMeshPair : CollisionPair {
    GP(SphereShape) sphere;     // 0x18
    GP(MeshShape) mesh;         // 0x1C
    U32 done;                   // 0x20: kDoneTest
    S32 hit;                    // 0x24
    MeshFaces touching;         // 0x28
    BoxTerrainWalk walk;        // 0x40

    SphereMeshPair(MarkPool* p, SphereShape* b, MeshShape* m) : CollisionPair(p, kPairSphereMesh), sphere(b), mesh(m) { walk.parts.pool = p; done = 0; }
    void Test();
    virtual ~SphereMeshPair();  // 0x802331F0
};
SIZE_CHECK(SphereMeshPair, 0x80);

// Sphere with oriented box, vtable 0x8037FD88.
struct SphereObbPair : CollisionPair {
    GP(SphereShape) sphere;     // 0x18
    GP(ObbShape) box;           // 0x1C
    U32 done;                   // 0x20: kDone
    S32 spheresHit;             // 0x24
    S32 hit;                    // 0x28
    S32 inside;                 // 0x2C: the centre is in the box
    Vec3f point;                // 0x30: point of the box nearest to the centre

    enum { kDoneSpheres = 1, kDoneBox = 2 };

    SphereObbPair(MarkPool* p, SphereShape* s, ObbShape* b) : CollisionPair(p, kPairSphereObb), sphere(s), box(b) { done = 0; }
    int Test();
    virtual ~SphereObbPair();   // 0x80237D78
};
SIZE_CHECK(SphereObbPair, 0x3C);
OFFSET_CHECK(SphereObbPair, point, 0x30);

// Point and normal of the hit that a ray kept; 0 if its mode does not keep one.
inline int GetHitPos(const RayShape& ray, Vec3f& out)
{
    if (!ray.KeepsHit()) return 0;
    const CollisionPair* p = ray.hit;
    switch (p->kind) {
    case kPairRayMesh: out = ((const RayMeshPair*)p)->Best()->pos; break;
    case kPairRayObb: out = ((const RayObbPair*)p)->pos; break;
    case kPairRayAabb: out = ((const RayAabbPair*)p)->pos; break;
    default: return 0;
    }
    return 1;
}
inline int GetHitNormal(const RayShape& ray, Vec3f& out)
{
    if (!ray.KeepsHit()) return 0;
    const CollisionPair* p = ray.hit;
    switch (p->kind) {
    case kPairRayMesh: out = ((const RayMeshPair*)p)->Best()->triangle->Normal(); break;
    case kPairRayObb: out = ((const RayObbPair*)p)->normal; break;
    case kPairRayAabb: out = ((const RayAabbPair*)p)->normal; break;
    default: return 0;
    }
    return 1;
}

// ---- Pairs on the stack ----

extern "C" {
extern char PooledObject__vtable[];             // vtable of PooledObject
extern char ObbObbPair__vtable[];             // vtable of ObbObbPair
}

// Base of the pairs that a test makes on the stack. Their destructor is inline; the virtual one of the classes above would be a call.
struct StackPooledObject {
    GP(MarkPool) pool;
    S32 prev, self, end;
    GP(char) vtable;            // 0x10

    StackPooledObject(MarkPool* p) { vtable = PooledObject__vtable; pool = p; }
    ~StackPooledObject() { vtable = PooledObject__vtable; }
};

// ObbObbPair on the stack.
struct StackObbObbPairBase : StackPooledObject {
    S32 kind;                   // 0x14
    GP(ObbShape) a;             // 0x18
    GP(ObbShape) b;             // 0x1C

    StackObbObbPairBase(MarkPool* p, int k, ObbShape* x, ObbShape* y) : StackPooledObject(p) { kind = k; vtable = ObbObbPair__vtable; a = x; b = y; }
};
struct StackObbObbPair : StackObbObbPairBase {
    U32 done;                   // 0x20
    S32 spheresHit;             // 0x24
    S32 hit;                    // 0x28
    char unk_2C[0x14C];
    Vec3f points[48];           // 0x178: as an array, because its construction leaves a loop
    char unk_3B8[0x28];

    StackObbObbPair(ObbShape* x, ObbShape* y) : StackObbObbPairBase(0, kPairObbObb, x, y) { done = 0; }
    ObbObbPair* Pair() { return (ObbObbPair*)(void*)this; }
    int Test() { return Pair()->Test(); }
};
SIZE_CHECK(StackObbObbPair, sizeof(ObbObbPair));
OFFSET_CHECK(StackObbObbPair, points, 0x178);

// ---- Quadtree of the moving entities ----

struct SpatialNode;

// Entry of an entity in the quadtree. It stays in the tree as long as the entity is on the stage.
struct SpatialEntry {
    RectXZ rect;
    GP(SpatialNode) node;       // 0x10
    GP(CStageEntity) entity;    // 0x14
    GP(SpatialEntry) prev;      // 0x18
    GP(SpatialEntry) next;      // 0x1C

    SpatialEntry(CStageEntity* e);  // inline in game/spatial_tree.h
};
SIZE_CHECK(SpatialEntry, 0x20);

// Node of the quadtree.
struct SpatialNode {
    RectXZ rect;
    List<SpatialEntry> entries;     // 0x10
    GP(SpatialNode) children[4];    // 0x20

    SpatialNode() : entries(0) {}   // the list does not own the entries
    // Adds the entities of this node and the nodes below it whose rectangles overlap r.
    void Collect(Array<GP(CStageEntity)>* out, RectXZ* r)
    {
        if (rect.Overlaps(r)) {
            for (SpatialEntry* e = entries.head; e; e = e->next) out->Add(e->entity);
            if (children[0]) ((SpatialNode*)children[0])->Collect(out, r);
            if (children[1]) ((SpatialNode*)children[1])->Collect(out, r);
            if (children[2]) ((SpatialNode*)children[2])->Collect(out, r);
            if (children[3]) ((SpatialNode*)children[3])->Collect(out, r);
        }
    }
};
SIZE_CHECK(SpatialNode, 0x30);

// Quadtree over the ground plane (named after SpatialTree__CollectEntriesOverlappingBounds).
struct SpatialTree : SpatialNode {
    NodePool<SpatialNode> nodePool;     // 0x30
    NodePool<SpatialEntry> entryPool;   // 0x40
    RingRef<SpatialEntry> all;          // 0x50
    F32 minArea;                        // 0x58: smaller nodes are not divided
    Array<GP(CStageEntity)> results;    // 0x5C: of the last search

    // The tree covers a square with twice the side of the area. minSize: side of the smallest node that is divided.
    SpatialTree(const RectXZ& area, float minSize);     // inline in collision/collision_mgr.cpp
    ~SpatialTree() {}
};
SIZE_CHECK(SpatialTree, 0x74);
OFFSET_CHECK(SpatialTree, all, 0x50);
OFFSET_CHECK(SpatialTree, results, 0x5C);

// ---- The static world ----

// The terrain meshes as an entity (type string "Terrain", the class name is descriptive), vtable 0x8037FD48. Its one shape is the mesh.
class CStageTerrain : public CStageEntity {
public:
    MeshShape mesh;                 // 0x34

    CStageTerrain(U32* layers) : CStageEntity(kClass_Terrain[0]), mesh(layers)
    {
        category |= kLayerTerrain;
        shape = &mesh;
        ignoreActor = 0;
        selectShape = 0;
    }
    virtual void DebugDraw(Contact* contact);                     // slot 3, CStageTerrain__DebugDrawContact
    virtual const char* GetTypeName();                                  // slot 4, CStageTerrain__GetTypeName
};
SIZE_CHECK(CStageTerrain, 0x1050);
OFFSET_CHECK(CStageTerrain, mesh, 0x34);

#include "game/collision_interface.h"

// The interface of an entity with one shape, vtable 0x80344E68 (descriptive name).
class SingleShapeInterface : public CollisionInterface {
public:
    GP(CollisionShape) shape;   // 0x04

    SingleShapeInterface() { shape = 0; }
    void SetShape(void* s) { shape = (CollisionShape*)s; }
    virtual void* GetCollisionShape() { return shape; }            // slot 0, 0x80003EC0
};
SIZE_CHECK(SingleShapeInterface, 8);

// Result of a query: the contacts found (name from the class evidence, descriptive). Its destructor deletes the owned ones.
struct PooledListChunk : PooledObject {
    GP(Contact) items;          // 0x14
    PooledListChunk(MarkPool* p) : PooledObject(p)
    {
        items = 0;
    }
    void Add(Contact* n, int own);
    virtual ~PooledListChunk(); // slot 0, 0x80003EC8, vtable 0x80344E50
};
SIZE_CHECK(PooledListChunk, 0x18);

inline Contact* Contact::First(const PooledListChunk* list) { return list->items; }
inline void PooledListChunk::Add(Contact* n, int own)
{
    Contact* head = items;
    n->list = this;
    n->prev = 0;
    n->next = head;
    n->owned = own;
    items = n;
}

// Deletes the contacts that belong to the list.
inline PooledListChunk::~PooledListChunk()
{
    while (items) {
        Contact* c = items;
        if (c->owned) {
            items = c->next;
            if (c) PoolDelete(c);
        } else {
            items = c->next;
        }
    }
}

// The static boxes near the entity that asks, one shape after the other, vtable 0x8037FCE8 (descriptive name).
class FoundBoxes : public CollisionInterface {
public:
    GP(MarkPool) pool;                          // 0x04
    GP(PooledArray<GP(StaticBox)>) boxes;       // 0x08, in the pool
    S32 current;                                // 0x0C: -1 before the first box

    FoundBoxes() { boxes = 0; }
    void SetPool(MarkPool* p) { pool = p; }
    virtual void* GetCollisionShape();                             // slot 0
};
SIZE_CHECK(FoundBoxes, 0x10);

// The static boxes as an entity (type string "Static", the class name is descriptive), vtable 0x8037FCA8, as the root of its shape tree
// 0x8037FC78.
class CStageStatic : public CStageEntity, public CollisionInterface {
public:
    GP(U32) layers;                 // 0x38: CCollisionMgr::layers
    List<TerrainQuadtree> parts;    // 0x3C
    FoundBoxes found;               // 0x4C

    CStageStatic(U32* l) : CStageEntity(kClass_Static[0]), layers(l)
    {
        category |= kLayerStaticBoxes;
        found.SetPool(0);
    }
    ~CStageStatic() {}
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);   // slot 1, CStageStatic__GetCollisionInterface
    virtual int EndCollision(Contact* contact);                      // slot 2, CStageStatic__EndCollision
    virtual void DebugDraw(Contact* contact);                     // slot 3, CStageStatic__DebugDraw
    virtual const char* GetTypeName();                                  // slot 4, CStageStatic__GetTypeName
    virtual CollisionInterface* NextChild();               // slot 3, CStageStatic__NextBox
};
SIZE_CHECK(CStageStatic, 0x5C);
OFFSET_CHECK(CStageStatic, layers, 0x38);
OFFSET_CHECK(CStageStatic, found, 0x4C);

typedef PooledArray<GP(StaticBox)> StaticBoxArray;
SIZE_CHECK(StaticBoxArray, 0x24);

// ---- Zones ----

// Region on the stage, sphere or box; only the environment sounds use them, vtable 0x80382AC8 (name from the message "ZoneGrid %dx%d used %d bytes.").
class Zone {
public:
    S32 id;
    // vtable pointer at 0x04

    Zone() {}
    Zone(int n) { id = n; }
    virtual ~Zone();                                // slot 0, 0x8026B9A4
    virtual RectXZ GetBoundsXZ() = 0;               // slot 1
    virtual int IntersectsRect(const RectXZ& r) = 0; // slot 2
    virtual int Contains(const Vec3f& p) = 0;       // slot 3
    virtual int IsActive() = 0;                     // slot 4
    virtual void DebugDraw();                       // slot 5, 0x8026B9D8

    int Id() const { return id; }
};
SIZE_CHECK(Zone, 8);

// Vtable 0x80384C60, slot 4 is still pure.
class ZoneSphere : public Zone {
public:
    Vec3f center;               // 0x08
    F32 radius;                 // 0x14

    ZoneSphere() {}
    ZoneSphere(int id, const Vec3f& center, float radius);
    virtual ~ZoneSphere();                          // 0x802C54CC
    virtual RectXZ GetBoundsXZ();                   // 0x802C3DE0
    virtual int IntersectsRect(const RectXZ& r);    // 0x802C3E20
    virtual int Contains(const Vec3f& p);           // 0x802C3F24
    virtual void DebugDraw();                       // 0x802C3FB0
};
SIZE_CHECK(ZoneSphere, 0x18);

// Vtable 0x80384C20, slot 4 is still pure.
class ZoneBox : public Zone {
public:
    OwnedObbShape box;          // 0x08

    ZoneBox() {}
    ZoneBox(int id, const ObbShape& box);      // copies the frame of the box
    virtual ~ZoneBox();                             // 0x802C5500
    virtual RectXZ GetBoundsXZ();                   // 0x802C4110
    virtual int IntersectsRect(const RectXZ& r);    // 0x802C42DC
    virtual int Contains(const Vec3f& p);           // 0x802C4390
    virtual void DebugDraw();                       // 0x802C4498
};
SIZE_CHECK(ZoneBox, 0x60);

// Cell of a ZoneGrid: the zones that touch it. The game destroys the array of them in a loop, so the empty destructor is written.
struct ZoneCell {
    GP(GP(Zone)) zones;
    S32 count;

    ZoneCell() {}
    ~ZoneCell() {}
};
SIZE_CHECK(ZoneCell, 8);

// Grid over the ground plane (name from the same message).
struct ZoneGrid {
    RectXZ rect;
    F32 cellSize, invCellSize;  // 0x10
    S32 countX, countZ;         // 0x18
    RingRef<Zone> zones;        // 0x20
    S32 maxZones;               // 0x28: largest number of zones that a search visits
    S32 built;                  // 0x2C
    GP(GP(Zone)) lists;         // 0x30: memory of all cells
    GP(ZoneCell) cells;         // 0x34: the used cells, the first is everywhere
    GP(GP(ZoneCell)) table;     // 0x38: the cell of each place, 0 if no zone touches it
    GP(ZoneCell) everywhere;    // 0x3C: zones that every search visits: they cover at least half of the grid or lie outside of it
};
SIZE_CHECK(ZoneGrid, 0x40);
OFFSET_CHECK(ZoneGrid, zones, 0x20);

// ---- The volumes of a body ----

// Oriented box of one part of a body, vtable 0x80384BF0.
class CollisionVolume : public CollisionInterface {
public:
    OwnedObbShape box;          // 0x04

    CollisionVolume() {}
    virtual void* GetCollisionShape();                             // slot 0, 0x802C5534
};
SIZE_CHECK(CollisionVolume, 0x5C);

// The volumes of a body inside one bounding box, vtable 0x80384BC0 (named after CollisionVolumeSet__Next).
class CollisionVolumeSet : public CollisionInterface {
public:
    GP(ObbShape) bounds;        // 0x04
    GP(CollisionVolume) volumes;    // 0x08
    S32 count;                  // 0x0C
    S32 capacity;               // 0x10
    S32 current;                // 0x14: -1 before the first volume, count when the bounds were not touched

    CollisionVolumeSet(ObbShape* bounds, int count);
    ~CollisionVolumeSet();
    virtual void* GetCollisionShape();                             // slot 0, 0x802C37C0, the bounds
    virtual int RejectsPair(CollisionPair* pair);            // slot 1, 0x802C37C8, rejects: only the volumes count
    virtual void ReportCollision(int report, Touch* touch);      // slot 2, 0x802C37D0
    virtual CollisionInterface* NextChild();               // slot 3, CollisionVolumeSet__Next
};
SIZE_CHECK(CollisionVolumeSet, 0x18);

#endif
