#include "port/types.h"
#include "game/vtab.h"
extern "C" char* fn_80190DEC(char* d, const char* s);   // strcpy
// Copies the record (name and fields); returns the destination.
extern "C" char* fn_80265600(char* a, char* b)
{
    fn_80190DEC(a, b);
    PORT_F(S32, a, 0x20) = PORT_F(S32, b, 0x20);
    PORT_F(F32, a, 0x24) = PORT_F(F32, b, 0x24);
    PORT_F(S32, a, 0x28) = PORT_F(S32, b, 0x28);
    PORT_F(S32, a, 0x2c) = PORT_F(S32, b, 0x2c);
    PORT_F(F32, a, 0x30) = PORT_F(F32, b, 0x30);
    PORT_F(F32, a, 0x34) = PORT_F(F32, b, 0x34);
    return a;
}
