#include "port/types.h"
struct Gl;
extern "C" {
extern GP(Gl) lbl_80405778;
extern char lbl_803C5D1C[];
void fn_80202124(char* p);   // r3 = the node's object (PORT proto_asm 2026-10-06)
}
struct Nd { GP(char) obj; char pad[0x10]; GP(Nd) next; };
struct Gl { char pad[0x14]; GP(Nd) head; };
// Clears the count, then walks the list calling fn_80202124 for each node whose first word matches the mask test.
extern "C" void fn_801E1C9C(char* o)
{
    PORT_F(S32, o, 0) = 0;
    Nd* n = lbl_80405778->head;
    if (n) do {
        if ((PORT_F(S32, n->obj, 0) & PORT_F(S32, lbl_803C5D1C, 4)) == PORT_F(S32, lbl_803C5D1C, 0))
            fn_80202124(n->obj);
        n = n ? n->next : lbl_80405778->head;
    } while (n);
}
