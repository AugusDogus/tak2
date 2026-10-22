#include "port/types.h"
#include "game/vtab.h"
// Sets or clears the flag (bit 3 of the byte at +4) on the four entries (from +0xf0), or only on entry idx (-1 = all).
extern "C" void fn_8026F95C(char* o, int on, int idx)
{
    char* p = o + 0xf0;
    for (int i = 0; i < 4; i++) {
        char* e = PORT_F(char*, p, 0);
        p += 4;
        if (e) {
            if (idx == -1 || idx == i) {
                unsigned char b = PORT_F(unsigned char, e, 4);
                if (on) b |= 8;
                else b &= 0xf7;
                PORT_F(unsigned char, e, 4) = b;
            }
        }
    }
}
