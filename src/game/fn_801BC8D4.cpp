// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801BCCA8(int, const char*, int);
extern S32 lbl_80405668;
}
// Register the profiler categories.
extern "C" void fn_801BC8D4(void) {
    lbl_80405668 = 0;
    fn_801BCCA8(0, "Entire loop", 1);
    fn_801BCCA8(1, "Render Async", 0);
    fn_801BCCA8(2, "Vsync", 0);
    fn_801BCCA8(3, "Render (immediate)", 0);
    fn_801BCCA8(4, "Collision tests", 0);
    fn_801BCCA8(5, "Sprite Render", 0);
    fn_801BCCA8(6, "Particle Render", 0);
    fn_801BCCA8(7, "Walk scene tree", 0);
    fn_801BCCA8(8, "Render buckets", 0);
    fn_801BCCA8(9, "Render shadows", 0);
    fn_801BCCA8(0xA, "Create shadows", 0);
    fn_801BCCA8(0xB, "Master list", 0);
    fn_801BCCA8(0xC, "Copy bones", 0);
    fn_801BCCA8(0xD, "Motion Processing", 0);
    fn_801BCCA8(0xE, "Script Processing", 0);
    fn_801BCCA8(0xF, "Animated height fields", 0);
    fn_801BCCA8(0x10, "File load", 0);
    fn_801BCCA8(0x11, "DBL parse", 0);
}
