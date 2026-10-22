#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/cross.h"
// Apply impulse J at world point P: accumulates linear (+0x324) and angular (+0x330) velocity.
extern "C" void fn_801B5CF8(char* p, Vec3f* J, Vec3f* P) {
    Mtx33& M = F(Mtx33, p, 0x228);
    Vec3f w;
    w.x = J->x * M.m[0] + J->y * M.m[1] + J->z * M.m[2];
    w.y = J->x * M.m[3] + J->y * M.m[4] + J->z * M.m[5];
    w.z = J->x * M.m[6] + J->y * M.m[7] + J->z * M.m[8];
    F(Vec3f, p, 0x324) += w;
    Vec3f d = *P - F(Vec3f, p, 0x21c);
    Vec3f q;
    q.x = d.x * M.m[0] + d.y * M.m[1] + d.z * M.m[2];
    q.y = d.x * M.m[3] + d.y * M.m[4] + d.z * M.m[5];
    q.z = d.x * M.m[6] + d.y * M.m[7] + d.z * M.m[8];
    Vec3f c = Cross(q, w);
    F(Vec3f, p, 0x330) += c;
    F(int, p, 0x344) = 1;
}
