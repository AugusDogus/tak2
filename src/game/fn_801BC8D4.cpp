// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int Profiler_SetName(int, const char*, int);
extern S32 lbl_80405668;
}
// Register the profiler categories.
extern "C" void Profiler__InitTimingBars(void) {
    lbl_80405668 = 0;
    Profiler_SetName(0, "Entire loop", 1);
    Profiler_SetName(1, "Render Async", 0);
    Profiler_SetName(2, "Vsync", 0);
    Profiler_SetName(3, "Render (immediate)", 0);
    Profiler_SetName(4, "Collision tests", 0);
    Profiler_SetName(5, "Sprite Render", 0);
    Profiler_SetName(6, "Particle Render", 0);
    Profiler_SetName(7, "Walk scene tree", 0);
    Profiler_SetName(8, "Render buckets", 0);
    Profiler_SetName(9, "Render shadows", 0);
    Profiler_SetName(0xA, "Create shadows", 0);
    Profiler_SetName(0xB, "Master list", 0);
    Profiler_SetName(0xC, "Copy bones", 0);
    Profiler_SetName(0xD, "Motion Processing", 0);
    Profiler_SetName(0xE, "Script Processing", 0);
    Profiler_SetName(0xF, "Animated height fields", 0);
    Profiler_SetName(0x10, "File load", 0);
    Profiler_SetName(0x11, "DBL parse", 0);
}
