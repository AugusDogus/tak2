#include "port/types.h"
extern "C" { extern GP(char) gProfilerRecords; extern S32 lbl_80405F4C; extern S32 lbl_8040566C; }
extern "C" void Profiler__AccumulateSection(int idx) {
    char* rec = (char*)(idx * 0x228 + (unsigned)gProfilerRecords);
    int dt = lbl_80405F4C - *(S32*)(rec + 0x1d4);
    if (dt < 0) dt = 0;
    int s = lbl_8040566C * 4;
    *(S32*)(rec + s) = *(S32*)(rec + s) + dt;
}
