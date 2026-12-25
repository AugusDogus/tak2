// CActorMgr: construction, destruction and the names of its profiler sections.
#include "game/functions.h"
#include "game/actor_mgr.h"

GP(CActorMgr) gActorMgr = 0;

CActorMgr::CActorMgr()
    : all(&nodes), nonProtagonists(&nodes), protagonists(&nodes), activeNonProtagonists(&nodes), activeProtagonists(&nodes),
      asleepNonProtagonists(&nodes), asleepProtagonists(&nodes), toWake(&nodes), toSleep(&nodes)
{
}

CActorMgr::~CActorMgr() {}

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
