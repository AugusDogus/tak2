#include "port/types.h"
#include "game/vtab.h"
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_802D31F4(void*, int);
void fn_802D3004(void*, float, float);
void* fn_801BB8D8(int);
char* fn_802D208C(void*);       // sprite ctor
char* fn_802D6D08(void*);       // text ctor
char* fn_802C68A4(void*);       // animation ctor
void fn_802D2190(void*, void*); // attach to parent
float fn_8018D424(float);       // sinf
void fn_802C6E10(void*, float, float, float);
void fn_802C6DA8(void*, float, float);
void fn_802C722C(void*, int);
extern F32 lbl_80406F88[];
extern F32 lbl_80385070[], lbl_80385074[], lbl_80385078[], lbl_8038507C[], lbl_80385080[], lbl_80385084[], lbl_80385088[];
extern F32 lbl_8038508C[], lbl_80385090[], lbl_80385094[], lbl_80385098[], lbl_8038509C[], lbl_803850A0[], lbl_803850A4[];
extern F32 lbl_803850A8[], lbl_803850AC[], lbl_803850B0[], lbl_803850B4[], lbl_803850B8[], lbl_803850BC[], lbl_803850C0[], lbl_803850C4[];
}
// HUD widget (vptr at +0x198), slot n at vtable offset 8 + 8 * n.
struct Wd {
    char pad[0x198];
    virtual void w0();
    virtual void Init(void* tex, int, int, int, int);   // slot 1
    VS8(a) VS5(b)
    virtual void SetSize(float, float);  // slot 15
    VS3(c)
    virtual void SetPos(float, float);   // slot 19
    VS8(d) VS3(e)
    virtual void SetTint(float, float, float, float);   // slot 31
    virtual void SetColor(int, int, int, int);   // slot 32
    VS8(f)
    virtual void SetCorner(int, float, float);   // slot 41
    VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS4(p)
    virtual void SetTextH(float);        // slot 118
};
// Animation track object (vptr at +0x2c).
struct Trk {
    char pad[0x2c];
    virtual void t0(); virtual void t1(); virtual void t2();
    virtual void Attach(void*);          // slot 3
    VS6(u)
    virtual void Key2(float, float);     // slot 10
    virtual void Key3(float, float, float);   // slot 11
};
// Debug menu object T (vptr at +0x10).
struct Menu {
    char pad[0x10];
    virtual void m0(); VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS7(h)
    virtual void Layout();               // slot 64
};

// Debug menu constructor part: builds the 18 rows (back sprite T+0x260, bar T+0x2a8, bar fill T+0x2f0, text T+0x338, two animation
// tracks T+0x3b0/0x3f8) on the sine-shaped column layout, then sets up the camera/animation object T+0x380 and runs Layout.
extern "C" void fn_802CA66C(char* T) {
    float c2 = lbl_80385070[0];
    float c22 = lbl_80385074[0];
    float z = lbl_8038507C[0];
    float span = (c2 + c22) * lbl_80385078[0];
    fn_802D31F4(T + 0xc4, 0xc000);
    float y = z;
    fn_802D3004(T + 0xc4, lbl_80385080[0], lbl_80385080[0]);
    float x0 = z;
    float k135 = lbl_80385084[0], k180 = lbl_80385088[0], k35 = lbl_8038508C[0], k3 = lbl_80385098[0];
    char* cT = T + 0xc4;
    for (int i = 0; i < 18; i++) {
        int off = i * 4;
        float s1 = fn_8018D424((y * k135 / span + k180) * lbl_80406F88[0]);
        float yn = (y + c22) * k135 / span + k180;
        float a = s1 * k35;
        float b0 = a;
        float b = fn_8018D424(yn * lbl_80406F88[0]) * k35;
        if (!OGe(b0, b)) b0 = b;
        Wd* W0;
        if (F(int, T + 0x260, off) == 0) {
            F(char*, T + 0x260, off) = fn_802D208C(fn_801BB8D8(0x19c));
        }
        W0 = F(Wd*, T + 0x260, off);
        W0->Init(F(void*, T, 0x450), 0, 0, 1, 1);
        W0->SetSize(lbl_80385090[0], c22);
        W0->SetPos(lbl_8038507C[0], y);
        W0->SetCorner(1, a, lbl_8038507C[0]);
        W0->SetCorner(2, b, lbl_8038507C[0]);
        W0->SetColor(0, 0, 0, 0);
        fn_802D2190(W0, cT);
        if (F(int, T + 0x2a8, off) == 0) {
            F(char*, T + 0x2a8, off) = fn_802D208C(fn_801BB8D8(0x19c));
        }
        Wd* W1 = F(Wd*, T + 0x2a8, off);
        W1->Init(F(void*, T, 0x450), 0, 0, 1, 1);
        float a3 = a * k3, b3 = b * k3;
        W1->SetSize(lbl_80385094[0], F(float, F(Wd*, T + 0x260, off), 0x30));
        float g2 = lbl_80385070[0];
        W1->SetPos(F(float, F(Wd*, T + 0x260, off), 0x2c) + g2, lbl_8038507C[0]);
        W1->SetCorner(0, a, lbl_8038507C[0]);
        W1->SetCorner(1, a3, lbl_8038507C[0]);
        W1->SetCorner(2, b3, lbl_8038507C[0]);
        W1->SetCorner(3, b, lbl_8038507C[0]);
        W1->SetColor(0, 0, 0, 0x40);
        fn_802D2190(F(Wd*, T + 0x2a8, off), F(Wd*, T + 0x260, off));
        if (F(int, T + 0x2f0, off) == 0) {
            F(char*, T + 0x2f0, off) = fn_802D208C(fn_801BB8D8(0x19c));
        }
        Wd* W2 = F(Wd*, T + 0x2f0, off);
        W2->Init(F(void*, T, 0x450), 0, 0, 1, 1);
        W2->SetSize(lbl_8038509C[0], c22);
        W2->SetPos(F(float, F(Wd*, T + 0x2a8, off), 0x2c) + g2, lbl_8038507C[0]);
        W2->SetCorner(0, a3, lbl_8038507C[0]);
        W2->SetCorner(1, a3, lbl_8038507C[0]);
        W2->SetCorner(2, b3, lbl_8038507C[0]);
        W2->SetCorner(3, b3, lbl_8038507C[0]);
        W2->SetTint(lbl_8038507C[0], lbl_8038507C[0], lbl_8038507C[0], lbl_803850A0[0]);
        fn_802D2190(F(Wd*, T + 0x2f0, off), F(Wd*, T + 0x2a8, off));
        if (F(int, T + 0x338, off) == 0) {
            F(char*, T + 0x338, off) = fn_802D6D08(fn_801BB8D8(0x1ec));
        }
        Wd* W3 = F(Wd*, T + 0x338, off);
        W3->SetPos(b0 + g2, lbl_8038507C[0]);
        F(Wd*, T + 0x338, off)->SetTextH(F(float, F(Wd*, T + 0x2a8, off), 0x30));
        fn_802D2190(F(Wd*, T + 0x338, off), F(Wd*, T + 0x2a8, off));
        float row = F(float, F(Wd*, T + 0x260, off), 0x30);
        y = y + row + g2;
        if (F(int, T + 0x3b0, off) == 0) {
            F(char*, T + 0x3b0, off) = fn_802C68A4(fn_801BB8D8(0x30));
        }
        Trk* X = F(Trk*, T + 0x3b0, off);
        X->Attach(F(char*, T + 0x260, off) + 0x38);
        F(Trk*, T + 0x3b0, off)->Key2(x0, lbl_8038507C[0]);
        F(Trk*, T + 0x3b0, off)->Key2(x0 + lbl_803850A4[0], lbl_803850A0[0]);
        if (F(int, T + 0x3f8, off) == 0) {
            F(char*, T + 0x3f8, off) = fn_802C68A4(fn_801BB8D8(0x30));
        }
        F(Trk*, T + 0x3f8, off)->Key3(lbl_8038507C[0], lbl_803850A8[0], lbl_803850A0[0]);
        F(Trk*, T + 0x3f8, off)->Key2(lbl_803850AC[0], lbl_8038507C[0]);
        x0 = x0 + lbl_803850B0[0];
    }
    char* cam = T + 0x380;
    fn_802C6E10(cam, lbl_8038507C[0], lbl_803850B4[0], lbl_803850B8[0]);
    fn_802C6E10(cam, lbl_803850AC[0], lbl_803850BC[0], lbl_803850C0[0]);
    fn_802C6DA8(cam, lbl_803850C4[0], lbl_803850B8[0]);
    fn_802C722C(cam, 1);
    ((Menu*)T)->Layout();
}
