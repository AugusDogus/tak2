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
struct Extra { GP(Page) page; F32 width; S32 shown; S32 xc; S32 hidden; F32 max; };
extern "C" {
extern Extra lbl_803C6B58;
}

// Show or hide the extra gauge page.
extern "C" void fn_80052A6C(int show) {
    Extra* e = &lbl_803C6B58;
    if (!e->shown) return;
    if (show) {
        lbl_803C6B58.page->Show();
        lbl_803C6B58.page->SetScale(0.0f, 0.0f);
        e->hidden = 0;
    } else {
        lbl_803C6B58.page->Hide();
        lbl_803C6B58.page->SetScale(1.0f, 1.0f);
        e->hidden = 1;
    }
    lbl_803C6B58.page->Draw();
}
