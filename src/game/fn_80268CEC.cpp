#include "port/types.h"
#include "game/vtab.h"
extern "C" char* fn_80191044(char* d, const char* s, int n);   // strncpy
// Constructor: copies the name (63 chars), stores the id (+0x40) and terminates the name; returns the object.
extern "C" char* fn_80268CEC(char* o, const char* s, int id)
{
    fn_80191044(o, s, 0x3f);
    int z = 0;
    PORT_F(S32, o, 0x40) = id;
    PORT_F(char, o, 0x3f) = z;
    return o;
}
