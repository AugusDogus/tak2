#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x80=0x92600000,0x92600104=0,a1+0x84=0x92700000,0x92700104=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x80=0x92600000,0x92600104=1,a1+0x84=0x92700000,0x92700104=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff: static S=lbl_803BF794 _.tmp_0=lbl_80405BA8
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern F32 lbl_803D525C[], lbl_803D5278[];
extern GP(char) lbl_80404F64;
extern GP(char) lbl_8040594C;
int fn_802E83C8(char*, int);
void fn_800E6894(char*);
void fn_802523D0(char*);
GP(S32)* fn_800863A8(char*, int);
void fn_80182FF0(char*, S32*);        // out a1=58
float fn_8018C24C(float, float);
float fn_8018CF54(float);
float fn_801B6C44(float, float, float, float);   // ballistic range
int fn_8023B8C8(char*, int, int, int, int);
void fn_800805F0(char*, int);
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
static inline float Heading(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return WrapPi(a);
}
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void E11(int); };   // vptr +0x30, entry 11

// Catapult-style launcher: keeps the held item at 1.11 in front of the actor, turns toward the first player at
// 30000/s while the heading error is above 5 degrees, and when the timer (+0x2bcc) runs out searches the launch speed
// (+0x2ae0) by step-halving until the predicted range matches the distance to the player within 1.0.
extern "C" void fn_800E7190(char* p) {
    if (F(int, p, 0x2bbc) != 0) {
        static Vec3f S = Vec3f(0.0f, 0.0f, 1.11f);
        Vec3f t = S * F(Mtx33, p, 0x40);
        Vec3f np = F(Vec3f, p, 0x34) + t;
        F(Vec3f, F(char*, p, 0x2bbc), 0x34) = np;
        char* q = F(char*, p, 0x2bbc);
        for (int i = 0; i < 9; i++) F(float, q, 0x40 + i * 4) = F(float, p, 0x40 + i * 4);
    }
    if (F(float, p, 0x2bcc) == 1000.0f) return;
    float t2 = F(float, p, 0x2bd0);
    if (t2 > 0.0f) {
        t2 = t2 - lbl_803D525C[7];
        F(float, p, 0x2bd0) = t2;
        if (t2 > 0.0f) return;
        ((Obj*)p)->E11(0);
        if (F(int, p, 0x2acc) != 0) fn_802E83C8(lbl_8040594C, F(int, p, 0x2acc));
        fn_800E6894(p);
        fn_802523D0(p);
        F(float, p, 0x2bcc) = 3.0f;
    }
    char* g = lbl_80404F64;
    char* pl = 0;
    if (F(int, g, 0x3e4) != 0) pl = F(char*, g, 0x3dc);
    Vec3f fw = Vec3f(F(float, p, 0x58), F(float, p, 0x5c), F(float, p, 0x60));
    if ((F(unsigned, F(char*, p, 0x80), 0x104) & 1) == 0) {
        float h = Atan2(fw.x, fw.z);
        float rel = Atan2(F(float, pl, 0x34) - F(float, p, 0x34), F(float, pl, 0x3c) - F(float, p, 0x3c)) - h;
        rel = Heading(rel);
        if (fabsf(rel) > lbl_80406F88 * 5.0f) {
            float k = lbl_803D525C[7] * 30000.0f;
            if (!(rel >= 0.0f)) k = -k;
            F(float, p, 0x2ae8) = 0.0f;
            F(float, p, 0x2af0) = 0.0f;
            F(float, p, 0x2aec) = k;
            F(float, p, 0x2bcc) = F(float, p, 0x2bcc) + lbl_803D525C[7];
        }
    }
    float tm = F(float, p, 0x2bcc) - lbl_803D5278[0];
    F(float, p, 0x2bcc) = tm;
    if (tm > 0.0f) return;
    GP(S32)* a = fn_800863A8(p + 0x2908, 0);
    Vec3f d = F(Vec3f, pl, 0x34) - F(Vec3f, p, 0x34);
    float dist = d.Length();
    if (!(dist >= 10.0f)) {
        F(float, p, 0x2bcc) = 0.5f;
        return;
    }
    float step = 0.5f;
    F(float, p, 0x2ae0) = 1.0f;
    char aim[0xe8];
    fn_80182FF0(aim, *a);
    float ae;
    do {
        Vec3f u = fw;
        Vec3f w = u + F(Vec3f, aim, 0x50);
        u = w;
        Vec3f s = u * F(float, aim, 0x5c);
        u = s;
        float inv = 0.7f / F(float, p, 0x2ae0);
        Vec3f s2 = u * inv;
        u = s2;
        float f = fn_801B6C44(2.8f, 0.0f, u.y, F(float, aim, 0x3c));
        float zz = u.z * u.z;
        float range = fn_8018CF54(u.x * u.x + zz) * f;
        ae = fabsf(dist - range);
        if (*(unsigned*)&ae <= 0x3f800000u) break;   // ae >= 0: ordered ae <= 1.0 (the original's cror test lets a NaN through)
        float sp = F(float, p, 0x2ae0);
        if (range > dist) sp = sp + step;
        else sp = sp - step;
        F(float, p, 0x2ae0) = sp;
        step = step * 0.5f;
    } while (*(unsigned*)&ae > 0x3f800000u && *(unsigned*)&ae <= 0x7f800000u && !(fabsf(step) < 0.01f));   // ordered ae > 1.0: a NaN ends the loop here
    fn_8023B8C8(p, 0x300, 0, 0, 0);
    F(float, p, 0x2bcc) = 5.0f;
    fn_800805F0(aim, 2);
}
