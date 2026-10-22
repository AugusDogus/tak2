extern "C" { int fn_80190C20(const char* a, const char* b); extern char lbl_80389F10[]; extern char lbl_80389F18[]; extern char lbl_80389B50[]; extern char lbl_80389F24[]; extern char lbl_80389F34[]; extern char lbl_80389F40[]; }
extern "C" int fn_802DF080(int u, const char* s) {
    if (fn_80190C20(s, lbl_80389F10) == 0) return 2;
    if (fn_80190C20(s, lbl_80389F18) == 0) return 3;
    if (fn_80190C20(s, lbl_80389B50) == 0) return 1;
    if (fn_80190C20(s, lbl_80389F24) == 0) return 5;
    if (fn_80190C20(s, lbl_80389F34) == 0) return 4;
    if (fn_80190C20(s, lbl_80389F40) == 0) return 6;
    return -1;
}
