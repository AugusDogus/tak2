extern "C" {
extern int lbl_80405F44; extern int lbl_803D49B8[15]; extern float lbl_80405654;
extern const float lbl_80379FA0[];   // 1/15000: 15 frames of milliseconds -> seconds per frame
extern const float lbl_80379FA4[];   // 0.1: longest frame delta
int fn_801BC6C4();
}
// Frame delta in seconds: time across the 15-sample ring of millisecond stamps / 15, at most 0.1.
extern "C" void fn_801BC750() {
    int ms = fn_801BC6C4();
    int idx = lbl_80405F44;
    float dt = (float)(unsigned)(ms - lbl_803D49B8[idx]) * lbl_80379FA0[0];
    lbl_80405654 = dt;
    if (!(dt <= lbl_80379FA4[0])) lbl_80405654 = lbl_80379FA4[0];
    lbl_803D49B8[idx] = ms;
    idx++;
    lbl_80405F44 = idx;
    if (idx == 15) lbl_80405F44 = 0;
}
