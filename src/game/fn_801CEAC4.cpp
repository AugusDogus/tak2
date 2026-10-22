#include "port/types.h"
#include "game/vtab.h"
struct Lst { char pad[4]; GP(Lst) next; VS4(a) virtual void Reset(); };
// Call Reset() on every listener of the list at +4.
extern "C" void fn_801CEAC4(char* o)
{
    for (Lst* n = PORT_F(Lst*, o, 4); n; n = n->next) n->Reset();
}
