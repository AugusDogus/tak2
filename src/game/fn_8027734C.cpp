#include "port/types.h"
#include "game/vtab.h"
// Sets or clears the flag bits (byte +1: 0x12, halfword +2: 0x1400).
extern "C" void fn_8027734C(char* o, int on)
{
    unsigned char b = PORT_F(unsigned char, o, 1);
    unsigned short h = PORT_F(U16, o, 2);
    if (on) {
        b |= 0x12;
        h |= 0x1400;
    } else {
        b &= 0xed;
        h &= 0xebff;
    }
    PORT_F(unsigned char, o, 1) = b;
    PORT_F(U16, o, 2) = h;
}
