#ifndef GAME_ACTOR_MGR_H
#define GAME_ACTOR_MGR_H
// The manager of all actors of the stage.
#include "game/check.h"
#include "game/actor.h"
#include "game/pool.h"
#include "game/rigid_body.h"

// Sections of the profiler for the update of a frame, registered as "Stage profile: ADVANCE" and so on. The others are in
// game/engine.h.
enum StageProfile {
    PROFILE_STAGE_ADVANCE = 0x12,
    PROFILE_STAGE_BEGIN_FRAME = 0x13,
    PROFILE_STAGE_BUILD_CLUSTER = 0x14,
    PROFILE_STAGE_PROTAGONIST = 0x15,
    PROFILE_STAGE_FIRST_SCATTER = 0x16,
    PROFILE_STAGE_CLUSTER = 0x17,
    PROFILE_STAGE_LAST_SCATTER = 0x18,
    PROFILE_STAGE_NON_PROTAGONIST = 0x19,
    PROFILE_STAGE_ANIMATE = 0x1A,
    PROFILE_STAGE_CHAIN_OBB = 0x1B,
    PROFILE_STAGE_CHAIN_PREP = 0x1C,
    PROFILE_STAGE_ANIM_PROCESS = 0x1D,
    PROFILE_STAGE_CHAIN_SIM = 0x1E,
    PROFILE_STAGE_GARBAGE = 0x1F,
    PROFILE_STAGE_DEBUG = 0x20,
    PROFILE_STAGE_END_FRAME = 0x21
};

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
