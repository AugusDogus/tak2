#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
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
    virtual void s27();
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
    virtual void V1a8();   // vtable +0x1a8
    virtual void s53();
    virtual void V1b8();   // vtable +0x1b8
};
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_8034C660[];
int fn_802CE0CC(void*);
void fn_802D3E3C(void*);
void fn_80062AE8(Page*);
void fn_801C09A4(char*, int, float, float);
}
// Open the HUD page: hide the screen's box at +0x757d8 if it is up (remember that), refresh,
// sound cue (owns its literals).
extern "C" void fn_800611DC(Page* p)
{
    int one = 1;
    F(int, p, 0x19c) = one;
    if (fn_802CE0CC(F(char*, lbl_80404F64, 0x388c) + 0x757d8)) {
        F(int, p, 0x4210) = one;
        fn_802D3E3C(F(char*, lbl_80404F64, 0x388c) + 0x757d8);
    }
    p->V1a8();
    fn_80062AE8(p);
    fn_801C09A4(lbl_8034C660, 0, 1.0f, 0.0f);
}
