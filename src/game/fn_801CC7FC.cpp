#include "port/types.h"
struct Cb { S32 pad; GP(Cb) next; GFN(void, fn, (void*)); GP(void) arg; };
struct O { char pad[0x154]; S32 on; char pad2[0x10]; GP(Cb) cbs; };
extern "C" {
void fn_801CC884(O*, int);
void fn_801CCA50(O*);
void PartitionMgr__ServiceFileRead(O*);
void PartitionMgr__LoadNextPartition(O*, int);
}
extern "C" void PartitionMgr__Update(O* o)
{
    fn_801CC884(o, 0);
    fn_801CCA50(o);
    PartitionMgr__ServiceFileRead(o);
    PartitionMgr__LoadNextPartition(o, 1);
    if (o->on) {
        Cb* n = o->cbs;
        if (n) do {
            n->fn(n->arg);
            n = n->next;
        } while (n);
        o->on = 0;
    }
}
