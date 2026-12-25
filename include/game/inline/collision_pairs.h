#ifndef GAME_INLINE_COLLISION_PAIRS_H
#define GAME_INLINE_COLLISION_PAIRS_H
#include "game/collision.h"

inline CollisionPair::~CollisionPair() {}
inline RayObbPair::~RayObbPair() { Unlink(); }
inline AabbObbPair::~AabbObbPair() {}

#endif
