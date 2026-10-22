#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
// Sets the entry's velocity (+0x288) from the channel vector (z first) and recomputes its world velocity (+0x27c) = velocity rotated by the matrix at +0x40 plus the position (+0x34).
extern "C" void fn_801D9860(char* o, int ch)
{
    float z = fn_802AB6B8(o, ch);
    float y = fn_802AB6B8(o, ch);
    float x = fn_802AB6B8(o, ch);
    char* g = fn_801D5FBC(o, ch, 0);
    Vec3f v(x, y, z);
    PORT_F(Vec3f, g, 0x288) = v;
    PORT_F(Vec3f, g, 0x27c) = PORT_F(Vec3f, g, 0x288) * PORT_F(Mtx33, g, 0x40) + PORT_F(Vec3f, g, 0x34);
}
