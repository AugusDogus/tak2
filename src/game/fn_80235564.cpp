#include "port/types.h"
extern "C" void fn_80231630(void* p, int v);
// Notifies every node of the list at +0x1c of the second object with 5.
extern "C" void fn_80235564(char* a, char* b)
{
    char* n = PORT_F(char*, b, 0x1c);
    if (n) do {
        fn_80231630(PORT_F(char*, n, 0x18), 5);
        n = PORT_F(char*, n, 0x28);
    } while (n);
}
