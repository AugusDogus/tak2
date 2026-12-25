#include "port/types.h"
extern "C" {
int fn_8029B220(void* a, int b, int c);
void SecondaryModelSet__SetVisibilitySetByIndex(void* a, int b);
}
// Applies the argument to the owner (+0x80) when it has no controller, then to the controller (+0xa4).
extern "C" void fn_8023AE8C(char* o, int a)
{
    char* p = PORT_F(char*, o, 0x80);
    if (p && !PORT_F(S32, o, 0xa4)) fn_8029B220(p, a, 0);
    if (PORT_F(S32, o, 0xa4)) SecondaryModelSet__SetVisibilitySetByIndex(PORT_F(char*, o, 0xa4), a);
}
