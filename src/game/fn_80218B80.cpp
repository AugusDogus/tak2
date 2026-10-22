#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037F2F8[];
float fn_8018CF54(float);
}
extern "C" void fn_80218B80(char* o, int k)
{
    char* tg = F(char*, o, 0x34);
    if (!tg)
        return;
    Vec3f p = F(Vec3f, tg, 0x34);
    p.y = p.y + F(float, o, 0x48);
    int a = (k < 0 ? -k : k) - 1;
    Vec3f dir;
    if (a == 1)
        dir = F(Vec3f, tg, 0x4c);
    else if (a == 2)
        dir = F(Vec3f, tg, 0x58);
    else
        dir = F(Vec3f, tg, 0x40);
    if (k > 0) {
        Vec3f n(-dir.x, -dir.y, -dir.z);
        dir = n;
    }
    Vec3f w = F(Vec3f, F(char*, o, 0x34), 0x64);
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    float d = F(float, o, 0x44);
    float t;
    if (len <= d)
        t = len / d;
    else
        t = lbl_8037F2F8[0];
    float lo = F(float, o, 0x3c);
    float s = (F(float, o, 0x40) - lo) * t + lo;
    Vec3f add(dir.x * s, dir.y * s, dir.z * s);
    Vec3f np(p.x + add.x, p.y + add.y, p.z + add.z);
    F(Vec3f, o, 0x10) = np;
    F(Vec3f, o, 0x1c) = F(Vec3f, o, 0x10);
    F(Vec3f, o, 0x28) = F(Vec3f, F(char*, o, 0x34), 0x34);
    F(float, o, 0x2c) = F(float, o, 0x2c) + F(float, o, 0x4c);
}
