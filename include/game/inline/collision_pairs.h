#ifndef GAME_INLINE_COLLISION_PAIRS_H
#define GAME_INLINE_COLLISION_PAIRS_H
// Inline members of the pairs, the contacts and the classes around them. A unit has its copies of them in this order.
#include "game/collision.h"
#include "game/functions.h"
#include "game/terrain_walk.h"

inline CollisionPair::~CollisionPair() {}
inline AabbAabbPair::~AabbAabbPair() {}
inline AabbObbPair::~AabbObbPair() {}

// ---- A point in a triangle ----

// Side of the line a-b on which the point (x, y) lies: the sign of the cross product. Like the next two functions it stands before the
// functions that it calls, so these are not inlined into it.
inline int Side(float bx, float by, float x, float y, float ax, float ay)
{
    float ex = bx - ax, ey = by - ay, dx = x - bx, dy = y - by;
    return Triangle__EdgeSign(ex * dy - ey * dx);
}
inline int AreInside(int sign0, int sign1, int sign2) { return Triangle__IsInsideFromEdgeSigns(sign0, sign1, sign2); }
inline void SetPart(TerrainTriangle& t, unsigned char part) { TerrainTriangle__SetPart(&t, part); }
inline void Release(LineTerrainWalk& walk) { TriangleCells__Release(&walk.parts.walk.found); }

extern "C" {
extern S32 kInsideSigns;

// Sign of f: 0 negative, 1 about zero (within 0.001), 2 positive.
inline int Triangle__EdgeSign(float f)
{
    if (f < -0.001f) return 0;
    if (f > 0.001f) return 2;
    return 1;
}
// Whether a point is in a triangle, from the signs (Triangle__EdgeSign) of its distances to the three edges.
inline int Triangle__IsInsideFromEdgeSigns(int sign0, int sign1, int sign2)
{
    int bit = sign0 + sign1 * 3 + sign2 * 9;
    int mask = 1 << bit;
    if (kInsideSigns & mask) return 1;
    return 0;
}

// Sets the number of the mesh part, the index into the tables of the corners and colours.
inline void TerrainTriangle__SetPart(TerrainTriangle* self, unsigned char part) { self->part = part; }

// Gives the scratch memory of the pool back.
inline void TriangleCells__Release(TriangleCells* self)
{
    if (self->pool && self->lock) self->pool->Unlock(self->lock);
    self->lock = 0;
}
}

// ---- Pairs and contacts ----

inline RayObbPair::~RayObbPair() { Unlink(); }
inline RayAabbPair::~RayAabbPair() { if (linked) RayObbPair::Unlink(ray, this, prevHit, prevLimit); }
inline RaySpherePair::~RaySpherePair() { if (linked) RayObbPair::Unlink(ray, this, prevHit, prevLimit); }
inline SphereObbPair::~SphereObbPair() {}
inline ObbObbPair::~ObbObbPair() {}
inline RayMeshPair::~RayMeshPair()
{
    if (best.triangle) RayObbPair::Unlink(ray, this, prevHit, prevLimit);
    if (hits) PoolDelete(hits);
    walk.parts.walk.found.Release();
}
inline Touch::~Touch()
{
    if (ownsPair) {
        if (pair) PoolDelete(pair);
    }
}
// Deletes the touches that belong to the contact.
inline Contact::~Contact()
{
    while (touches) {
        Touch* touch = touches;
        if (touch->owned) {
            touches = touch->next;
            if (touch) PoolDelete(touch);
        } else {
            touches = touch->next;
        }
    }
}

#endif
