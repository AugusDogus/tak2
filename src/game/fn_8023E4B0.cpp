#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_803814E0[]; }
// Constructor: links the entry into the owner's list (+0x84) and the group list (+0xc / +0x14).
extern "C" char* fn_8023E4B0(char* o, char* a, char* g)
{
    PORT_F(char*, o, 0x18) = lbl_803814E0;
    int z = 0;
    PORT_F(char*, o, 0) = a;
    PORT_F(S32, o, 4) = z;
    char* h = PORT_F(char*, a, 0x84);
    PORT_F(char*, o, 8) = h;
    if (h) PORT_F(char*, h, 4) = o;
    PORT_F(char*, PORT_F(char*, o, 0), 0x84) = o;
    PORT_F(S32, o, 0x10) = z;
    PORT_F(char*, o, 0xc) = g;
    char* n = PORT_F(char*, g, 0);
    PORT_F(char*, o, 0x14) = n;
    if (n) PORT_F(char*, n, 0x10) = o;
    PORT_F(char*, PORT_F(char*, o, 0xc), 0) = o;
    return o;
}
