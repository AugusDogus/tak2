#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803823D0[];
char* fn_80191044(char* d, const char* s, int n);   // strncpy
}
// Constructor: table pointer, name (31 chars) and counters; returns the object.
extern "C" char* fn_80265AA0(char* o, const char* s)
{
    PORT_F(char*, o, 0x28) = lbl_803823D0;
    fn_80191044(o, s, 0x1f);
    int z = 0;
    PORT_F(char, o, 0x1f) = 0;
    PORT_F(S32, o, 0x20) = z;
    PORT_F(S32, o, 0x24) = 1;
    return o;
}
