extern "C" void UiAnimator__Stop(char*);
extern "C" void fn_802D1DAC(char* o) {
    int n = 4;
    char* a = o + 0x3c4;
    char* j = o + 0x9f4;
    char* i = o + 0x9c4;
    char* h = o + 0x514;
    char* g = o + 0x4e4;
    char* f = o + 0x4b4;
    char* e = o + 0x484;
    char* d = o + 0x454;
    char* c = o + 0x424;
    char* b = o + 0x3f4;
    UiAnimator__Stop(o);
    UiAnimator__Stop(o + 0x34);
    UiAnimator__Stop(o + 0x64);
    UiAnimator__Stop(o + 0x94);
    UiAnimator__Stop(o + 0xc4);
    UiAnimator__Stop(o + 0xf4);
    UiAnimator__Stop(o + 0x124);
    UiAnimator__Stop(o + 0x244);
    UiAnimator__Stop(o + 0x274);
    UiAnimator__Stop(o + 0x2a4);
    UiAnimator__Stop(o + 0x2d4);
    UiAnimator__Stop(o + 0x304);
    UiAnimator__Stop(o + 0x334);
    UiAnimator__Stop(o + 0x364);
    UiAnimator__Stop(o + 0x394);
    UiAnimator__Stop(o + 0x214);
    UiAnimator__Stop(o + 0x154);
    UiAnimator__Stop(o + 0x184);
    UiAnimator__Stop(o + 0x1b4);
    UiAnimator__Stop(o + 0x1e4);
    for (; n; n--) {
        UiAnimator__Stop(a); a += 0x180;
        UiAnimator__Stop(b); b += 0x180;
        UiAnimator__Stop(c); c += 0x180;
        UiAnimator__Stop(d); d += 0x180;
        UiAnimator__Stop(e); e += 0x180;
        UiAnimator__Stop(f); f += 0x180;
        UiAnimator__Stop(g); g += 0x180;
        UiAnimator__Stop(h); h += 0x180;
        UiAnimator__Stop(i); i += 0x60;
        UiAnimator__Stop(j); j += 0x60;
    }
}
