#include "port/types.h"
#include "math/vec.h"
#include "game/cross.h"
#define F(T, p, off) PORT_F(T, p, off)

// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000
// Velocity of the rigid body at world point p: linear velocity (+0x49c) plus (centre (+0x46c) - p) x the world angular
// velocity (body-space +0x70 through the orientation +0x40).
extern "C" Vec3f fn_801840DC(char* b, const Vec3f* p) {
    Vec3f c;
    Vec3f d = F(Vec3f, b, 0x46c) - *p;
    Vec3f w = F(Vec3f, b, 0x70) * F(Mtx33, b, 0x40);
    c = Cross(d, w);
    return F(Vec3f, b, 0x49c) + c;
}
