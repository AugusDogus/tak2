#ifndef GAME_INLINE_QUERY_AABB_MEMBERS_H
#define GAME_INLINE_QUERY_AABB_MEMBERS_H
// The other members of CQueryAabb. Include it behind the functions that use such a query: they call the destructor.
#include "game/query_aabb.h"

inline CQueryAabb::~CQueryAabb() {}

// The volume in which entities are looked for is the box itself.
inline int CQueryAabb::GetStageVolume(StageVolume* out)
{
    out->kind = StageVolume::kBox;
    out->box.lo = box.Lo();
    out->box.hi = box.Hi();
    return 1;
}

#endif
