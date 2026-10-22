#include "port/types.h"
extern "C" {
extern char lbl_8037B890[];   // vtable
void fn_801BBA44(void* p);    // operator delete[]
void fn_801CA458(void* o, int flags);
}
// Destructor: frees the buffer at +0x1c, then the base destructor.
extern "C" void fn_801CDADC(char* o, int flags)
{
    PORT_F(void*, o, 0x18) = lbl_8037B890;
    if (PORT_F(void*, o, 0x1c)) fn_801BBA44(PORT_F(void*, o, 0x1c));
    fn_801CA458(o, flags);
}
