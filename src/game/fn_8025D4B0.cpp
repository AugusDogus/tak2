// ppcdiff-run: PPC_ARGS=a2=0
#include "port/types.h"
#include "game/vtab.h"
struct Ch { char d[0x3c]; VS2(a) virtual void Act(); VS1(b) virtual void Free(int flags); };   // vptr at +0x3c, slots 2 (Act) and 4 (Free)
// Removes node n from the list at +0x1c8 (v == 0) and releases it, or just activates it.
extern "C" int fn_8025D4B0(char* o, char* n, int v)
{
    if (!n) return 0;
    if (v == 0) {
        char* l = o + 0x1c8;
        if (PORT_F(char*, o, 0x1c8) == n) PORT_F(S32, o, 0x1c8) = PORT_F(S32, n, 0x38);
        else PORT_F(S32, PORT_F(char*, n, 0x34), 0x38) = PORT_F(S32, n, 0x38);
        if (PORT_F(char*, l, 4) == n) PORT_F(S32, l, 4) = PORT_F(S32, n, 0x34);
        else PORT_F(S32, PORT_F(char*, n, 0x38), 0x34) = PORT_F(S32, n, 0x34);
        int z = PORT_F(S32, l, 8);
        if (z) {
            if (n) ((Ch*)n)->Free(3);
        } else {
            PORT_F(S32, n, 0x34) = z;
            PORT_F(S32, n, 0x38) = z;
        }
        PORT_F(S32, l, 0xc) = PORT_F(S32, l, 0xc) - 1;
    } else {
        ((Ch*)n)->Act();
    }
    return 1;
}
