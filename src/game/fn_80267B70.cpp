#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80381E60[];
void fn_80268A1C(void* o);
float fn_8025E640(void* p);
}
// Refreshes; when the value (+0x98) is small, reloads it from the object at +4.
extern "C" void Voice3D__RandomizeVariation(char* o)
{
    fn_80268A1C(o);
    if (__builtin_fabsf(PORT_F(F32, o, 0x98)) < lbl_80381E60[0]) PORT_F(F32, o, 0x98) = fn_8025E640(PORT_F(char*, o, 4));
}
