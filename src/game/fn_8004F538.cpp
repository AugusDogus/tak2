#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Text {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void SetAlign(float, float);   // vtable +0xe0
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void Show();   // vtable +0x1a8
    virtual void s53();
    virtual void Hide();   // vtable +0x1b8
    virtual void s55();
    virtual void s56();
    virtual void Update();   // vtable +0x1d0
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void SetText(const char*);   // vtable +0x338
};
extern "C" {
extern GP(Text) lbl_8039165C[];            // counter texts
extern F32 lbl_8039166C[];            // x
extern F32 lbl_8039167C[];            // y
extern F32 lbl_8039168C[];            // x offset
extern F32 lbl_8039169C[];            // y offset
extern char lbl_8034BB90[];
extern char lbl_8034E608[];             // "%d/%d"
extern char lbl_8034E610[];             // "%d"
extern F32 lbl_8034E614[];
extern F32 lbl_8034E618[];
extern F32 lbl_8034E61C[];
extern F32 lbl_8034E620[];
float fn_8004F3D0(void*, float);        // screen x
float fn_8004F3E0(void*, float);        // screen y
Text* fn_8004F3F0(float, float, float); // create a text
int fn_8018E650(char*, const char*, ...);   // sprintf
}

// Show counter idx as "cur/max" (or just "cur" without a maximum); hidden when cur and show
// are both 0. The text is created on first use.
extern "C" void fn_8004F538(void* v, unsigned int cur, int idx, int show, unsigned int max) {
    if (!lbl_8039165C[idx]) {
        if (max) {
            float x = fn_8004F3D0(v, lbl_8039166C[idx]) + lbl_8039168C[idx];
            lbl_8039165C[idx] = fn_8004F3F0(x, fn_8004F3E0(v, lbl_8039167C[idx]) + lbl_8039169C[idx], lbl_8034E614[0]);
        } else {
            float x = fn_8004F3D0(v, lbl_8039166C[idx]) + lbl_8039168C[idx];
            lbl_8039165C[idx] = fn_8004F3F0(x, fn_8004F3E0(v, lbl_8039167C[idx]) + lbl_8039169C[idx], lbl_8034E618[0]);
        }
    }
    char buf[128];
    if (!cur && !show) {
        fn_8018E650(buf, lbl_8034BB90);
        lbl_8039165C[idx]->Hide();
        return;
    }
    if (max) {
        if (cur > max) fn_8018E650(buf, lbl_8034E608, max, max);
        else fn_8018E650(buf, lbl_8034E608, cur, max);
    } else {
        fn_8018E650(buf, lbl_8034E610, cur);
    }
    lbl_8039165C[idx]->SetText(buf);
    lbl_8039165C[idx]->SetAlign(lbl_8034E61C[0], lbl_8034E620[0]);
    lbl_8039165C[idx]->Update();
    lbl_8039165C[idx]->Show();
}
