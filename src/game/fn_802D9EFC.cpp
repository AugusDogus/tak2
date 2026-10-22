#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80385500[], lbl_80385504[], lbl_80385508[], lbl_8038550C[], lbl_80385510[], lbl_80385514[], lbl_80385518[];
extern char lbl_80385240[];
void fn_802D2690(void* page);
void fn_802D2DE0(void* w, int a, int b, int z, int one, int one2);
void fn_802D3130(void* w, float x, float y);
void fn_802D30C8(void* w, float x, float y);
void fn_802D31EC(void* w, float x);
void fn_802D30D4(void* w);
void fn_802D31F4(void* w, int v);
float fn_802D405C(void* w);
float fn_802D4064(void* w);
}
// HUD widget (vptr at +0x198) with the slots this page uses.
struct Wdg {
    char d[0x198];
    VS8(a) VS3(b)
    virtual void Init(int a, int b, int z, int one, int one2);   // slot 11
    VS2(c)
    virtual void Reset();                                        // slot 14
    virtual void Set2(float x, float y);                         // slot 15
    VS7(e)
    virtual void Set2b(float x, float y);                        // slot 23
    virtual void s24();
    virtual void Set1(float x);                                  // slot 25
    VS8(f) VS8(g) VS7(h)
    virtual void Flag(int v);                                    // slot 49
    VS8(i) VS6(j)
    virtual float Get64();                                       // slot 64
    virtual float Get65();                                       // slot 65
    VS8(k) VS8(l) VS8(m) VS8(n) VS5(o)
    virtual void Page(char* s, float x, float y);                // slot 102
};
#define W(off) ((Wdg*)((char*)page + (off)))
// Page layout pass: initialises its six panels (+0x19c, +0x29d8, +0x338, +0xce0, +0x1688, +0x2030) and the four rows of five sub-widgets (stride 0x19c at +0x4d4, +0xe7c, +0x1824, +0x21cc),
// positions them for the layout selected by +0x18 (0x12345678 or a counter) and finally sizes the page from the panels' extents.
extern "C" void fn_802D9EFC(char* page)
{
    fn_802D2690(page);
    int a = PORT_F(S32, page, 0x14);
    int b = PORT_F(S32, page, 0x18);
    Wdg* A = W(0x19c);
    Wdg* B = W(0x29d8);
    Wdg* C = W(0x338);
    Wdg* D = W(0xce0);
    Wdg* E = W(0x1688);
    Wdg* Fp = W(0x2030);
    if (b == 0x12345678) {
        fn_802D2DE0(A, a, 0x12345678, 0, 1, 1);
        fn_802D2DE0(B, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D2DE0(C, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D2DE0(D, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D2DE0(E, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D2DE0(Fp, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D3130(C, lbl_80385500[0], lbl_80385500[0]);
        fn_802D3130(D, lbl_80385500[0], lbl_80385504[0]);
        fn_802D3130(E, lbl_80385500[0], lbl_80385500[0]);
        fn_802D3130(Fp, lbl_80385500[0], lbl_80385500[0]);
        for (int k = 0; k < 5; k++) {
            Wdg* e1 = W(0x4d4 + k * 0x19c);
            Wdg* e2 = W(0xe7c + k * 0x19c);
            Wdg* e3 = W(0x1824 + k * 0x19c);
            Wdg* e4 = W(0x21cc + k * 0x19c);
            e1->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
            e2->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
            e3->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
            e4->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
            e1->Set2(lbl_80385500[0], lbl_80385500[0]);
            e2->Set2(lbl_80385500[0], lbl_80385504[0]);
            e3->Set2(lbl_80385500[0], lbl_80385500[0]);
            e4->Set2(lbl_80385500[0], lbl_80385500[0]);
        }
    } else {
        fn_802D2DE0(A, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D2DE0(B, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18), 0, 1, 1);
        fn_802D2DE0(D, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 1, 0, 1, 1);
        fn_802D2DE0(E, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 1, 0, 1, 1);
        fn_802D31EC(E, lbl_80385508[0]);
        fn_802D2DE0(C, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 1, 0, 1, 1);
        fn_802D30C8(C, lbl_8038550C[0], lbl_80385510[0]);
        fn_802D2DE0(Fp, PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 1, 0, 1, 1);
        fn_802D30C8(Fp, lbl_8038550C[0], lbl_80385510[0]);
        fn_802D31EC(Fp, lbl_80385514[0]);
        for (int k = 0; k < 5; k++) {
            Wdg* e1 = W(0x4d4 + k * 0x19c);
            Wdg* e2 = W(0xe7c + k * 0x19c);
            Wdg* e3 = W(0x1824 + k * 0x19c);
            Wdg* e4 = W(0x21cc + k * 0x19c);
            e1->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 2, 0, 1, 1);
            e2->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 2, 0, 1, 1);
            e2->Set1(lbl_80385508[0]);
            e2->Set2b(lbl_80385510[0], lbl_8038550C[0]);
            e4->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 2, 0, 1, 1);
            e4->Set1(lbl_80385514[0]);
            e4->Set2b(lbl_80385510[0], lbl_8038550C[0]);
            e3->Init(PORT_F(S32, page, 0x14), PORT_F(S32, page, 0x18) + 2, 0, 1, 1);
        }
        fn_802D30D4(C);
        fn_802D30D4(D);
        fn_802D30D4(E);
        fn_802D30D4(Fp);
        for (int p = 0; p <= 0x670; p += 0x19c) {
            W(0x4d4 + p)->Reset();
            W(0xe7c + p)->Reset();
            W(0x1824 + p)->Reset();
            W(0x21cc + p)->Reset();
        }
    }
    ((Wdg*)page)->Page(lbl_80385240, lbl_80385518[0], lbl_80385504[0]);
    fn_802D31F4(A, -0x32);
    fn_802D31F4(C, -0x32);
    fn_802D31F4(D, -0x32);
    fn_802D31F4(E, -0x32);
    fn_802D31F4(Fp, -0x32);
    for (int p = 0; p <= 0x670; p += 0x19c) {
        W(0x4d4 + p)->Flag(-0x34);
        W(0xe7c + p)->Flag(-0x34);
        W(0x1824 + p)->Flag(-0x34);
        W(0x21cc + p)->Flag(-0x34);
    }
    fn_802D31F4(B, -0x33);
    float w = fn_802D405C(C);
    w = w + W(0x4d4)->Get64();
    w = w + fn_802D405C(D);
    float h = fn_802D4064(C);
    h = h + W(0x21cc)->Get65();
    h = h + fn_802D4064(Fp);
    ((Wdg*)page)->Set2(w, h);
}
