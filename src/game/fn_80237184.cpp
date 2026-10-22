#include "port/types.h"
extern "C" int fn_8023723C(void* o, int a, int b);
// Computes the three derived values (+0x40, +0x44, +0x48) of every entry of the table at +0xc when the object (+0x14) has none yet; returns 0 when there is no object.
extern "C" int fn_80237184(char* o)
{
    char* c = PORT_F(char*, o, 0x14);
    if (!c) return 0;
    if (PORT_F(S32, c, 0x18) <= 0) {
        int n = PORT_F(S32, PORT_F(char*, o, 0xc), 0x18);
        if (n > 0) {
            int cnt = n;
            int off = 0;
            do {
                char* e = PORT_F(char*, PORT_F(char*, o, 0xc), 0x20) + off;
                off += 0x4c;
                PORT_F(S32, e, 0x40) = fn_8023723C(o, PORT_F(S32, e, 0x34), PORT_F(S32, e, 0x38));
                PORT_F(S32, e, 0x44) = fn_8023723C(o, PORT_F(S32, e, 0x38), PORT_F(S32, e, 0x3c));
                PORT_F(S32, e, 0x48) = fn_8023723C(o, PORT_F(S32, e, 0x3c), PORT_F(S32, e, 0x34));
            } while (--cnt);
        }
    }
    return 1;
}
