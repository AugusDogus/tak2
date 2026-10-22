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
    virtual void SetFrame(int, int, int, int);   // vtable +0x68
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
    virtual void Show();   // vtable +0x1a8
    virtual void s53();
    virtual void Hide();   // vtable +0x1b8
};
struct Extra { GP(Page) page; F32 width; S32 shown; S32 xc; S32 on; F32 max; };
extern "C" {
extern Extra lbl_803C6B58;
extern GP(char) lbl_80404EDC;              // HUD
extern S32 lbl_80404F00;
void fn_80052A6C(int);
}

// Update the extra gauge page for value v: hidden while v is below the maximum.
extern "C" void fn_80052884(float v) {
    Extra* e = &lbl_803C6B58;
    if (!e->shown) return;
    if (F(int, lbl_80404EDC, 0x54b8)) fn_80052A6C(0);
    if ((F(int, F(char*, lbl_80404EDC, 0x54a0), 0x4c) & 0x800) || lbl_80404F00) {
        if (F(int, lbl_80404EDC, 0x54b8)) {
            e->xc = 0;
            fn_80052A6C(1);
        }
        return;
    }
    if (!(e->max > v)) {
        switch (F(int, lbl_80404EDC, 0x54b8)) {
        default: lbl_803C6B58.page->SetFrame(0x16, 0, 1, 1); break;
        case 1: lbl_803C6B58.page->SetFrame(0x18, 0, 1, 1); break;
        case 2: lbl_803C6B58.page->SetFrame(0x15, 0, 1, 1); break;
        case 4: lbl_803C6B58.page->SetFrame(0x17, 0, 1, 1); break;
        }
        if (F(int, lbl_80404EDC, 0x54b8)) lbl_803C6B58.page->Show();
    } else {
        if (F(int, lbl_80404EDC, 0x54b8)) lbl_803C6B58.page->Hide();
    }
    lbl_803C6B58.page->Draw();
}
