#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);   // in a1=3 out a2=3   (place the eye on a heading in degrees at a distance)
int Camera__TryComputeHeadingBetweenXZPoints(void*, float, float, float*);    // in a1=3 out a2=1   (integer args only; heading in degrees from a point to (x, z))
}
// Owns .rodata 0x8035F324-0x8035F32C (0.5, -1000): both literals are used only here.
// Camera__TryComputeHeadingBetweenXZPoints is declared (point, x, z, out): with the out pointer second one argument load is scheduled differently.
// Follow camera setup: target (+0x2c) is the focus object's position, eye (+0x20) the owner's position raised by
// 0.5; with a fixed heading (+0x38 not the -1000 "unset" value) the eye is swung to that heading at the current
// distance and raised to the owner's +0x38 height. The yaw (+0x60) is then taken from eye to target.
extern "C" void fn_80104A24(char* c)
{
    Vec3f* tgt = &F(Vec3f, c, 0x2c);
    Vec3f* eye = &F(Vec3f, c, 0x20);
    *tgt = F(Vec3f, F(GP(char), c, 0x14), 0x34);
    *eye = F(Vec3f, F(GP(char), c, 0x10), 0x34);
    eye->y += 0.5f;
    if (F(F32, c, 0x38) != -1000.0f) {
        Vec3f d;
        d = *tgt - *eye;
        float len = d.Length();
        MathUtil__OffsetPointXZByAngle(F(F32, c, 0x38), len, tgt, eye);
        eye->y = F(F32, F(GP(char), c, 0x10), 0x38) + 0.5f;
    }
    Camera__TryComputeHeadingBetweenXZPoints(tgt, eye->x, eye->z, &F(F32, c, 0x60));
}
