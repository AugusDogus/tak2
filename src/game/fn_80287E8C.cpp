#include "port/types.h"
struct Node { char pad[8]; U16 id; char pad2[0x7a]; GP(Node) next; };
extern "C" GP(Node) lbl_803D6EB8[];      // list head
// 1 when id is in use.
extern "C" int WindMgr__IsGroupIdInUse(int id)
{
    for (Node* n = lbl_803D6EB8[0]; n; n = n->next)
        if (n->id == id) return 1;
    return 0;
}
