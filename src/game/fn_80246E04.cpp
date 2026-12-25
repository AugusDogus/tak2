#include "port/types.h"
extern "C" {
void fn_80246ECC(void* a, void* b);
void fn_80246F24(void* a, void* b);
void fn_80246574(void* n);
}
// Updates all entries of the list at +0x14 (linked by +0x34): marks, resolves the two kinds of tree, then commits each.
extern "C" void ProtagonistGroup__ResolveAttachments(char* o)
{
    char* n = PORT_F(char*, o, 0x14);
    if (n) do {
        PORT_F(S32, n, 0x3c) = 2;
        n = PORT_F(char*, n, 0x34);
    } while (n);
    n = PORT_F(char*, o, 0x14);
    if (n) do {
        if (!PORT_F(S32, n, 0x54)) fn_80246ECC(o, PORT_F(char*, n, 0));
        n = PORT_F(char*, n, 0x34);
    } while (n);
    n = PORT_F(char*, o, 0x14);
    if (n) do {
        if (!PORT_F(S32, n, 0x1c)) fn_80246F24(o, PORT_F(char*, n, 0));
        n = PORT_F(char*, n, 0x34);
    } while (n);
    n = PORT_F(char*, o, 0x14);
    if (n) do {
        fn_80246574(n);
        n = PORT_F(char*, n, 0x34);
    } while (n);
}
