#include "port/types.h"
#include "game/vtab.h"
struct P2 { S32 a, b; };
// Copies the pair into entry i (8 bytes each) of the table.
extern "C" void fn_8026B0BC(P2* t, int i, P2* p)
{
    t[i] = *p;
}
