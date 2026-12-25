#ifndef GAME_INLINE_PROTAGONIST_H
#define GAME_INLINE_PROTAGONIST_H
#include "game/protagonist.h"

static inline void SetReach(F32* reach, float minX, float minZ, float maxX, float maxZ)
{
    reach[0] = minX;
    reach[1] = minZ;
    reach[2] = maxX;
    reach[3] = maxZ;
}

// Rectangle on the ground (x and z) that the box can reach in dt seconds at the present velocity.
inline void CProtagonist::UpdateReach(F32 dt)
{
    ObbShape* shape = &box;
    float r = shape->radius;
    float x0 = shape->pos->x - r, z0 = shape->pos->z - r, x1 = shape->pos->x + r, z1 = shape->pos->z + r;
    Vec3f* v = GetVelocity();
    if (v->x < 0.0f) x0 += v->x * dt;
    else x1 += v->x * dt;
    if (v->z < 0.0f) z0 += v->z * dt;
    else z1 += v->z * dt;
    SetReach(&reach.minX, x0, z0, x1, z1);
}

#endif
