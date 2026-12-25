#include "port/types.h"
struct M { S32 v, m; };
extern "C" M kClass_Pickup[];
struct Node { GP(char) o; char pad[0x10]; GP(Node) next; };
struct List { char pad[0x14]; GP(Node) first; Node* Next(Node* n) { if (n) return n->next; return first; } };
extern "C" GP(List) gActorMgr;
extern "C" void fn_8009C0C4(char*, float);
extern "C" void fn_80118F90(char* p, char* self) { for (Node* n = gActorMgr->first; n; n = gActorMgr->Next(n)) { char* o = n->o; if (o && (PORT_F(S32, o, 0) & kClass_Pickup[0].m) == kClass_Pickup[0].v && o != self && PORT_F(S32, o, 0x63c)) fn_8009C0C4(o, 5.0f); } }
