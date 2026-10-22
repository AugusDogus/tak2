#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=5
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_FEWVALS=6 PPC_RANDDATA=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80361AAC[], lbl_80361AB0[], lbl_80361AB4[], lbl_80361AB8[], lbl_80361ABC[], lbl_80361AC0[];
extern GP(char) lbl_80404F64;
int fn_80119DC0(float, float);
float fn_80119E68(float, float);
float fn_80119DF0(float, float);
float fn_80102308(char*);
float fn_800FA5F0(char*);
float fn_80140D4C(char*, int);
float fn_8018C24C(float, float);
float fabsf(float);
}
static inline float WrapPi(float a) {
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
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
// Heading in [-pi, pi]; out-of-range input (beyond +-1000) becomes 0.
static inline float Heading(float a) {
    if (a > lbl_80361AB0[0]) a = 0.0f;
    else if (!(a >= lbl_80361AB4[0])) a = 0.0f;
    return WrapPi(a);
}
struct Mode { char pad[0xc]; VS4(a) virtual int Get(); };   // vptr +0xc, entry 4
struct Glob { char pad[0x3a0]; GP(char) game; };

// Player move command from the stick (x, y) and a speed scale: writes the mode (+0x27e4), heading (+0x27ec),
// forward amount (+0x27e8), turn (+0x27f0) and the two follow-up values (+0x27f4, +0x27f8) into the controller block
// at p+0xf0.
extern "C" void fn_8013DEC4(char* p, float x, float y, float scale) {
    char* actor = F(char*, F(char*, p, 0), 0x5bc4);
    int mode = 0;
    if (F(int, ((Glob*)lbl_80404F64)->game, 4) == 0x1c) y = 0.0f;
    if (fn_80119DC0(x, y) == 0 && actor != 0) {
        char* s = F(char*, actor, 0x80);
        mode = s ? ((Mode*)(s))->Get() : 0;
    }
    if (mode == 6 && F(int, ((Glob*)lbl_80404F64)->game, 4) == 0xc) y = fabsf(x) * lbl_80361AAC[0];
    int flag = F(int, p, 0x104);
    if (flag != 0) {
        char* S = F(char*, p, 0xf0);
        F(int, S, 0x27e4) = 3;
        F(float, S, 0x27f0) = 0.0f;
        float f = F(float, p, 0x108);
        S = F(char*, p, 0xf0);
        F(float, S, 0x27f8) = f;
        F(int, S, 0x27f4) = 0;
        return;
    }
    if (mode == 1 || mode == 6 || mode == 9 || mode == 0xa || mode == 0x14 || mode == 0xd || mode == 0xc || mode == 0x10) {
        if ((F(unsigned, F(char*, F(char*, p, 0), 0x80), 0x104) & 0x1000) != 0) {
            char* S = F(char*, p, 0xf0);
            F(int, S, 0x27e4) = 5;
            S = F(char*, p, 0xf0);
            F(float, S, 0x27f8) = 0.0f;
            F(int, S, 0x27f4) = 0;
            return;
        }
        char* S = F(char*, p, 0xf0);
        float lim = F(float, F(char*, S, 0x128), 0x64);
        float amt = fn_80119E68(x, y);
        float ang;
        if (mode == 0x10) {
            char* a = F(char*, actor, 0x80);
            ang = Heading(F(float, a, 0x34) + fn_80119DF0(x, y));
        } else if (mode != 0xa && mode != 0xd && mode != 0xc) {
            float base = Atan2(-F(float, actor, 0x64), -F(float, actor, 0x6c));
            ang = Heading(base + fn_80119DF0(x, y));
        } else if ((unsigned)(mode - 0xc) <= 1) {
            char* a = F(char*, actor, 0x80);
            int k = F(int, a, 0x18);
            if (k == 2 || k == 5 || mode == 0xc) {
                float base = Atan2(-F(float, actor, 0x64), -F(float, actor, 0x6c));
                ang = Heading(base + fn_80119DF0(x, y));
            } else if (k == 7) {
                float base = fn_80102308(a);   // a (actor+0x80) is still in r3
                ang = Heading(base + fn_80119DF0(x, y));
            } else {
                ang = 0.0f;
            }
        } else {
            float base = fn_800FA5F0(F(char*, actor, 0x80));
            ang = Heading(base + fn_80119DF0(x, y));
        }
        S = F(char*, p, 0xf0);
        if (amt < lim) {
            F(float, S, 0x27ec) = ang;
            F(int, S, 0x27e4) = 0;
            F(float, S, 0x27f0) = 0.0f;
            F(float, S, 0x27e8) = amt / lim;
            S = F(char*, p, 0xf0);
            F(float, S, 0x27f8) = 0.0f;
            F(int, S, 0x27f4) = 0;
        } else {
            float zero = 0.0f;
            F(float, S, 0x27ec) = ang;
            F(float, S, 0x27e8) = lbl_80361ABC[0];
            F(int, S, 0x27e4) = 0;
            F(float, S, 0x27f0) = zero;
            unsigned bits = F(unsigned, F(char*, F(char*, p, 0), 0x80), 0x104) & 0x8000;
            S = F(char*, p, 0xf0);
            if (bits != 0) {
                F(float, S, 0x27f8) = zero;
                F(int, S, 0x27f4) = 0;
            } else {
                F(int, S, 0x27f4) = bits;
                F(float, S, 0x27f8) = scale * (amt - lim) / (lbl_80361ABC[0] - lim);
            }
        }
        return;
    }
    char* S = F(char*, p, 0xf0);
    float turn = fn_80140D4C(S + 0x128, F(int, S, 0x282c));
    if (!(fabsf(x) >= lbl_80361AC0[0])) x = 0.0f;
    S = F(char*, p, 0xf0);
    F(float, S, 0x27f0) = -x * turn;
    F(int, S, 0x27e4) = 3;
    S = F(char*, p, 0xf0);
    F(float, S, 0x27f8) = y * scale;
    F(int, S, 0x27f4) = flag;
}
