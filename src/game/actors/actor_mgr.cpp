// CActorMgr: construction, destruction and the names of its profiler sections.
#include "game/functions.h"
#include "game/actor_mgr.h"

CActorMgr::CActorMgr()
    : nodePool(0x40, 0), all(this), nonProtagonists(this), protagonists(this), activeNonProtagonists(this), activeProtagonists(this),
      asleepNonProtagonists(this), asleepProtagonists(this), toWake(this), toSleep(this)
{
}

// Destructor of CActorMgr.
extern "C" void CActorMgr__dtor(CActorMgr* self, int flags)
{
    ProtagonistGroup__Destroy(&self->physics, 2);
    self->toSleep.ActorList::~ActorList();
    self->toWake.ActorList::~ActorList();
    self->asleepProtagonists.ActorList::~ActorList();
    self->asleepNonProtagonists.ActorList::~ActorList();
    self->activeProtagonists.ActorList::~ActorList();
    self->activeNonProtagonists.ActorList::~ActorList();
    self->protagonists.ActorList::~ActorList();
    self->nonProtagonists.ActorList::~ActorList();
    self->all.ActorList::~ActorList();
    self->nodePool.~NodePool<ActorListNode>();
    if (flags & 1) operator delete(self);
}

// Names the sections that this manager measures.
extern "C" void Profiler__InitStageTimingBars(CActorMgr* self)
{
    ProtagonistGroup__InitStageTimingBars(&self->physics);
    Profiler__SetName(PROFILE_STAGE_ADVANCE, "Stage profile: ADVANCE", 0);
    Profiler__SetName(PROFILE_STAGE_BEGIN_FRAME, "Stage profile: BEGIN_FRAME", 0);
    Profiler__SetName(PROFILE_STAGE_BUILD_CLUSTER, "Stage profile: BUILD_CLUSTER", 0);
    Profiler__SetName(PROFILE_STAGE_PROTAGONIST, "Stage profile: PROTAGONIST", 0);
    Profiler__SetName(PROFILE_STAGE_FIRST_SCATTER, "Stage profile: FIRST_SCATTER", 0);
    Profiler__SetName(PROFILE_STAGE_CLUSTER, "Stage profile: CLUSTER", 0);
    Profiler__SetName(PROFILE_STAGE_LAST_SCATTER, "Stage profile: LAST_SCATTER", 0);
    Profiler__SetName(PROFILE_STAGE_NON_PROTAGONIST, "Stage profile: NON_PROTAGONIST", 0);
    Profiler__SetName(PROFILE_STAGE_ANIMATE, "Stage profile: ANIMATE", 0);
    Profiler__SetName(PROFILE_STAGE_CHAIN_OBB, "Stage profile: CHAIN_OBB", 0);
    Profiler__SetName(PROFILE_STAGE_CHAIN_PREP, "Stage profile: CHAIN_PREP", 0);
    Profiler__SetName(PROFILE_STAGE_ANIM_PROCESS, "Stage profile: ANIM_PROCESS", 0);
    Profiler__SetName(PROFILE_STAGE_CHAIN_SIM, "Stage profile: CHAIN_SIM", 0);
    Profiler__SetName(PROFILE_STAGE_GARBAGE, "Stage profile: GARBAGE", 0);
    Profiler__SetName(PROFILE_STAGE_DEBUG, "Stage profile: DEBUG", 0);
    Profiler__SetName(PROFILE_STAGE_END_FRAME, "Stage profile: END_FRAME", 0);
}
