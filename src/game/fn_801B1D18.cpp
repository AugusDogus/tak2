#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/cross.h"
extern "C" void fn_801B1D18(char* p, Vec3f* a, Vec3f* b) {
    F(Vec3f, p, 0x24c) = *a;
    F(Vec3f, p, 0x258) = *b;
    F(Vec3f, p, 0x70) = F(Vec3f, p, 0x258) * F(Mtx33, p, 0x1f8);
    Vec3f t = Cross(F(Vec3f, p, 0x70), F(Vec3f, p, 0x1ec));
    Vec3f u = t;
    Vec3f c = u * F(Mtx33, p, 0x40);
    F(Vec3f, p, 0x64) = F(Vec3f, p, 0x24c) - c;
}
