#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D525C[];
extern const float lbl_80389BA0[], lbl_80389BA4[], lbl_80389BA8[], lbl_80389BAC[];
float fn_8018CF54(float);
void fn_801BCD70(int);
void fn_801BCE44(int);
void fn_802E2010(void*, void*, float);
void fn_802E2140(void*, float, void*);
}
static inline float Clamp(float q)
{
    float c = lbl_80389BA4[0];
    if (!(q < lbl_80389BA4[0])) {
        c = q;
        if (!(q <= lbl_80389BA8[0]))
            c = lbl_80389BA8[0];
    }
    return c;
}
extern "C" void fn_802DD3E4(char* o, void* arg)
{
    float dt = F(float, lbl_803D525C, 0x1c);
    if (!F(int, lbl_803D525C, 0x3c))
        return;
    fn_801BCD70(0xf);
    for (char* n = F(char*, o, 0x14); n; n = F(char*, n, 0x10)) {
        char* src = F(char*, n, 0);
        Vec3f v = F(Vec3f, src, 0x64);
        v.y = v.y * lbl_80389BA0[0];
        Vec3f sq(v.x * v.x, v.y * v.y, v.z * v.z);
        float len = fn_8018CF54(sq.x + sq.y + sq.z);
        float c = Clamp(len / F(float, n, 4));
        if (!(__builtin_fabs(c) < lbl_80389BAC[0])) {
            float s = c * F(float, n, 8);
            for (char* w = F(char*, o, 4); w; w = F(char*, w, 0x3b4))
                fn_802E2010(w, F(char*, n, 0) + 0x34, s);
        }
    }
    for (char* n = F(char*, o, 0x24); n; n = F(char*, n, 0x14)) {
        float c;
        char* p = F(char*, n, 4);
        if (!p)
            c = lbl_80389BA8[0];
        else {
            Vec3f sq(F(float, p, 0) * F(float, p, 0), F(float, p, 4) * F(float, p, 4), F(float, p, 8) * F(float, p, 8));
            float len = fn_8018CF54(sq.x + sq.y + sq.z);
            c = Clamp(len / F(float, n, 8));
        }
        if (!(__builtin_fabs(c) < lbl_80389BAC[0])) {
            float s = c * F(float, n, 0xc);
            for (char* w = F(char*, o, 4); w; w = F(char*, w, 0x3b4))
                fn_802E2010(w, F(void*, n, 0), s);
        }
    }
    for (char* w = F(char*, o, 4); w; w = F(char*, w, 0x3b4))
        fn_802E2140(w, dt, arg);
    fn_801BCE44(0xf);
}
