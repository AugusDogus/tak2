// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct Node {
    char pad0[0x1c];
    S32 busy;
    char pad20[8];
    S32 child;
    int Idle() {
        int r = 0;
        if (!busy) r = child == 0;
        return r;
    }
};
struct Owner {
    char pad0[0x184];
    GP(Node) node;
};
// True when there is no node at +0x184 or it has neither the flag (+0x1c) nor a child (+0x28).
extern "C" int fn_80250C20(Owner* o)
{
    Node* n = o->node;
    return !n || n->Idle();
}
