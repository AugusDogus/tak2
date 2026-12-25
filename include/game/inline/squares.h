#ifndef GAME_INLINE_SQUARES_H
#define GAME_INLINE_SQUARES_H
// Conversions of a console variable that stores the square of the distance it shows.
#include "math/vec.h"

extern "C" {
inline float MeshLOD__SquaredToDistance(float squared) { return sqrtf(squared); }
inline float MeshLOD__DistanceToSquared(float distance) { return distance * distance; }
}

#endif
