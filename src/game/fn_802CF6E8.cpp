// ppcdiff: vskip=r10   (the original has a dead `mr r10, r7` before the Index() call; the arity scan takes it for an argument)
// ppcdiff-plain: off the item count comes from the stubbed fn_802CC6C0 (up to 100000 items, step limit); steered counts below
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400 PPC_RETF=fn_802D8510=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=9,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400 PPC_RETF=fn_802D8510=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400,0x8100AAA8=1,0x8100AAB4=1,0x8100AAC0=2,0x8300017c=0x85000000,0x83000218=1,0x830003b4=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_RET=fn_802CC6C0=3,fn_802CC668=0x83000000,V@80003300=0x83000000,V@80003400=1 PPC_POKE=0x8100AA84=0x83000000,0x83000010=0x84000000,0x84000050=0,0x84000054=0x80003300,0x84000090=0,0x84000094=0x80003400,0x8100AAA8=1,0x8100AAB4=1,0x8100AAC0=2,0x8300017c=0x85000000,0x83000218=1,0x830003b4=1 PPC_SEEDSTUB=1 PPC_RETF=fn_802DBEA0=0.5
// ppcdiff-run: PPC_RET=fn_802CC6C0=3
// ppcdiff-run: PPC_RET=fn_802CC6C0=6 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CC6C0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802CC6C0=4 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802CC6C0=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80385270[], lbl_80385274[], lbl_80385280[], lbl_80385284[], lbl_80385288[], lbl_8038528C[], lbl_80385290[], lbl_80385294[], lbl_80385298[];
void fn_802CE0D4(void* page);
float fn_802D8510(void* w);
float fn_802DBEA0(void* w);
float fn_802DBF10(void* w);
void fn_802D309C(void* w, float x, float y);
void fn_802D8B30(void* w, float x, float y);
float fn_802D8B28(void* w);
void fn_802D3004(void* w, float x, float y);
void fn_802D3130(void* w, float x, float y);
int fn_802CC6C0(void* list);
void* fn_802CC668(void* list);
void fn_802C8710(void* w, int a, int b);   // b (+0x80c) = n - 1, left in r5 by the test (PORT proto_asm 2026-10-06)
void fn_802C8724(void* w, int a);
void fn_802C871C(void* w, int a);
void fn_802D3494(void* w, float a, float b, float c, float d);
void fn_802D8A88(void* w, float v);
void fn_802D8ADC(void* w, float v);
void fn_802D3ED8(void* w, int a, int b, int c, int d);
int fn_802C7500(void* p);
void fn_802D32EC(void* w, float a, float b, float c, float d);
void fn_802D8B10(void* w, float v);
void fn_802D8550(void* w, F32* out);
void fn_802D2230(void* w, void* w2);
void fn_802D3818(void* w, int idx, float x, float y);
void fn_802D31FC(void* w, float x, float y);
void fn_802D9E60(void* w);
}
// Widget with the slots used here (vptr at +0x198, 0x19c bytes).
struct Wd {
    char d[0x198];
    VS8(a) VS7(b)
    virtual void Set2(float x, float y);                  // slot 15
    VS3(c)
    virtual void SetPos(float x, float y);                // slot 19
    VS7(e)
    virtual void Set2c(float x, float y);                 // slot 27
    VS7(f)
    virtual void Set4(float a, float b, float c, float d);   // slot 35
    VS8(g) VS7(h)
    virtual void S51();                                   // slot 51
    VS8(i) VS1(j)
    virtual void Set4i(int a, int b, int c, int d);       // slot 61
};
// List item (vptr at +0x10): slot 9 = Next, slot 17 = Index.
struct Item {
    char d[0x10];
    VS8(a) VS1(b) virtual Item* Next();
    VS7(c) virtual int Index();
};
// The page object: vptr at +0x198, slot 138 = RebuildList.
struct Pg {
    char d[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS8(p) VS8(q) VS2(r)
    virtual void RebuildList();
};
static inline int Bits(float f) { float t = f; return *(int*)&t; }
#define PFL(o) PORT_F(F32, page, o)
#define BF(o) PORT_F(F32, page, 0x10000 + (o))
#define BI(o) PORT_F(S32, page, 0x10000 + (o))
#define BU8(o) PORT_F(U8, page, 0x10000 + (o))
#define BS8(o) PORT_F(S8, page, 0x10000 + (o))
#define K70 lbl_80385270[0]
#define K74 lbl_80385274[0]
#define K80 lbl_80385280[0]
#define K84 lbl_80385284[0]
#define K88 lbl_80385288[0]
#define K8C lbl_8038528C[0]
#define K90 lbl_80385290[0]
#define K94 lbl_80385294[0]
#define K98 lbl_80385298[0]
// Lays out and draws the scrolling list page: computes the margins and the visible height, clamps and scrolls the window so the selected entry is visible, positions every entry's widgets (hiding those outside the window, spreading them over columns), then places the scroll bar widgets.
extern "C" void fn_802CF6E8(char* page)
{
    fn_802CE0D4(page);
    if (BI(-0x557c) == 0) ((Pg*)page)->RebuildList();
    float H = fn_802D8510(page + 0x2d14);
    float a = BF(-0x5518);
    float b = BF(-0x550c);
    float c = BF(-0x5514);
    float d = BF(-0x5510);
    if (Bits(a) == 0) a = fn_802DBEA0(page + 0x1a0);
    if (Bits(c) == 0) c = fn_802DBEA0(page + 0x1a0);
    if (Bits(d) == 0) d = fn_802DBF10(page + 0x1a0);
    if (Bits(d) < Bits(H)) d = H;
    if (Bits(b) == 0) {
        b = fn_802DBF10(page + 0x1a0);
        float t = PFL(0x5e9c);
        if (Bits(b) < Bits(t)) b = t;
    }
    float e = PFL(0x2c) - a;
    float f = PFL(0x30) - d;
    float g29 = f - b;
    float f25 = e - c;
    char* W = page + 0x5c80;
    fn_802D309C(W, K70, K70);
    float f27 = a;
    fn_802D8B30(W, K74, g29);
    float f26 = BF(-0x552c);
    float f30 = fn_802D8510(W);
    int n = fn_802CC6C0(page + 0x10000 - 0x5590);
    int bits30 = Bits(f30);
    BF(-0x6094) = K74;
    float f31 = f26 * (float)n;
    if (bits30 > 0) {
        if (f30 > g29) f30 = g29;
        float t = g29 - f31;
        if (f30 < t) f30 = t;
    }
    f31 = g29 - f30;
    bool has = n > 0;
    if (has) {
        int m = BI(-0x551c);
        if (n < m) m = n;
        float t = f26 * (float)m;
        if (f31 < t) {
            f31 = t;
            f30 = g29 - f31;
        }
    }
    float r8b28 = fn_802D8B28(W);
    char* W2 = page + 0x2f10;
    char* W3 = page + 0x5e6c;
    fn_802D309C(W, r8b28, K70);
    fn_802D3004(W, PFL(0x2c) * K70, f30 * K70 + d);
    if (has) {
        if (Bits(f30) == 0) {
            f31 = f26 * (float)n;
            if (f31 > g29) f31 = g29;
        }
        int vis = (int)(f31 / f26);
        f31 = (float)vis * f26;
        int sel = ((Item*)BI(-0x557c))->Index();
        int top = BI(-0x5598);
        int bot = BI(-0x5594);
        if (sel < top) top = sel;
        else if (sel > bot) top = sel - vis + 1;
        if (BI(-0x5548) != 0) top = sel - vis / 2;
        else if (top < 0) top = 0;
        bot = top + vis - 1;
        BI(-0x5598) = top;
        BI(-0x5594) = bot;
        float f12 = f26 * K70;
        int bits30b = Bits(f30);
        f30 = (PFL(0x30) - b - f31) + f12;
        if (bits30b == 0) f30 = (g29 * K70 + d - f31 * K70) + f12;
        if (top != 0 || bot != n - 1) {
            float f0 = f30 - f12;
            BF(-0x60c4) = f31;
            BF(-0x60cc) = f0;
            char* W4 = page + 0x10000 - 0x60f4;
            fn_802C8710(W4, 0, n - 1);
            fn_802C8724(W4, sel);
            fn_802D3494(W4, K80, K80, K80, K84);
            fn_802C871C(W4, bot - top);
        }
        Item* item = (Item*)fn_802CC668(page + 0x10000 - 0x5590);
        if (top < 0) f30 -= f26 * (float)top;
        f30 += BF(-0x5538);
        if (n < BI(-0x5540)) BI(-0x5540) = n;
        int cols = BI(-0x5540);
        int q = n / cols;
        int stk20 = q;
        int stk24 = -1;
        int rem = n - q * cols;
        f27 = f27;
        float f28 = f25 / (float)cols + K88;
        if (cols > 1) f27 = K74;
        float f18 = f30;
        float tmp[8];
        for (int i = 0; i < n; ) {
            char* it = (char*)item;
            char* it18 = it + 0x18;
            int i1 = i + 1;
            if (i < top || i > bot) {
                fn_802D3494(it18, K80, K80, K80, K74);
                for (int k = 0; k < 2; k++) ((Wd*)(it + 0x204 + k * 0x19c))->Set4(K80, K80, K80, K74);
            } else {
                if (BI(-0x5540) > 1) {
                    stk24++;
                    BF(-0x5524) = K74;
                    int flag = rem > 0 ? 1 : 0;
                    if (stk24 >= stk20 + flag) {
                        stk24 = 0;
                        rem--;
                        f30 = f18;
                        f27 += f28;
                    }
                }
                fn_802D3494(it18, K80, K80, K80, K80);
                for (int k = 0; k < 2; k++) ((Wd*)(it + 0x204 + k * 0x19c))->Set4(K80, K80, K80, K80);
                float f29 = f30 + f26;
                fn_802D309C(it18, BF(-0x5524), K70);
                fn_802D8A88(it18, f26);
                fn_802D8ADC(it18, BF(-0x5528));
                fn_802D3ED8(it18, BI(-0x5534), BU8(-0x5530), BS8(-0x552f), BS8(-0x552e));
                if (PORT_F(S32, it, 0x17c)) {
                    if (fn_802C7500(PORT_F(char*, it, 0x17c) + 0x244) == 0) fn_802D32EC(it18, BF(-0x5574), BF(-0x5570), BF(-0x556c), BF(-0x5568));
                }
                fn_802D8B10(it18, BF(-0x5520));
                fn_802D8B30(it18, f25, K74);
                fn_802D3004(it18, f25 * BF(-0x5524) + f27, f30);
                if (PORT_F(S32, it, 0x218) != 0) {
                    fn_802D8550(it18, tmp);
                    int cnt = 0;
                    for (int k = 0; k < 2; k++)
                        if (PORT_F(S32, it, 0x218 + k * 0x19c) != 0) cnt++;
                    if (cnt > 0) {
                        for (int m = 0; m < cnt; m++) {
                            Wd* w = (Wd*)(it + 0x204 + m * 0x19c);
                            w->Set2c(K70, K70);
                            w->Set2(tmp[5], tmp[5]);
                            w->Set4i(1, 0xff, 2, 2);
                            float s = tmp[5];
                            float s2 = s * K70;
                            float x = s * (float)m + ((tmp[0] - s2) - (float)(cnt - 1) * s);
                            float y = tmp[1] + s2;
                            w->SetPos(x, y);
                            w->S51();
                        }
                    }
                }
                if (it == (char*)BI(-0x557c)) {
                    fn_802D8550(it18, tmp);
                    if (BI(-0x5558) != 0 && PORT_F(S32, it, 0x17c) != 0) {
                        if (fn_802C7500(PORT_F(char*, it, 0x17c) + 0x244) == 0) fn_802D32EC(it18, BF(-0x5564), BF(-0x5560), BF(-0x555c), BF(-0x5558));
                    }
                    char* W6 = page + 0x10000 - 0x58d8;
                    fn_802D2230(it18, W6);
                    if (BI(-0x554c) != 0) {
                        float h = f25 - K8C;
                        if (BI(-0x5540) > 1) {
                            fn_802D3004(W6, f27, K74);
                            fn_802D3130(W6, f28, tmp[5] * K90);
                        } else {
                            fn_802D3004(W6, f27, K74);
                            fn_802D3130(W6, h, tmp[5] * K90);
                        }
                        float v = K8C + f27;
                        v = v + a;
                        v = v + c;
                        v = -v;
                        v = v * K70;
                        fn_802D3818(W6, 0, v, BF(-0x58a8) * K94);
                        fn_802D3818(W6, 1, K74, BF(-0x58a8) * K94);
                        fn_802D3818(W6, 2, K74, BF(-0x58a8) * K98);
                        fn_802D3818(W6, 3, v, BF(-0x58a8) * K98);
                        for (int k = 0; k < 2; k++) {
                            if (PORT_F(S32, it, 0x218 + k * 0x19c) != 0) fn_802D31FC(page + 0x10000 - 0x58d8, -PORT_F(F32, it, 0x230 + k * 0x19c), K74);
                        }
                    }
                }
                f30 = f29 + BF(-0x553c);
            }
            item = item->Next();
            i = i1;
        }
    }
    fn_802D9E60(W2);
    fn_802D3130(W3, f25, b);
    fn_802D309C(W3, K70, K70);
    fn_802D3004(W3, PFL(0x2c) * K70, PFL(0x30) - b * K70);
}
