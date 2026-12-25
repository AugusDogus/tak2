#ifndef GAME_ACTOR_MGR_H
#define GAME_ACTOR_MGR_H
// The manager of all actors of the stage.
#include "game/check.h"
#include "game/actor.h"
#include "game/pool.h"
#include "game/rigid_body.h"

// All actors of the stage and their update order (class name by analogy with CActorMgr__Advance).
class CActorMgr : public ActorListOwner {
public:
    NodePool<ActorListNode> nodePool; // 0x04
    ActorList all;                  // 0x14
    ActorList nonProtagonists;      // 0x20
    ActorList protagonists;         // 0x2C
    ActorList activeNonProtagonists; // 0x38
    ActorList activeProtagonists;   // 0x44
    ActorList asleepNonProtagonists; // 0x50
    ActorList asleepProtagonists;   // 0x5C
    ActorList toWake;               // 0x68, moved to the active lists twice in a frame
    ActorList toSleep;              // 0x74, moved to the asleep lists
    ProtagonistGroup physics;       // 0x80, groups of colliding actors

    CActorMgr();                                                            // 0x80253A80
};
SIZE_CHECK(CActorMgr, 0xDC);
OFFSET_CHECK(CActorMgr, all, 0x14);
OFFSET_CHECK(CActorMgr, toSleep, 0x74);
OFFSET_CHECK(CActorMgr, physics, 0x80);

#endif
