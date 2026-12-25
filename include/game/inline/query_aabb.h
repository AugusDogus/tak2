#ifndef GAME_INLINE_QUERY_AABB_H
#define GAME_INLINE_QUERY_AABB_H
#include "game/query_aabb.h"

#ifndef UNIT_COPIES      // else behind the class
inline const char* CQueryAabb::GetTypeName() { return "Aabb"; }
#endif

#endif
