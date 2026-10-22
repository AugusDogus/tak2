#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80269408(void* l, void* o);
char* fn_8026942C(void* l, void* o, void* n);
void fn_802685BC(void* n);
}
// Runs fn_802685BC on every entry of the object's list.
extern "C" void fn_80264B0C(char* o)
{
    char* n = fn_80269408(PORT_F(char*, o, 0x24), o);
    if (n) do {
        fn_802685BC(n);
        n = fn_8026942C(PORT_F(char*, o, 0x24), o, n);
    } while (n);
}
