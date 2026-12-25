#ifndef GAME_INLINE_QUERY_LINE_H
#define GAME_INLINE_QUERY_LINE_H
#include "game/query.h"

// Not in query.h: collision/ray_queries.cpp has a copy of each inline member of CQueryLine, but not of this one.
inline CQueryLine::CQueryLine(const TypeId& id, int) : CQuery(id, 0)
{
    selectShape = 0;
    SetShape(&ray);
}

#endif
