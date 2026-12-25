extern "C" { int sprintf(char* d, const char* f, ...); void fn_802DEEA4(void* a, void* b, char* buf, char* buf2); int fn_801C2160(int g, char* b); int fn_802DCADC(void* a, void* b, char* buf); extern char lbl_80389B98[]; extern int gConsole; }
extern "C" int fn_802DD1E0(void* a, void* b) {
    char buf[0x100];
    char buf2[0x100];
    for (int i = 0; i < 16; i++) {
        sprintf(buf, lbl_80389B98, i);
        fn_802DEEA4(a, b, buf, buf2);
        if (fn_801C2160(gConsole, buf2)) fn_802DCADC(a, b, buf);
    }
    return 1;
}
