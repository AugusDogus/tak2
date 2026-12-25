extern "C" {
extern int lbl_80405664; extern void* gProfilerRecords; extern void* lbl_80405660;
extern int lbl_80405674, lbl_80405F64, gProfilerRunning, lbl_80405678, lbl_8040566C, lbl_80405670;
void* MemAlloc(int, int); void* memset(void*, int, unsigned); void Profiler__InitTimingBars();
}
extern "C" void Profiler_Init(unsigned n) {
    if (n) {
        if (n <= 0x11) lbl_80405664 = 0x12;
        else lbl_80405664 = n;
        gProfilerRecords = MemAlloc(lbl_80405664 * 0x228, 8);
        memset(gProfilerRecords, 0, lbl_80405664 * 0x228);
        lbl_80405660 = MemAlloc(lbl_80405664 * 4, 8);
        lbl_80405F64 = 0;
        gProfilerRunning = 0;
        lbl_80405678 = 0;
        lbl_8040566C = 0;
        lbl_80405670 = 0;
        lbl_80405674 = 0;
        Profiler__InitTimingBars();
    }
}
