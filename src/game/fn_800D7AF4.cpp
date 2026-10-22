// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0,f3=3.0,f4=4.0
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0,f3=3.0,f4=-100.0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_80205134(char*, float, float, float);   // set the collision extents
}
// Equivalent (88.8%): the final world-position copy reads the temporary through a pointer here; literal pool 0x8035D324-0x8035D32C is private.
// Sets the creature's collision extents (also kept at +0xa9c) and its height (+0xaa8); unless the height is the
// -100 "unset" value, the local offset (0, height, 0) is stored at +0x288 and its world position (rotation +0x40,
// position +0x34) at +0x27c.
extern "C" void fn_800D7AF4(char* o, float x, float y, float z, float h)
{
    Vec3f up(0.0f, h, 0.0f);
    F(Vec3f, o, 0xa9c).Set(x, y, z);
    F(F32, o, 0xaa8) = h;
    fn_80205134(o, x, y, z);
    if (h != -100.0f) {
        F(Vec3f, o, 0x288) = up;
        F(Vec3f, o, 0x27c) = F(Vec3f, o, 0x288) * F(Mtx33, o, 0x40) + F(Vec3f, o, 0x34);
    }
}
