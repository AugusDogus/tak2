#include "port/types.h"
#include "game/vtab.h"
// Pushes the node at the head of the list (+4) and links it back to the owner.
extern "C" void fn_80281F80(char* o, char* n)
{
    PORT_F(S32, n, 8) = PORT_F(S32, o, 4);
    PORT_F(char*, o, 4) = n;
    PORT_F(char*, n, 0xc) = o;
}
