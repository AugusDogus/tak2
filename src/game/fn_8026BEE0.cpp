#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382E08[], lbl_80382B9C[];
void fn_8026C088(void* o, void* t, unsigned a, int b);
}
// Constructor: clears the 32 slots, sets the table pointer and the defaults; returns the object.
extern "C" char* fn_8026BEE0(char* o)
{
    int z = 0;
    PORT_F(S32, o, 4) = z;
    PORT_F(char*, o, 0x98) = lbl_80382E08;
    S32* p = (S32*)(o + 0x84);
    for (int i = 0; i < 32; i++) {
        *p = 0;
        p--;
    }
    int y = 0;
    PORT_F(S32, o, 0) = y;
    fn_8026C088(o, lbl_80382B9C, 0x80000000, 1);
    PORT_F(S32, o, 0x94) = y;
    PORT_F(S32, o, 0x88) = -1;
    PORT_F(S32, o, 0x8c) = y;
    PORT_F(S32, o, 0x90) = y;
    return o;
}
