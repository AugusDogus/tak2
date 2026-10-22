#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5 PPC_CMPVALS=1 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5 PPC_CMPVALS=1 PPC_POKE=a1+0x264=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x264=1,a1+0x40c=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x264=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_POKE=a1+0x264=0
#define F(T, p, off) PORT_F(T, p, off)
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
extern char lbl_803D55F4[], lbl_803D53E4[], lbl_803D5328[];
extern char lbl_8037D17C[], lbl_8037D188[], lbl_8037D198[], lbl_8037D1A0[], lbl_8037D1AC[], lbl_8037D1B4[], lbl_8037D1C0[], lbl_8037D1CC[];
extern char lbl_8037D1D8[], lbl_8037D1E0[], lbl_8037D1EC[], lbl_8037D1F8[], lbl_8037D208[], lbl_8037D220[], lbl_8037D234[], lbl_8037D244[];
extern char lbl_8037D258[], lbl_8037D264[], lbl_8037D278[], lbl_8037D28C[], lbl_8037D2A0[], lbl_8037D2B8[], lbl_8037D2C0[];
extern F32 lbl_8037D2C8[1], lbl_8037D2CC[1], lbl_8037D2D0[1], lbl_8037D2D4[1], lbl_8037D2D8[1], lbl_8037D2DC[1];
extern S32 lbl_8040706C, lbl_80405BD8, lbl_80405BE8, lbl_80405BC4, lbl_80405BCC, lbl_80407054, lbl_8040705C, lbl_80407060;
extern F32 lbl_80406F68;
int fn_80202138(char*);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);
int fn_801E1E04(char*, const char*, const char*);
float fn_801E1E30(char*, const char*, const char*);
int fn_80190C20(const char*, const char*);   // strcmp
char* fn_801CC020(char*, const char*, int);
char* fn_801CBA50(char*, const char*, int, int);
int fn_8028BF70(char*, const char*);
void fn_8024FEF0(char*, char*, const char*, int);
void fn_8020099C(char*, Vec3f*);   // in a2=3
void fn_8020041C(char*);
void fn_80207D58(char*, const char*, int);
float fn_8018C24C(float, float);
}

static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Is the setting s the literal text `lit`?
static inline int Is(const char* s, const char* lit) { return s != 0 && fn_80190C20(s, lit) == 0; }

// Bounds-checked record i of the array object a (count a+8, records at *(a+0x3c), 0x6c bytes each): in range?
static inline int InRange(char* a, int i) { return i >= 0 && i < F(int, a, 8); }
static inline char* Rec(char* a, int i) { return F(char*, a, 0x3c) + i * 0x6c; }

// Rope setup of an actor from its settings section: slippery / pump / attach (point or instance) / release options and the
// target the rope is pulled toward, then the physics object at +0x40c with its per-node defaults. Returns 0 when the
// actor cannot be set up.
extern "C" int fn_801FFAF4(char* p) {
    if (fn_80202138(p) == 0) return 0;
    F(int, p, 0x128) = lbl_8040706C;
    F(int, p, 0x5ec) = 2;
    F(int, p, 0x610) = 1;
    F(float, p, 0x620) = lbl_8037D2C8[0];
    F(float, p, 0x624) = lbl_8037D2CC[0];
    F(int, p, 0x614) = 0;
    F(int, p, 0x5e8) = 0;
    F(int, p, 0x608) = 0;
    F(int, p, 0x60c) = 1;
    F(int, p, 0x61c) = 0;
    F(int, p, 0x628) = 0;
    PORT_TEMP0(Vec3f, att);
    PORT_TEMP0(Vec3f, tgt);
    if (F(int, p, 0x264) != 0) {
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8037D17C);
        int slippery = 0;
        { char* s = fn_801E1E58(lbl_803D55F4, lbl_8037D188, lbl_8037D188); if (s != 0 && fn_80190C20(s, lbl_8037D198) != 0) slippery = 1; }
        F(int, p, 0x608) = slippery;
        int pump = 0;
        { char* s = fn_801E1E58(lbl_803D55F4, lbl_8037D1A0, lbl_8037D1A0); if (s == 0 || fn_80190C20(s, lbl_8037D1AC) == 0) pump = 1; }
        F(int, p, 0x60c) = pump;
        if (Is(fn_801E1E58(lbl_803D55F4, lbl_8037D1B4, lbl_8037D1B4), lbl_8037D1AC)) {
            char* t = fn_801E1E58(lbl_803D55F4, lbl_8037D1C0, lbl_8037D1C0);
            char* n = fn_801E1E58(lbl_803D55F4, lbl_8037D1CC, lbl_8037D1CC);
            if (t != 0 && t[0] != 0 && n != 0 && n[0] != 0) {
                if (fn_80190C20(t, lbl_8037D1D8) == 0) {
                    char* r = fn_801CC020(lbl_803D53E4, n, 0);
                    if (r != 0) { att = F(Vec3f, r, 0); F(int, p, 0x5e8) = 1; }
                } else if (fn_80190C20(t, lbl_8037D1E0) == 0) {
                    char* r = fn_801CBA50(lbl_803D53E4, n, 0, 1);
                    if (r != 0) { att = Vec3f(F(float, r, 0x40), F(float, r, 0x44), F(float, r, 0x48)); F(int, p, 0x5e8) = 1; }
                }
            }
            F(int, p, 0x5f0) = fn_801E1E04(lbl_803D55F4, lbl_8037D1EC, lbl_8037D1EC);
            if (F(int, p, 0x5f0) == 0x7fffffff) F(int, p, 0x5f0) = 0;
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8037D1F8, lbl_8037D1F8);
              if (s != 0 && s[0] != 0) { F(int, p, 0x5e8) = F(int, p, 0x5e8) | 8; F(int, p, 0x5fc) = fn_8028BF70(lbl_803D5328, s); } }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8037D208, lbl_8037D208); if (s == 0 || fn_80190C20(s, lbl_8037D1AC) == 0) F(int, p, 0x5e8) = F(int, p, 0x5e8) | 4; }
            if (Is(fn_801E1E58(lbl_803D55F4, lbl_8037D220, lbl_8037D220), lbl_8037D1AC)) {
                F(int, p, 0x5e8) = F(int, p, 0x5e8) | 2;
                F(float, p, 0x600) = fn_801E1E30(lbl_803D55F4, lbl_8037D234, lbl_8037D234);
                if (F(float, p, 0x600) == lbl_8037D2D0[0]) F(float, p, 0x600) = lbl_8037D2CC[0];
            }
            { char* s = fn_801E1E58(lbl_803D55F4, lbl_8037D244, lbl_8037D244); if (s == 0 || fn_80190C20(s, lbl_8037D1AC) == 0) F(int, p, 0x5e8) = F(int, p, 0x5e8) | 0x10; }
        }
        if (Is(fn_801E1E58(lbl_803D55F4, lbl_8037D258, lbl_8037D258), lbl_8037D1AC)) {
            char* t = fn_801E1E58(lbl_803D55F4, lbl_8037D264, lbl_8037D264);
            char* n = fn_801E1E58(lbl_803D55F4, lbl_8037D278, lbl_8037D278);
            if (t != 0 && t[0] != 0 && n != 0 && n[0] != 0) {
                if (fn_80190C20(t, lbl_8037D1D8) == 0) {
                    char* r = fn_801CC020(lbl_803D53E4, n, 0);
                    if (r != 0) { tgt = F(Vec3f, r, 0); F(int, p, 0x614) = 1; }
                } else if (fn_80190C20(t, lbl_8037D1E0) == 0) {
                    char* r = fn_801CBA50(lbl_803D53E4, n, 0, 0);
                    if (r != 0) { tgt = Vec3f(F(float, r, 0x40), F(float, r, 0x44), F(float, r, 0x48)); F(int, p, 0x614) = 1; }
                }
            }
        }
        int rel = 0;
        { char* s = fn_801E1E58(lbl_803D55F4, lbl_8037D28C, lbl_8037D28C); if (s != 0 && fn_80190C20(s, lbl_8037D198) != 0) rel = 1; }
        F(int, p, 0x61c) = rel;
        if (rel != 0) {
            float f = fn_801E1E30(lbl_803D55F4, lbl_8037D2A0, lbl_8037D2A0);
            if (f != lbl_8037D2D0[0]) F(float, p, 0x62c) = f;
        }
    }
    F(int, p, 0x10) = F(int, p, 0x10) | lbl_80405BD8;
    F(int, p, 0x10) = F(int, p, 0x10) | lbl_80405BE8;
    F(int, p, 0x14) = lbl_80405BC4 | lbl_80405BCC;
    float zero = lbl_8037D2CC[0];
    F(float, p, 0x64) = zero; F(float, p, 0x68) = zero; F(float, p, 0x6c) = zero;
    F(float, p, 0x70) = zero; F(float, p, 0x74) = zero; F(float, p, 0x78) = zero;
    char* rope = p + 0x40c;
    fn_8024FEF0(rope, F(char*, p, 0x80), lbl_8037D2B8, 0);
    F(float, rope, 0x40) = lbl_8037D2D4[0];
    F(float, rope, 0x44) = lbl_8037D2C8[0];
    F(float, p, 0x454) = zero; F(float, p, 0x458) = lbl_8037D2D8[0]; F(float, p, 0x45c) = zero;
    if (InRange(rope, 0)) { char* r = Rec(rope, 0); F(int, r, 4) = lbl_80407054; }
    if (InRange(rope, 0)) { char* r = Rec(rope, 0); F(float, r, 0x54) = lbl_8037D2C8[0]; }
    for (int i = 1; i < F(int, rope, 8); i++) {
        if (InRange(rope, i)) { char* r = Rec(rope, i); F(int, r, 4) = lbl_8040705C | lbl_80407060; }
        if (InRange(rope, i)) { char* r = Rec(rope, i); F(float, r, 0x54) = lbl_8037D2C8[0]; }
        if (InRange(rope, i)) { char* r = Rec(rope, i); F(float, r, 0x64) = lbl_8037D2DC[0]; }
    }
    if ((F(int, p, 0x5e8) & 1) != 0) {
        int idx = F(int, p, 0x5f0);
        if (idx <= 0 || idx >= F(int, rope, 8)) F(int, p, 0x5e8) = 0;
        else fn_8020099C(p, &att);
    }
    if (F(int, p, 0x614) != 0) {
        char* b = F(char*, rope, 0xc);
        Vec3f v(tgt.x - F(float, b, 0x28), tgt.y - F(float, b, 0x2c), tgt.z - F(float, b, 0x30));
        F(float, p, 0x618) = Atan2(v.x, v.z);
    }
    fn_8020041C(p);
    fn_80207D58(p, lbl_8037D2C0, 0);
    F(int, p, 0x630) = 0;
    return 1;
}
