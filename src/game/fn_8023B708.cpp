#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
void fn_801CB398(void* t, void* p, int a, int b, int c, int d, int e);
}
// Forwards the arguments to the registry with the owner at +0x80.
extern "C" void fn_8023B708(char* o, int a, int b, int c, int d, int e)
{
    fn_801CB398(lbl_803D53E4, PORT_F(char*, o, 0x80), a, b, c, d, e);
}
