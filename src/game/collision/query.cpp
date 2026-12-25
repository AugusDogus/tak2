// Base class of the collision queries.
#define OWNS_802304E4
#include "game/functions.h"
#include "game/query.h"

void CQuery::Begin() {}

void CQuery::End() {}

static inline int Contains(IgnoreList* list, CStageEntity* entity)
{
    if (list != 0 && entity != 0) {
        int count = list->count;
        for (int i = 0; i < count; i++)
            if (entity == list->data[i]) return 1;
    }
    return 0;
}

// The shape of the query, 0 for an ignored actor.
// (CQuery::StageEntity_v01; written as a member it would put the vtable into this file.)
extern "C" CollisionInterface* CQuery__GetCollisionInterface(CQuery* self, CStageEntity* other)
{
    if (Contains(self->ignored, other)) return 0;
    return &self->single;
}

const char* CQuery::GetTypeName() { return "Query"; }
