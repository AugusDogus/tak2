// CStageEntity: what the virtual functions do in entities that do not override them.
#include "game/functions.h"
#include "game/entity.h"
#include "game/inline/timing_bars.h"

int CStageEntity::GetStageVolume(StageVolume* out) { return 0; }

CollisionInterface* CStageEntity::GetCollisionInterface(CStageEntity* other) { return 0; }

int CStageEntity::EndCollision(Contact* contact) { return 1; }

void CStageEntity::DebugDraw(Contact* contact) {}

const char* CStageEntity::GetTypeName() { return "StageEntity"; }

void CStageEntity::AppendInstanceName(char* text) {}

// Nothing uses the object of this class, whose name is a guess.
struct StageEntityState {
    S32 value;
    StageEntityState();
};
static StageEntityState gStageEntityState;
StageEntityState::StageEntityState() { value = 0; }

// The bars of the display "Stage Timings". Retail's linker dropped the function; its code is a guess.
extern "C" const char* StageTimings__Dropped1(const TimingBar** bars, int* count)
{
    static const TimingBar kBars[] = {
        { "Advance          ", 1, 7, 0 },
        { "Control        ", 1, 7, 0 },
        { "Build Cluster  ", 1, 7, 0 },
        { "Protagonist    ", 1, 7, 0 },
        { "First Scatter", 1, 7, 0 },
        { "Cluster      ", 1, 7, 0 },
        { "Last Scatter ", 1, 7, 0 },
        { "Non-Protagonist", 1, 7, 0 },
        { "Animate        ", 1, 7, 0 },
        { "Chain OBB    ", 1, 7, 1 },
        { "Chain Prep   ", 1, 7, 1 },
        { "Anim Process ", 1, 7, 1 },
        { "Chain Sim  ", 1, 7, 1 },
        { "Garbage        ", 1, 7, 0 },
        { "Debug          ", 1, 7, 1 },
    };
    *bars = kBars;
    *count = sizeof(kBars) / sizeof(kBars[0]);
    return "Stage Timings";
}
