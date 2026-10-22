#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_80280EEC(void* p);
}
// Pushes a new node holding the id at the head of the list (+8) and counts it (+0x18).
extern "C" void fn_802814A0(char* o, int id)
{
    char* n = fn_80280EEC(fn_801BB8D8(0xc));
    PORT_F(S32, n, 4) = 0;
    PORT_F(S32, n, 8) = PORT_F(S32, o, 8);
    PORT_F(char*, o, 8) = n;
    PORT_F(S32, n, 0) = id;
    PORT_F(S32, o, 0x18) = PORT_F(S32, o, 0x18) + 1;
}
