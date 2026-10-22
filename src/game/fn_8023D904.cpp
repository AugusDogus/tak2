#include "port/types.h"
// Sets or clears bit 0 of the owner's flags (+0x80, +2); clearing also sets +0x9c.
extern "C" void fn_8023D904(char* o, int on)
{
    if (on) {
        char* p = PORT_F(char*, o, 0x80);
        PORT_F(U16, p, 2) = PORT_F(U16, p, 2) | 1;
    } else {
        char* p = PORT_F(char*, o, 0x80);
        int one = 1;
        PORT_F(U16, p, 2) = PORT_F(U16, p, 2) & 0xfffe;
        PORT_F(S32, o, 0x9c) = one;
    }
}
