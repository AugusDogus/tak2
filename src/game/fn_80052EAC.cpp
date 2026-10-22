#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x158=0xffffffff,0x80404EE4=1 PPC_RET=fn_80053710=1,fn_801ABE04=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x158=0xffffffff,0x80404EE4=1 PPC_RET=fn_80053710=1,fn_801ABE04=0
// ppcdiff-run: PPC_POKE=a1+0x158=0xffffffff,0x80404EE4=0,0x80404EE8=0 PPC_RET=fn_80053710=1,fn_801ABE04=1 PPC_RETSEQ=fn_801BC6C4=1000/2000/3000/4000/5000/6000/7000/8000/9000/10000/11000/12000/13000/14000/15000/16000/17000/18000/19000/20000/21000/22000/23000/24000/25000/26000/27000/28000/29000/30000/31000/32000/33000/34000/35000/36000/37000/38000/39000 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Card {
    char data[0xc];
    virtual void Open(const char*, const char*, int);   // vtable +0x8
};
struct Game { virtual ~Game(); virtual void Init(); virtual void Start(); };
struct Pad { char d[0xe4]; S32 rumbling; };
struct Pads {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual unsigned int Count();   // vtable +0x50
    virtual void s10();
    virtual struct Pad* Controller(unsigned int);   // vtable +0x60
};
struct Hud {
    char pad[0xdc]; GP(void) xdc; char p1[0xe0 - 0xe0]; S32 xe0; char p2[0xec - 0xe4]; S32 xec, xf0; char p3[0xfc - 0xf4]; S32 xfc;
};
struct Opts { char pad[0x28]; F32 music; F32 sfx; S32 stereo; };
extern "C" {
extern GP(void) lbl_804055B0;
extern GP(Card) lbl_804055C0;
extern GP(Pads) lbl_804055C4;
extern GP(char) lbl_80405788;              // sound system
struct Sys { char pad[0x34]; S32 x34; };
extern GP(Sys) lbl_804058E4;
extern S32 lbl_80404EE4;
extern S32 lbl_80404EE8;
extern GP(void) lbl_80404F48;
extern S32 lbl_803C64B8[];
extern char lbl_80391720[];
extern char lbl_803963C0[];
extern char lbl_80397FE0[];
extern char lbl_8034C344[];
int fn_80053710(void);
void fn_801C02D0(void*, const char*);
void fn_80053BD4(void*, const char*, void*, int);
void fn_80272E6C(void);
void fn_802C78D8(const char*);
GP(void)* fn_802C792C(void);
void fn_802752C4(void*, int);
void fn_802BEF44(void);
int fn_801B88C8(void);
void fn_802B3F84(S32*);
void fn_802B3F94(int);
void fn_80299188(void);
unsigned int fn_801BC6C4(void);         // tick count
void* fn_801BB8D8(unsigned int);        // operator new
Game* fn_8003C2E8(void*, void*, void*);
void fn_802C7904(void);
void fn_80272310(void);
void fn_80190DEC(char*, const char*);
void fn_802601BC(void*, char*);
int fn_801AC1EC(void*);
void fn_80093D68(void);
void fn_80099628(void);
void fn_8002F9E4(void);
void* fn_8004E568(void*);
void fn_80052B68(void*);
void* fn_80070E4C(void*);
void* fn_8003AB84(void*);
void fn_80053D18(void*, int);
void fn_8005389C(void*);
void fn_80053D80(void);
void fn_80055868(void*);
void fn_801B8B48(const char*);
int fn_8025BB40(void*, float);
int fn_8025BBB4(void*, float);
float fn_8025BB94(void*);
int fn_8025BC0C(void*);
float fn_8025BC04(void*);
int fn_80055030(void*, const char*, int);
int fn_80053D10(void*);
void fn_800537C4(void*);
int fn_801ABE04(void*, void*);
}

// HUD/front-end start-up: load fonts and data, play the intro logos, create the subsystems,
// restore settings, then start the game object.
extern "C" int fn_80052EAC(char* h) {
    int zero = 0;
    F(int, h, 0x54a8) = zero;
    F(int, h, 0x54ac) = zero;
    F(int, h, 0x54b0) = zero;
    F(int, h, 0x54b4) = zero;
    F(int, h, 0x54b8) = -1;
    if (!fn_80053710()) return 0;
    void* busy = lbl_804055B0;
    F(int, h, 0x10c) = zero;
    fn_801C02D0(lbl_80391720, "fonts\\Karavan.dbl");
    unsigned int start = 0;
    fn_80053BD4(h, "fonts\\Karavan.fnt", lbl_803963C0, 0x1c14);
    fn_80272E6C();
    fn_80053BD4(h, "jjgcn.ico", lbl_80397FE0, 0x1460);
    fn_802C78D8(lbl_8034C344);
    fn_802752C4(*fn_802C792C(), 1);
    fn_80272E6C();
    lbl_804058E4->x34 = 1;
    if (!lbl_80404EE4 && !lbl_80404EE8) {
        fn_802BEF44();
        fn_801B88C8();
        int v = start;
        fn_802B3F84(&v);
        fn_802B3F94(1);
        for (int i = 0; i <= 3; i++) {
            fn_80299188();
            unsigned int t = fn_801BC6C4();
            while (fn_801BC6C4() - t <= 0x31) {}
        }
        lbl_803C64B8[0] = -1;
        Game* g = fn_8003C2E8(fn_801BB8D8(0xef0), h, h + 0x114);
        F(Game*, h, 0x110) = g;
        g->Init();
        F(Game*, h, 0x110)->Start();
        fn_80299188();
        fn_801B88C8();
        lbl_804058E4->x34 = 0;
        start = fn_801BC6C4();
        delete F(Game*, h, 0x110);
        F(Game*, h, 0x110) = 0;
        fn_802C7904();
        fn_80272310();
    }
    char* snd = lbl_80405788;
    fn_80190DEC(snd + 0x1d8, "english\\");
    fn_802601BC(snd + 0xcc, snd + 0x1d8);
    fn_801AC1EC(busy);
    fn_80093D68();
    fn_80099628();
    fn_8002F9E4();
    F(void*, h, 0xdc) = fn_8004E568(fn_801BB8D8(0xc8));
    fn_80052B68(h);
    F(void*, h, 0x54a4) = fn_80070E4C(fn_801BB8D8(0x16c));
    F(void*, h, 0x54a0) = fn_8003AB84(fn_801BB8D8(0x110));
    ((Hud*)h)->xfc = 0;
    fn_80053D18(lbl_80404F48, 0x2000);
    unsigned int t = fn_801BC6C4();
    while (fn_801BC6C4() - t <= 0x4e1) {}
    fn_8005389C(h);
    fn_80053D80();
    fn_80055868(h + 0x549c);
    ((Hud*)h)->xe0 = 1;
    ((Hud*)h)->xec = 0;
    ((Hud*)h)->xf0 = zero;
    lbl_804055C0->Open("jjgcn.ico", "Bigjuj0_2003.hdr", 1);
    fn_801B8B48("Tak 2: The Staff of Dreams");
    fn_8025BB40(lbl_80405788, 0.7f);
    fn_8025BBB4(lbl_80405788, 0.7f);
    char* s = lbl_80405788;
    fn_8025BB94(s);
    fn_8025BC0C(s);
    fn_80055030(h + 0x15c, "dinkyChar_jibolba", 1);
    fn_80055030(h + 0x15c, "dinkyChar_dave2", 1);
    fn_80055030(h + 0x15c, "dinkyChar_flora", 1);
    for (unsigned int i = 0; i < lbl_804055C4->Count(); i++) lbl_804055C4->Controller(i)->rumbling = 1;
    Opts* o = (Opts*)(h + 0x114);
    o->music = fn_8025BB94(lbl_80405788);
    o->sfx = fn_8025BC04(lbl_80405788);
    o->stereo = 1;
    S32* b = (S32*)(h + 0x148);
    for (unsigned int i = 0; i < 2; i++) b[i] = 1;
    if (F(int, h, 0x158) != -1) return fn_80053D10(h);
    fn_800537C4(h);
    F(Game*, h, 0x110) = fn_8003C2E8(fn_801BB8D8(0xef0), h, h + 0x114);
    if (!fn_801ABE04(h, F(Game*, h, 0x110))) return 0;
    if (start) F(float, F(char*, h, 0x110), 0xee8) -= (float)(fn_801BC6C4() - start) * 0.001f;
    return 1;
}
// The pool above (strings in source order, 0.7, the int-to-float double, 0.001) ends at 0x8034F1DC, 4 mod 8; the
// compiler pads the section to 8 bytes, so the next function's 4-byte string is defined here to fill the pad.
extern "C" const char lbl_8034F1DC[4] __attribute__((section(".rodata"))) = { 't', 'h', 'q', 0 };
