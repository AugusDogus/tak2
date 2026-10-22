// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
// ppcdiff-sweep: poke=0x92301004 PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern char* lbl_80404F64;               // game globals (+0x3a0: level state, +0x3dc/0x3e4: player)
extern char lbl_8034CC00[], lbl_8034CFD4[], lbl_8034DFB0[], lbl_8034DFC4[], lbl_8034DFD8[], lbl_8034DFE4[], lbl_8034DFF0[], lbl_8034DFF8[], lbl_8034E004[], lbl_8034E014[], lbl_8034E024[], lbl_8034E028[], lbl_8034E034[], lbl_8034E03C[], lbl_8034E044[], lbl_8034E050[], lbl_8034E058[], lbl_8034E060[], lbl_8034E070[], lbl_8034E07C[], lbl_8034E084[], lbl_8034E098[], lbl_8034E0A4[], lbl_8034E0AC[], lbl_8034E0BC[], lbl_8034E0C4[], lbl_8034E0D0[], lbl_8034E0D8[], lbl_8034E0EC[], lbl_8034E100[], lbl_8034E108[], lbl_8034E114[], lbl_8034E118[], lbl_8034E120[], lbl_8034E130[], lbl_8034E140[], lbl_8034E148[], lbl_8034E15C[];
void fn_802D32EC(char*, float, float, float, float);
void fn_802CE57C(char*);
void fn_802CED3C(char*, float, float, float);
void fn_802CED24(char*, int, int, int, int);
void fn_802CED50(char*, float);
void fn_802CEC3C(char*, float, float, float, float);
void fn_802CEC54(char*, float, float, float, float);
void fn_802CED14(char*, float, float);
void fn_802D30A8(char*, float, float);
void fn_802CE8B8(char*, char*, int);
void fn_802CF2AC(char*, int);
float fn_802D2388(void);
float fn_802D23D4(void);
float fn_802D4064(char*);
void fn_802D3004(char*, float, float);
void fn_802CF2C4(char*, int, void*, int, int);
void fn_802CF37C(char*, int, float, float);
void fn_802CF414(char*, int, float, float);
void fn_802CF2B8(char*, float);
void fn_802CEE34(char*, float, float, float, float);
void fn_802C8A1C(char*, int, char*, void*, int);
void fn_802D31F4(char*, int);
}

// Screen widget host (game/extras_menu.h names): vptr at +0x198, vtable entry offset = 8 + 8 * slot.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
#define VI(o, d, a) VFN(void, (char*, int), o, 0x198, d)(VTHIS(o, 0x198, d), a)
#define VIF(o, d, a, b) VFN(void, (char*, int, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b)
#define VS(o, d, a) VFN(void, (char*, const char*), o, 0x198, d)(VTHIS(o, 0x198, d), a)
#define VF2(o, d, a, b) VFN(void, (char*, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b)
#define VF3(o, d, a, b, c) VFN(void, (char*, float, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c)
#define VF4(o, d, a, b, c, e) VFN(void, (char*, float, float, float, float), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c, e)
#define VI4(o, d, a, b, c, e) VFN(void, (char*, int, int, int, int), o, 0x198, d)(VTHIS(o, 0x198, d), a, b, c, e)
#define VRP(o, d) VFN(char*, (char*), o, 0x198, d)(VTHIS(o, 0x198, d))
#define VINIT(o, tex, id, a, b, c) VFN(void, (char*, void*, int, int, int, int), o, 0x198, 0x10)(VTHIS(o, 0x198, 0x10), tex, id, a, b, c)
#define BANK(s) VRP(s, 0x388)

#define W (p + 0x10000 - 0x54f4)
#define A(s, id) fn_802CE8B8(W, lbl_8034##s, id)
#define CALC1() do { w = fn_802D2388() * 0.5f; h = fn_802D23D4() * 0.63f; } while (0)
#define CALC2() do { w = fn_802D2388() * 0.7f; h = fn_802D23D4() * 0.63f; } while (0)
// Size/position tail of a column layout: n columns, label x scale fk, y from the text height.
#define TAIL(n, fk, dk) do { fn_802CF2AC(W, n); float fx = w * (fk); fn_802D3004(W, fx, fn_802D4064(W) * (dk) + F(F32, p, 0x2ec0)); } while (0)
#define L1(dk) TAIL(1, 0.52f, dk)
#define L1B(dk) TAIL(1, 0.5f, dk)
#define L2() TAIL(2, 0.5f, 0.6f)

// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000,0x92301004=0x17,0x923080b4=0xc
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000,0x92301004=0x17,0x923080b4=0xd
// ppcdiff-run: PPC_POKE=0x80404F64=0x92300000,0x92300000=0,0x923003a0=0x92301000,0x923003e4=1,0x923003dc=0x92302000,0x92301004=0x17,0x923080b4=0xc,0x923003e4=2
// Level info panel layout (the extras level list): the title/label ids shown depend on the
// current level; then the shared label bank, sprite strip and flags.
extern "C" void fn_8004C9D4(char* p) {
    char* s = p;
    float w, h;
    VS(s, 0x378, lbl_8034CC00);
    VINIT(s, BANK(s), 9, 0, 1, 1);
    VF2(s, 0xb0, 0.5f, 0.5f);
    VS(s, 0x350, lbl_8034DFB0);
    VF3(s, 0x360, 48.0f, -4.0f, 0.5f);
    VI4(s, 0x368, 1, 0xff, 2, 2);
    VF4(s, 0x358, 0.82f, 0.48f, 0.14f, 1.0f);
    VF4(s, 0x100, 0.0f, 0.0f, 0.0f, 0.0f);
    VF4(s, 0x440, 0.0f, 0.0f, 0.0f, 40.0f);
    fn_802D32EC(p + 0x2f10, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_802CE57C(W);
    fn_802CED3C(W, 28.0f, -4.0f, 0.0f);
    fn_802CED24(W, 1, 0xff, 2, 2);
    fn_802CED50(W, 0.5f);
    fn_802CEC3C(W, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CEC54(W, 0.87f, 0.66f, 0.24f, 1.0f);
    fn_802CED14(W, 1.0f, 1.0f);
    fn_802D30A8(W, 0.0f, 0.0f);
    char* ps = 0;
    if (F(S32, lbl_80404F64, 0x3e4) != 0) ps = F(GP(char), lbl_80404F64, 0x3dc);
    switch (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4)) {
    case 0x28:
        CALC1(); A(DFC4, 0x120); A(DFD8, 0x119); L1(0.38f); break;
    case 0x21:
        CALC1(); A(DFE4, 0x120); A(DFF0, 0x118); L1(0.38f); break;
    case 0x29:
        CALC1(); A(DFE4, 0x120); A(DFF8, 0x119); L1(0.36f); break;
    case 9:
    case 0x25:
        A(E004, 0x118); A(E014, 0x11a); A(E024, 0x119); A(DFC4, 0x120); A(E028, 0x11c);
        fn_802CF2AC(W, 2); CALC2(); { float fx = w * 0.5f; fn_802D3004(W, fx, fn_802D4064(W) * 0.6f + F(F32, p, 0x2ec0)); } break;
    case 0x1c:
        CALC1(); A(E034, 0x119); A(E03C, 0x120); L1(0.38f); break;
    case 0x1d:
        CALC1(); A(E034, 0x119); A(E044, 0x120); A(E028, 0x11c); L1(0.38f); break;
    case 0x24:
        A(E034, 0x119); A(E044, 0x120); A(E050, 0x118); A(E058, 0x117); A(E028, 0x11c);
        fn_802CF2AC(W, 2); CALC2(); { float fx = w * 0.5f; fn_802D3004(W, fx, fn_802D4064(W) * 0.6f + F(F32, p, 0x2ec0)); } break;
    case 0x23:
        A(E034, 0x119); A(E044, 0x120); A(E050, 0x118); A(E060, 0x117); A(E028, 0x11c);
        fn_802CF2AC(W, 2); CALC2(); { float fx = w * 0.5f; fn_802D3004(W, fx, fn_802D4064(W) * 0.6f + F(F32, p, 0x2ec0)); } break;
    case 0x22:
        CALC1(); A(E034, 0x119); A(E044, 0x120); A(E070, 0x118); L1(0.38f); break;
    case 8:
        A(E050, 0x118);
    case 2:
    case 0x26:
    case 0x27:
        CALC1(); A(E034, 0x119); A(E07C, 0x11a); A(E084, 0x120); L1(0.38f); break;
    case 0x15:
        CALC1(); A(E034, 0x119); A(E07C, 0x11a); A(E084, 0x120); A(E098, 0x11c); L1(0.36f); break;
    case 0x18:
        A(E034, 0x119); A(E0A4, 0x117); A(E0AC, 0x120); A(E050, 0x118); fn_802CF2AC(W, 1); CALC1();
        { float fx = w * 0.52f; fn_802D3004(W, fx, fn_802D4064(W) * 0.36f + F(F32, p, 0x2ec0)); } break;
    case 0x1e:
    case 0x20:
        A(E044, 0x120); A(E050, 0x118); A(E034, 0x119); A(E060, 0x117); A(E028, 0x11c);
        fn_802CF2AC(W, 2); CALC2(); { float fx = w * 0.5f; fn_802D3004(W, fx, fn_802D4064(W) * 0.6f + F(F32, p, 0x2ec0)); } break;
    case 0x1f:
        A(E044, 0x120); A(E050, 0x118); A(E034, 0x119); A(E028, 0x11c); CALC1(); L1(0.36f); break;
    case 0x19:
    case 0x1a:
    case 0x1b:
        A(E034, 0x119); A(E0BC, 0x117); A(E0C4, 0x120); A(E0D0, 0x118); A(E0D8, 0x11e); A(E0EC, 0x11d); A(E100, 0x121);
        fn_802CF2AC(W, 2); CALC2(); { float fx = w * 0.5f; fn_802D3004(W, fx, fn_802D4064(W) * 0.6f + F(F32, p, 0x2ec0)); } break;
    case 0:
        A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); CALC1(); L1(0.36f); break;
    case 1:
    case 4:
        A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); A(E114, 0x11a); A(E118, 0x11c); A(E120, 0x121);
        CALC2(); L2(); break;
    case 3:
        A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); A(E118, 0x11c); CALC1(); L1B(0.36f); break;
    case 5:
        A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); A(E118, 0x11c); A(E130, 0x11d); CALC1(); L1B(0.36f); break;
    case 0x17:
        if (F(S32, ps, 0x60b4) != 0xc) {
            A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); A(E114, 0x11a); A(E118, 0x11c); A(E130, 0x11d);
            CALC2(); L2();
        } else {
            A(E140, 0x117); A(E148, 0x118); A(E148, 0x11a); A(E15C, 0x120); CALC1(); L1(0.38f);
        }
        break;
    case 7:
    case 0xc:
    case 0xd:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x16:
        A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); A(E114, 0x11a); A(E118, 0x11c); A(E130, 0x11d);
        CALC2(); L2(); break;
    default:
        A(E060, 0x117); A(E108, 0x118); A(E034, 0x119); A(E114, 0x11a); A(E118, 0x11c); A(E130, 0x11d); A(E120, 0x121);
        CALC2(); L2(); break;
    }
    VF2(s, 0x80, w, h);
    fn_802CF2C4(W, 0x117, BANK(s), 0x16, -1);
    fn_802CF2C4(W, 0x118, BANK(s), 0x18, -1);
    fn_802CF2C4(W, 0x119, BANK(s), 0x17, -1);
    fn_802CF2C4(W, 0x11a, BANK(s), 0x19, -1);
    fn_802CF2C4(W, 0x11b, BANK(s), 0x1b, -1);
    fn_802CF2C4(W, 0x11c, BANK(s), 0x1a, -1);
    fn_802CF2C4(W, 0x11d, BANK(s), 0x1b, -1);
    fn_802CF2C4(W, 0x11e, BANK(s), 0x1a, -1);
    fn_802CF2C4(W, 0x120, BANK(s), 0x1d, -1);
    fn_802CF2C4(W, 0x121, BANK(s), 0x1c, -1);
    fn_802CF37C(W, 0x121, 1.4f, 0.8f);
    fn_802CF414(W, 0x121, -10.0f, 0.0f);
    fn_802CF37C(W, 0x11c, 1.4f, 0.8f);
    fn_802CF414(W, 0x11c, -10.0f, 0.0f);
    fn_802CF37C(W, 0x11d, 1.4f, 1.1f);
    fn_802CF37C(W, 0x11e, 1.4f, 1.1f);
    fn_802CF414(W, 0x11d, -10.0f, 0.0f);
    fn_802CF414(W, 0x11e, -10.0f, 0.0f);
    fn_802CF2B8(W, 10.0f);
    fn_802CEE34(W, 4.0f, 4.0f, 4.0f, 4.0f);
    fn_802C8A1C(p + 0x5e6c, 0, lbl_8034CFD4, BANK(s), 0x18);
    fn_802D31F4(p + 0x1a0, 0x4e20);
    VIF(s, 0x340, 0, 0.75f);
    VI(s, 0x330, 1);
}
