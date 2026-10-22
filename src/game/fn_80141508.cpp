#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80362F30[];
extern F32 lbl_80362F34[];
extern F32 lbl_80362F38[];
extern F32 lbl_80362F3C[];
extern F32 lbl_80362F40[];
extern F32 lbl_80362F44[];
extern F32 lbl_80362F48[];
extern F32 lbl_80362F4C[];
extern F32 lbl_80362F50[];
extern F32 lbl_80362F54[];
extern F32 lbl_80362F58[];
extern F32 lbl_803D5278[];
extern F32 lbl_80406F88;
extern F32 lbl_80406F8C;
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern char lbl_8035CD68[];
void fn_8023B958(char*, char*, void*);  // out a3=1
Vec3f fn_8023BF5C(char*, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)  // out a1=3
void fn_80205680(char*, float);
void fn_801187FC(char*, int, int, int, int, int);
void fn_801E2328(char*, Vec3f*);
void fn_801B74A0(Vec3f*, Vec3f*, float, float);  // in a1=3 out a2=3
void fn_80131CCC(char*);
}
static inline float Abs(float x) { return __builtin_fabs(x); }
#define K(n) lbl_80362F##n[0]
struct Ob { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void s17(); VS2(d) virtual void s20(); };

static inline float Wrap(float a) {
    if (a > K(44) || a < K(48)) a = K(3C);
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Walk the frog toward its target position/heading (flags +0x134: 1 follow the target, 0x10
// approach a point, 0x200 hold): move the goal point (+0x6364 object) a fraction of the way each
// step, ease the target's heading toward ours, and update the target object.
extern "C" void fn_80141508(char* p) {
    float dt = lbl_803D5278[0];
    if (F(unsigned, p, 0x134) & 1) {
        char* me = F(char*, p, 0);
        Vec3f P = F(Vec3f, me, 0x34);
        float f13 = lbl_80406F88 * K(34);
        float f30 = f13 * dt;
        float f31 = dt * K(30);
        char* tg = F(char*, me, 0x6364);
        Vec3f Q = F(Vec3f, tg, 0x34);
        unsigned char id[8];
        fn_8023B958(me, lbl_8035CD68, id);
        Vec3f V;
        V = fn_8023BF5C(F(char*, p, 0), id[0]);
        P.y = V.y - K(38);
        if (F(unsigned, p, 0x134) & 4) {
            Q = P;
            fn_80205680(F(char*, F(char*, p, 0), 0x6364), F(float, F(char*, p, 0), 0x36c));
            char* r11 = F(char*, p, 0xf0);
            if (F(float, r11, 0x27f8) != K(3C) && F(int, r11, 0x2824) != 0) {
                char* m = F(char*, F(char*, F(char*, p, 0), 0x80), 0xf0);
                if (F(short, m, 0xa) != 0x1802) fn_801187FC(F(char*, p, 0), 0x1802, 0, 0, 0, 1);
            }
        } else {
            char* v = F(char*, F(char*, p, 0), 0x6364);
            float z = K(3C);
            Vec3f* vel = &F(Vec3f, v, 0x64);
            vel->x = z; vel->z = z; vel->y = z;
            Vec3f d = Q - P;
            if (!(Abs(d.x) <= K(40))) {
                if (d.x > z) Q.x = Q.x - f31;
                else Q.x = Q.x + f31;
            }
            if (!(Abs(d.z) <= K(40))) {
                if (d.z > z) Q.z = Q.z - f31;
                else Q.z = Q.z + f31;
            }
            char* me2 = F(char*, p, 0);
            float h = Wrap(F(float, me2, 0x36c));
            float h2 = Wrap(F(float, F(char*, me2, 0x6364), 0x2a4));
            float delta = h2 - h;
            float lim = lbl_80406F88 * K(4C);
            if (!(Abs(delta) <= lim)) {
                if (delta > z) h2 = h2 - f30;
                else h2 = h2 + f30;
                fn_80205680(F(char*, F(char*, p, 0), 0x6364), h2);
            }
        }
        fn_801E2328(F(char*, F(char*, p, 0), 0x6364), &Q);
        ((Ob*)F(char*, F(char*, p, 0), 0x6364))->s20();
        ((Ob*)F(char*, F(char*, p, 0), 0x6364))->s17();
    } else if (F(unsigned, p, 0x134) & 0x10) {
        char* me = F(char*, p, 0);
        Vec3f P = F(Vec3f, me, 0x34);
        float f31 = dt * K(50);
        Vec3f Q = F(Vec3f, F(char*, me, 0x6364), 0x34);
        Vec3f R;
        fn_801B74A0(&P, &R, F(float, me, 0x36c) * lbl_80406F8C, K(54));
        Vec3f d = Q - R;
        float z = K(3C);
        if (!(Abs(d.x) <= K(58))) {
            if (d.x > z) Q.x = Q.x - f31;
            else Q.x = Q.x + f31;
        }
        if (!(Abs(d.z) <= K(58))) {
            if (d.z > z) Q.z = Q.z - f31;
            else Q.z = Q.z + f31;
        }
        if (Abs(d.x) < K(58) && Abs(d.z) < K(58)) F(unsigned, p, 0x134) &= ~0x10u;
        fn_801E2328(F(char*, F(char*, p, 0), 0x6364), &Q);
    } else if (!(F(unsigned, p, 0x134) & 0x200)) {
        Vec3f* vel = &F(Vec3f, F(char*, F(char*, p, 0), 0x6364), 0x64);
        float z = K(3C);
        vel->x = z; vel->z = z; vel->y = z;
    }
    fn_80131CCC(F(char*, p, 0xf0));
}
