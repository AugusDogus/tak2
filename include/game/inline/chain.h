#ifndef GAME_INLINE_CHAIN_H
#define GAME_INLINE_CHAIN_H
// Functions of the bone chains that go on to the chains below. The callers have the step for the first chain inline.
#include "game/chain.h"
#include "game/functions.h"

// Grows the box from lo to hi by a chain and those below it, or sets it to their box if grow is 0.
inline void BoneChain__GetBounds(BoneChain* self, Vec3f* lo, Vec3f* hi, int grow)
{
    if (self->child) {
        BoneChain__GetBounds(self->child, lo, hi, grow);
        grow = 1;
    }
    if (grow) {
        *lo = Min(*lo, self->bounds.lo);
        *hi = Max(*hi, self->bounds.hi);
    } else {
        *lo = self->bounds.lo;
        *hi = self->bounds.hi;
    }
}

// The mass of a node, 0 if it has none. Nothing calls it, but the actors unit has its constants: the name and the code are a guess.
inline float DynamicBoneChain::Mass(int i) const
{
    float mass = 0.0f;
    if (i >= 0 && i < count && !IsZero(nodes[i].invMass, 1.0f)) mass = 1.0f / nodes[i].invMass;
    return mass;
}

// Clears the forces on the nodes of a chain and of the chains below it.
inline void DynamicBoneChain::ClearForces()
{
    for (int i = 0; i < count; i++) ZeroVec(nodes[i].force);
    if (nextChain) nextChain->ClearForces();
}

// Moves a chain and the chains below it out of the boxes, without a pass over the link lengths.
inline void DynamicBoneChain::CollideAllWithBoxes(Colliders* colliders)
{
    DynamicBoneChain__SatisfyConstraints(this, colliders, 0);
    if (nextChain) nextChain->CollideAllWithBoxes(colliders);
}

// The node is where its control bone or its control position puts it.
static inline int IsHeld(const DynamicBoneChain* chain, int i)
{
    int held = 0;
    if (!(chain->nodes[i].controlMask & kChainMaskSpring) && (chain->nodes[i].controlMask & kChainMaskPinned)) held = 1;
    return held;
}
static inline int Collides(const DynamicBoneChain* chain, int i)
{
    int mask = chain->nodes[i].controlMask;
    int collides = 0;
    if ((mask & kChainMaskSpring) || !(mask & kChainMaskPinned)) {
        if (!(mask & kChainMaskNoCollision)) collides = 1;
    }
    return collides;
}
// The goal of the node comes from the skeleton.
static inline int FollowsSkeleton(const DynamicBoneChain* chain, int i)
{
    int mask = chain->nodes[i].controlMask;
    int follows = 0;
    if (mask & kChainMaskSpring) follows = !(mask & kChainMaskPinned);
    return follows;
}

#endif
