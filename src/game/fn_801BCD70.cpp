// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
unsigned int fn_801BC6C4(void);
void Profiler__AccumulateSection(int);
extern S32 gProfilerStack[];
extern S32 gProfilerRecords;
extern unsigned long long gTimerLo_A;
extern S32 gProfilerRunning;
extern S32 gProfilerDepth;

void Profiler_Start(int id) {
    if (gProfilerRecords != 0) {
        if (id != -1) {
            if (gProfilerRunning != 0) {
                int off = id * 0x228;
                fn_801BC6C4();
                char* sec = PORT_PTR(char, off + gProfilerRecords);
                if (PORT_F(U32, sec, 0x1D8) == 1) {
                    PORT_F(unsigned long long, sec, 0x1D0) = gTimerLo_A;
                    return;
                }
                if (gProfilerDepth > 0) {
                    Profiler__AccumulateSection(gProfilerStack[gProfilerDepth - 1]);
                }
                char* top = PORT_PTR(char, off + gProfilerRecords);
                S32* cnt = &gProfilerDepth;
                unsigned long long ts = gTimerLo_A;
                int idx = *cnt;
                gProfilerStack[idx] = id;
                idx += 1;
                *cnt = idx;
                PORT_F(unsigned long long, top, 0x1D0) = ts;
            }
        }
    }
}
}
