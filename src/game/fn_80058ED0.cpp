#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Spr {
    char data[0x198];
    virtual void s0();
    virtual void Init(int tex, int id, int, int, int);   // vtable +0x10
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
    virtual void SetSize(float w, float h);   // vtable +0x80
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void SetPos(float x, float y);   // vtable +0xa0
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
    virtual void SetUV(float, float, float, float);   // vtable +0x100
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
    virtual void SetFlags(int);   // vtable +0x190
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void Show2();   // vtable +0x1b0
};
extern "C" {
extern GP(char) gWorld;
void CMenuItem_AddChild(void*, void*);
float GetScreenWidthF();
float GetScreenHeightF();
}

// Lay out a four-sprite frame: register and initialise the sprites, then size and place the
// two horizontal and two vertical pieces.
extern "C" void fn_80058ED0(void* parent, Spr* s, float x0, float x1, float y0, float y1,
                            float u, float v, float w)
{
    for (int i = 0; i < 4; i++) {
        Spr* p = &s[i];
        CMenuItem_AddChild(parent, p);
        p->Init(F(int, F(char*, gWorld, 0x388c), 0x19c), 0x12345678, 0, 1, 1);
        p->SetFlags(0xfff0);
        p->SetUV(u, v, w, 1.0f);
        p->Show2();
    }
    s[0].SetSize(1.0f, GetScreenHeightF() - y0 - (4.8e+02f - y1));
    s[0].SetPos(x0, y0);
    s[1].SetSize(1.0f, GetScreenHeightF() - y0 - (4.8e+02f - y1));
    s[1].SetPos(x1, y0);
    s[2].SetSize(GetScreenWidthF() - x0 - (6.4e+02f - x1), 1.0f);
    s[2].SetPos(x0, y0);
    s[3].SetSize(GetScreenWidthF() - x0 - (6.4e+02f - x1), 1.0f);
    s[3].SetPos(x0, y1);
}
