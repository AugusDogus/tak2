#ifndef GAME_QUERY_AABB_H
#define GAME_QUERY_AABB_H
// Base of the collision queries, and the query for the entities in a box.
#include "port/types.h"
#include "math/vec.h"
#include "game/actor.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/collision_mgr.h"
#include "game/entity.h"
#include "game/pool.h"

// The actors that a query does not see, vtable 0x803735D0.
typedef PooledArray<GP(CActor)> IgnoreList;
#ifndef WHOLE_UNIT
extern template struct PooledArray<GP(CActor)>;
#endif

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

#endif
