#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
    char data[0x198];
    virtual void Destroy(int);   // vtable +0x8
    virtual void SetFrame(void*, int, int, int, int);   // vtable +0x10
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void Draw();   // vtable +0x38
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
    virtual void SetPos(float, float);   // vtable +0xa0
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void SetRotation(float);   // vtable +0xd0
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
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void Update();   // vtable +0x1d0
};
extern "C" {
extern GP(Page) lbl_80404EB4;              // item picture
extern GP(void) lbl_80404EA0;              // icon resource
extern GP(char) lbl_80404F64;              // game globals
extern S32 lbl_80404E08;
extern F32 lbl_8034E670[];
extern F32 lbl_8034E674[];
extern F32 lbl_8034E678[];
extern F32 lbl_8034E67C[];
extern F32 lbl_8034E680[];
extern F32 lbl_8034E684[];
void* fn_801BB8D8(unsigned int);        // operator new
Page* fn_802D208C(void*);               // page ctor
float fn_8004F3D0(int, float);          // screen x
float fn_8004F3E0(int, float);          // screen y
void fn_8004F538(int, unsigned short, int, int, unsigned int);   // counter text
void fn_8004F784(int, const char*, int);   // message text
}

// Show the picture `frame` with its counter and message in HUD slot `slot`.
extern "C" void fn_8004FD88(void*, int slot, int frame, int count, const char* msg, int rotate) {
    if (frame < 0) return;
    if (lbl_80404EB4) {
        lbl_80404EB4->Destroy(3);
        lbl_80404EB4 = 0;
    }
    Page* p = fn_802D208C(fn_801BB8D8(0x19c));
    lbl_80404EB4 = p;
    p->SetFrame(lbl_80404EA0, frame, 0, 1, 1);
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 0x4) == 0x17 && lbl_80404E08) {
        lbl_80404EB4->SetPos(fn_8004F3D0(slot, lbl_8034E670[0]) - lbl_8034E674[0], fn_8004F3E0(slot, lbl_8034E678[0]) + lbl_8034E67C[0]);
    } else {
        lbl_80404EB4->SetPos(fn_8004F3D0(slot, lbl_8034E670[0]), fn_8004F3E0(slot, lbl_8034E678[0]) + lbl_8034E674[0]);
    }
    lbl_80404EB4->SetAlign(lbl_8034E680[0], lbl_8034E680[0]);
    lbl_80404EB4->Update();
    if (rotate) lbl_80404EB4->SetRotation(lbl_8034E684[0]);
    lbl_80404EB4->Draw();
    fn_8004F538(slot, count, 2, 0, 0);
    fn_8004F784(slot, msg, 2);
}
