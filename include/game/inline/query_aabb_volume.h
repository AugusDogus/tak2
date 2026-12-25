#ifndef GAME_INLINE_QUERY_AABB_VOLUME_H
#define GAME_INLINE_QUERY_AABB_VOLUME_H
// The actors unit has a copy of the vtable of CQueryAabb, so this one is inline there. The game unit defines it in
// collision/ray_cast_and_box_query.cpp: inline, its copy would come at another place than in retail.
#include "game/query_aabb.h"

// The volume in which entities are looked for is the box itself.
inline int CQueryAabb::GetStageVolume(StageVolume* out)
{
    out->kind = StageVolume::kBox;
    out->box.lo = box.Lo();
    out->box.hi = box.Hi();
    return 1;
}

#endif
