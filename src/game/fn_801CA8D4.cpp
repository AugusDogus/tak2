#include "port/types.h"
#include "game/vtab.h"
struct Listener {
    char pad[0xc]; GP(Listener) next; char pad2[8];
    VS1(a) virtual void Handle(int a, int b, int c);
};
struct Chain { char pad[4]; GP(Listener) head; };
// Deliver (a, b, c) to every listener on the chain.
extern "C" void fn_801CA8D4(Chain* c, int a, int b, int d)
{
    for (Listener* n = c->head; n; n = n->next) n->Handle(a, b, d);
}
