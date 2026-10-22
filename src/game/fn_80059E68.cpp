#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TW {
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
    virtual void On();   // vtable +0x1a0
    virtual void s52();
    virtual void Off();   // vtable +0x1b0
};
struct Text : TW { char more[0x1ec - 0x19c]; };
struct Screen {
    char pad0[0x41d8];
    char a[0x43c4 - 0x41d8];
    char b[0x45b0 - 0x43c4];
    char c[0x4e2c - 0x45b0];
    char d[0x5018 - 0x4e2c];
    Text t6[6];
    char pad1[0x5ba0 - 0x5018 - 6 * 0x1ec];
    Text t8[8];
    char pad2[0x6b04 - 0x5ba0 - 8 * 0x1ec];
    S32 on;
};
extern "C" void fn_802D3DB4(void*);
extern "C" void fn_802D3E30(void*);
extern "C" void fn_80059E68(Screen* s, int on)
{
    s->on = on;
    if (on) {
        for (int i = 0; i < 6; i++) s->t6[i].On();
        for (int i = 0; i < 8; i++) s->t8[i].On();
        fn_802D3DB4(s->a);
        fn_802D3DB4(s->b);
        fn_802D3DB4(s->c);
        fn_802D3DB4(s->d);
    } else {
        for (int i = 0; i < 6; i++) s->t6[i].Off();
        for (int i = 0; i < 8; i++) s->t8[i].Off();
        fn_802D3E30(s->a);
        fn_802D3E30(s->b);
        fn_802D3E30(s->c);
        fn_802D3E30(s->d);
    }
}
