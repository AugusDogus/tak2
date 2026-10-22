#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"

// out(3x3) = M(3x3) * R(3x3) (row vectors times matrix).
static inline void MulRot(F32* o, const F32* m, const F32* r) {
    o[0] = m[0] * r[0] + m[1] * r[3] + m[2] * r[6];
    o[1] = m[0] * r[1] + m[1] * r[4] + m[2] * r[7];
    o[2] = m[0] * r[2] + m[1] * r[5] + m[2] * r[8];
    o[3] = m[3] * r[0] + m[4] * r[3] + m[5] * r[6];
    o[4] = m[3] * r[1] + m[4] * r[4] + m[5] * r[7];
    o[5] = m[3] * r[2] + m[4] * r[5] + m[5] * r[8];
    o[6] = m[6] * r[0] + m[7] * r[3] + m[8] * r[6];
    o[7] = m[6] * r[1] + m[7] * r[4] + m[8] * r[7];
    o[8] = m[6] * r[2] + m[7] * r[5] + m[8] * r[8];
}

// World-space cache of a rigid body b: the body matrix R (b+0x40, packed 3x3) carries its local points
// (+0x1ec, +0x2dc), local frames (+0x1f8, +0x2e8) and the axis cross product u x q (u = +0x70, q = +0x1ec) into
// +0x21c (point), +0x228 (frame), +0x24c (point about +0x64), +0x258 (u in the local frame), +0x2ac (point), +0x2b8 (frame).
extern "C" void fn_801AFE8C(char* b) {
    F32* R = (F32*)(b + 0x40);
    Vec3f w1 = F(Vec3f, b, 0x1ec) * *(Mtx33*)R;
    Vec3f p1 = F(Vec3f, b, 0x34) + w1;
    F(Vec3f, b, 0x21c) = p1;
    MulRot((F32*)(b + 0x228), (F32*)(b + 0x1f8), R);
    Vec3f u = F(Vec3f, b, 0x70);
    Vec3f q = F(Vec3f, b, 0x1ec);
    Vec3f c = Vec3f(u.y * q.z - q.y * u.z, q.x * u.z - u.x * q.z, u.x * q.y - u.y * q.x);
    Vec3f w2 = c * *(Mtx33*)R;
    Vec3f p2 = F(Vec3f, b, 0x64) + w2;
    F(Vec3f, b, 0x24c) = p2;
    F32* M = (F32*)(b + 0x1f8);
    F(float, b, 0x258) = u.x * M[0] + u.y * M[1] + u.z * M[2];
    F(float, b, 0x25c) = u.x * M[3] + u.y * M[4] + u.z * M[5];
    F(float, b, 0x260) = u.x * M[6] + u.y * M[7] + u.z * M[8];
    Vec3f w3 = F(Vec3f, b, 0x2dc) * *(Mtx33*)R;
    Vec3f p3 = F(Vec3f, b, 0x34) + w3;
    F(Vec3f, b, 0x2ac) = p3;
    MulRot((F32*)(b + 0x2b8), (F32*)(b + 0x2e8), R);
}
