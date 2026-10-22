extern "C" { extern int lbl_80405638[2]; extern int* lbl_80405F2C; }
extern "C" void fn_801B9E58(int i) {
    if (i > 1) return;
    lbl_80405F2C[8] = lbl_80405638[i];
}
