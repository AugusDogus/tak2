#ifndef GAME_INLINE_ZONES_H
#define GAME_INLINE_ZONES_H
#include "game/collision.h"

inline Zone::~Zone() {}
inline void Zone::DebugDraw() {}
inline ZoneSphere::~ZoneSphere() {}
inline ZoneBox::~ZoneBox() {}
inline void* CollisionVolume::GetCollisionShape() { return &box; }

#endif
