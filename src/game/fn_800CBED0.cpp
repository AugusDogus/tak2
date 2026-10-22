// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-sweep: prange=0x92000944:0:3 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=0,0x803D5298=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=0,0x803D5298=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=5,0x803D5298=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=0,0x92210004=5,0x803D5298=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=0,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=0 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=0,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_800543DC=1,fn_80054618=1 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,0x92130004=0x92140000,0x92140004=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00000001,0x92100330=0x92130000,0x92130004=0x92140000,0x92140000=0x92150000,a1+0x960=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92100000=0x92210000,a1+0x934=1,0x92110000=1,a1+0x908=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x8f0=0,a1+0x908=0x92100000,0x92100080=0x92110000,0x921100f0=0x92120000,0x92120008=0x00006f00
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_800B65C8(char*, int);
void fn_8003371C(char*, const char*, int);
int fn_8023B8C8(char*, int, int, int, int);
void fn_800B6808(char*, int);
void fn_80111894(char*, char*, float);
void fn_8010F108(char*, int);
void fn_80115A54(char*, float);
int fn_8011B0F8(char*, int, float);
int fn_800543DC(char*, int, int);
int fn_80054618(char*, int, int);
int fn_8028D774(const char*, float*, int, int, int, int, int, int, int, int, float, float, float, float);   // in a2=3
void fn_801C0BFC(const char*, char*, int);
void fn_8023AF58(char*, float);
void fn_800B6A34(char*, int);
void fn_8010F408(char*, float*, float);   // in a2=3
void fn_8010F474(char*, float*, float);   // in a2=3
extern char* const lbl_80404F64;
extern const int lbl_80405708;
extern char lbl_803BF0E0[], lbl_8035CB60[], lbl_8035CB68[], lbl_8035CB70[], lbl_8035CB78[], lbl_8035CB80[], lbl_8035CB94[], lbl_80354678[], lbl_8035C100[];
extern F32 lbl_803D525C[], lbl_803D527C[];
extern F32 lbl_8035CBA4[], lbl_8035CBA8[], lbl_8035CBAC[], lbl_8035CBB0[], lbl_8035CBB4[], lbl_8035CBB8[], lbl_8035CBBC[], lbl_8035CBC0[], lbl_8035CBC4[], lbl_8035CBC8[];
}
struct V3 { F32 x, y, z; };
// Effects object (vptr at +0xe8): slot 6 = Spawn(a, b, c), slot 7 = Pre(a).
struct Fx2 { char pad[0xe8]; virtual void f0(); VS5(a) virtual void Spawn(int, int, int); virtual void Pre(int); };
// Controlled object P (vptr at +0x30): slot 11 = Reset(int).
struct Pc { char pad[0x30]; virtual void p0(); VS8(a) VS2(b) virtual void Reset(int); };
// Actor (vptr at +0): slot 5 returns its body.
struct Actor { virtual char* A0(); virtual char* A1(); virtual char* A2(); virtual char* A3(); virtual char* A4(); virtual char* Obj(); };
// HUD object (vptr at +0x198): slot 122 = Show(int).
struct Hud { char pad[0x198]; virtual void hh0(); VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS1(p) virtual void Show(int); };

static inline void Spawn(const char* name, V3& p, float y0, float y1) {
    float a = y1;
    fn_8028D774(name, &p.x, 0, 0, 0, 0, 0, -1, 0, 0, y0, a, a, a);
}

// Creature behaviour step (mode T[0x934] 0, 1, 5): 0 = spawn setup, 1 = hold/land the carried object with timed effects and sounds,
// 5 = release sequence (T[0x944] counts 0..3: lift, throw, drop effects, next target). T[0x960] is set when the step finished.
extern "C" void fn_800CBED0(char* T) {
    char* P = F(char*, T, 0x908);
    if (F(int, T, 0x8f0) != 0 || F(short, F(char*, F(char*, P, 0x80), 0xf0), 0xa) == 0x6f00) {
        fn_800B65C8(T, 1);
        return;
    }
    char* r28 = F(char*, F(char*, P, 0x330), 4);
    int r27 = F(int, T, 0x960);
    if (r27 != 0) return;
    int m = F(int, T, 0x934);
    F32* g525c;
    float f31;
    if (m == 1) goto C074;
    if (m > 1) {
        if (m == 5) goto C490;
        return;
    }
    if (m != 0) return;
    g525c = lbl_803D525C;
    if (F(int, lbl_803D525C, 0x3c) != 0) {
        ((Fx2*)F(char*, r28, 0))->Pre(1);
        ((Fx2*)F(char*, r28, 0))->Spawn(0x7d0, 0x196, 0);
    }
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 5) {
        fn_8003371C(lbl_803BF0E0, lbl_8035CB60, 2);
        fn_8003371C(lbl_803BF0E0, lbl_8035CB68, 2);
        fn_8003371C(lbl_803BF0E0, lbl_8035CB70, 2);
        fn_8003371C(lbl_803BF0E0, lbl_8035CB78, 2);
    }
    F(int, T, 0x944) = r27;
    F(int, T, 0xa28) = 1;
    F(int, T, 0xa24) = 1;
    F(float, T, 0xa30) = F(float, T, 0x91c);
    F(float, T, 0xa34) = lbl_8035CBA4[0];
    fn_8023B8C8(T, 0x800, 1, 0, 0);
    fn_800B6808(T, 1);
    F(int, T, 0x960) = 1;
    F(float, T, 0x964) = g525c[8];
    return;
C074:
    if (F(unsigned short, F(char*, P, 0x80), 2) & 1) goto C1A4;
    ((Pc*)P)->Reset(1);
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
            F(int, T, 0x378) = r27;
            F(int, T, 0x28) = r27;
        }
    }
    {
        char* Pp = F(char*, T, 0x908);
        fn_80111894(Pp, T + 0x34, F(float, Pp, 0x36c));
        fn_8010F108(F(char*, T, 0x908), 1);
        fn_8010F108(F(char*, T, 0x908), 0);
        F(int, lbl_80404F64, 0x38dc) = 1;
        char* q = F(char*, F(char*, T, 0x908), 0x330);
        int fl = (F(int, q, 4) != 0) ? 1 : 0;
        F(int, q, 0xc) = fl;
        float z = lbl_8035CBA4[0];
        F(float, T, 0x968) = z;
        F(int, T, 0x894) = 0;
        F(float, T, 0x890) = z;
        F(float, T, 0x948) = lbl_803D527C[0] + lbl_8035CBA8[0];
    }
    return;
C1A4:
    f31 = lbl_803D527C[0];
    if (!OLe(f31, F(float, T, 0x948))) {
        F(float, T, 0x948) = f31 + lbl_8035CBA8[0];
        fn_80115A54(P, F(float, P, 0x21c) - lbl_8035CBAC[0]);
        ((Hud*)F(char*, lbl_80404F64, 0x388c))->Show(0);
        {
            char* Pp = F(char*, T, 0x908);
            fn_8011B0F8(F(char*, Pp, 0x5bf8), 1, lbl_8035CBB0[0]);
            if (!OGt(F(float, F(char*, T, 0x908), 0x21c), lbl_8035CBA4[0])) {
                F(int, T, 0x374) = r27;
                F(int, T, 0x28) = r27;
                F(int, T, 0x378) = r27;
                F(int, lbl_80404F64, 0x38dc) = r27;
                fn_8010F108(F(char*, T, 0x908), 1);
                fn_800B65C8(T, 1);
            }
        }
    }
    if (fn_800543DC(r28, 1, 1) != 0) {
        PORT_TEMP0(V3, v20);
        v20.x = F(float, T, 0x34); v20.y = F(float, T, 0x38); v20.z = F(float, T, 0x3c);
        v20.y = v20.y + lbl_8035CBB4[0];
        fn_8028D774(lbl_8035CB80, &v20.x, 0, 0, 0, 0, 0, -1, 0, 0, lbl_8035CBA4[0], lbl_8035CBA8[0], lbl_8035CBA8[0], lbl_8035CBA8[0]);
        fn_8023B8C8(T, 0xe00, 1, 0, 0);
        int n = F(int, T, 0x894) + 1;
        F(float, T, 0x890) = f31 + lbl_8035CBA8[0];
        F(int, T, 0x894) = n;
        if (n > 0xf) {
            F(int, T, 0x944) = 0;
            fn_800B6808(T, 5);
        }
    } else {
        float z = lbl_8035CBA4[0];
        float t890 = F(float, T, 0x890);
        if (t890 != z && !OLe(f31, t890)) {
            F(float, T, 0x890) = z;
            F(int, T, 0x894) = 0;
            fn_8023B8C8(T, 0xd00, 0, 0, 0);
        }
    }
    if (fn_80054618(r28, 4, 1) != 0 || fn_80054618(r28, 7, 1) != 0) {
        if (!OLe(F(float, F(char*, F(char*, T, 0x908), 0x5bf8), 0x108), lbl_8035CBB8[0])) {
            float t968 = F(float, T, 0x968);
            if (t968 == lbl_8035CBA4[0]) {
                fn_8023B8C8(T, 0xf00, 0, 0, 0);
                F(float, T, 0x968) = f31 + lbl_8035CBBC[0];
                return;
            }
            if (OLe(f31, t968)) return;
            fn_8023B8C8(T, 0xc00, 0, 0, 0);
            fn_800B6808(T, 5);
            F(int, T, 0x944) = 2;
            F(int, T, 0x960) = 1;
            F(float, T, 0x964) = lbl_803D527C[0];
            return;
        }
    }
    {
        float z = lbl_8035CBA4[0];
        if (F(float, T, 0x968) != z) {
            fn_8023B8C8(T, 0x1000, 0, 0, 0);
            F(float, T, 0x968) = z;
        }
    }
    return;
C490:
    F(int, lbl_80404F64, 0x38dc) = r27;
    {
        int st = F(int, T, 0x944);
        if (st == 0) {
            F(int, T, 0x944) = 1;
            fn_8023B8C8(T, 0xa00, 1, 0, 0);
            F(int, T, 0x960) = 1;
            F(float, T, 0x964) = lbl_803D527C[0];
            return;
        }
        if (st == 1) {
            PORT_TEMP0(V3, v10);
            float z = lbl_8035CBA4[0];
            float k = lbl_8035CBC0[0];
            v10.x = z; v10.y = z; v10.z = k;
            F32* M = (F32*)(T + 0x40);
            PORT_TEMP0(V3, r);
            r.x = v10.x * M[0] + M[6] * k;
            r.y = v10.x * M[1] + M[7] * k;
            r.z = v10.x * M[2] + M[8] * k;
            v10 = r;
            PORT_TEMP0(V3, s);
            s.x = v10.x + F(float, T, 0x34); s.z = v10.z + F(float, T, 0x3c); s.y = v10.y + F(float, T, 0x38);
            char* Pp = F(char*, T, 0x908);
            v10 = s;
            fn_8010F108(Pp, 1);
            ((Pc*)Pp)->Reset(0);
            fn_8010F408(Pp, &v10.x, v10.y + lbl_8035CBA8[0]);
            fn_8010F474(Pp, &v10.x, lbl_8035CBC4[0]);
            if (F(int, Pp, 0x32c) == 0xb) F(int, Pp, 0x32c) = 0xc;
            F(int, T, 0x960) = st;
            F(int, T, 0x944) = 3;
            F(float, T, 0x964) = lbl_803D527C[0];
            return;
        }
        if (st == 2) {
            PORT_TEMP0(V3, v20);
            v20.x = F(float, T, 0x34); v20.y = F(float, T, 0x38); v20.z = F(float, T, 0x3c);
            float f = lbl_8035CBA8[0];
            v20.y = v20.y + f;
            ((Pc*)F(char*, T, 0x908))->Reset(0);
            fn_8010F108(F(char*, T, 0x908), 1);
            fn_801C0BFC(lbl_8035CB94, T + 0x34, 0);
            fn_8028D774(lbl_80354678, &v20.x, 0, 0, 0, 0, 0, -1, 0, 0, lbl_8035CBA4[0], f, f, f);
            fn_8023AF58(T, lbl_8035CBA4[0]);
            return;
        }
        if (st == 3) {
            PORT_TEMP0(V3, v20);
            v20.x = F(float, T, 0x34); v20.y = F(float, T, 0x38); v20.z = F(float, T, 0x3c);
            v20.y = v20.y + lbl_8035CBC8[0];
            if (F(int, T, 0x870) != 0) {
                do {
                    int c = F(int, T, 0xac0) + 1;
                    F(int, T, 0xac0) = c;
                    if (c > 4) F(int, T, 0xac0) = 0;
                } while (F(int, T + 0xaac, F(int, T, 0xac0) * 4) == 0);
            }
            fn_800B6A34(T, 4);
            float f = lbl_8035CBA8[0];
            fn_8028D774(lbl_8035C100, &v20.x, 0, 0, 0, 0, 0, -1, 0, 0, lbl_8035CBA4[0], f, f, f);
            fn_800B65C8(T, 1);
        }
    }
}
