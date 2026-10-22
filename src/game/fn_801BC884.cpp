extern "C" {
extern int lbl_80405664; extern void* lbl_8040565C;
extern int lbl_80405674, lbl_80405F64, lbl_80405F68, lbl_80405678, lbl_8040566C, lbl_80405670;
void* memset(void*, int, unsigned); void fn_801BC8D4();
}
// Clear the profiler records and re-register the categories.
extern "C" void fn_801BC884() {
    memset(lbl_8040565C, 0, lbl_80405664 * 0x228);
    lbl_80405F64 = 0;
    lbl_80405F68 = 0;
    lbl_80405678 = 0;
    lbl_8040566C = 0;
    lbl_80405670 = 0;
    lbl_80405674 = 0;
    fn_801BC8D4();
}
