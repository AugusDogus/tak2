extern "C" { int strcasecmp(const char* a, const char* b); extern char lbl_80389F10[]; extern char lbl_80389F18[]; extern char lbl_80389B50[]; extern char lbl_80389F24[]; extern char lbl_80389F34[]; extern char lbl_80389F40[]; }
extern "C" int MaterialLayer__ParseTevMode(int u, const char* s) {
    if (strcasecmp(s, lbl_80389F10) == 0) return 2;
    if (strcasecmp(s, lbl_80389F18) == 0) return 3;
    if (strcasecmp(s, lbl_80389B50) == 0) return 1;
    if (strcasecmp(s, lbl_80389F24) == 0) return 5;
    if (strcasecmp(s, lbl_80389F34) == 0) return 4;
    if (strcasecmp(s, lbl_80389F40) == 0) return 6;
    return -1;
}
