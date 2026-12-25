#ifndef GAME_ROPE_H
#define GAME_ROPE_H
// CRope, a rope to climb and swing on, and the function that lays it out between two points.
#include "port/types.h"
#include "game/chain.h"
#include "game/check.h"
#include "game/simple.h"

class Path;

// Rope of CRope, at 0x40C of it; adds only a vtable (descriptive name). vtable 0x8037E070
class RopeChain : public DynamicBoneChain {
public:
    // The destructor, slot 0, is made by the compiler: 0x8020C448.
};
SIZE_CHECK(RopeChain, 0x17C);

// CRope::attachFlags
enum RopeAttachFlags {
    kRopeAttached = 0x1,            // has a second point, also while the node is released
    kRopeTimedReset = 0x2,
    kRopeLeaveSceneReset = 0x4,
    kRopeSendEvent = 0x8,           // setting attach_event
    kRopeAllowRelease = 0x10
};

// CRope::attachState
enum RopeAttachState {
    kRopeFixed = 0,                 // the node stays at the attach point
    kRopeHeld = 1,                  // it follows heldPosition
    kRopeReleased = 2,
    kRopeWaitLeaveScene = 3,        // fixed again when the rope is out of sight
    kRopeWaitTime = 4               // fixed again after resetTime
};

// CRope::motion
enum RopeMotion {
    kRopeMoving = 0,
    kRopeSwinging = 1,              // by itself, setting rope_autoSwinger
    kRopeSettling = 2,
    kRopeResting = 3                // not simulated
};

// A rope to climb and swing on. The type name is original, the C by analogy; settings: rope_info.
class CRope : public CSimple {
public:
    RopeChain chain;                // 0x40C
    Colliders hits;                 // 0x588, shapes that touched the rope
    GP(CollisionShape) hitItems[20];// 0x598, storage of hits
    S32 attachFlags;                // 0x5E8, RopeAttachFlags
    S32 attachState;                // 0x5EC, RopeAttachState
    S32 attachNode;                 // 0x5F0, setting attach_node
    GP(Vec3f) attachPositions;      // 0x5F4, of all nodes while the rope is attached
    GP(Vec3f) heldPosition;         // 0x5F8
    S32 attachEvent;                // 0x5FC, event id
    F32 resetTime;                  // 0x600
    F32 resetTimeLeft;              // 0x604
    S32 slippery;                   // 0x608
    S32 pump;                       // 0x60C
    S32 grabable;                   // 0x610, an avatar may pull it in; argument of Rope__SetGrabable
    S32 hasSwingTarget;             // 0x614, setting rope_target
    F32 targetHeading;              // 0x618, direction of the swing
    S32 autoSwinger;                // 0x61C
    F32 swingSide;                  // 0x620, 1 or -1
    F32 swingTime;                  // 0x624, since the push changed its side
    S32 swingStart;                 // 0x628, begin to swing in the next update
    F32 autoSwingStrength;          // 0x62C
    S32 motion;                     // 0x630, RopeMotion
    F32 settleTime;                 // 0x634, when it began to settle
    GP(Path) ownedPath;             // 0x638, only the destructor uses it, which deletes it; most likely a path
    S32 showBounds;                 // 0x63C, the box around the chain is drawn; nothing sets it
    S32 unk_640;
    S32 unk_644;

    int IsSettling() const { return settleTime > 0.0f; }                // called by nothing, a guess from its constant

    CRope();                                                            // 0x801FF9B0
    virtual const char* GetTypeName();                                  // slot 4, 0x80201C78
    virtual void AppendInstanceName(char* text);                           // slot 5, 0x80201C84
    virtual ~CRope();                                                   // slot 6, 0x801FFA54
    virtual void UpdateModel();                                           // slot 12, 0x80201848
    virtual void PreUpdate();                                           // slot 14, 0x80200F6C
    virtual void PostUpdate();                                           // slot 16, 0x80201804
    virtual void BeginStep();                               // slot 25, 0x80201694
    virtual void Move(F32 dt);                               // slot 26, 0x802016C4
    virtual void EndStep(F32 dt);                               // slot 27, 0x80201770
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x80201914
    virtual int Setup();                                           // slot 45, 0x801FFAF4
    virtual int GetCollisionUse() { return 7; }   // slot 55, 0x8020C468
};
SIZE_CHECK(CRope, 0x648);
OFFSET_CHECK(CRope, hits, 0x588);
OFFSET_CHECK(CRope, attachFlags, 0x5E8);
OFFSET_CHECK(CRope, resetTime, 0x600);
OFFSET_CHECK(CRope, motion, 0x630);

// Function of one variable for MathUtil__FindRootSecant, which looks for its root.
struct RootFunction {
    virtual int ReturnsZero();                                      // slot 0, 0x801B7684
    virtual int Eval(float x, F32* y) = 0;          // 0 if there is no value at x
};

// Length of a catenary with the parameter x, less the length of the rope. The parameter is the radius of the curve
// at its lowest point.
struct RopeCatenaryFunction : RootFunction {
    F32 length;                     // 0x04, of the rope
    F32 halfSpan;                   // 0x08, half the horizontal distance of the ends
    F32 shift;                      // 0x0C, atanh(height / length)

    RopeCatenaryFunction();
    virtual int Eval(float x, F32* y);
};
SIZE_CHECK(RopeCatenaryFunction, 0x10);

#endif
