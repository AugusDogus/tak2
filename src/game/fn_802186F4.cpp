#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037F290[];
extern char lbl_803D6148[];
void fn_8021428C(Vec3f*, Vec3f*, void*, void*);  // in a1=3 a2=3
}
extern "C" void fn_802186F4(char* o, void* arg)
{
    char* T = F(char*, o, 0x34);
    if (!T)
        return;
    Vec3f tp = F(Vec3f, T, 0x34);
    tp.y = tp.y + F(float, o, 0x48);
    Vec3f c = F(Vec3f, o, 0x10);
    Vec3f d(c.x - tp.x, c.y - tp.y, c.z - tp.z);
    c = d;
    Vec3f d2 = c;
    float len = d2.Length();
    Vec3f vel = F(Vec3f, T, 0x64);
    float len2 = vel.Length();
    float s;
    if (len2 > F(float, o, 0x44))
        s = lbl_8037F290[0];
    else
        s = len2 / F(float, o, 0x44);
    float lo = F(float, o, 0x3c);
    float dist = (F(float, o, 0x40) - lo) * s + lo;
    if (len > dist) {
        float l2 = Vec3f(c).Length();
        float inv = lbl_8037F290[0] / l2;
        Vec3f n(c.x * inv, c.y * inv, c.z * inv);
        c = n;
        Vec3f m(c.x * dist, c.y * dist, c.z * dist);
        c = m;
        Vec3f r(c.x + tp.x, c.y + tp.y, c.z + tp.z);
        F(Vec3f, o, 0x10) = r;
    } else if (len < F(float, o, 0x38)) {
        float l2 = Vec3f(c).Length();
        float inv = lbl_8037F290[0] / l2;
        float mn = F(float, o, 0x38);
        Vec3f n(c.x * inv, c.y * inv, c.z * inv);
        c = n;
        Vec3f m(c.x * mn, c.y * mn, c.z * mn);
        c = m;
        Vec3f r(c.x + tp.x, c.y + tp.y, c.z + tp.z);
        F(Vec3f, o, 0x10) = r;
    }
    Vec3f q = F(Vec3f, F(char*, o, 0x34), 0x34);
    q.y = q.y + F(float, o, 0x4c);
    F(Vec3f, o, 0x1c) = F(Vec3f, o, 0x10);
    F(Vec3f, o, 0x28) = q;
    fn_8021428C((Vec3f*)(o + 0x50), &q, lbl_803D6148, arg);
}
