#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the squared distance between the entry's position (+0x34) and the owner's block position.
extern "C" void fn_801DFAD0(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    Vec3f d = PORT_F(Vec3f, e, 0x34) - PORT_F(Vec3f, PORT_F(char*, o, 0xc8), 0x34);
    fn_802AB5A4(o, ch, (d * d).Ref().Sum());
}
