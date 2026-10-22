#include "port/types.h"
#include "game/vtab.h"
struct El { char d[0xb0]; El() {} };
// Constructor: stores the owner and capacity, allocates the entry array (0xb0 bytes each) when positive; returns the object.
extern "C" char* fn_8028016C(char* o, int n, int a)
{
    PORT_F(S32, o, 0) = a;
    PORT_F(S32, o, 8) = n;
    if (n <= 0) {
        PORT_F(S32, o, 0xc) = 0;
    } else {
        PORT_F(El*, o, 0xc) = new El[n];
    }
    int z = 0;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 0x10) = z;
    return o;
}
