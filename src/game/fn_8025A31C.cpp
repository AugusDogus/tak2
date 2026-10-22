#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801BBA44(void* p);   // operator delete[]
void fn_801CDADC(void* o, int flags);
}
// Frees the array (+0x28) and runs the base destructor.
extern "C" void fn_8025A31C(char* o, int flags)
{
    char* a = PORT_F(char*, o, 0x28);
    if (a) delete[] a;
    fn_801CDADC(o, flags);
}
