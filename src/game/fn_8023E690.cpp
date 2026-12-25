#include "port/types.h"
// Moves the entry after p (head of the group list when p is 0) in the doubly linked list (+0x10 prev, +0x14 next, +0xc group).
extern "C" void ActorNode__InsertAfter(char* o, char* p)
{
    char* pr = PORT_F(char*, o, 0x10);
    if (pr) PORT_F(S32, pr, 0x14) = PORT_F(S32, o, 0x14);
    else PORT_F(S32, PORT_F(char*, o, 0xc), 0) = PORT_F(S32, o, 0x14);
    char* nx = PORT_F(char*, o, 0x14);
    if (nx) PORT_F(S32, nx, 0x10) = PORT_F(S32, o, 0x10);
    PORT_F(char*, o, 0x10) = p;
    if (!p) {
        char* g = PORT_F(char*, o, 0xc);
        PORT_F(S32, o, 0x14) = PORT_F(S32, g, 0);
        PORT_F(char*, g, 0) = o;
    } else {
        PORT_F(S32, o, 0x14) = PORT_F(S32, p, 0x14);
        PORT_F(char*, p, 0x14) = o;
    }
    char* n2 = PORT_F(char*, o, 0x14);
    if (n2) PORT_F(char*, n2, 0x10) = o;
}
