#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80264C58(int a, void* p);
void fn_802685BC(void* p);
void fn_8026A5CC(void* p, int v);
}
// Releases the entry referenced by the pointer slot and clears it.
extern "C" void fn_80264AB4(int a, GP(char)* pp)
{
    char* q = fn_80264C58(a, *pp);
    if (q) fn_802685BC(q);
    if (*pp) fn_8026A5CC(*pp, 3);
    *pp = 0;
}
