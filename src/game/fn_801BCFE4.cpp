extern "C" { extern int gProfilerRunning; extern int lbl_80405F64; }
extern "C" int fn_801BCFE4() {
    if (!gProfilerRunning) return 0;
    return lbl_80405F64;
}
