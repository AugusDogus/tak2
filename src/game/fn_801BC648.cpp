extern "C" {
extern long long lbl_80405F58; extern long long lbl_80405F48; extern int lbl_80405658; extern int lbl_8040567C;
extern int lbl_80405F60; extern int lbl_80405F44; extern int lbl_803D49B8[15];
long long OSGetTime(); int fn_801BC6C4();
}
extern "C" void fn_801BC648() {
    long long t = OSGetTime();
    lbl_80405F48 = t;
    lbl_80405F58 = t;
    int ms = fn_801BC6C4();
    lbl_80405658 = ms;
    if (lbl_8040567C) {
        lbl_80405F60 = ms;
        lbl_8040567C = 0;
    }
    lbl_80405F44 = 0;
    for (int i = 14; i >= 0; i--) lbl_803D49B8[i] = ms;
}
