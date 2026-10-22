#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/cross.h"
extern "C" Vec3f fn_801B0D30(char* o, Vec3f* p) {
    Vec3f u;
    Vec3f d = F(Vec3f, o, 0x21c) - *p;
    Vec3f t = F(Vec3f, o, 0x258) * F(Mtx33, o, 0x228);
    Vec3f c = Cross(d, t);
    u = c;
    return F(Vec3f, o, 0x24c) + u;
}
