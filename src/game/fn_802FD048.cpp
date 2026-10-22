#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; };
struct M9 { F32 m[9]; };
struct PList { GP(GP(void)) data; S32 count; };
extern "C" {
void fn_802FF5FC(void* h, float dt);
void fn_802FF800(void*, float);
void fn_8030033C(void*);
void fn_80305BB0(void*, float, void*);
}
extern "C" void fn_802FD048(char* o, float dt, void* a)
{
    unsigned n = F(PList*, o, 0)->count;
    F(float, o, 0x154) = F(float, o, 0x154) + dt;
    F(float, o, 0x158) = dt;
    float cur = F(float, o, 0x138);
    float tgt = F(float, o, 0x13c);
    if (cur != tgt) {
        if (!(tgt <= cur)) {
            float v = F(float, o, 0x140) * dt + cur;
            F(float, o, 0x138) = v;
            if (!(v <= tgt))
                F(float, o, 0x138) = tgt;
        } else {
            float v = cur - F(float, o, 0x140) * dt;
            F(float, o, 0x138) = v;
            if (!(v >= tgt))
                F(float, o, 0x138) = tgt;
        }
    }
    F(V3, o, 0x74) = F(V3, o, 0x1c);
    F(V3, o, 0x80) = F(V3, o, 0x28);
    F(float, o, 0x8c) = F(float, o, 0x34);
    F(M9, o, 0x98) = F(M9, o, 0x40);
    F(V3, o, 0xbc) = F(V3, o, 0x64);
    F(float, o, 0xc0) = F(float, o, 0xc0) + F(float, o, 0x138);
    fn_802FF5FC(o, dt);
    fn_802FF800(o, dt);
    fn_8030033C(o);
    for (unsigned i = 0; i < n;) {
        PList* l = F(PList*, o, 0);
        int k = i;
        i++;
        int c = l->count;
        while (k < 0)
            k += c;
        while (k >= c)
            k -= c;
        fn_80305BB0(l->data[k], dt, a);
    }
}
