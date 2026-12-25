// Base class of the collision queries.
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
CollisionInterface* CQuery::GetCollisionInterface(CStageEntity* other)
{
    if (Contains(ignored, other)) return 0;
    return &single;
}

const char* CQuery::GetTypeName() { return "Query"; }
