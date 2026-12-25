#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5E5C[];
struct Node { GP(char) o; char pad[0x10]; GP(Node) next; };
struct List { char pad[0x14]; GP(Node) first; Node* Next(Node* n) { if (n) return n->next; return first; } };
extern "C" GP(List) lbl_80405778;
extern "C" void fn_8009C0C4(char*, float);
extern "C" void fn_80118F90(char* p, char* self) { for (Node* n = lbl_80405778->first; n; n = lbl_80405778->Next(n)) { char* o = n->o; if (o && (PORT_F(S32, o, 0) & lbl_803C5E5C[0].m) == lbl_803C5E5C[0].v && o != self && PORT_F(S32, o, 0x63c)) fn_8009C0C4(o, 5.0f); } }
