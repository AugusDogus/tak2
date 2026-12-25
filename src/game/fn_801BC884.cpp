extern "C" {
extern int lbl_80405664; extern void* gProfilerRecords;
extern int lbl_80405674, lbl_80405F64, gProfilerRunning, lbl_80405678, lbl_8040566C, lbl_80405670;
void* memset(void*, int, unsigned); void Profiler__InitTimingBars();
}
// Clear the profiler records and re-register the categories.
extern "C" void fn_801BC884() {
    memset(gProfilerRecords, 0, lbl_80405664 * 0x228);
    lbl_80405F64 = 0;
    gProfilerRunning = 0;
    lbl_80405678 = 0;
    lbl_8040566C = 0;
    lbl_80405670 = 0;
    lbl_80405674 = 0;
    Profiler__InitTimingBars();
}
