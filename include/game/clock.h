#ifndef GAME_CLOCK_H
#define GAME_CLOCK_H
// Frame clock update shared by fn_80056BF0 and the application loop fn_801AB854 (inlined there three
// times): reads the tick counter, clamps the step, derives the fixed-step length and advances the
// accumulators of the clock block lbl_803D525C.
extern "C" {
#ifndef TAK2_HOST
extern char lbl_803D525C[];
#else
#define lbl_803D525C ((char*)GM(0x803D525C))
#endif
#ifndef TAK2_HOST
extern unsigned char lbl_803D6C40;       // fixed frame length (1/60 s units)
#else
#define lbl_803D6C40 (Ref<unsigned char>(GM(0x803D6C40)))       // fixed frame length (1/60 s units)
#endif
unsigned fn_801BC6C4();
}
#ifndef F
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#endif
static inline void ClockHead() {
    char* k = lbl_803D525C;
    unsigned now = fn_801BC6C4();
    F(unsigned, k, 4) = now;
    if (now < F(unsigned, k, 8)) F(unsigned, k, 8) = now;
    unsigned d = F(unsigned, k, 4) - F(unsigned, k, 8);
    F(unsigned, k, 8) = F(unsigned, k, 4);
    F(unsigned, k, 0xc) = d;
    if (d > F(unsigned, k, 0x48)) F(unsigned, k, 0xc) = F(unsigned, k, 0x48);
    switch (F(int, k, 0x3c)) {
    case 0:
        F(unsigned, k, 0x10) = 0;
        if (F(int, k, 0x44)) {
            F(unsigned, k, 0x10) = (unsigned)((float)(int)lbl_803D6C40 * 16.666667f);
            F(int, k, 0x44) = 0;
        }
        break;
    case 1: F(unsigned, k, 0x10) = F(unsigned, k, 0xc) >> F(int, k, 0x40); break;
    case 2: F(unsigned, k, 0x10) = F(unsigned, k, 0xc) << F(int, k, 0x40); break;
    default: F(unsigned, k, 0x10) = F(unsigned, k, 0xc); break;
    }
}
static inline void ClockTail() {
    char* k = lbl_803D525C;
    unsigned st = F(unsigned, k, 0x10);
    float fs = (float)st * 0.001f;
    float r = F(float, k, 0x34) * fs + F(float, k, 0x38) * F(float, k, 0x28);
    int t18 = F(int, k, 0x18);
    float t24 = F(float, k, 0x24), t30 = F(float, k, 0x30);
    F(int, k, 0) += 1;
    F(int, k, 0x18) = t18 + st;
    F(float, k, 0x24) = t24 + fs;
    F(float, k, 0x30) = t30 + r;
    F(int, k, 0x14) = t18;
    F(float, k, 0x1c) = fs;
    F(float, k, 0x20) = t24;
    F(float, k, 0x28) = r;
    F(float, k, 0x2c) = t30;
}
static inline void ClockTick() { ClockHead(); ClockTail(); }
#endif
