#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F8C;   // radians -> degrees
void fn_80176980(char*);
char* fn_80171538(char*, Vec3f*, Vec3f*, char*, F32*, int);   // out a4=18 a5=1
void fn_80170A74(char*, char*);   // out a2=16
float fn_8018BDD4(float);     // acosf
void fn_80177E10(char*, float, int);
}

// Angle of the first body row against the ground plane: the heading change (degrees) that brings row 0 of the object's
// matrix into the plane perpendicular to the ground normal, accumulated in p+0x9b4 (clamped to +-20 per second), then
// the three decaying values at p+0xbec/0xbf0/0xbf4 are advanced.
extern "C" void fn_80175140(char* p, char* q, float dt) {
    if (F(int, p, 0x95c) != 0) {
        fn_80176980(p);
        F(float, p, 0x9b4) = 0.0f;
    }
    char hit[0x48];
    char out2[0x10];
    char S2[0x40];
    float zero = 0.0f;
    F(int, hit, 4) = 0;
    Vec3f up = Vec3f(zero, 1.0f, zero);
    char* obj = F(char*, p, 0);
    Vec3f r1 = F(Vec3f, obj, 0x4c);
    Vec3f r0 = F(Vec3f, obj, 0x40);
    Vec3f pos = F(Vec3f, obj, 0x34);
    Vec3f upc = up;
    if (fn_80171538(p, &pos, &upc, hit, (F32*)out2, 0) != 0) up = F(Vec3f, hit, 0x14);
    fn_80170A74(p, S2);
    Vec3f a = F(Vec3f, S2, 0x10);
    Vec3f b = F(Vec3f, S2, 0);
    float ang = zero;
    if (fabsf(up.y) > 0.05f) {
        Vec3f n = r0;
        float d = (r0 * up).Ref().Sum();
        n.y = n.y - d / up.y;
        Vec3f t = n * (1.0f / n.Length());
        n = t;
        float c = (r0 * n).Ref().Sum();
        if (c < -1.0f) c = -1.0f;
        if (c > 1.0f) c = 1.0f;
        float v = -(fn_8018BDD4(c) * lbl_80406F8C) - F(float, p, 0x9b4);
        float d2 = (r0 * up).Ref().Sum();
        ang = v;
        if (!(d2 >= zero)) ang = -ang;
        Vec3f m = b;
        float e = (b * up).Ref().Sum();
        m.y = m.y - e / up.y;
        Vec3f u = m * (1.0f / m.Length());
        m = u;
        float c2 = (b * m).Ref().Sum();
        if (c2 < -1.0f) c2 = -1.0f;
        if (c2 > 1.0f) c2 = 1.0f;
        fn_8018BDD4(c2);
    }
    float delta = ang * dt;
    float lim = dt * 20.0f;
    if (delta > lim) delta = lim;
    lim = dt * -20.0f;
    if (delta < lim) delta = lim;
    F(float, p, 0x9b4) = F(float, p, 0x9b4) + delta;
    fn_80177E10(p + 0xa5c, delta, 2);
    float a1 = F(float, p, 0xbec);
    if (a1 > zero) {
        float r = a1 - F(float, p, 0x9a8) * dt;
        F(float, p, 0xbec) = r;
        if (!(r >= 0.01f)) F(float, p, 0xbec) = 0.01f;
    } else if (a1 < zero) {
        float r = F(float, p, 0x9a8) * dt + a1;
        F(float, p, 0xbec) = r;
        if (!(r <= -0.01f)) F(float, p, 0xbec) = -0.01f;
    }
    float a2 = F(float, p, 0xbf4);
    if (a2 > zero) {
        float r = a2 - F(float, p, 0x9a8) * dt;
        F(float, p, 0xbf4) = r;
        if (!(r >= zero)) F(float, p, 0xbf4) = zero;
    } else if (a2 < zero) {
        float r = F(float, p, 0x9a8) * dt + a2;
        F(float, p, 0xbf4) = r;
        if (!(r <= zero)) F(float, p, 0xbf4) = zero;
    }
    float w = F(float, p, 0x9ac) * F(float, p, 0x9c4);
    w = w * dt;
    w = w * 0.0066666668f;
    F(float, p, 0xbf0) = w * F(float, p, 0x9c8) + F(float, p, 0xbf0);
    F(unsigned, q, 0x104) &= ~0x10000000u;
}
