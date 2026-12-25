extern "C" void UiAnimator__Restart(char*, int);
extern "C" void fn_802D19DC(char* o, int arg) {
    UiAnimator__Restart(o, arg);
    char* pa = o + 0x3c4;
    UiAnimator__Restart(o + 0x34, arg);
    char* pj = o + 0x9f4;
    UiAnimator__Restart(o + 0x64, arg);
    char* pi = o + 0x9c4;
    UiAnimator__Restart(o + 0x94, arg);
    char* ph = o + 0x514;
    UiAnimator__Restart(o + 0xc4, arg);
    char* pg = o + 0x4e4;
    UiAnimator__Restart(o + 0xf4, arg);
    char* pf = o + 0x4b4;
    UiAnimator__Restart(o + 0x124, arg);
    char* pe = o + 0x484;
    UiAnimator__Restart(o + 0x244, arg);
    char* pd = o + 0x454;
    UiAnimator__Restart(o + 0x274, arg);
    char* pc = o + 0x424;
    UiAnimator__Restart(o + 0x2a4, arg);
    char* pb = o + 0x3f4;
    UiAnimator__Restart(o + 0x2d4, arg);
    int n = 4;
    UiAnimator__Restart(o + 0x304, arg);
    UiAnimator__Restart(o + 0x334, arg);
    UiAnimator__Restart(o + 0x364, arg);
    UiAnimator__Restart(o + 0x394, arg);
    UiAnimator__Restart(o + 0x214, arg);
    UiAnimator__Restart(o + 0x154, arg);
    UiAnimator__Restart(o + 0x184, arg);
    UiAnimator__Restart(o + 0x1b4, arg);
    UiAnimator__Restart(o + 0x1e4, arg);
    for (; n; n--) {
        UiAnimator__Restart(pa, arg); pa += 0x180;
        UiAnimator__Restart(pb, arg); pb += 0x180;
        UiAnimator__Restart(pc, arg); pc += 0x180;
        UiAnimator__Restart(pd, arg); pd += 0x180;
        UiAnimator__Restart(pe, arg); pe += 0x180;
        UiAnimator__Restart(pf, arg); pf += 0x180;
        UiAnimator__Restart(pg, arg); pg += 0x180;
        UiAnimator__Restart(ph, arg); ph += 0x180;
        UiAnimator__Restart(pi, arg); pi += 0x60;
        UiAnimator__Restart(pj, arg); pj += 0x60;
    }
}
