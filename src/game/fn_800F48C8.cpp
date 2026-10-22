#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_8036E940[];              // vtable
extern char lbl_803C60B0[];              // shared table (0x320 bytes)
void fn_8022944C(char*, char*, char*, int);
float fn_8018CF54(float);                // sqrt
void* memset(void*, int, unsigned long);
}
static inline float Fabs(float x)
{
    unsigned b = *(unsigned*)&x & 0x7fffffffu;
    return *(float*)&b;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Zero3(char* p)
{
    F(F32, p, 0) = 0.0f;
    F(F32, p, 8) = 0.0f;
    F(F32, p, 4) = 0.0f;
}
static inline float Max(float a, float b)
{
    if (!OLe(a, b))
        return a;
    return b;
}
// Constructor of a camera-like controller: zeroed state, default tuning (distances -3.25 / -2.55 / -3.55, limits
// 16 / 20, ...), an oriented box (half extents 0.5) with its bounds and radius, and the minimum reach (o+0x25c).
extern "C" char* fn_800F48C8(char* o)
{
    F(S32, o, 0x0) = 0;
    F(S32, o, 0x4) = 0;
    F(S32, o, 0x8) = 0;
    F(GP(char), o, 0xc) = lbl_8036E940;
    fn_8022944C(o + 0x1f4, o + 0x1d0, o + 0x1c4, 0);
    F(S32, o, 0x10) = 0;
    Zero3(o + 0x18);
    Zero3(o + 0x24);
    F(F32, o, 0x30) = 0.0f;
    F(F32, o, 0x38) = -2.0f;
    F(F32, o, 0x34) = 2.0f;
    F(S32, o, 0xb4) = 9;
    F(S32, o, 0x198) = -1;
    F(F32, o, 0xc4) = 0.0f;
    F(F32, o, 0xe0) = 0.0f;
    F(S32, o, 0x14) = 0;
    F(S32, o, 0x19c) = 0;
    Zero3(o + 0x3c);
    Zero3(o + 0x64);
    F(F32, o, 0xd8) = 0.0f;
    F(F32, o, 0xdc) = 0.0f;
    F(F32, o, 0xe4) = 0.0f;
    Zero3(o + 0x48);
    Zero3(o + 0x54);
    float base = -3.25f;
    float nearer = base + 0.7f;
    float farther = base + -0.3f;
    F(F32, o, 0xd0) = farther;
    F(F32, o, 0x160) = base;
    F(F32, o, 0xfc) = base;
    F(F32, o, 0x100) = farther;
    F(F32, o, 0xcc) = base;
    F(F32, o, 0x144) = base;
    F(F32, o, 0xec) = 16.0f;
    F(F32, o, 0xf4) = 20.0f;
    F(F32, o, 0x150) = 0.45f;
    F(F32, o, 0x134) = -10000.0f;
    F(F32, o, 0xf8) = nearer;
    F(F32, o, 0x14c) = 0.75f;
    F(F32, o, 0x60) = 0.0f;
    F(F32, o, 0xf0) = 0.0f;
    F(S32, o, 0x190) = 0;
    F(F32, o, 0xbc) = 0.0f;
    F(F32, o, 0xe8) = 0.0f;
    F(S32, o, 0x258) = 0;
    F(S32, o, 0x140) = 0;
    F(F32, o, 0x148) = 0.5f;
    F(F32, o, 0x104) = 0.5f;
    F(S32, o, 0x138) = 0;
    F(F32, o, 0xc8) = 0.5f;
    F(F32, o, 0x164) = 0.5f;
    F(F32, o, 0x168) = 0.75f;
    F(S32, o, 0x194) = 0;
    Zero3(o + 0x7c);
    Zero3(o + 0x70);
    F(S32, o, 0x16c) = 1;
    F(F32, o, 0x188) = 5.0f;
    F(S32, o, 0x124) = 0;
    F(S32, o, 0x110) = 0;
    F(S32, o, 0x11c) = 0;
    F(S32, o, 0x128) = 0;
    F(S32, o, 0x10c) = 0;
    F(S32, o, 0x118) = 0;
    Zero3(o + 0x17c);
    Zero3(o + 0x170);
    F(S32, o, 0xb8) = -1;
    memset(lbl_803C60B0, 0, 0x320);
    for (int i = 0; i < 9; i++)
        F(F32, o, 0x1d0 + i * 4) = (i % 4 == 0) ? 1.0f : 0.0f;
    F(F32, o, 0x1b8) = 0.5f;
    F(F32, o, 0x1bc) = 0.5f;
    F(F32, o, 0x1c0) = 0.5f;
    float nx = -F(F32, o, 0x1b8);
    F(F32, o, 0x1a0) = nx;
    F(F32, o, 0x1a4) = -0.5f;
    F(F32, o, 0x1a8) = -0.5f;
    F(U32, o, 0x1ac) = F(U32, o, 0x1b8);
    F(U32, o, 0x1b0) = F(U32, o, 0x1bc);
    F(U32, o, 0x1b4) = F(U32, o, 0x1c0);
    char* box = o + 0x1a0;
    if (box != 0) {
        float bz = Fabs(F(F32, o, 0x1b4));
        float az = Fabs(F(F32, o, 0x1a8)), ay = Fabs(F(F32, o, 0x1a4)), ax = Fabs(F(F32, o, 0x1a0));
        float bx = Fabs(F(F32, o, 0x1ac)), by = Fabs(F(F32, o, 0x1b0));
        float mx = Max(ax, bx), my = Max(ay, by), mz = Max(az, bz);
        F(F32, o, 0x204) = mx;
        F(F32, o, 0x208) = my;
        F(F32, o, 0x20c) = mz;
        float x = -F(F32, o, 0x204), y = -F(F32, o, 0x208), z = -F(F32, o, 0x20c);
        F(F32, o, 0x1f8) = x;
        F(F32, o, 0x200) = z;
        F(F32, o, 0x1fc) = y;
        float ex = F(F32, o, 0x204), ey = F(F32, o, 0x208), ez = F(F32, o, 0x20c);
        F(F32, o, 0x210) = fn_8018CF54(Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez));
    }
    float reach = fn_8018CF54(F(F32, o, 0xfc) * F(F32, o, 0xfc) + Mulf(F(F32, o, 0x104), F(F32, o, 0x104)));
    F(F32, o, 0x25c) = reach;
    if (!OGe(reach, 3.5f))
        F(F32, o, 0x25c) = 3.5f;
    return o;
}
