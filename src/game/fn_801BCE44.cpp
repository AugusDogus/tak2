#include "port/types.h"
extern "C" {
extern GP(char) gProfilerRecords; extern S32 gProfilerRunning; extern S32 gProfilerDepth; extern S32 gProfilerStack[]; extern long long gTimerLo_A;
int fn_801BC6C4(); void Profiler__AccumulateSection(int);
}
// Stop timing category idx and restart its parent on the nesting stack.
extern "C" void Profiler_Stop(int idx) {
    if (gProfilerRecords && idx != -1 && gProfilerRunning) {
        fn_801BC6C4();
        Profiler__AccumulateSection(idx);
        if (*(S32*)(gProfilerRecords + idx * 0x228 + 0x1d8) != 1) {
            gProfilerDepth = gProfilerDepth - 1;
            if (gProfilerDepth > 0) {
                int p = gProfilerStack[gProfilerDepth - 1];
                *(long long*)(gProfilerRecords + p * 0x228 + 0x1d0) = gTimerLo_A;
            }
        }
    }
}
