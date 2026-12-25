// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_80246A68(char *);
int Profiler_SetName(int, const char *, int);
}
extern "C" void Profiler__InitStageTimingBars(char *arg0) {
    fn_80246A68(arg0 + 0x80);
    Profiler_SetName(0x12, "Stage profile: ADVANCE", 0);
    Profiler_SetName(0x13, "Stage profile: BEGIN_FRAME", 0);
    Profiler_SetName(0x14, "Stage profile: BUILD_CLUSTER", 0);
    Profiler_SetName(0x15, "Stage profile: PROTAGONIST", 0);
    Profiler_SetName(0x16, "Stage profile: FIRST_SCATTER", 0);
    Profiler_SetName(0x17, "Stage profile: CLUSTER", 0);
    Profiler_SetName(0x18, "Stage profile: LAST_SCATTER", 0);
    Profiler_SetName(0x19, "Stage profile: NON_PROTAGONIST", 0);
    Profiler_SetName(0x1A, "Stage profile: ANIMATE", 0);
    Profiler_SetName(0x1B, "Stage profile: CHAIN_OBB", 0);
    Profiler_SetName(0x1C, "Stage profile: CHAIN_PREP", 0);
    Profiler_SetName(0x1D, "Stage profile: ANIM_PROCESS", 0);
    Profiler_SetName(0x1E, "Stage profile: CHAIN_SIM", 0);
    Profiler_SetName(0x1F, "Stage profile: GARBAGE", 0);
    Profiler_SetName(0x20, "Stage profile: DEBUG", 0);
    Profiler_SetName(0x21, "Stage profile: END_FRAME", 0);
}
