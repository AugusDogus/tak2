#ifndef GAME_INLINE_TERRAIN_H
#define GAME_INLINE_TERRAIN_H
#include "game/collision.h"
#include "game/functions.h"

inline const char* CStageTerrain::GetTypeName() { return "Terrain"; }
// Draws the triangles that the contact touches.
inline void CStageTerrain::DebugDraw(Contact* contact)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) {
        CollisionPair* pair = touch->pair;
        switch (pair->kind) {
        case kPairRayMesh: RayMeshPair__DebugDraw((RayMeshPair*)pair); break;
        case kPairObbMesh: ObbMeshPair__DebugDraw((ObbMeshPair*)pair); break;
        case kPairAabbMesh: AabbMeshPair__DebugDraw((AabbMeshPair*)pair); break;
        }
    }
}

// The copy of this function in the unit collision stands behind those of CStageTerrain.
inline void* CollisionInterface::GetCollisionShape() { return 0; }

#endif
