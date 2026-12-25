#ifndef GAME_QUERY_H
#define GAME_QUERY_H
// Collision queries: a query is an entity that lives on the stack, holds its shape and is cast into the collision world.
#include "port/types.h"
#include "math/vec.h"
#include "game/actor.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/pool.h"

// The actors that a query does not see, vtable 0x803735D0.
typedef PooledArray<GP(CActor)> IgnoreList;
extern template struct PooledArray<GP(CActor)>;

// Base of the queries. The type string is "Query", the C is by analogy, like in the derived classes.
class CQuery : public CStageEntity {
public:
    S32 ownShape;               // 0x34: the shape is part of the query
    SingleShapeInterface single;    // 0x38: gives out the shape when several actors are ignored
    GP(IgnoreList) ignored;     // 0x40
    S32 ownsIgnored;            // 0x44: ignored is deleted with the query
    PoolMark mark;              // 0x48: keeps ignored in the pool

    void Init()
    {
        category |= kLayerQueries;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    CQuery(const TypeId& id) : CStageEntity(id) { Init(); }
    CQuery(const TypeId& id, int) : CStageEntity(id, 0) { Init(); }     // see CStageEntity
    ~CQuery()
    {
        if (ownsIgnored) {
            if (ignored) PoolDelete(ignored);
        }
        mark.Release();
    }
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);   // slot 1, 0x80232DC8, 0 for an ignored actor
    virtual const char* GetTypeName();                                  // slot 4, 0x80232E30
    virtual void Begin();                                               // slot 6, 0x80232DC0, before a cast
    virtual void End();                                                 // slot 7, 0x80232DC4, after it

    // The actors up to the first 0, 0 if there are none.
    static IgnoreList* MakeIgnoreList(MarkPool* pool, ...) asm("CQuery__MakeIgnoreList");

    // One ignored actor is compared by the narrow test itself; more than one need slot 1.
    void ApplyIgnored()
    {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
    void SetShape(void* s)
    {
        ownShape = 1;
        shape = s;
        single.SetShape(s);
        ApplyIgnored();
    }
    void FreeIgnored()
    {
        if (ownsIgnored) {
            mark.Release();
            if (ignored) {
                IgnoreList* l = ignored;
                PoolDelete(l);
            }
        }
    }
    // Ignores this actor only, or none.
    void Ignore(CActor* actor);
    void SetIgnored(IgnoreList* list, int own)
    {
        if (ownsIgnored) {
            mark.Release();
            if (ignored) PoolDelete(ignored);
        }
        ignored = list;
        if (!list) {
            ownsIgnored = 0;
            if (ownShape) {
                selectShape = 0;
                ignoreActor = 0;
            }
        } else {
            ownsIgnored = own;
            if (ownsIgnored && ignored->pool) mark.Set(ignored->pool);
            if (ownShape) {
                int n = ignored->count;
                if (n > 1) {
                    selectShape = 1;
                } else {
                    selectShape = 0;
                    if (n == 1) ignoreActor = ignored->data[0];
                    else ignoreActor = 0;
                }
            }
        }
    }
};
SIZE_CHECK(CQuery, 0x5C);
OFFSET_CHECK(CQuery, ownShape, 0x34);
OFFSET_CHECK(CQuery, mark, 0x48);

// Entities in an axis-aligned box. Type string "Aabb", vtable 0x80368728.
class CQueryAabb : public CQuery {
public:
    AabbShape box;              // 0x5C

    CQueryAabb(const TypeId& id = kClass_QueryAabb[0]) : CQuery(id) { SetShape(&box); }
    ~CQueryAabb();                                                      // 0x80183B80
    virtual int GetStageVolume(StageVolume* out);                      // 0x80183D98
    virtual const char* GetTypeName();                                  // 0x80183DEC
};
SIZE_CHECK(CQueryAabb, 0x78);

// Entities in a sphere. Type string "Sphere", vtable 0x80373530.
class CQuerySphere : public CQuery {
public:
    SphereShape sphere;         // 0x5C

    CQuerySphere(const TypeId& id = kClass_QuerySphere[0]) : CQuery(id) { SetShape(&sphere); }
    ~CQuerySphere();                                                    // 0x80181AE4
    virtual int GetStageVolume(StageVolume* out);                      // 0x80181CFC
    virtual const char* GetTypeName();                                  // 0x80181DA8
};
SIZE_CHECK(CQuerySphere, 0x70);

// Entities in an oriented box. Type string "Obb", vtable 0x80373580.
class CQueryObb : public CQuery {
public:
    OwnedObbShape box;          // 0x5C

    CQueryObb(const TypeId& id = kClass_QueryObb[0]) : CQuery(id) { SetShape(&box); }
    ~CQueryObb();                                                       // 0x801816FC
    virtual int GetStageVolume(StageVolume* out);                      // 0x80181914
    virtual const char* GetTypeName();                                  // 0x80181AD8
};
SIZE_CHECK(CQueryObb, 0xB4);

// Oriented box with a list of shapes, not used by the game. Type string "ObbChildList", vtable 0x8037DD18.
class CQueryObbChildList : public CQuery {
public:
    GP(CollisionVolumeSet) volumes;     // 0x5C

    CQueryObbChildList(const TypeId& id) : CQuery(id) {}
    virtual int GetStageVolume(StageVolume* out);                      // 0x8020C478
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);   // 0x8020C5DC
    virtual const char* GetTypeName();                                  // 0x8020C644
};

// Ray or segment. Type string "Line", vtable 0x80384B70. A new one is a segment that collects all hits: set the mode.
class CQueryLine : public CQuery {
public:
    RayShape ray;                    // 0x5C

    CQueryLine(const TypeId& id = kClass_QueryLine[0]) : CQuery(id)
    {
        selectShape = 0;
        SetShape(&ray);
    }
    CQueryLine(const TypeId& id, int);                                  // see CStageEntity; in game/inline/query_line.h
    ~CQueryLine();                                                      // CQueryLine__dtor
    RayShape& GetRay() { return ray; }
    virtual int GetStageVolume(StageVolume* out);                      // 0x802C3544
    virtual const char* GetTypeName();                                  // 0x802C3644
    virtual void Begin();                                               // 0x802C3394
    virtual void End();                                                 // 0x802C34F0
};
SIZE_CHECK(CQueryLine, 0x90);

extern "C" {
extern F32 kQueryXZHeight;        // 20: height from which CQueryXZ starts
extern F32 kQueryXZLength;        // 40: its length
}

// Vertical ray through a point of the ground plane, nearest hit. Type string "XZ", vtable 0x80384B20.
class CQueryXZ : public CQuery {
public:
    RayShape ray;                    // 0x5C
    Vec3f end;                  // 0x90: set by End, the point at ray.t

    // The game does not call all of these: collision/ray_queries.cpp has the constants of ten functions that set the
    // direction, each one down or up. Which arguments the unused ones had is a guess.
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetTop(const Vec3f& p) { SetTop(p.y); }
    void SetBottom(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, 1.0f, 0.0f); }
    void SetBottom(const Vec3f& p) { SetBottom(p.y); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Set(const Vec3f& p) { Set(p.x, p.y, p.z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    void SetUp(float x, float y, float z) { SetBottom(y); SetXZ(x, z); }
    void SetUp(const Vec3f& p) { SetUp(p.x, p.y, p.z); }
    void Below(const Vec3f& p, float h) { SetUp(p.x, p.y - h, p.z); }

    CQueryXZ(const TypeId& id = kClass_QueryXZ[0]) : CQuery(id)
    {
        selectShape = 0;
        SetShape(&ray);
        ray.Init(kRayNearest, 0.0f, kQueryXZLength);
        SetTop(kQueryXZHeight);
        SetXZ(0.0f, 0.0f);
    }
    CQueryXZ(const TypeId& id, int) : CQuery(id, 0)                    // see CStageEntity
    {
        selectShape = 0;
        SetShape(&ray);
        ray.Init(kRayNearest, 0.0f, kQueryXZLength);
        SetTop(kQueryXZHeight);
        SetXZ(0.0f, 0.0f);
    }
    RayShape& GetRay() { return ray; }
    virtual int GetStageVolume(StageVolume* out);                      // 0x802C3D6C
    virtual const char* GetTypeName();                                  // 0x802C3D9C
    virtual void Begin();                                               // 0x802C3C54
    virtual void End();                                                 // 0x802C3CA0
};
SIZE_CHECK(CQueryXZ, 0x9C);
OFFSET_CHECK(CQueryXZ, end, 0x90);

// ---- The collision world ----

// Collision data of the level or of a level section.
struct CollisionSection {
    S32 id;
    GP(DatabaseFile) file;          // 0x04: the file with its mesh and its boxes
    GP(TerrainMesh) mesh;           // 0x08
    GP(TerrainQuadtree) boxes;      // 0x0C
    GP(CollisionSection) prev;      // 0x10
    GP(CollisionSection) next;      // 0x14
};
SIZE_CHECK(CollisionSection, 0x18);

// Bounds of the level and of its sections, from the level file.
struct CollisionBounds {
    struct Section {
        Vec3f min, max;
        S32 id;
    };
    S32 version;
    Vec3f min, max;
    S32 count;                      // 0x1C
    Section sections[1];            // 0x20
};

// Holder of the quadtree of the moving entities.
struct SpatialTreeRef {
    GP(SpatialTree) tree;

    SpatialTreeRef() { tree = 0; }
    operator SpatialTree*() const { return tree; }
    void Create(const RectXZ& area);                    // inline in collision/collision_mgr.cpp
    void Clear()
    {
        delete tree;
        tree = 0;
    }
    ~SpatialTreeRef() { Clear(); }
};

// The collision world, gCollision (0x534 in CWorld, constructor CCollisionMgr__ctor; the class name is descriptive).
class CCollisionMgr {
public:
    typedef void (*LayerFunc)(unsigned layer, int on, void* arg);

    GP(CollisionBounds) bounds;     // 0x00
    MarkPool pool;                  // 0x04: results of the casts, gCollisionPool
    CStageTerrain terrain;          // 0x38
    CStageStatic statics;           // 0x1088
    SpatialTreeRef entities;        // 0x10E4: actors that can be hit
    List<CollisionSection> sections;    // 0x10E8
    U32 layers;                     // 0x10F8: mesh parts and static boxes that are switched on
    LayerFunc onLayerChange;        // 0x10FC
    GP(void) onLayerChangeArg;      // 0x1100

    CCollisionMgr() asm("CCollisionMgr__ctor");
    CCollisionMgr(U32 layersOn);    // the same, inline in collision/collision_mgr.cpp
    ~CCollisionMgr();               // likewise
    // Puts the contacts of the query into the list. A line keeps only its nearest or farthest hit.
    void Cast(PooledListChunk* out, MarkPool* p, CStageEntity* query) asm("CCollisionMgr__Cast");
    void CastList(PooledListChunk* out, MarkPool* p, CStageEntity* query, ActorList* actors, ActorListNode* first)
        asm("CCollisionMgr__CastList");

    static PooledListChunk* NewResult(MarkPool* p)
    {
        if (p) return new (p) PooledListChunk(p);
        return new PooledListChunk(p);
    }
    // Casts a query; 0 if nothing was hit. The result stays in the pool until the next Rewind.
    PooledListChunk* Find(CStageEntity* query)
    {
        MarkPool* p = &pool;
        PooledListChunk* n = NewResult(p);
        if (!n) return 0;
        Cast(n, p, query);
        if (!n->items) {
            PoolDelete(n);
            n = 0;
        }
        return n;
    }
    // The same with the actors of a list in place of all actors.
    PooledListChunk* Find(CStageEntity* query, ActorList* actors)
    {
        MarkPool* p = &pool;
        PooledListChunk* n = NewResult(p);
        if (!n) return 0;
        CastList(n, p, query, actors, actors->head);
        if (!n->items) {
            PoolDelete(n);
            n = 0;
        }
        return n;
    }
};
SIZE_CHECK(CCollisionMgr, 0x1104);
OFFSET_CHECK(CCollisionMgr, terrain, 0x38);
OFFSET_CHECK(CCollisionMgr, statics, 0x1088);
OFFSET_CHECK(CCollisionMgr, entities, 0x10E4);
OFFSET_CHECK(CCollisionMgr, layers, 0x10F8);

extern "C" {
extern GP(CCollisionMgr) gCollision;
extern GP(MarkPool) gCollisionPool;    // &gCollision->pool
}

// Releases the results of earlier casts, then casts the query.
static inline PooledListChunk* CastQuery(CStageEntity* query)
{
    gCollision->pool.Rewind();
    return gCollision->Find(query);
}

inline void CQuery::Ignore(CActor* actor)
{
    FreeIgnored();
    if (ownShape) {
        selectShape = 0;
        ignoreActor = actor;
    }
    if (!actor) {
        ignored = 0;
        ownsIgnored = 0;
    } else {
        ignored = MakeIgnoreList(gCollisionPool, actor, 0);
        MarkPool* p = gCollisionPool;
        ownsIgnored = 1;
        mark.Set(p);
    }
}

// What a ray hit, read from the result of its cast (descriptive name).
struct RayHit {
    GP(CStageEntity) entity;    // 0x00
    GP(CActor) actor;           // 0x04: the entity if it is an actor with a surface, else 0
    Vec3f pos;                  // 0x08
    Vec3f normal;               // 0x14
    U16 material;               // 0x20: 0xFFFF: none
    U8 surface;                 // 0x22: surface type, 0xFF: none
    F32 t;                      // 0x24
    GP(CollisionPair) pair;     // 0x28
    GP(Contact) contact;        // 0x2C
    S32 hasColor;               // 0x30
    F32 shade;                  // 0x34
    Vec3f color;                // 0x38

    RayHit() { actor = 0; }
    // All but the entity and the contact.
    RayHit& operator=(const RayHit& o)
    {
        actor = o.actor;
        pos = o.pos;
        normal = o.normal;
        material = o.material;
        surface = o.surface;
        t = o.t;
        pair = o.pair;
        hasColor = o.hasColor;
        shade = o.shade;
        color = o.color;
        return *this;
    }
    Vec3f& Color() { return color; }
    Vec3f& Normal() { return normal; }
    static Contact* FindContact(const PooledListChunk* list, const RayShape& ray)
    {
        for (Contact* c = Contact::First(list); c; c = c->next)
            for (Touch* t = c->touches; t; t = t->next)
                if (t->pair == ray.hit) return c;
        return 0;
    }
    // 0 if nothing was hit. With kRayAny and kRayAll only the result says something.
    int Fill(RayShape& ray, PooledListChunk* list)
    {
        if (!list) { actor = 0; return 0; }
        U32 mode = ray.flags & kRayModeMask;
        if (mode == kRayAny) {
            int any = 1;
            actor = 0;
            if (!ray.hit) any = 0;
            return any;
        }
        if (mode == kRayAll) {
            actor = 0;
            return 1;
        }
        if (!ray.hit) { actor = 0; return 0; }
        contact = FindContact(list, ray);
        entity = contact->b;
        t = ray.t;
        pair = ray.hit;
        CollisionPair* p = pair;
        switch (p->kind) {
        case kPairRayMesh: {
            TriangleHit* h = ((RayMeshPair*)p)->Best();
            actor = 0;
            pos = h->pos;
            normal = h->triangle->Normal();
            material = h->triangle->material;
            surface = h->triangle->surface;
            if (h->triangle->HasColor()) {
                hasColor = 1;
                color = h->triangle->Color();
                shade = h->triangle->Shade();
            } else {
                Color().Set(0.0f, 0.0f, 0.0f);
                shade = 0.0f;
                hasColor = 0;
            }
            break;
        }
        case kPairRayObb:
            pos = ((RayObbPair*)p)->pos;
            normal = ((RayObbPair*)p)->normal;
            if (kClass_Static->Is(entity->type.value)) {
                StaticBox* s = (StaticBox*)(ObbShape*)((RayObbPair*)p)->box;
                actor = 0;
                material = s->material;
                surface = s->surface;
            } else if (kClass_Protagonist->Is(entity->type.value)) {
                actor = (CActor*)(CStageEntity*)entity;
                material = 0xffff;
                ActorInterface* a = (ActorInterface*)(CollisionInterface*)actor->collision;
                if (!a) surface = 0xff;
                else surface = a->GetSurfaceType(pos, -Normal(), -1);
            } else {
                actor = 0;
                material = 0xffff;
                surface = 0xff;
            }
            break;
        case kPairRayAabb:
            pos = ((RayAabbPair*)p)->pos;
            normal = ((RayAabbPair*)p)->normal;
            actor = 0;
            material = 0xffff;
            surface = 0xff;
            break;
        }
        return 1;
    }
};
SIZE_CHECK(RayHit, 0x44);
OFFSET_CHECK(RayHit, t, 0x24);
OFFSET_CHECK(RayHit, color, 0x38);
#endif
