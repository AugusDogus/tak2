#ifndef GAME_INLINE_QUERY_AABB_VOLUME_H
#define GAME_INLINE_QUERY_AABB_VOLUME_H
// The units actors and script_natives have CQueryAabb::GetStageVolume inline. The game unit has it in
// game/query_aabb.h, behind Collision__CastSegment: that is the order of the copies in retail.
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
