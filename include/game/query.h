#ifndef GAME_QUERY_H
#define GAME_QUERY_H
// Collision queries: a query is an entity that lives on the stack, holds its shape and is cast into the collision world.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/query_aabb.h"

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
    // Self twice: the compiler moves the address of dir out of a loop only if it passes through this many inline functions
    // (proved by SplinePath__GetHeightAboveGround).
    void SetTop(float y) { ray.Start().y = y; Self(Self(ray.Dir())).Set(0.0f, -1.0f, 0.0f); }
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
