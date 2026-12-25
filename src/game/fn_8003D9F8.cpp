#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Menu {
    char data[0x198];
    virtual void Delete(int);       // vtable +0x08
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual void m57();
    virtual void m58();
    virtual void m59();
    virtual void m60();
    virtual void m61();
    virtual void m62();
    virtual void m63();
    virtual void m64();
    virtual void m65();
    virtual void m66();
    virtual void m67();
    virtual void m68();
    virtual void m69();
    virtual void m70();
    virtual void m71();
    virtual void m72();
    virtual void m73();
    virtual void m74();
    virtual void m75();
    virtual void m76();
    virtual void m77();
    virtual void m78();
    virtual void m79();
    virtual void m80();
    virtual void m81();
    virtual void m82();
    virtual void m83();
    virtual void m84();
    virtual void m85();
    virtual void m86();
    virtual void m87();
    virtual void m88();
    virtual void m89();
    virtual void m90();
    virtual void m91();
    virtual void m92();
    virtual void m93();
    virtual void m94();
    virtual void m95();
    virtual void m96();
    virtual void m97();
    virtual void m98();
    virtual void m99();
    virtual void m100();
    virtual void m101();
    virtual void m102();
    virtual void m103();
    virtual void m104();
    virtual void m105();
    virtual void m106();
    virtual void m107();
    virtual void m108();
    virtual void m109();
    virtual void m110();
    virtual void m111();
    virtual void Wrap();            // vtable +0x388
    virtual void Last();            // vtable +0x390
};
extern "C" {
extern S32 gRequestedLevel[];              // current level
extern char lbl_8034C650[];             // sound
extern const F32 lbl_8034C658[];
extern const F32 lbl_8034C65C[];
int Sfx_Play2D(const char*, float, int, float);   // play sound
}

// Select the previous item (the first when none); at the end the menu wraps. In the front end
// (level 0x34) a sound plays.
extern "C" void fn_8003D9F8(Menu* m) {
    char* cur = F(char*, m, 0x1a0);
    F(char*, m, 0x1a4) = cur;
    if (!cur) {
        F(char*, m, 0x1a0) = F(char*, m, 0x4);
    } else {
        char* n = F(char*, cur, 0xc);
        F(char*, m, 0x1a0) = n;
        if (!n) m->Wrap();
        else if (gRequestedLevel[0] == 0x34) Sfx_Play2D(lbl_8034C650, lbl_8034C658[0], 0, lbl_8034C65C[0]);
    }
}
