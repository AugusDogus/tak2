#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8038551C[], lbl_80385520[], lbl_80385524[], lbl_80385528[], lbl_8038552C[], lbl_80385530[], lbl_80385534[], lbl_80385538[], lbl_8038553C[];
extern F32 lbl_80385540[], lbl_80385544[], lbl_80385550[], lbl_80385554[], lbl_80385558[], lbl_8038555C[], lbl_80385560[], lbl_80385564[], lbl_80385568[];
extern F32 lbl_8038556C[], lbl_80385570[], lbl_80385574[], lbl_80385578[], lbl_8038557C[];
void fn_802D2DE0(void* w, int a, int b, int z, int one, int one2);
void fn_802D3130(void* w, float x, float y);
void fn_802D309C(void* w, float x, float y);
void fn_802D3004(void* w, float x, float y);
void fn_802D30C8(void* w, float x, float y);
void fn_802D31EC(void* w, float x);
void fn_802D30D4(void* w);
void fn_802D8B30(void* w, float x, float y);
float fn_802D405C(void* w);
float fn_802D4064(void* w);
float fn_802D403C(void* w);
void fn_802D4BDC(void* w, float a, float b, float c, float d);
void fn_802D3728(void* w, int idx, float a, float b, float c, float d);
void fn_802D3848(void* w, float a, float b, float c, float d);
void fn_802D32EC(void* w, float a, float b, float c, float d);
float fn_8018C698(float a, float b);
float fn_802DBF80(void* page);
}
// HUD widget (vptr at +0x198, 0x19c bytes) with the slots this page uses.
struct Wd {
    char d[0x198];
    VS8(a) VS3(b)
    virtual void Init(int a, int b, int z, int one, int one2);   // 11
    VS2(c)
    virtual void Reset();                                        // 14
    VS4(e)
    virtual void SetPos(float x, float y);                       // 19
    VS3(f)
    virtual void S23(float x, float y);                          // 23
    VS1(g)
    virtual void S25(float x);                                   // 25
    VS2(h)
    virtual void S28(float x, float y);                          // 28
    VS2(i)
    virtual void S31(float a, float b, float c, float d);        // 31
    VS8(j) VS3(k)
    virtual void S43(float a, float b, float c, float d);        // 43
    VS7(l)
    virtual void S51();                                          // 51
    VS1(m)
    virtual void S53();                                          // 53
    VS8(n) VS2(o)
    virtual float Get64();                                       // 64
    virtual float Get65();                                       // 65
    VS8(p) VS8(q) VS1(r)
    virtual void S83(float a, float b, float c, float d);        // 83
};
#define PFL(o) PORT_F(F32, page, o)
#define PIN(o) PORT_F(S32, page, o)
#define WD(off) ((Wd*)(page + (off)))
#define R1(i) WD(0x4d4 + (i) * 0x19c)
#define R2(i) WD(0xe7c + (i) * 0x19c)
#define R3(i) WD(0x1824 + (i) * 0x19c)
#define R4(i) WD(0x21cc + (i) * 0x19c)
#define K1C lbl_8038551C[0]
#define K20 lbl_80385520[0]
#define K24 lbl_80385524[0]
#define K28 lbl_80385528[0]
#define K2C lbl_8038552C[0]
#define K30 lbl_80385530[0]
#define K34 lbl_80385534[0]
#define K38 lbl_80385538[0]
#define K3C lbl_8038553C[0]
#define K40 lbl_80385540[0]
#define K44 lbl_80385544[0]
#define K50 lbl_80385550[0]
#define K54 lbl_80385554[0]
// HUD page layout/draw pass (the full version of fn_802D9EFC): re-initialises the six panels and the four rows of five sub-widgets for the current layout, lays them out against the page extents, then colours, sizes and restyles them.
extern "C" void fn_802DAA14(char* page)
{
    float k1c = K1C;
    float k20 = K20;
    if (PIN(0x114) == 0 || PIN(0x60) == 0) return;
    char* W0 = page + 0x2b74;
    int a = PIN(0x14);
    Wd* A = WD(0x19c);
    Wd* B = WD(0x29d8);
    Wd* C = WD(0x338);
    Wd* D = WD(0xce0);
    Wd* E = WD(0x1688);
    Wd* F = WD(0x2030);
    float f20 = -k1c;
    float f21 = -k20;
    float f15 = k1c + k1c;
    float f14 = k20 + k20;
    if (a != 0) {
        int b = PIN(0x18);
        if (b == 0x12345678) {
            fn_802D2DE0(A, a, 0x12345678, 0, 1, 1);
            fn_802D2DE0(B, PIN(0x14), PIN(0x18), 0, 1, 1);
            fn_802D2DE0(C, PIN(0x14), PIN(0x18), 0, 1, 1);
            fn_802D2DE0(D, PIN(0x14), PIN(0x18), 0, 1, 1);
            fn_802D2DE0(E, PIN(0x14), PIN(0x18), 0, 1, 1);
            fn_802D2DE0(F, PIN(0x14), PIN(0x18), 0, 1, 1);
            for (int i = 0; i < 5; i++) {
                R1(i)->Init(PIN(0x14), PIN(0x18), 0, 1, 1);
                R2(i)->Init(PIN(0x14), PIN(0x18), 0, 1, 1);
                R3(i)->Init(PIN(0x14), PIN(0x18), 0, 1, 1);
                R4(i)->Init(PIN(0x14), PIN(0x18), 0, 1, 1);
            }
            fn_802D3130(C, K24, K24);
            fn_802D3130(D, K24, K24);
            fn_802D3130(E, K24, K24);
            fn_802D3130(F, K24, K24);
        } else {
            fn_802D2DE0(A, a, b, 0, 1, 1);
            fn_802D2DE0(B, PIN(0x14), PIN(0x18), 0, 1, 1);
            fn_802D2DE0(D, PIN(0x14), PIN(0x18) + 1, 0, 1, 1);
            fn_802D2DE0(E, PIN(0x14), PIN(0x18) + 1, 0, 1, 1);
            fn_802D31EC(E, K28);
            fn_802D2DE0(C, PIN(0x14), PIN(0x18) + 1, 0, 1, 1);
            fn_802D30C8(C, K2C, K30);
            fn_802D2DE0(F, PIN(0x14), PIN(0x18) + 1, 0, 1, 1);
            fn_802D30C8(F, K2C, K30);
            fn_802D31EC(F, K34);
            for (int i = 0; i < 5; i++) {
                Wd* e1 = R1(i);
                Wd* e2 = R2(i);
                Wd* e3 = R3(i);
                Wd* e4 = R4(i);
                e1->Init(PIN(0x14), PIN(0x18) + 2, 0, 1, 1);
                e1->Reset();
                e1->S28(K38, -PFL(0x2d6c));
                e2->Init(PIN(0x14), PIN(0x18) + 2, 0, 1, 1);
                e2->S25(K34);
                e2->S23(K30, K2C);
                float h1 = e1->Get65();
                float f31 = h1 + PFL(0x2d68);
                e2->S28(f31, e1->Get64());
                e4->Init(PIN(0x14), PIN(0x18) + 2, 0, 1, 1);
                e4->S25(K28);
                e4->S23(K30, K2C);
                e4->S28(-PFL(0x2d68), K38);
                e3->Init(PIN(0x14), PIN(0x18) + 2, 0, 1, 1);
                e3->S25(K3C);
                float w1 = e1->Get64();
                float h1b = e1->Get65();
                e3->S28(w1, h1b + PFL(0x2d6c));
            }
            fn_802D30D4(C);
            fn_802D30D4(D);
            fn_802D30D4(E);
            fn_802D30D4(F);
            for (int i = 0; i < 5; i++) {
                R1(i)->Reset();
                R3(i)->Reset();
                R2(i)->Reset();
                R4(i)->Reset();
            }
        }
        // common layout
        float f13 = PFL(0x2c) + f20;
        float f12 = PFL(0x30) + f21;
        f13 = f13 - PFL(0x16b4);
        f12 = f12 - PFL(0x16b8);
        float f0 = f20 + PFL(0x364);
        float f11 = f21 + PFL(0x368);
        float f24 = f13 + f15;
        float f25 = f12 + f14;
        float f16 = f0 + k1c;
        float f17 = f11 + k20;
        float f22 = f24 - f16;
        fn_802D3004(C, f20 + fn_802D405C(C), f21);
        float f23 = f25 - f17;
        fn_802D3004(D, f24, f21);
        fn_802D3004(E, f24 + fn_802D405C(E), f25);
        fn_802D3004(F, f20, f25);
        float f28 = K40, f26 = K44, f27 = K50;
        Wd* r1 = R1(0);
        Wd* r2 = R2(0);
        Wd* r3 = R3(0);
        Wd* r4 = R4(0);
        for (int i = 0; i <= 4; i++) {
            float fi = (float)i;
            float w = r1->Get64();
            float w2 = r1->Get64();
            float f31 = w * f28 + f20;
            f31 = f31 - f26;
            float h = r1->Get65();
            R1(i)->SetPos(w2 * fi + f31, h * f28 + f21 - f27);
            float w3 = r3->Get64();
            float w1 = r1->Get64();
            f31 = w3 * f28 + f20;
            f31 = f31 - f26;
            float h3 = r3->Get65();
            R3(i)->SetPos(w1 * fi + f31, h3 * f28 + f25 + f27);
            float h4 = r4->Get65();
            float f30 = h4 * f28 + f20;
            f30 = f30 - f27;
            float w4 = r4->Get64();
            float w1b = r1->Get64();
            f31 = w4 * f28 + f21;
            f31 = f31 - f26;
            R4(i)->SetPos(f30, w1b * fi + f31);
            float h2 = r2->Get65();
            f30 = h2 * f28 + f24 + f27;
            float w2b = r2->Get64();
            float w1c = r1->Get64();
            f31 = w2b * f28 + f21;
            f31 = f31 - f26;
            R2(i)->SetPos(f30, w1c * fi + f31);
        }
        float s31 = f22 + f15;
        int r21 = (int)(s31 * K54);
        float s29 = f23 + f14;
        int r20 = (int)(s29 * K54);
        float wcol = fn_8018C698(s31, r1->Get64());
        if (wcol > fn_802D405C(C) * K40) r21++;
        wcol = fn_8018C698(s29, r1->Get64());
        if (wcol > fn_802D405C(C) * K40) r20++;
        float k30 = K30, k38 = K38;
        float f27b = (f23 / fn_802D4064(C)) * K40 + k30;
        if (f27b < k38) f27b = k38;
        if (f27b > k30) f27b = k30;
        float f29b = (f22 / fn_802D405C(C)) * K40 + k30;
        if (f29b < k38) f29b = k38;
        if (f29b > k30) f29b = k30;
        fn_802D4BDC(C, k38, k38, f29b, f27b);
        float g31 = k30 - f29b;
        fn_802D4BDC(D, g31, k38, k30, f27b);
        float g30 = k30 - f27b;
        fn_802D4BDC(E, g31, g30, k30, k30);
        fn_802D4BDC(F, k38, g30, f29b, k30);
        float t24 = f16 - k1c;
        float t28 = f17 - k20;
        for (int i = 0; i < 5; i++) {
            R1(i)->S83(k38, k38, K30, f27b);
            R2(i)->S83(k30 - f29b, k38, k30, k30);
            R3(i)->S83(k38, k30 - f27b, k30, k30);
            R4(i)->S83(k38, k38, f29b, k30);
        }
        if (f22 < k38) f22 = k38;
        if (f23 < k38) f23 = k38;
        float u29 = f22 + k1c;
        float u27 = f23 + k20;
        for (int i = 0; i < 5; i++) {
            R1(i)->S53();
            R3(i)->S53();
            R4(i)->S53();
            R2(i)->S53();
        }
        if (r21 > 0) {
            for (int k = 0; k < r21; k++) {
                R1(k)->S51();
                R3(k)->S51();
            }
        }
        if (r20 > 0) {
            for (int k = 0; k < r20; k++) {
                R4(k)->S51();
                R2(k)->S51();
            }
        }
        float c31 = (float)PIN(0x4f0);
        float c30 = (float)PIN(0x21ec);
        if (c31 < f22) c31 = f22;
        if (c30 < f23) c30 = f23;
        fn_802D3848(C, k38, k38, k30, k30);
        c30 = f23 / c30;
        fn_802D3848(F, k38, k38, k30, k30);
        c31 = f22 / c31;
        fn_802D3848(D, k38, k38, k30, k30);
        fn_802D3848(E, k38, k38, k30, k30);
        for (int i = 0; i < 5; i++) {
            R4(i)->S43(k38, k38, k30, c30);
            R1(i)->S43(k38, k38, c31, k30);
            R2(i)->S43(k38, k38, k30, c30);
            R3(i)->S43(k38, k38, c31, k30);
        }
        fn_802D3004(A, t24, t28);
        fn_802D3130(A, u29, u27);
        fn_802D3004(B, t24, t28);
        fn_802D3130(B, u29, fn_802DBF80(page));
        fn_802D32EC(C, PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
        fn_802D32EC(D, PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
        fn_802D32EC(E, PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
        fn_802D32EC(F, PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
        for (int i = 0; i < 5; i++) {
            R1(i)->S31(PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
            R2(i)->S31(PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
            R3(i)->S31(PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
            R4(i)->S31(PFL(0x54), PFL(0x58), PFL(0x5c), PFL(0x50));
        }
        fn_802D3728(A, 0, lbl_80385558[0], lbl_8038555C[0], lbl_80385560[0], fn_802D403C(A));
        fn_802D3728(A, 1, lbl_80385558[0], lbl_8038555C[0], lbl_80385560[0], fn_802D403C(A));
        fn_802D3728(A, 2, K38, lbl_80385564[0], lbl_80385568[0], fn_802D403C(A));
        fn_802D3728(A, 3, K38, lbl_80385564[0], lbl_80385568[0], fn_802D403C(A));
        fn_802D3728(B, 0, lbl_8038556C[0], lbl_80385570[0], lbl_80385574[0], fn_802D403C(B));
        fn_802D3728(B, 1, lbl_8038556C[0], lbl_80385570[0], lbl_80385574[0], fn_802D403C(B));
        fn_802D3728(B, 2, lbl_80385578[0], lbl_8038556C[0], lbl_8038557C[0], fn_802D403C(B));
        fn_802D3728(B, 3, lbl_80385578[0], lbl_8038556C[0], lbl_8038557C[0], fn_802D403C(B));
        int p0 = PIN(0x118), p1 = PIN(0x11c);
        PIN(0x2148) = p0;
        PIN(0x214c) = p1;
        PIN(0x2b4) = p0;
        PIN(0x2b8) = p1;
        PIN(0x2af0) = p0;
        PIN(0x2af4) = p1;
        PIN(0x450) = p0;
        PIN(0x454) = p1;
        PIN(0xdf8) = p0;
        PIN(0xdfc) = p1;
        PIN(0x17a0) = p0;
        PIN(0x17a4) = p1;
        for (int k = 0; k < 5; k++) {
            char* q = page + k * 0x19c;
            PORT_F(S32, q, 0x5ec) = PIN(0x118);
            PORT_F(S32, q, 0x5f0) = PIN(0x11c);
            PORT_F(S32, q, 0xf94) = PIN(0x118);
            PORT_F(S32, q, 0xf98) = PIN(0x11c);
            PORT_F(S32, q, 0x193c) = PIN(0x118);
            PORT_F(S32, q, 0x1940) = PIN(0x11c);
            PORT_F(S32, q, 0x22e4) = PIN(0x118);
            PORT_F(S32, q, 0x22e8) = PIN(0x11c);
        }
    }
    fn_802D309C(W0, PFL(0x2d60), PFL(0x2d64));
    fn_802D3004(W0, PFL(0x2c) * PFL(0x2d60), PFL(0x30) * PFL(0x2d64));
    fn_802D8B30(W0, PFL(0x1c8), PFL(0x1cc));
    if (PIN(0x14) == 0) fn_802D8B30(W0, PFL(0x2c), PFL(0x30));
}
