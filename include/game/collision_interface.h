#ifndef GAME_COLLISION_INTERFACE_H
#define GAME_COLLISION_INTERFACE_H
#include "port/types.h"
#include "game/check.h"

struct CollisionPair;
struct Touch;

// Node of the shape tree of an entity (descriptive name).
class CollisionInterface {
public:
    // vtable pointer at 0x00
    virtual void* GetCollisionShape();                               // slot 0, the shape; inline in game/inline/terrain.h
    virtual int RejectsPair(CollisionPair* pair) { return 0; }          // slot 1, not zero rejects the pair
    virtual void ReportCollision(int report, Touch* touch) {}      // slot 2, CollisionReport and the touch made, or 0
    virtual CollisionInterface* NextChild() { return 0; }               // slot 3, the next child
};
SIZE_CHECK(CollisionInterface, 0x4);

#endif
