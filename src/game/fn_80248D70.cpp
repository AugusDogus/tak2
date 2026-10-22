#include "port/types.h"
extern "C" {
void fn_801BBA44(void* p);   // operator delete[]
int fn_8023E7CC(void* o);
}
// Frees the array (+0x3c) and runs the base clear.
extern "C" int fn_80248D70(char* o)
{
    char* a = PORT_F(char*, o, 0x3c);
    if (a) delete[] a;
    PORT_F(S32, o, 0x3c) = 0;
    return fn_8023E7CC(o);
}
