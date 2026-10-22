#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Spr {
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
    virtual void SetSize(float, float);   // vtable +0x80
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void Vb0(float, float);   // vtable +0xb0
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void Ve0(float, float);   // vtable +0xe0
};
extern "C" {
void fn_802D2230(void*, void*);
void fn_802D3EEC(void*, int);
float fn_802D2388();
float fn_802D23D4();
}
// HUD element layout: attach the three icon sprites and two texts to the element, each icon's
// label to its icon, full-screen size, centred (owns its literal).
extern "C" void fn_8005FAE0(Spr* s)
{
    char* i0 = (char*)s + 0x85c;
    char* i1 = (char*)s + 0x9f8;
    char* i2 = (char*)s + 0xb94;
    F(int, s, 0x14e4) = 0;
    fn_802D2230(s, i0);
    fn_802D2230(s, i1);
    fn_802D2230(s, i2);
    fn_802D2230(s, (char*)s + 0x12f4);
    fn_802D2230(s, (char*)s + 0x19c);
    fn_802D2230(i0, (char*)s + 0xd30);
    fn_802D2230(i1, (char*)s + 0xf1c);
    fn_802D2230(i2, (char*)s + 0x1108);
    fn_802D3EEC(i0, -1);
    fn_802D3EEC(i1, -1);
    fn_802D3EEC(i2, -1);
    float w = fn_802D2388();
    s->SetSize(w, fn_802D23D4());
    s->Ve0(0.5f, 0.5f);
    s->Vb0(0.5f, 0.5f);
}
