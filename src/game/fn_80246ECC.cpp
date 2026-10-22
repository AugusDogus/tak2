#include "port/types.h"
// Clears the flag (+0x3c) of the node reached through +0x184 and of its two subtrees (+0x5c, +0x60).
extern "C" void fn_80246ECC(char* a, char* b)
{
    char* n = PORT_F(char*, b, 0x184);
    PORT_F(S32, n, 0x3c) = 0;
    char* l = PORT_F(char*, n, 0x5c);
    if (l) fn_80246ECC(a, l);
    char* r = PORT_F(char*, n, 0x60);
    if (r) fn_80246ECC(a, r);
}
