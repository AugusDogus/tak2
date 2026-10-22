#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8026557C(void* a, void* b);
void fn_80265600(void* p, void* a);
}
// Forwards the argument to the second member when the first accepts it.
extern "C" void fn_80264DF0(char* o, char* a)
{
    if (fn_8026557C(a, o + 0x38)) fn_80265600(o + 0x70, a);
}
