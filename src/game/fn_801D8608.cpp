#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the distance between the owner's position (+0x34 of its block) and the entry's position (+0x34).
extern "C" void fn_801D8608(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    Vec3f* a = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    Vec3f* b = (Vec3f*)(e + 0x34);
    Vec3f d = *a - *b;
    fn_802AB5A4(o, ch, d.Length());
}
