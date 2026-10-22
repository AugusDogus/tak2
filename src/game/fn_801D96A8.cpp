#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_802AB6B8(void* o, int ch);
// Adds the channel vector (z first), scaled per axis by the owner's factors (+0x2c4), to the owner's velocity (+0x288) and recomputes the world velocity (+0x27c) = velocity rotated by the matrix at +0x40 plus the position (+0x34).
extern "C" void fn_801D96A8(char* o, int ch)
{
    Vec3f v;
    v.z = fn_802AB6B8(o, ch);
    v.y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    Vec3f A = PORT_F(Vec3f, g, 0x2c4);
    Vec3f s(v.x * A.x, v.y * A.y, v.z * A.z);
    Vec3f vel = PORT_F(Vec3f, g, 0x288);
    Vec3f nv = vel + s;
    PORT_F(Vec3f, g, 0x288) = nv;
    PORT_F(Vec3f, g, 0x27c) = PORT_F(Vec3f, g, 0x288) * PORT_F(Mtx33, g, 0x40) + PORT_F(Vec3f, g, 0x34);
}
