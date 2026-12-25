extern "C" {
extern int lbl_8040564C; extern int lbl_80405650; extern int lbl_80405658;
extern long long lbl_80405F58; extern long long lbl_80405F48;
long long OSGetTime(); long long fn_801963A4(...);
}
// Milliseconds since fn_801BC648 (cached value when the clock is frozen).
extern "C" int fn_801BC6C4() {
    if (lbl_8040564C) return lbl_80405650;
    long long now = OSGetTime();
    long long t = now;
    int t1 = 0x80000000; unsigned tpms = *(unsigned*)((char*)t1 + 0xf8) / 4000;
    long long start = lbl_80405F58;
    lbl_80405F48 = t;
    long long ms = fn_801963A4(t - start, (long long)tpms);
    lbl_80405658 = (int)ms;
    return (int)ms;
}
