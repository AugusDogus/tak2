#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/cross.h"
extern "C" int fn_801B1874(void*, Vec3f*, Vec3f*);
extern "C" void fn_801B16AC(char* p) {
    Vec3f* a = &F(Vec3f, p, 0x24c);
    Vec3f* b = &F(Vec3f, p, 0x258);
    if (fn_801B1874(p, a, b)) {
        F(Vec3f, p, 0x70) = *b * F(Mtx33, p, 0x1f8);
        Vec3f c = Cross(F(Vec3f, p, 0x70), F(Vec3f, p, 0x1ec)) * F(Mtx33, p, 0x40);
        F(Vec3f, p, 0x64) = *a - c;
    }
}
