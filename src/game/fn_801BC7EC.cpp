extern "C" {
extern int lbl_80405664; extern void* lbl_8040565C; extern void* lbl_80405660;
extern int lbl_80405674, lbl_80405F64, lbl_80405F68, lbl_80405678, lbl_8040566C, lbl_80405670;
void* fn_801BA0CC(int, int); void* memset(void*, int, unsigned); void fn_801BC8D4();
}
extern "C" void fn_801BC7EC(unsigned n) {
    if (n) {
        if (n <= 0x11) lbl_80405664 = 0x12;
        else lbl_80405664 = n;
        lbl_8040565C = fn_801BA0CC(lbl_80405664 * 0x228, 8);
        memset(lbl_8040565C, 0, lbl_80405664 * 0x228);
        lbl_80405660 = fn_801BA0CC(lbl_80405664 * 4, 8);
        lbl_80405F64 = 0;
        lbl_80405F68 = 0;
        lbl_80405678 = 0;
        lbl_8040566C = 0;
        lbl_80405670 = 0;
        lbl_80405674 = 0;
        fn_801BC8D4();
    }
}
