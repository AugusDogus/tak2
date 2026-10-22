#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80382D90[], lbl_80382D94[];
extern GP(void) lbl_804057B0;
void fn_801BCD70(void*);
void fn_801BCE44(void*);
float fn_8026DCDC(void*, float);
int fn_8026DE20(void*, float);   // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
int fn_8026BB24(void*);
}
// returns Vec3f via hidden pointer
extern "C" Vec3f fn_8026EC24(char* o, float d0)
{
    fn_801BCD70(lbl_804057B0);
    float d = fn_8026DCDC(o, d0);
    int idx = fn_8026DE20(o, d);
    char* seg = F(char*, o, 0x24) + idx * 0x1c;
    union { float f; int i; } u, k;
    u.f = F(float, seg, 0x14);
    k.f = lbl_80382D90[0];
    unsigned e = ((unsigned)u.i >> 23) & 0xff;
    int tiny;
    if (e != 0)
        tiny = !((unsigned)(e + 0x7f) > (((unsigned)k.i >> 23) & 0xff));
    else
        tiny = 1;
    float t;
    if (!tiny)
        t = (d - F(float, seg, 0x18)) / F(float, seg, 0x14);
    else
        t = lbl_80382D90[0];
    float b = lbl_80382D90[0] - t;
    float b2 = b * b;
    float c0 = b * b2;
    float c1 = t * (b2 * lbl_80382D94[0]);
    float t2 = t * t;
    float c2 = t2 * (b * lbl_80382D94[0]);
    float c3 = t * t2;
    char* P0 = F(char*, o, 0x1c) + idx * 0xc;
    char* P1 = F(char*, o, 0x58) + idx * 0x18;
    char* P2 = P1 + 0xc;
    char* P3 = P0 + 0xc;
    if (fn_8026BB24(o) && idx == F(int, o, 0x18) - 1)
        P3 = F(char*, o, 0x1c);
    Vec3f a(F(float, P0, 0) * c0, F(float, P0, 4) * c0, F(float, P0, 8) * c0);
    Vec3f bb(F(float, P1, 0) * c1, F(float, P1, 4) * c1, F(float, P1, 8) * c1);
    Vec3f s1(a.x + bb.x, a.y + bb.y, a.z + bb.z);
    Vec3f cc(F(float, P2, 0) * c2, F(float, P2, 4) * c2, F(float, P2, 8) * c2);
    Vec3f s2(s1.x + cc.x, s1.y + cc.y, s1.z + cc.z);
    Vec3f dd(F(float, P3, 0) * c3, F(float, P3, 4) * c3, F(float, P3, 8) * c3);
    Vec3f r(s2.x + dd.x, s2.y + dd.y, s2.z + dd.z);
    F(char*, o, 0x74) = P3;
    F(float, o, 0x60) = d;
    F(float, o, 0x64) = t;
    F(char*, o, 0x68) = P0;
    F(char*, o, 0x6c) = P1;
    F(char*, o, 0x70) = P2;
    fn_801BCE44(lbl_804057B0);
    return r;
}
