#include "port/types.h"
struct Node { char pad[0xb4]; GP(Node) next; U16 id; };
extern "C" GP(Node) lbl_803D66F4[];      // list head
// 1 when id is in use.
extern "C" int ParticleMgr__IsGroupIdInUse(int id)
{
    for (Node* n = lbl_803D66F4[0]; n; n = n->next)
        if (n->id == id) return 1;
    return 0;
}
