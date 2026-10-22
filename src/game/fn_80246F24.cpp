#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80246550(void* n);
void fn_80246ECC(void* a, void* b);
}
struct Ob { char d[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS7(e) virtual void Visit(); };   // vptr at +0x30, slot 39
// Walks the tree (+0x24 / +0x28 children): flagged nodes (+0x3c) call the visitor, reset and clear their subtree.
extern "C" void fn_80246F24(char* a, char* b)
{
    char* n = PORT_F(char*, b, 0x184);
    if (PORT_F(S32, n, 0x3c)) {
        PORT_F(Ob*, n, 0)->Visit();
        fn_80246550(n);
        fn_80246ECC(a, PORT_F(char*, n, 0));
    }
    char* l = PORT_F(char*, n, 0x24);
    if (l) fn_80246F24(a, l);
    char* r = PORT_F(char*, n, 0x28);
    if (r) fn_80246F24(a, r);
}
