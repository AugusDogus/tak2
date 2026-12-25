// A ray cast with a short parameter list, and the members of CQueryAabb.
#include "game/functions.h"
#include "game/collision.h"
#include "game/query.h"
#include "game/query_aabb.h"
#include "game/inline/helpers.h"
#include "game/inline/cast_segment.h"

#ifndef WHOLE_UNIT       // there they are in game/query_aabb.h
CQueryAabb::~CQueryAabb() {}

// The volume in which entities are looked for is the box itself.
int CQueryAabb::GetStageVolume(StageVolume* out)
{
    out->kind = StageVolume::kBox;
    out->box.lo = box.Lo();
    out->box.hi = box.Hi();
    return 1;
}

const char* CQueryAabb::GetTypeName() { return "Aabb"; }
#endif
