#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_803D61F4[];
void fn_8028741C(void* a, int b);
}
// Forwards the argument to the object of every node with the given id.
extern "C" void fn_80284458(int id, int a)
{
    char* n = lbl_803D61F4[0];
    if (n) do {
        if (PORT_F(S32, n, 8) == id) fn_8028741C(PORT_F(char*, n, 0), a);
        n = PORT_F(char*, n, 4);
    } while (n);
}
