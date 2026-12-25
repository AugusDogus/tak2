#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Item {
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
    virtual Item* Next();           // vtable +0x330
    virtual void m102();
    virtual int Activate();         // vtable +0x340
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
extern GP(char) gGame;              // HUD
int fn_802D2358(void*);                 // number of children
Item* fn_8003DC0C(char*, int);          // menu item n
void fn_802D2690(void*);
void Sphere__EnsureAnimSet(void*, int);
void UiAnimator__ClearKeys(void*);                // clear keys
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);  // add key
void UiAnimator__Restart(void*, int);
void fn_802D3DC0(void*);
}

// Menu intro: every item fades in with a delay of 0.2 s per position (or slides in when the
// HUD flag +0xac is set).
extern "C" void fn_8003E6D4(char* s) {
    char* m = s + 0x10;
    int n = fn_802D2358(m);
    Item* it = fn_8003DC0C(m, 0);
    for (int i = 0; i < n; i++) {
        fn_802D2690((char*)it + 0x85c);
        if (!F(void*, it, 0x824)) Sphere__EnsureAnimSet((char*)it + 0x6c0, 0);
        if (!F(int, gGame, 0xac)) {
            char* a = F(char*, it, 0x824) + 0x304;
            UiAnimator__ClearKeys(a);
            fn_802C71CC(F(char*, it, 0x824) + 0x304, 1);
            float t = (float)i * 0.2f;
            fn_802C6DA8(F(char*, it, 0x824) + 0x304, t, 0.0f);
            fn_802C6DA8(F(char*, it, 0x824) + 0x304, t + 1.0f, 1.0f);
            UiAnimator__Restart(F(char*, it, 0x824) + 0x304, 0);
        } else {
            Sphere__EnsureAnimSet((char*)it + 0x524, 0);
            UiAnimator__ClearKeys(F(char*, it, 0x688) + 0x304);
            fn_802C6DA8(F(char*, it, 0x688) + 0x304, 0.0f, 0.0f);
            fn_802C6DA8(F(char*, it, 0x688) + 0x304, (float)i * 0.2f + 1.0f, 1.0f);
            UiAnimator__Restart(F(char*, it, 0x688) + 0x304, 0);
        }
        it = it->Next();
    }
    fn_802D3DC0(s + 0x1b8);
}
