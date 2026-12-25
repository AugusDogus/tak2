#ifndef GAME_QUERY_AABB_H
#define GAME_QUERY_AABB_H
// The query for the entities in a box.
#include "game/check.h"
#include "game/collision.h"
#include "game/query_base.h"

// Entities in an axis-aligned box. Type string "Aabb", vtable 0x80368728.
class CQueryAabb : public CQuery {
public:
    AabbShape box;              // 0x5C

    CQueryAabb(const TypeId& id = kClass_QueryAabb[0]) : CQuery(id) { SetShape(&box); }
#ifndef WHOLE_UNIT       // there the compiler makes it
    ~CQueryAabb();                                                      // 0x80183B80
#endif
    virtual int GetStageVolume(StageVolume* out);                      // 0x80183D98
    virtual const char* GetTypeName();                                  // 0x80183DEC
};
SIZE_CHECK(CQueryAabb, 0x78);

#endif
