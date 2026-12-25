#ifndef GAME_INLINE_QUERY_CHILDREN_H
#define GAME_INLINE_QUERY_CHILDREN_H
#include "game/query.h"

// Oriented box with a list of shapes, not used by the game. Type string "ObbChildList", vtable 0x8037DD18.
class CQueryObbChildList : public CQuery {
public:
    GP(CollisionVolumeSet) volumes;     // 0x5C

    CQueryObbChildList(const TypeId& id) : CQuery(id) {}
    virtual int GetStageVolume(StageVolume* out);                      // 0x8020C478
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);   // 0x8020C5DC
    virtual const char* GetTypeName();                                  // 0x8020C644
};

static inline void SetBoxAround(StageVolume* out, const Vec3f& center, const Vec3f& half)
{
    out->box.lo = center - half;
    out->box.hi = center + half;
}

// The bounding box of the volumes, along the axes of the world.
inline int CQueryObbChildList::GetStageVolume(StageVolume* out)
{
    CollisionVolumeSet* volumes = this->volumes;
    out->kind = 2;
    ObbShape* b = volumes->bounds;
    Vec3f e;
    e.x = X(b->Half()) * Abs(b->rot->m[0]) + Y(b->Half()) * Abs(b->rot->m[3]) + Z(b->Half()) * Abs(b->rot->m[6]);
    e.y = X(b->Half()) * Abs(b->rot->m[1]) + Y(b->Half()) * Abs(b->rot->m[4]) + Z(b->Half()) * Abs(b->rot->m[7]);
    e.z = X(b->Half()) * Abs(b->rot->m[2]) + Y(b->Half()) * Abs(b->rot->m[5]) + Z(b->Half()) * Abs(b->rot->m[8]);
    SetBoxAround(out, b->Pos(), e);
    return 1;
}

static inline int Contains(IgnoreList* list, CActor* actor)
{
    if (list && actor) {
        int n = list->count;
        for (int i = 0; i < n; i++) {
            if (actor == list->data[i]) return 1;
        }
    }
    return 0;
}

inline CollisionInterface* CQueryObbChildList::GetCollisionInterface(CStageEntity* other)
{
    int skip = Contains(ignored, (CActor*)other);
    if (skip) return 0;
    return volumes;
}

inline const char* CQueryObbChildList::GetTypeName() { return "ObbChildList"; }

#endif
