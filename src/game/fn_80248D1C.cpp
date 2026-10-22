#include "port/types.h"
extern "C" {
extern char lbl_80381418[];
void fn_801BBA44(void* p);   // operator delete[]
void fn_8023E73C(void* o, int flags);
}
// Destructor: restores the table, frees the array (+0x3c) and runs the base destructor.
extern "C" void fn_80248D1C(char* o, int flags)
{
    char* a = PORT_F(char*, o, 0x3c);
    PORT_F(char*, o, 0x34) = lbl_80381418;
    if (a) delete[] a;
    fn_8023E73C(o, flags);
}
