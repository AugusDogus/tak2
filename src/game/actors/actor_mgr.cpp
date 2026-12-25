// CActorMgr: construction, destruction and the names of its profiler sections.
#define OWNS_8025013C
#include "game/functions.h"
#include "game/actor_mgr.h"

CActorMgr::CActorMgr()
    : nodePool(0x40, 0), all(this), nonProtagonists(this), protagonists(this), activeNonProtagonists(this), activeProtagonists(this),
      asleepNonProtagonists(this), asleepProtagonists(this), toWake(this), toSleep(this)
{
}

// Destructor. The compiler would make the same one, but the header does not declare it.
extern "C" void Cast__Destroy(CActorMgr* self, int flags)
{
    ProtagonistGroup__Destroy((char*)&self->physics, 2);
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

// Numbers of the profiler sections of a frame (descriptive names, after the texts).
enum StageProfile {
    kProfileAdvance = 0x12,
    kProfileBeginFrame,
    kProfileBuildCluster,
    kProfileProtagonist,
    kProfileFirstScatter,
    kProfileCluster,
    kProfileLastScatter,
    kProfileNonProtagonist,
    kProfileAnimate,
    kProfileChainObb,
    kProfileChainPrep,
    kProfileAnimProcess,
    kProfileChainSim,
    kProfileGarbage,
    kProfileDebug,
    kProfileEndFrame
};

extern "C" void Profiler__InitStageTimingBars(CActorMgr* self)
{
    fn_80246A68((char*)&self->physics);
    Profiler__SetName(kProfileAdvance, "Stage profile: ADVANCE", 0);
    Profiler__SetName(kProfileBeginFrame, "Stage profile: BEGIN_FRAME", 0);
    Profiler__SetName(kProfileBuildCluster, "Stage profile: BUILD_CLUSTER", 0);
    Profiler__SetName(kProfileProtagonist, "Stage profile: PROTAGONIST", 0);
    Profiler__SetName(kProfileFirstScatter, "Stage profile: FIRST_SCATTER", 0);
    Profiler__SetName(kProfileCluster, "Stage profile: CLUSTER", 0);
    Profiler__SetName(kProfileLastScatter, "Stage profile: LAST_SCATTER", 0);
    Profiler__SetName(kProfileNonProtagonist, "Stage profile: NON_PROTAGONIST", 0);
    Profiler__SetName(kProfileAnimate, "Stage profile: ANIMATE", 0);
    Profiler__SetName(kProfileChainObb, "Stage profile: CHAIN_OBB", 0);
    Profiler__SetName(kProfileChainPrep, "Stage profile: CHAIN_PREP", 0);
    Profiler__SetName(kProfileAnimProcess, "Stage profile: ANIM_PROCESS", 0);
    Profiler__SetName(kProfileChainSim, "Stage profile: CHAIN_SIM", 0);
    Profiler__SetName(kProfileGarbage, "Stage profile: GARBAGE", 0);
    Profiler__SetName(kProfileDebug, "Stage profile: DEBUG", 0);
    Profiler__SetName(kProfileEndFrame, "Stage profile: END_FRAME", 0);
}
