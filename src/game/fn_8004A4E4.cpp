#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char* lbl_80404F64;               // game globals (+0x3a0: level state)
extern char* lbl_80404EDC;               // front-end state
extern char* lbl_80405788;               // sound/music manager
extern char lbl_80399440[];              // level table (0x34-byte entries from +0x20)
extern char lbl_8034CC00[], lbl_8034CC14[], lbl_8034CC1C[], lbl_8034CC24[], lbl_8034DE2C[], lbl_8034DE3C[],
    lbl_8034DE4C[], lbl_8034DE5C[], lbl_8034DE74[], lbl_8034DE8C[], lbl_8034DE94[];
int fn_8025BCA4(char*);
void fn_8026063C(char*, int);
int fn_80190E70(int);
void fn_8025DC20(char*, int, int, float, float);
void fn_802D32EC(char*, float, float, float, float);
void fn_802CE57C(char*);
void fn_802CED3C(char*, float, float, float);
void fn_802CED24(char*, int, int, int, int);
void fn_802CED50(char*, float);
void fn_802CEC3C(char*, float, float, float, float);
void fn_802CEC54(char*, float, float, float, float);
void fn_802CED14(char*, float, float);
void fn_802CE8B8(char*, char*, int);
float fn_802D2388(void);
float fn_802D23D4(void);
void fn_802D3130(char*, float, float);
void fn_802CEE34(char*, float, float, float, float);
float fn_802D405C(char*);
float fn_802D4064(char*);
void fn_802D3004(char*, float, float);
void fn_802C8A1C(char*, int, char*, void*, int);
void fn_802C8BDC(char*, float, float, float);
void fn_802D30C8(char*, float, float);
void fn_802C8A14(char*, int);
void fn_802C8E28(char*, int, float, float);
void fn_802D24E4(char*, char*, int, int, int, int);
void fn_802D30A8(char*, float, float);
void fn_802D30D4(char*);
void fn_802D31F4(char*, int);
}

// Screen and its 0x19c-byte sprite widgets: vptr at +0x198, vtable entry offset = 8 + 8 * slot (game/extras_menu.h names).
// Sprite entries: +0x10 Init, +0x78 Reset, +0xe8 SetScale, +0x100 SetColor, +0x190 SetFlags.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define V0(o, d) VFN(void, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define VI(o, d, a) VFN(void, (char*, int), o, 0x198, d)(VTHIS(o, 0x198, d), a)
#define VIF(o, d, a, b) VFN(void, (char*, int, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b)
#define VS(o, d, a) VFN(void, (char*, const char*), o, 0x198, d)(VTHIS(o, 0x198, d), a)
#define VF2(o, d, a, b) VFN(void, (char*, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b)
#define VF3(o, d, a, b, c) VFN(void, (char*, float, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c)
#define VF4(o, d, a, b, c, e) VFN(void, (char*, float, float, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c, e)
#define VRF(o, d) VFN(float, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define VRP(o, d) VFN(char*, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define VINIT(o, tex, id, a, b, c) VFN(void, (char*, void*, int, int, int, int), o, 0x198, 0x10)(VTHIS(o, 0x198, 0x10), tex, id, a, b, c)
#define BANK(s) VRP(s, 0x388)

#define COND() ((((F(U32, lbl_80399440, 0x20 + F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34) & 0x80) \
                   && F(S32, lbl_80404EDC, 0xf0) != 0)) \
                || F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x20) == 5)
#define W1 (p + 0x10000 - 0x54f4)

// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=1,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=1,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=1,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0x80,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1,0x92100020=5
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1,0x92100020=5
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=1,0x92100020=5
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=0/1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=1/0 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RETSEQ=fn_8025BCA4=2/2 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x80399460=0,0x922000f0=0,0x92100020=0
// ppcdiff-run: PPC_RET=fn_80190E70=0
// ppcdiff-run: PPC_RET=fn_80190E70=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0,0x80404EDC=0x92200000,0x92200148=0,0x9220014c=1,0x80399460=0x80,0x922000f0=1
// Memory card / save slot screen layout: title, panel, sprite rows and the slot list.
extern "C" void fn_8004A4E4(char* p) {
    char* s = p;
    int lvl = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
    int r = fn_8025BCA4(lbl_80405788);
    char* q = p + 0x20000;
    if (r == 0 || r == 1) F(S32, q, -0x5e44) = r;
    {
        S32* src = (S32*)(lbl_80404EDC + 0x148);
        S32* dst = (S32*)(q - 0x5e40);
        for (int i = 0; i < 2; i++) *dst++ = *src++;
    }
    VS(s, 0x378, lbl_8034CC00);
    float w = fn_802D2388() * 0.7f;
    float h;
    if (COND()) h = fn_802D23D4() * 0.82f;
    else h = fn_802D23D4() * 0.62f;
    VINIT(s, BANK(s), 9, 0, 1, 1);
    VF2(s, 0xb0, 0.5f, 0.5f);
    VF2(s, 0x80, w, h);
    VF4(s, 0x100, 1.0f, 1.0f, 1.0f, 0.0f);
    VF4(s, 0x440, 0.0f, 0.0f, 0.0f, 40.0f);
    VF3(s, 0x360, 50.0f, 0.0f, 0.5f);
    fn_802D32EC(p + 0x2f10, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802CE57C(W1);
    fn_802CED3C(W1, 32.0f, -4.0f, 0.0f);
    fn_802CED24(W1, 1, 0xff, 2, 2);
    fn_802CED50(W1, 1.0f);
    fn_802CEC3C(W1, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CEC54(W1, 0.643f, 0.651f, 0.929f, 1.0f);
    fn_802CED14(W1, 1.1f, 1.1f);
    fn_802CE8B8(W1, lbl_8034DE2C, 0x102);
    fn_802CE8B8(W1, lbl_8034DE3C, 0x103);
    fn_802CE8B8(W1, lbl_8034DE4C, 0x104);
    fn_802CE8B8(W1, lbl_8034DE5C, 0x105);
    if (COND()) fn_802CE8B8(W1, lbl_8034DE74, 0x107);
    fn_802CE8B8(W1, lbl_8034DE8C, 0x106);
    fn_802CE8B8(W1, lbl_8034DE94, 0x80000001);
    float cw = VRF(s, 0x208) * 0.4f;
    fn_802D3130(W1, cw, VRF(s, 0x210) - F(F32, p, 0x2ec0) - F(F32, p + 0x10000, -0x550c));
    fn_802CEE34(W1, 4.0f, 4.0f, 4.0f, 4.0f);
    float tw = fn_802D405C(W1) * 0.73f;
    fn_802D3004(W1, tw, fn_802D4064(W1) * 0.5f + F(F32, p, 0x2ec0));
    char* sp = p + 0x5e6c;
    fn_802C8A1C(sp, 0, lbl_8034CC14, BANK(s), 0x12);
    fn_802C8A1C(sp, 1, lbl_8034CC1C, BANK(s), 0x17);
    fn_802C8A1C(sp, 2, lbl_8034CC24, BANK(s), 0x18);
    fn_802C8BDC(sp, 32.0f, -4.0f, 0.0f);
    fn_802D30C8(sp, 1.0f, 1.0f);
    fn_802C8A14(sp, 1);
    fn_802C8E28(sp, 0, 0.0f, 3.0f);
    fn_802C8E28(sp, 1, 145.0f, 3.0f);
    fn_802C8E28(sp, 2, 280.0f, 3.0f);
    float base;
    if (COND()) base = 36.0f;
    else base = 0.0f;
    float one = 1.0f;
    VRF(s, 0x208);
    fn_802D405C(W1);
    fn_802D4064(W1);
    char* w2 = p + 0x10000 + 0x5618;
    fn_802D24E4(w2, BANK(s), 0x23, 0, 1, 1);
    fn_802D30C8(w2, 0.8f, 0.8f);
    fn_802D3004(w2, fn_802D405C(w2) * 0.5f - 10.0f, 0.0f);
    fn_802D32EC(w2, one, one, one, one);
    fn_802D31F4(w2, 0x6000);
    int r2 = fn_8025BCA4(lbl_80405788);
    F(S32, q, -0x5e20) = r2;
    char* w3 = p + 0x10000 + 0x57b4;
    char* w4 = p + 0x10000 + 0x5950;
    if (r2 == 1) {
        fn_802D24E4(w3, BANK(s), 0x26, 0, 1, 1);
        fn_802D24E4(w4, BANK(s), 0x29, 0, 1, 1);
    } else {
        fn_802D24E4(w3, BANK(s), 0x27, 0, 1, 1);
        fn_802D24E4(w4, BANK(s), 0x28, 0, 1, 1);
    }
    float y3 = base + 57.0f;
    fn_802D30A8(w3, 240.0f, y3);
    fn_802D32EC(w3, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802D31F4(w3, 0x6000);
    fn_802D30A8(w4, 330.0f, y3);
    fn_802D30D4(w4);
    fn_802D32EC(w4, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802D31F4(w4, 0x6000);
    char* e = lbl_80404EDC + 0x114;
    float e0 = F(F32, e, 0x28);
    F(F32, q, -0x5e28) = e0;
    F(F32, q, -0x5e30) = e0;
    float e1 = F(F32, e, 0x2c);
    F(F32, q, -0x5e24) = e1;
    F(F32, q, -0x5e2c) = e1;
    char* pa = (char*)(p + 0x10000 + 0x7174);
    char* pb = (char*)(p + 0x10000 + 0x615c);
    char* pc = (char*)(p + 0x20000 - 0x7e74);
    char* pd = (char*)(p + 0x20000 - 0x6e5c);
    int c = 10;
    do {
        VINIT(pa, BANK(s), 0x25, 0, 1, 1); pa += 0x19c;
        VINIT(pb, BANK(s), 0x24, 0, 1, 1); pb += 0x19c;
        VINIT(pc, BANK(s), 0x25, 0, 1, 1); pc += 0x19c;
        VINIT(pd, BANK(s), 0x24, 0, 1, 1); pd += 0x19c;
    } while (--c);
    V0(s, 0x538);
    int n = COND() ? 2 : 1;
    char* sx = (char*)(p + 0x10000 + 0x5aec);
    for (int j = 0; j < n; j++) {
        int v = F(S32, lbl_80404EDC + 0x148, j * 4);
        F(S32, q - 0x5e38, j * 4) = v;
        if (v != 0) {
            VINIT((sx + j * 0x19c), BANK(s), 0x21, 0, 1, 1);
            VINIT((sx + (j + 2) * 0x19c), BANK(s), 0x1f, 0, 1, 1);
        } else {
            VINIT((sx + j * 0x19c), BANK(s), 0x22, 0, 1, 1);
            VINIT((sx + (j + 2) * 0x19c), BANK(s), 0x20, 0, 1, 1);
        }
        float y = (float)j * 40.0f + 158.0f + base - (float)j * 5.0f;
        VF2((sx + j * 0x19c), 0xe8, 240.0f, y);
        VF2((sx + (j + 2) * 0x19c), 0xe8, 330.0f, y);
        V0((sx + j * 0x19c), 0x78);
        VF4((sx + j * 0x19c), 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
        VI((sx + j * 0x19c), 0x190, 0x6000);
        V0((sx + (j + 2) * 0x19c), 0x78);
        VF4((sx + (j + 2) * 0x19c), 0x100, 1.0f, 1.0f, 1.0f, 1.0f);
        VI((sx + (j + 2) * 0x19c), 0x190, 0x6000);
    }
    fn_802D31F4(p + 0x1a0, 0x4e20);
    fn_8026063C(lbl_80405788, 0);
    int t = F(S32, lbl_80399440 + 0xc, lvl * 0x34);
    if (fn_80190E70(t)) fn_8025DC20(lbl_80405788, t, 1, 4.0f, 0.0f);
    F(S32, lbl_80405788, 0x7c) = 0;
    VIF(s, 0x340, 0, 0.75f);
    VI(s, 0x330, 1);
}
