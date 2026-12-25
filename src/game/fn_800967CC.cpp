#include "port/types.h"
struct M { S32 v, m; };
struct Node { S32 o; char pad[0x10]; GP(Node) next; };
struct List {
    char pad[0x14]; GP(Node) first;
    int Has(int o) { for (Node* n = first; n; n = n->next) if (o == n->o) return 1; return 0; }
};
extern "C" M kClass_Pickup[];
extern "C" GP(List) gActorMgr;
extern "C" int ts_PopInt(char*, int);
extern "C" void ts_PushInt(char*, int, int);
extern "C" void CheckActorValid(char* p, int i)
{
    int o = ts_PopInt(p, i);
    int f = gActorMgr->Has(o);
    if (f && (PORT_F(S32, o, 0) & kClass_Pickup[0].m) == kClass_Pickup[0].v && PORT_F(S32, o, 0x5e0)) f = 0;
    ts_PushInt(p, i, f);
}
