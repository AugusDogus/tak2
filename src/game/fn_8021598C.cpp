#include "port/types.h"
extern "C" {
void fn_801BBA44(void* p);   // operator delete[]
void fn_801BB9E0(void* p);   // operator delete
}
// Destructor of the array holder: frees the array at +8 and the object when bit 0 of the flags is set.
extern "C" void fn_8021598C(char* o, int flags)
{
    char* a = PORT_F(char*, o, 8);
    if (a) delete[] a;
    PORT_F(S32, o, 8) = 0;
    if (flags & 1) delete o;
}
