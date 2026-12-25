#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018CF54(float x);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the horizontal (x/z) distance between the owner and the entry.
static inline void Inline1(Vec3f& d, int ch, char* o) { fn_802AB5A4(o, ch, fn_8018CF54(d.x * d.x + d.z * d.z)); }
extern "C" void fn_801D86C0(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    Vec3f* a = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    Vec3f* b = (Vec3f*)(e + 0x34);
    Vec3f d = *a - *b;
    Inline1(d, ch, o);
}
