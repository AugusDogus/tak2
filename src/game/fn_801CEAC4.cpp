#include "port/types.h"
#include "game/vtab.h"
struct Lst { char pad[4]; GP(Lst) next; VS4(a) virtual void Reset(); };
// Call Reset() on every listener of the list at +4.
extern "C" void TableSet__ClearAll(char* o)
{
    for (Lst* n = PORT_F(Lst*, o, 4); n; n = n->next) n->Reset();
}
