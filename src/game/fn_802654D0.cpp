#include "port/types.h"
#include "game/vtab.h"
extern "C" char* strcpy(char* d, const char* s);   // strcpy
// Copies the parameter block (name at +0x64 of the source, flag bit 0, five values) into this record; returns it.
extern "C" char* AmbientTrack__InitFromDef(char* o, char* p)
{
    strcpy(o, p + 0x64);
    PORT_F(S32, o, 0x20) = PORT_F(S32, p, 0) & 1;
    PORT_F(F32, o, 0x24) = PORT_F(F32, p, 0x84);
    PORT_F(S32, o, 0x28) = PORT_F(S32, p, 0x88);
    PORT_F(S32, o, 0x2c) = PORT_F(S32, p, 0x8c);
    PORT_F(F32, o, 0x30) = PORT_F(F32, p, 0x90);
    PORT_F(F32, o, 0x34) = PORT_F(F32, p, 0x94);
    return o;
}
