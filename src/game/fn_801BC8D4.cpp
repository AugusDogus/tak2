extern "C" { extern int lbl_80405668; void fn_801BCCA8(int, const char*, int); }
// Register the profiler categories.
extern "C" void fn_801BC8D4() {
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
    fn_801BCCA8(10, "Create shadows", 0);
    fn_801BCCA8(11, "Master list", 0);
    fn_801BCCA8(12, "Copy bones", 0);
    fn_801BCCA8(13, "Motion Processing", 0);
    fn_801BCCA8(14, "Script Processing", 0);
    fn_801BCCA8(15, "Animated height fields", 0);
    fn_801BCCA8(16, "File load", 0);
    fn_801BCCA8(17, "DBL parse", 0);
}
