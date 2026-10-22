#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
    char data[0x198];
    virtual void Destroy(int);   // vtable +0x8
    virtual void s1();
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
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void SetScale(float, float);   // vtable +0xc0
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
    virtual void Hide();   // vtable +0x1a0
    virtual void s52();
    virtual void Show();   // vtable +0x1b0
};
struct Entry { GP(Page) p[2]; S32 x8, xc; S32 on; S32 used; S32 active; S32 hidden; F32 timer; };
extern "C" {
extern Entry lbl_803C6B10[];
}

// Show or hide both pages of gauge entry i.
extern "C" void fn_8005241C(int i, int show) {
    if (!lbl_803C6B10[i].on) return;
    for (int j = 0; j < 2; j++) {
        if (show) {
            lbl_803C6B10[i].p[j]->Show();
            lbl_803C6B10[i].p[j]->SetScale(0.0f, 0.0f);
            lbl_803C6B10[i].hidden = 0;
        } else {
            lbl_803C6B10[i].p[j]->Hide();
            lbl_803C6B10[i].p[j]->SetScale(1.0f, 1.0f);
            lbl_803C6B10[i].hidden = 1;
        }
        lbl_803C6B10[i].p[j]->Draw();
    }
}
