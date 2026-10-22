#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Page {
    char data[0x198];
    virtual void s0();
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
    virtual void SetScale(float, float);   // vtable +0xc0
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void SetAlign(float, float);   // vtable +0xe0
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void SetColor(float, float, float, float);   // vtable +0x100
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
    virtual void SetLayer(int);   // vtable +0x190
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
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
    virtual float Width();   // vtable +0x210
};
struct Extra { GP(Page) page; F32 width; S32 shown; S32 xc; S32 on; F32 max; };
extern "C" {
extern Extra lbl_803C6B58;
extern GP(void) lbl_80404EA0;              // icon resource
extern GP(char) lbl_80404EDC;              // HUD
extern S32 lbl_80404F00;
void* fn_801BB8D8(unsigned int);        // operator new
Page* fn_802D208C(void*);               // page ctor
float fn_802D2388(void);                // screen width
float fn_802D23D4(void);                // screen height
void fn_80052A6C(int);
}

// Create the extra gauge page (frame depends on the HUD mode) or mark it hidden.
extern "C" void fn_80052554(int create, char* player) {
    if (create) {
        Extra* e = &lbl_803C6B58;
        e->page = fn_802D208C(fn_801BB8D8(0x19c));
        switch (F(int, lbl_80404EDC, 0x54b8)) {
        default:
            lbl_803C6B58.page->SetFrame(lbl_80404EA0, 0x16, 0, 1, 1);
            lbl_803C6B58.max = F(float, player, 0x324);
            break;
        case 1:
            lbl_803C6B58.page->SetFrame(lbl_80404EA0, 0x18, 0, 1, 1);
            e->max = F(float, player, 0x31c);
            break;
        case 2:
            lbl_803C6B58.page->SetFrame(lbl_80404EA0, 0x15, 0, 1, 1);
            e->max = 600.0f;
            break;
        case 4:
            lbl_803C6B58.page->SetFrame(lbl_80404EA0, 0x17, 0, 1, 1);
            e->max = 600.0f;
            break;
        }
        lbl_803C6B58.page->SetAlign(0.5f, 0.5f);
        lbl_803C6B58.page->SetColor(1.0f, 1.0f, 1.0f, 0.7f);
        lbl_803C6B58.page->SetScale(1.0f, 1.0f);
        lbl_803C6B58.page->Update();
        lbl_803C6B58.page->SetLayer(0x1e00);
        lbl_803C6B58.page->SetPos(fn_802D2388() * 0.156f, fn_802D23D4() * 0.12f);
        lbl_803C6B58.page->Draw();
        float w = lbl_803C6B58.page->Width();
        lbl_803C6B58.shown = 1;
        lbl_803C6B58.width = w;
        lbl_803C6B58.on = 1;
        if (lbl_80404F00 && F(int, lbl_80404EDC, 0x54b8)) fn_80052A6C(1);
    } else {
        lbl_803C6B58.shown = create;
    }
}
