extern "C" { extern int lbl_80405638[2]; extern int* gCurMemPool; }
extern "C" void fn_801B9E58(int i) {
    if (i > 1) return;
    gCurMemPool[8] = lbl_80405638[i];
}
