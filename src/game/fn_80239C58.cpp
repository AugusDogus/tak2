#include "port/types.h"
extern "C" {
int fn_8023A764(void* n);
void fn_8023A778(void* n, int a);
}
// Finds the sibling-list node with the id and applies the argument to it.
extern "C" void fn_80239C58(char* o, int id, int a)
{
    char* n = PORT_F(char*, o, 0);
    if (n) do {
        if (id == fn_8023A764(n)) {
            fn_8023A778(n, a);
            break;
        }
        n = PORT_F(char*, n, 0x17c);
    } while (n);
}
