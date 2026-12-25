#ifndef GAME_COLLISION_MGR_H
#define GAME_COLLISION_MGR_H
// The collision world, into which the queries are cast.
#include "port/types.h"
#include "math/vec.h"
#include "game/actor_list.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/pool.h"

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

#endif
