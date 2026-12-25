#ifndef GAME_INLINE_QUERY_H
#define GAME_INLINE_QUERY_H
#include "game/query.h"

#ifndef UNIT_COPIES     // else in the classes
inline const char* CQueryObb::GetTypeName() { return "Obb"; }
inline const char* CQuerySphere::GetTypeName() { return "Sphere"; }
#endif

#endif
