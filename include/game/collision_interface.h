#ifndef GAME_COLLISION_INTERFACE_H
#define GAME_COLLISION_INTERFACE_H
#include "port/types.h"
#include "game/check.h"

struct CollisionPair;
struct CollisionShape;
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

// The interface of an entity with one shape, vtable 0x80344E68 (descriptive name).
class SingleShapeInterface : public CollisionInterface {
public:
    GP(CollisionShape) shape;   // 0x04

    SingleShapeInterface() { shape = 0; }
    void SetShape(void* s) { shape = (CollisionShape*)s; }
    virtual void* GetCollisionShape() { return shape; }            // slot 0, 0x80003EC0
};
SIZE_CHECK(SingleShapeInterface, 8);

#endif
