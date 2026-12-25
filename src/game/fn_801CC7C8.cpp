#include "port/types.h"
struct Node { char pad[4]; GP(Node) next; S32 id; };
struct Holder { GP(Node) head; };
// True when the list of h holds a node whose id (at +8) equals id.
extern "C" int PartitionMgr__ListContains(void* self, Holder* h, int id)
{
    for (Node* n = h->head; n; n = n->next)
        if (n->id == id) return 1;
    return 0;
}
