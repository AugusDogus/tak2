#include "port/types.h"
struct M { S32 v, m; };
struct Node { S32 o; char pad[0x10]; GP(Node) next; };
struct List {
    char pad[0x14]; GP(Node) first;
    int Has(int o) { for (Node* n = first; n; n = n->next) if (o == n->o) return 1; return 0; }
};
extern "C" M lbl_803C5E5C[];
extern "C" GP(List) lbl_80405778;
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_800967CC(char* p, int i)
{
    int o = fn_802AB650(p, i);
    int f = lbl_80405778->Has(o);
    if (f && (PORT_F(S32, o, 0) & lbl_803C5E5C[0].m) == lbl_803C5E5C[0].v && PORT_F(S32, o, 0x5e0)) f = 0;
    fn_802AB564(p, i, f);
}
