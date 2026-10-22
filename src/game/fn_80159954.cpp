#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
extern "C" F32 lbl_8036497C[];
#define VEC_ONE lbl_8036497C[0]
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80364978[];
extern F32 lbl_80364980[];
extern F32 lbl_80364984[];
extern F32 lbl_80364988[];
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern char lbl_80351DA4[];
extern GP(char) lbl_80404F64;
float fn_80140E24(char*, int, int);
char* fn_8026C034();
int fn_8026C4B0(char*, char*);
int fn_8026C1CC(char*, char*);
char* fn_8026C52C(char*, Vec3f*, int);
void fn_8026BB30(char*, int);
float fn_8018C24C(float, float);
float fn_80119DF0(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8013DEC4(char*, float, float, float);
}
struct Hit { char pad[0x14]; VS1(a) virtual Vec3f At(float t); virtual Vec3f s2(float); virtual float Nearest(Vec3f* p); };   // slot 3, as in fn_80161940 / fn_8017343C (r4 = &Pm in the original)

static inline float Ang(float x, float z) {
    float zero = lbl_80364978[0];
    if (z == zero) {
        if (x == zero) return zero;
        if (x > zero) return lbl_80406F68 * lbl_80364980[0];
        return -lbl_80406F68 * lbl_80364980[0];
    }
    return fn_8018C24C(x, z);
}

static inline float Wrap(float a) {
    if (a > lbl_80364984[0] || a < lbl_80364988[0]) a = lbl_80364978[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Steer the frog toward the target while it is tongue-latched (flags +0x19c/+0x1a0): when a world
// target is selected (+0xf0 state: 0x2824 handle, 0x282c world id) turn toward it from the
// scaled input (f1, f2); otherwise pass the input on to fn_8013DEC4; afterwards turn toward the
// follow target.
extern "C" void fn_80159954(char* p, float in1, float in2) {
    float r = fn_80140E24(F(GP(char), p, 0xf0) + 0x128, F(S32, F(GP(char), p, 0xf0), 0x282c), F(S32, F(GP(char), p, 0xf0), 0x2824));
    if (F(S32, p, 0x1a4) != 0 || F(S32, p, 0x1a8) != 0) {
        r = lbl_80364978[0];
        in1 = r;
        in2 = r;
    }
    char* g = F(GP(char), p, 0xf0);
    if (F(S32, g, 0x2824) != 0 && F(S32, g, 0x282c) == F(S32, lbl_80404F64, 0x38ec)) {
        if (fn_8026C4B0(fn_8026C034(), lbl_80351DA4) == 0) goto turn;
        Vec3f Pm = F(Vec3f, F(GP(char), p, 0), 0x34);
        char* a2 = fn_8026C034();
        char* b2 = fn_8026C034();
        char* hit = fn_8026C52C(a2, &Pm, fn_8026C1CC(b2, lbl_80351DA4));
        if (hit != 0) {
            fn_8026BB30(hit, 1);
            Pm = F(Vec3f, F(GP(char), p, 0), 0x34);
            float h = ((Hit*)hit)->Nearest(&Pm);
            Pm = ((Hit*)hit)->At(h);   // f1 = h in the original (slot 1 is At(float), fn_80161940)
            Vec3f x18 = ((Hit*)hit)->s2(h);
            float zero = lbl_80364978[0];
            x18.y = zero;
            float l18 = x18.Length();
            x18 *= VEC_ONE / l18;
            float ang = Wrap(Ang(x18.x, x18.z));
            float in1s = in1 * F(F32, p, 0x218);
            float in2s = in2 * F(F32, p, 0x214) + F(F32, p, 0x210);
            Vec3f x28(in1s, zero, in2s);
            Vec3f y38 = x28;
            y38 *= VEC_ONE / y38.Length();
            float ang2 = fn_80119DF0(y38.x, y38.z);
            float len2 = x28.Length();
            float sn = fn_8018D424(ang2);
            float cs = fn_8018D25C(ang2);
            Vec3f sc(sn, zero, cs);
            float tot = ang + ang2;
            F(S32, F(GP(char), p, 0xf0), 0x27f4) = 1;
            F(F32, F(GP(char), p, 0xf0), 0x27f8) = len2;
            F(F32, F(GP(char), p, 0xf0), 0x27fc) = tot;
            char* g4 = F(GP(char), p, 0xf0);
            F(F32, g4, 0x27e8) = VEC_ONE;
            F(S32, g4, 0x27e4) = 0;
            F(F32, g4, 0x27ec) = tot;
            F(F32, g4, 0x27f0) = zero;
        }
    } else {
        fn_8013DEC4(p, in1, in2, r);
    }
turn:
    if (F(S32, p, 0x19c) != 0) {
        char* t = F(GP(char), p, 0x1a0);
        Vec3f d = F(Vec3f, t, 0x34) - F(Vec3f, F(GP(char), p, 0), 0x34);
        float a = Wrap(Ang(d.x, d.z));
        char* g = F(GP(char), p, 0xf0);
        F(S32, g, 0x27e4) = 0;
        F(F32, g, 0x27e8) = VEC_ONE;
        F(F32, g, 0x27ec) = a;
        F(F32, g, 0x27f0) = lbl_80364978[0];
    }
}
