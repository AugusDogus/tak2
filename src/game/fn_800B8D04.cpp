#include "port/types.h"
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x85c=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x85c=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=1,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=1,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=0,a1+0x908=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=0,a1+0x908=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0x10,0x80404F64=0x92200000,0x92200000=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0x10,0x80404F64=0x92200000,0x92200000=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92210004=7,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92210004=7,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=6,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x09000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=6,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=1
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_8020B538(char*, float, float);
void fn_800D0D74(char*, int);
void fn_800D7AF4(char*, float, float, float, float);
void fn_801E8AE8(char*, float);
void fn_8023B8C8(char*, int, int, int, int);
void fn_800B65C8(char*, int);
void fn_8020B34C(char*);
void fn_8025145C(char*, int);
void fn_80251500(char*, const char*);
void fn_80251C28(char*);
void fn_80251C44(char*, const char*, F32* v);    // in a3=3
char* fn_8026C034();
int fn_8026C3A4(char*, const char*, int);
void fn_800B6808(char*, int);
float fn_801CDFCC(void*, float, float);
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
void fn_800B5820(char*, F32*, float);            // in a2=3
void fn_80206B40(char*, F32*, int, float, float);   // in a2=3
void fn_80252418(char*);
float fn_800D4478(char*);
extern GP(char) lbl_80404F64;
extern unsigned lbl_80407070, lbl_80405C20, lbl_80405BCC;
extern S32 lbl_80405708;
extern char lbl_80405F88[];
extern char lbl_8035C034[], lbl_8035C040[], lbl_8035C04C[], lbl_80350034[], lbl_80354E40[], lbl_80350028[], lbl_8034B96C[], lbl_8035C058[], lbl_8035BE4C[], lbl_8035C060[];
extern const F32 lbl_8035C074[], lbl_8035C078[], lbl_8035C07C[], lbl_8035C080[], lbl_8035C084[], lbl_8035C088[], lbl_8035C08C[], lbl_8035C090[];
extern const F32 lbl_8035C094[], lbl_8035C098[], lbl_8035C09C[], lbl_8035C0A0[], lbl_8035C0A4[], lbl_8035C0A8[], lbl_8035C0AC[], lbl_8035C0B0[];
extern const F32 lbl_8035C0B4[], lbl_8035C0B8[], lbl_803D527C[], lbl_80406F6C[];
}
struct V3 { F32 x, y, z; };
// Character body (vptr at +0x30): slot 37 = SetMode(int).
struct Ch {
    char pad[0x30];
    virtual void v0(); VS8(a) VS8(b) VS8(c) VS8(d) VS4(e)
    virtual void SetMode(int);           // slot 37
};
// Actor (vptr at +0): slot 5 returns its body object.
struct Actor { virtual char* A0(); virtual char* A1(); virtual char* A2(); virtual char* A3(); virtual char* A4(); virtual char* Obj(); };
// Follower sub-object at T+0x40c (vptr at +0xa0): slot 11 = SetTarget(obj).
struct Fol {
    char pad[0xa0];
    virtual void f0(); VS8(a) VS2(b)
    virtual void SetTarget(int);         // slot 11
};

// Creature behaviour step: for the mode T[0x934] == 0 selects, by the animation state T[0x824] (-1..11), the set of posture/animation
// calls (fn_800D7AF4 / fn_8020B538 / fn_800B65C8) and one-time setups (state 1: club bone set; 6: hold object; 0: spawn), the finish
// state sets T[0x960]. Mode 5 only handles state 6; other modes go to fn_800B6808(T, 0).
extern "C" void fn_800B8D04(char* T) {
    if (F(int, T, 0x960) != 0) return;
    int m = F(int, T, 0x934);
    if (m != 0) {
        if (m == 5) goto L94C0;
        fn_800B6808(T, 0);
        return;
    }
    {
        char* q = T + 0x34;
        F(int, T, 0xa84) = F(int, T, 0x34);
        F(int, T, 0xa8c) = F(int, q, 8);
        F(int, T, 0xa88) = F(int, q, 4);
        F(int, T, 0xa90) = F(int, T, 0xa84);
        F(int, T, 0xa98) = F(int, q, 8);
        F(int, T, 0xa94) = F(int, q, 4);
        F(int, T, 0x374) = m;
        F(int, T, 0x28) = 0;
        F(int, T, 0x378) = 0;
    }
    {
        int st = F(int, T, 0x824);
        if (st == 5) goto C5;
        if (st > 5) {
            if (st == 8) goto C8;
            if (st > 8) {
                if (st == 10) goto C10;
                if (st < 10) goto C9;
                if (st == 11) goto C11;
                goto L9530;
            }
            if (st == 6) goto C6;
            if (st == 7) goto C7;
            goto L9530;
        }
        if (st == 1) goto C1;
        if (st > 1) {
            if (st == 3) goto C3;
            if (st > 3) goto C4;
            goto C2;
        }
        if (st == -1) return;
        if (st == 0) goto C0;
        goto L9530;
    }
C5:
    fn_8020B538(T, lbl_8035C074[0], lbl_8035C078[0]);
    goto L9530;
C0:
    fn_800D0D74(T, 0);
    fn_800D7AF4(T, lbl_8035C074[0], lbl_8035C078[0], lbl_8035C074[0], lbl_8035C07C[0]);
    fn_8020B538(T, lbl_8035C074[0], lbl_8035C078[0]);
    if (F(int, T, 0x864) == 0) goto L9530;
    fn_801E8AE8(T, lbl_8035C080[0]);
    fn_8023B8C8(T, 0x1600, 0, 0, 0);
    fn_800B65C8(T, 1);
    goto L92C4;
C2:
    F(int, T, 0x250) = 1;
    F(int, T, 0x24c) = 1;
    fn_8020B34C(T);
    F(int, T, 0x860) = 1;
    fn_800B65C8(T, 1);
    fn_800D7AF4(T, lbl_8035C088[0], lbl_8035C08C[0], lbl_8035C088[0], lbl_8035C07C[0]);
    if (F(int, T, 0x85c) != 0) return;
    fn_800D0D74(T, 0);
    goto L9354;
C1:
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 7) F(unsigned, T, 0x128) = lbl_80407070;
    fn_8025145C(T, 9);
    fn_80251500(T, lbl_8035C034);
    fn_80251500(T, lbl_8035C040);
    fn_80251500(T, lbl_8035C04C);
    fn_80251500(T, lbl_80350034);
    fn_80251500(T, lbl_80354E40);
    fn_80251500(T, lbl_80350028);
    fn_80251500(T, lbl_8034B96C);
    fn_80251500(T, lbl_8035C058);
    fn_80251500(T, lbl_8035BE4C);
    fn_80251C28(T);
    {
        PORT_TEMP0(V3, v);
        v.x = lbl_8035C074[0]; v.z = v.x; v.y = v.x;
        fn_80251C44(T, lbl_8034B96C, &v.x);
        v.x = lbl_8035C090[0]; v.z = v.x; v.y = v.x;
        fn_80251C44(T, lbl_8035BE4C, &v.x);
    }
    ((Ch*)T)->SetMode(1);
    fn_8020B538(T, lbl_8035C094[0], lbl_8035C094[0]);
    {
        float a = lbl_8035C098[0], b = lbl_8035C09C[0];
        F(float, T, 0x838) = a * a;
        F(float, T, 0x850) = b * b;
        F(float, T, 0x834) = a;
        F(float, T, 0x84c) = b;
    }
    if (F(int, T, 0x864) == 0) goto L9530;
    {
        char* g = fn_8026C034();
        int r = fn_8026C3A4(g, lbl_8035C060, -1);
        if (r == 0) goto L9530;
        ((Fol*)(T + 0x40c))->SetTarget(r);
    }
    fn_800B65C8(T, 0x15);
    return;
C7:
    fn_800D7AF4(T, lbl_8035C0A0[0], lbl_8035C08C[0], lbl_8035C0A0[0], lbl_8035C07C[0]);
    fn_8020B538(T, lbl_8035C08C[0], lbl_8035C08C[0]);
    goto L9530;
C6:
    {
        char* a = F(char*, T, 0x908);
        char* r11 = 0;
        if (a != 0) r11 = a + 0x190;
        F(char*, T, 0x374) = r11;
        if (r11) {
            F(char*, T, 0x28) = ((Actor*)r11)->Obj();
            char* w = F(char*, T, 0x374);
            char* r3 = ((Actor*)w)->Obj();
            int mm = lbl_80405708;
            F(char*, T, 0x378) = r3;
            if (mm != 0) F(int, r3, 0x10c) = F(int, r3, 0x10c) | mm;
        } else {
            F(int, T, 0x378) = 0;
            F(int, T, 0x28) = 0;
        }
    }
    {
        unsigned fl = lbl_80405C20 | lbl_80405BCC;
        F(unsigned, T, 0x14) = fl;
        PORT_TEMP0(V3, p);
        PORT_TEMP0(V3, v8);
        float ang = fn_801CDFCC(lbl_80405F88, lbl_8035C084[0], lbl_80406F6C[0]);
        F(float, T, 0x984) = ang;
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        v8.x = s; v8.z = c;
        float four = lbl_8035C0A4[0];
        float cx = c * four;
        float sx = v8.x * four;
        float yy = v8.y * four;
        p.x = F(float, T, 0x34) + sx;
        p.y = F(float, T, 0x38) + yy;
        p.z = F(float, T, 0x3c) + cx;
        p.y = lbl_8035C084[0];
        fn_800B5820(T, &p.x, cx);
    }
    fn_800B6808(T, 5);
    F(float, T, 0xa2c) = lbl_8035C084[0];
    fn_800D7AF4(T, lbl_8035C08C[0], lbl_8035C090[0], lbl_8035C08C[0], lbl_8035C0A8[0]);
    F(int, T, 0x904) = 0;
    {
        int k = F(short, F(char*, F(char*, T, 0x80), 0xf0), 0xa);
        if (k == 0x400) goto L92C4;
        if (k == 0x900) {
            float y = fn_800D4478(T) - lbl_8035C0AC[0];
            F(float, T, 0x38) = y;
        }
    }
    return;
L92C4:
    F(int, T, 0x960) = 1;
    F(float, T, 0x964) = lbl_803D527C[0];
    return;
C4:
    fn_80252418(T);
    F(int, T, 0x898) = 4;
    F(int, T, 0x878) = 1;
    F(float, F(char*, T, 0x80), 0x8c) = lbl_8035C084[0];
    fn_800D7AF4(T, lbl_8035C08C[0], lbl_8035C08C[0], lbl_8035C08C[0], lbl_8035C07C[0]);
    fn_800B65C8(T, 1);
L9354:
    fn_8020B538(T, lbl_8035C074[0], lbl_8035C078[0]);
    return;
C8:
    fn_800D7AF4(T, lbl_8035C0A0[0], lbl_8035C074[0], lbl_8035C0A0[0], lbl_8035C0B0[0]);
    fn_800B65C8(T, 1);
    fn_8020B538(T, lbl_8035C074[0], lbl_8035C074[0]);
    {
        PORT_TEMP0(V3, v);
        v.x = lbl_8035C074[0]; v.z = v.x; v.y = v.x;
        fn_80206B40(T, &v.x, 0, lbl_8035C0B4[0], lbl_8035C084[0]);
    }
    return;
C3:
    F(int, T, 0x878) = 1;
    fn_800D7AF4(T, lbl_8035C08C[0], lbl_8035C08C[0], lbl_8035C08C[0], lbl_8035C0A8[0]);
    goto L9530;
C9:
    F(int, T, 0x878) = 1;
    F(int, T, 0x898) = m;
    fn_8020B538(T, lbl_8035C074[0], lbl_8035C078[0]);
    goto L9530;
C10:
    fn_80252418(T);
    F(float, F(char*, T, 0x80), 0x8c) = lbl_8035C084[0];
    F(int, T, 0x878) = 1;
    F(int, T, 0x898) = 4;
    fn_800B65C8(T, 1);
    fn_800D7AF4(T, lbl_8035C08C[0], lbl_8035C08C[0], lbl_8035C08C[0], lbl_8035C07C[0]);
    goto L9530;
C11:
    F(int, T, 0x860) = 1;
    F(float, T, 0x534) = lbl_8035C084[0];
    fn_800B65C8(T, 1);
    return;
L94C0:
    if (F(int, T, 0x824) != 6) return;
    F(float, T, 0x534) = lbl_8035C084[0];
    if (F(short, F(char*, F(char*, T, 0x80), 0xf0), 0xa) == 0x900) goto L9530;
    F(float, T, 0x38) = F(float, T, 0x38) + lbl_8035C0B8[0];
    fn_8023B8C8(T, 0x100, 0, 0, 0);
    fn_8020B538(T, lbl_8035C07C[0], lbl_8035C07C[0]);
L9530:
    fn_800B65C8(T, 1);
}
