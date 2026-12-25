#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
static inline float LengthSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
// Pushes the squared horizontal (x/z) distance between the entry's position (+0x34) and the owner's block position.
extern "C" void fn_801DFB84(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    Vec3f d = *(Vec3f*)(e + 0x34) - *(Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    fn_802AB5A4(o, ch, LengthSqXZ(d));
}
