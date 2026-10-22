#include "port/types.h"
extern "C" {
void fn_8029AEA0(void* a, int b, int c);
void fn_802803C0(void* a, int b);
}
// Applies the argument to the owner (+0x80) when it has no controller, then to the controller (+0xa4).
extern "C" void fn_8023AE1C(char* o, int a)
{
    char* p = PORT_F(char*, o, 0x80);
    if (p && !PORT_F(S32, o, 0xa4)) fn_8029AEA0(p, 0, a);
    if (PORT_F(S32, o, 0xa4)) fn_802803C0(PORT_F(char*, o, 0xa4), a);
}
