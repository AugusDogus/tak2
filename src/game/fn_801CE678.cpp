#include "port/types.h"
#include "game/vtab.h"
struct Node { char pad[4]; GP(Node) next; VS1(a) virtual void Notify(int v); };
// Call Notify(o->0) on every node of the list at +4 (next pointer at +4 of each node).
extern "C" void TableSet__NotifyBeginLoad(char* o)
{
    for (Node* n = PORT_F(Node*, o, 4); n; n = n->next) n->Notify(PORT_F(S32, o, 0));
}
